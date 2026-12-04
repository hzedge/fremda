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

#ifndef FARM_TV_H
#define FARM_TV_H

#include <any>
#include <string>

#include "farm_api.h"
#include "listener_base.h"
#include "support/logger/logger.h"

// 电视：监听开关机消息，发布对应事件
class Television : public ListenerBase
{
public:
    Television() = default;
    ~Television() override = default;

protected:
    void regMessageHandlers(KeyedMessageHandlers& out) override
    {
        out.emplace(DeliveryKey{MODULE_FARM, MESSAGE_TV_TURN_ON},
                    bindHandler(this, &Television::handleTurnOn));
        out.emplace(DeliveryKey{MODULE_FARM, MESSAGE_TV_TURN_OFF},
                    bindHandler(this, &Television::handleTurnOff));
    }

    void initDynListen(MessageCollection& out) override {}

private:
    void handleTurnOn(const std::any& data)
    {
        (void)data;
        logInfo("TV is on");
        (void)publishEvent(MODULE_FARM, EVENT_TV_ON, NullData{});
    }

    void handleTurnOff(const std::any& data)
    {
        (void)data;
        logInfo("TV is off");
        (void)publishEvent(MODULE_FARM, EVENT_TV_OFF, NullData{});
    }
};

#endif // FARM_TV_H