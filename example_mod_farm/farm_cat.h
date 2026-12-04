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

#ifndef FARM_CAT_H
#define FARM_CAT_H

#include <any>
#include <chrono>
#include <memory>

#include "farm_api.h"
#include "listener_base.h"
#include "support/logger/logger.h"
#include "workable.h"

class Cat : public ListenerBase
{
public:
    Cat() = default;
    ~Cat() override = default;

    void startLeaveCountdown()
    {
        auto wf = makeWorkflow();
        auto w = makeWork
        (
            [this] 
            { 
                logInfo("BabyCat left the farm");
                dynClearListen();
            }
        );
        w->setTimingPolicy(DelayOncePolicy::make(std::chrono::seconds(15)));
        w->ensureLife(weak_from_this());
        wf->add(w);
        (void)submitWorkable(wf);
    }

protected:
    void regMessageHandlers(KeyedMessageHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_FARM, MESSAGE_CALLING_BABYCAT},
                    bindHandler(this, &Cat::handleCalling));
    }

    void initDynListen(MessageCollection& out) override
    {
        out.emplace_back(DeliveryKey{MODULE_FARM, MESSAGE_CALLING_BABYCAT});
    }

private:
    void handleCalling(const std::any& data)
    {
        (void)data;
        logInfo("Meow!");
        (void)publishEvent(MODULE_FARM, EVENT_MEOW, NullData{});
    }
};

#endif // FARM_CAT_H