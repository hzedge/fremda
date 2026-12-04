#ifndef WORKFLOW_DEMO_RUNNER_H
#define WORKFLOW_DEMO_RUNNER_H

#include <any>
#include <chrono>
#include <memory>

#include "subscriber_base.h"
#include "system_control_service.h"
#include "support/logger/logger.h"
#include "workable.h"

// 验证Workflow组合模式 + 定时：
//   root(Workflow, repeat forever delay 1s)
//     ├─ A(Work, immediate)
//     ├─ B(Workflow, immediate)
//     │    ├─ B1(Work, immediate)
//     │    └─ B2(Work, immediate)
//     ├─ C(Workflow, immediate)
//     │    ├─ C1(Workflow)
//     │    │    ├─ C1_1(Work, delay 1s)
//     │    │    └─ C1_2(Work, delay 1s)
//     │    ├─ C2(Workflow)
//     │    │    ├─ C2_1(Workflow)
//     │    │    │    ├─ C2_1_1(Work, delay 1s)
//     │    │    │    ├─ C2_1_2(Work, delay 1s)
//     │    │    │    └─ C2_1_3(Work, delay 1s)
//     │    │    └─ C2_2(Workflow)
//     │    │         ├─ C2_2_1(Work, delay 1s)
//     │    │         └─ C2_2_2(Work, delay 1s)
//     │    └─ C3(Work, delay 1s)
//     └─ D(Workflow, RepeatTimes 1s 3)
//          ├─ D1(Work, immediate)
//          └─ D2(Work, delay 1s)
class WorkflowDemoRunner : public SubscriberBase
{
public:
    WorkflowDemoRunner() = default;
    ~WorkflowDemoRunner() override = default;

protected:
    void regEventHandlers(KeyedEventHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_SYSTEM_CONTROL, EVENT_SYSCTRL_SYSTEM_STARTED},
                    bindHandler(this, &WorkflowDemoRunner::onSystemStarted));
    }

    void initDynSubscribe(EventCollection& out) override {}

private:
    void onSystemStarted(const std::any& data)
    {
        (void)data;   // NullData
        logInfo("WorkflowDemo: submit a composite workflow");
        (void)submitWorkable(buildWorkflow());
    }

    std::shared_ptr<Work> makeDelayedLeaf(const char* name)
    {
        auto w = makeWork([name] { logInfo("WorkflowDemo: execute {}", name); });
        w->setTimingPolicy(DelayOncePolicy::make(std::chrono::milliseconds(1000)));
        return w;
    }

    std::shared_ptr<Workable> buildWorkflow()
    {
        auto root = makeWorkflow();
        handleOfRoot_ = root->handle();
        root->setTimingPolicy(RepeatForeverPolicy::make(std::chrono::milliseconds(1000)));

        auto a = makeWork
        (
            [this] 
            { 
                ++round_;
                logInfo("WorkflowDemo: ************ round {} ************", round_); 
                logInfo("WorkflowDemo: execute A"); 
            }
        );
        a->ensureLife(weak_from_this());
        handleOfA_ = a->handle();
        root->add(a);

        // B 在 C 前面，拆成 B1/B2
        auto b = makeWorkflow();
        handleOfB_ = b->handle();
        b->add(makeWork([] { logInfo("WorkflowDemo: execute B1"); }));
        b->add(makeWork([] { logInfo("WorkflowDemo: execute B2"); }));
        root->add(b);

        auto c = buildC();
        handleOfC_ = c->handle();
        root->add(c);

        auto d = buildD();
        handleOfD_ = d->handle();
        root->add(d);

        auto checkCancelWork = makeWork([this] { checkCancel(); });
        checkCancelWork->ensureLife(weak_from_this());
        root->add(checkCancelWork);
        return root;
    }

    std::shared_ptr<Workable> buildC()
    {
        auto c = makeWorkflow();

        auto c1 = makeWorkflow();
        c1->add(makeDelayedLeaf("C1_1"));
        c1->add(makeDelayedLeaf("C1_2"));
        c->add(c1);

        auto c2 = makeWorkflow();
        auto c21 = makeWorkflow();
        c21->add(makeDelayedLeaf("C2_1_1"));
        c21->add(makeDelayedLeaf("C2_1_2"));
        c21->add(makeDelayedLeaf("C2_1_3"));
        c2->add(c21);
        auto c22 = makeWorkflow();
        c22->add(makeDelayedLeaf("C2_2_1"));
        c22->add(makeDelayedLeaf("C2_2_2"));
        c2->add(c22);
        c->add(c2);

        c->add(makeDelayedLeaf("C3"));
        return c;
    }

    std::shared_ptr<Workable> buildD()
    {
        auto d = makeWorkflow();
        // D自身延时1秒 + 重复3次
        d->setTimingPolicy(RepeatTimesPolicy::make(std::chrono::milliseconds(1000), 3));

        auto d1 = makeWork([] { logInfo("WorkflowDemo: execute D1"); }); // 不设延时

        auto d2 = makeWork([] { logInfo("WorkflowDemo: execute D2"); });
        d2->setTimingPolicy(DelayOncePolicy::make(std::chrono::milliseconds(1000))); // 设延时

        d->add(d1);
        d->add(d2);
        return d;
    }

    void checkCancel()
    {
        if (1 == round_)
        {
            auto cancelB = makeWork
            (
                [this]
                {
                    logInfo("WorkflowDemo: CANCEL ---> B");
                    (void)cancelWorkable(handleOfB_);
                }
            );
            cancelB->ensureLife(weak_from_this());
            (void)submitWorkable(cancelB);
        }
        else if (2 == round_)
        {
            auto cancelD = makeWork
            (
                [this]
                {
                    logInfo("WorkflowDemo: CANCEL ---> D");
                    (void)cancelWorkable(handleOfD_);
                }
            );
            cancelD->ensureLife(weak_from_this());
            (void)submitWorkable(cancelD);
        }
        else if (3 == round_)
        {
            auto cancelRoot = makeWork
            (
                [this]
                {
                    logInfo("WorkflowDemo: CANCEL ---> Root");
                    (void)cancelWorkable(handleOfRoot_);
                }
            );
            cancelRoot->ensureLife(weak_from_this());
            (void)submitWorkable(cancelRoot);
        }
    }

private:
    uint64_t round_ = 0;

    WorkHandle handleOfRoot_ = 0;
    WorkHandle handleOfA_    = 0;
    WorkHandle handleOfB_    = 0;
    WorkHandle handleOfC_    = 0;
    WorkHandle handleOfD_    = 0;
};

#endif // WORKFLOW_DEMO_RUNNER_H