// Copyright (c) 2026 hzedge. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef FARM_FARMER_H
#define FARM_FARMER_H

#include <any>
#include <chrono>
#include <memory>

#include "deliverable.h"      // NullData
#include "farm_api.h"
#include "subscriber_base.h"
#include "support/logger/logger.h"
#include "workable.h"

class Farmer : public SubscriberBase
{
public:
    Farmer() = default;
    ~Farmer() override = default;

protected:
    void regEventHandlers(KeyedEventHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_ROOSTER_CROW},
                    bindHandler(this, &Farmer::handleRoosterCrow));
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_TV_ON},
                    bindHandler(this, &Farmer::handleTvOn));
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_TV_OFF},
                    bindHandler(this, &Farmer::handleTvOff));
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_CAT_APPEARED},
                    bindHandler(this, &Farmer::handleCatAppeared));
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_MEOW},
                    bindHandler(this, &Farmer::handleMeow));
    }

    void initDynSubscribe(EventCollection& out) override {}

private:
    void handleRoosterCrow(const std::any& data)
    {
        (void)data;   // RoosterCrowData

        auto wf = makeWorkflow();
        auto w1 = makeWork([] { logInfo("Farmer wakes up in 3s..."); });
        wf->add(w1);

        auto w2 = makeWork([] { logInfo("Farmer wakes up in 2s..."); });
        w2->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(1)));
        wf->add(w2);

        auto w3 = makeWork([] { logInfo("Farmer wakes up in 1s..."); });
        w3->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(1)));
        wf->add(w3);

        auto woke = makeWork([] { logInfo("Farmer woke up."); });
        woke->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(1)));
        wf->add(woke);

        auto turnOn = makeWork
        (
            [this] 
            { 
                logInfo("Farmer sends message '{}:{}'", MODULE_FARM, MESSAGE_TV_TURN_ON);
                (void)sendMessage(MODULE_FARM, MESSAGE_TV_TURN_ON, NullData{});
            }
        );
        turnOn->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(3)));
        turnOn->ensureLife(weak_from_this());
        wf->add(turnOn);

        (void)submitWorkable(wf);
    }

    void handleTvOn(const std::any& data)
    {
        (void)data;
        logInfo("Farmer is happy");
    }

    void handleTvOff(const std::any& data)
    {
        (void)data;

        auto wf = makeWorkflow();
        auto w = makeWork([] { logInfo("What a wonderful day"); });
        w->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(5)));
        wf->add(w);
        (void)submitWorkable(wf);
    }

    void handleCatAppeared(const std::any& data)
    {
        (void)data;
        logInfo("Farmer sees the little cat");
        logInfo("Farmer calls her BabyCat");

        auto wf = makeWorkflow();

        auto repeat = makeWork
        (
            [this] 
            { 
                logInfo("Farmer calls BabyCat");
                (void)sendMessage(MODULE_FARM, MESSAGE_CALLING_BABYCAT, NullData{});
            }
        );
        repeat->setTimingPolicy(RepeatForeverPolicy::make(std::chrono::seconds(3)));
        repeat->ensureLife(weak_from_this());
        wf->add(repeat);
        (void)submitWorkable(wf);
    }

    void handleMeow(const std::any& data)
    {
        (void)data;
        logInfo("farmer is happy");
    }
};

#endif // FARM_FARMER_H