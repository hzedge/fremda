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

#ifndef APP_FARM_DEMO_H
#define APP_FARM_DEMO_H

#include <memory>

#include "app_base.h"
#include "farm_api.h"
#include "farm_controller.h"
#include "farm_farmer.h"
#include "farm_rooster.h"
#include "farm_tv.h"
#include "system_control_service.h"

class AppFarmDemo final : public AppBase
{
public:
    AppFarmDemo() = default;
    ~AppFarmDemo() override = default;

    AppFarmDemo(const AppFarmDemo&) = delete;
    AppFarmDemo& operator=(const AppFarmDemo&) = delete;

private:
    logger::LoggerSingleton::Config buildLoggerCfg() override
    {
        logger::LoggerSingleton::Config cfg;
        cfg.mode           = logger::LoggerSingleton::Mode::Async;
        cfg.level          = logger::LoggerSingleton::Level::Trace;
        cfg.flush_level    = logger::LoggerSingleton::Level::Warn;
        cfg.log_dir        = "./logs";
        cfg.base_name      = "farm";
        cfg.enable_console = true;
        cfg.enable_file    = true;
        return cfg;
    }

    SystemSeeds::DeliverySymbols buildEventTable() override
    {
        return SystemSeeds::DeliverySymbols
        {
            {
                MODULE_FARM,
                {
                    EVENT_ROOSTER_CROW,
                    EVENT_TV_ON,
                    EVENT_TV_OFF,
                    EVENT_CAT_APPEARED,
                    EVENT_MEOW
                }
            },
        };
    }

    SystemSeeds::DeliverySymbols buildMessageTable() override
    {
        return SystemSeeds::DeliverySymbols
        {
            {
                MODULE_FARM,
                {
                    MESSAGE_TV_TURN_ON,
                    MESSAGE_TV_TURN_OFF,
                    MESSAGE_ROOSTER_CROW,
                    MESSAGE_CALLING_BABYCAT
                }
            },
        };
    }

    void buildRegistrations(SystemSeeds::KeyedSubscribers& subscribersReg,
                            SystemSeeds::KeyedListeners& listenersReg) override
    {
        auto controller = std::make_shared<FarmController>();
        auto rooster = std::make_shared<Rooster>();
        auto farmer = std::make_shared<Farmer>();
        auto tv = std::make_shared<Television>();

        subscribersReg =
        {
            { { MODULE_SYSTEM_CONTROL, EVENT_SYSCTRL_SYSTEM_STARTED }, { controller } },
            { { MODULE_FARM, EVENT_ROOSTER_CROW },                { farmer } },
            { { MODULE_FARM, EVENT_TV_ON },                       { controller, farmer } },
            { { MODULE_FARM, EVENT_CAT_APPEARED },                { farmer } },
            { { MODULE_FARM, EVENT_MEOW },                        { farmer } },
        };

        listenersReg =
        {
            { { MODULE_FARM, MESSAGE_ROOSTER_CROW },    rooster },
            { { MODULE_FARM, MESSAGE_TV_TURN_ON  },     tv },
            { { MODULE_FARM, MESSAGE_TV_TURN_OFF },     tv },
        };
    }

    void buildlayouts(SystemLayouts& layouts) override
    {
        layouts.workerThreads = 4;
    }

    void cleantmp() override {}
};

#endif // APP_FARM_DEMO_H