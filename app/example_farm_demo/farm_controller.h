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

#ifndef FARM_CONTROLLER_H
#define FARM_CONTROLLER_H

#include <any>
#include <chrono>
#include <memory>

#include "farm_api.h"
#include "farm_cat.h"
#include "subscriber_base.h"
#include "subscription_service.h"
#include "system_control_service.h"
#include "support/logger/logger.h"
#include "workable.h"

class FarmController : public SubscriberBase
{
public:
    FarmController() = default;
    ~FarmController() override = default;

protected:
    void regEventHandlers(KeyedEventHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_SYSTEM_CONTROL, EVENT_SYSCTRL_SYSTEM_STARTED},
                    bindHandler(this, &FarmController::handleSystemStarted));
        out.emplace(DeliveryKey{MODULE_FARM, EVENT_TV_ON},
                    bindHandler(this, &FarmController::handleTvOn));
    }

    void initDynSubscribe(EventCollection& out) override {}

private:
    void handleSystemStarted(const std::any& data)
    {
        (void)data;
        logInfo("FarmController sends crow message");
        (void)sendMessage(MODULE_FARM, MESSAGE_ROOSTER_CROW, NullData{});
    }

    void handleTvOn(const std::any& data)
    {
        (void)data;
        auto wf = makeWorkflow();
        auto w = makeWork([this] { makeCatAppear(); });
        w->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(5)));
        w->ensureLife(weak_from_this());
        wf->add(w);
        (void)submitWorkable(wf);
    }

    void makeCatAppear()
    {
        cat_ = std::make_shared<Cat>();
        cat_->bindDelivery(deliveryQueue(), eventTable(), messageTable());
        cat_->initDynListener(); 
        logInfo("A little cat walks in the farm");

        (void)publishEvent(MODULE_FARM, EVENT_CAT_APPEARED, NullData{});
        cat_->startLeaveCountdown();
    }

    std::shared_ptr<Cat> cat_;   // 持有引用，保证小猫对象存活到应用结束
};

#endif // FARM_CONTROLLER_H