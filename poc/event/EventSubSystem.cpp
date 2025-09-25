/*
** EPITECH PROJECT, 2024
** BBOC RType
** File description:
** EventSubSystem.cpp
*/

#include <map>
#include <functional>
#include <stack>
#include <iostream>
#include <cstdint>
#include <queue>
#include <typeindex>
#include "include/engine/util/Singleton.hpp"

namespace BBOC
{
    struct Event
    {
    };

    struct InputEvent : public Event
    {
        std::vector<char *> inputData;
    };
}