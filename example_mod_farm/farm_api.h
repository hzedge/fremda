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

#ifndef FARM_API_H
#define FARM_API_H

#include <string>

// 演示模块的符号常量：事件/消息都用 (模块名, 符号名) 注册成32位id
#define MODULE_FARM        "MODULE_FARM"

// message: MESSAGE_ROOSTER_CROW —— 让公鸡打鸣的消息
#define MESSAGE_ROOSTER_CROW "MESSAGE_ROOSTER_CROW"
// MESSAGE_ROOSTER_CROW use NullData defined in deliverable.h

// event: EVENT_ROOSTER_CROW —— 公鸡打鸣事件，携带打鸣时刻
#define EVENT_ROOSTER_CROW "EVENT_ROOSTER_CROW"
struct RoosterCrowData
{
    std::string time = "07:00";   // 打鸣时刻（演示用假时间戳，固定早上7点）
};

// event: EVENT_TV_ON —— 电视开机事件
#define EVENT_TV_ON "EVENT_TV_ON"
// EVENT_TV_ON use NullData defined in deliverable.h

// event: EVENT_TV_OFF —— 电视关机事件
#define EVENT_TV_OFF "EVENT_TV_OFF"
// EVENT_TV_OFF use NullData defined in deliverable.h

// message: MESSAGE_TV_TURN_ON —— 打开电视消息
#define MESSAGE_TV_TURN_ON "MESSAGE_TV_TURN_ON"
// MESSAGE_TV_TURN_ON use NullData defined in deliverable.h

// message: MESSAGE_TV_TURN_OFF —— 关闭电视消息
#define MESSAGE_TV_TURN_OFF "MESSAGE_TV_TURN_OFF"
// MESSAGE_TV_TURN_OFF use NullData defined in deliverable.h

// event: EVENT_CAT_APPEARED —— 小猫出现事件
#define EVENT_CAT_APPEARED "EVENT_CAT_APPEARED"
// EVENT_CAT_APPEARED use NullData defined in deliverable.h

// message: MESSAGE_CALLING_BABYCAT —— 呼唤小猫的消息
#define MESSAGE_CALLING_BABYCAT "MESSAGE_CALLING_BABYCAT"
// MESSAGE_CALLING_BABYCAT use NullData defined in deliverable.h

// event: EVENT_MEOW —— 小猫喵叫事件
#define EVENT_MEOW "EVENT_MEOW"
// EVENT_MEOW use NullData defined in deliverable.h

#endif // FARM_API_H