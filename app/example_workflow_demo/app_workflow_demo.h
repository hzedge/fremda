#ifndef APP_WORKFLOW_DEMO_H
#define APP_WORKFLOW_DEMO_H

#include <memory>

#include "app_base.h"
#include "system_control_service.h"
#include "workflow_demo_runner.h"

class AppWorkflowDemo final : public AppBase
{
public:
    AppWorkflowDemo() : runner_(std::make_shared<WorkflowDemoRunner>()) {}
    ~AppWorkflowDemo() override = default;

    AppWorkflowDemo(const AppWorkflowDemo&) = delete;
    AppWorkflowDemo& operator=(const AppWorkflowDemo&) = delete;

private:
    logger::LoggerSingleton::Config buildLoggerCfg() override
    {
        logger::LoggerSingleton::Config cfg;
        cfg.mode           = logger::LoggerSingleton::Mode::Async;
        cfg.level          = logger::LoggerSingleton::Level::Trace;
        cfg.flush_level    = logger::LoggerSingleton::Level::Warn;
        cfg.log_dir        = "./logs";
        cfg.base_name      = "workflow_demo";
        cfg.enable_console = true;
        cfg.enable_file    = true;
        return cfg;
    }

    SystemSeeds::DeliverySymbols buildEventTable() override
    {
        return {};   // 本demo不注册额外事件
    }

    SystemSeeds::DeliverySymbols buildMessageTable() override
    {
        return {};
    }

    void buildRegistrations(SystemSeeds::KeyedSubscribers& subscribersReg,
                            SystemSeeds::KeyedListeners& listenersReg) override
    {
        subscribersReg =
        {
            { { MODULE_SYSTEM_CONTROL, EVENT_SYSCTRL_SYSTEM_STARTED }, { runner_ } },
        };
        (void)listenersReg; 
    }

    void buildlayouts(SystemLayouts& layouts) override
    {
        layouts.workerThreads = 4;
    }

    void cleantmp() override {}

    std::shared_ptr<WorkflowDemoRunner> runner_;
};

#endif // APP_WORKFLOW_DEMO_H