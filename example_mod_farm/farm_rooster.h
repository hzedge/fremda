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

#ifndef FARM_ROOSTER_H
#define FARM_ROOSTER_H

#include <any>
#include <string>

#include "farm_api.h"
#include "listener_base.h"
#include "support/logger/logger.h"

// 公鸡：监听打鸣消息，打鸣并发布打鸣事件（假时间戳07:00）
class Rooster : public ListenerBase
{
public:
    Rooster() = default;
    ~Rooster() override = default;

protected:
    void regMessageHandlers(KeyedMessageHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_FARM, MESSAGE_ROOSTER_CROW},
                    bindHandler(this, &Rooster::handleCrowMessage));
    }

    void initDynListen(MessageCollection& out) override {}

private:
    void handleCrowMessage(const std::any& data)
    {
        (void)data;
        logInfo("Rooster crowed at 7 o'clock");
        (void)publishEvent(MODULE_FARM, EVENT_ROOSTER_CROW, RoosterCrowData{});
    }
};

#endif // FARM_ROOSTER_H