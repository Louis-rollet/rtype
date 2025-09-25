/*
** EPITECH PROJECT, 2024
** BBOC RType
** File description:
** EventBusSubSystem.cpp
*/

#include <map>
#include <functional>
#include <stack>
#include <iostream>
#include <cstdint>
#include <queue>
#include <typeindex>
#include <stdexcept>
#include "include/engine/util/Singleton.hpp"
#include "EventSubSystem.cpp"

namespace BBOC
{
class EventBus
{
public:
    EventBus() = default;
    ~EventBus() = default;

    void addToQueue(Event *event)
    {
        _eventQueue.push(event);
    }

    template <typename T>
    void registerEvent(std::vector<std::function<void()>> handlerList)
    {
        std::size_t uid = std::type_index(typeid(T)).hash_code();
        if (_eventsTable.find(uid) != _eventsTable.end())
        {
            throw std::runtime_error("Erreur : L'UID déjà enregistré !");
        }
        _eventsTable[uid] = handlerList;
    }

    void executeEventQueue()
    {
        while (!_eventQueue.empty())
        {
            Event *tmpEvent = _eventQueue.front();
            int id = std::type_index(typeid(*tmpEvent)).hash_code();
            _eventQueue.pop();

            if (_eventsTable.find(id) != _eventsTable.end())
            {
                for (auto &func : _eventsTable[id])
                {
                    func(std::make_shared<Event>(tmpEvent));
                }
            }
            else
            {
                throw std::runtime_error("Event ID non trouvé : " + std::to_string(id));
            }
        }
    }

private:

    using EventFunctions = std::vector<std::function<void(std::shared_ptr<Event>)>>;
    std::map<std::size_t, EventFunctions> _eventsTable;
    std::queue<Event *> _eventQueue;
};

extern BBOC::Singleton<EventBus> eventBus;
} 
