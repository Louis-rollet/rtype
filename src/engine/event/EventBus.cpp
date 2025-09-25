#include "bboc/engine/event/EventBus.hpp"

#include <algorithm>

namespace BBOC {
    void EventBus::subscribe(const std::type_index &type, EventHandlerFunction<Event> handler, void *origin) {
        std::lock_guard<std::mutex> lock(this->_queueMutex);

        Map::iterator handlerListIt = this->_handlers.find(type);

        if (handlerListIt == this->_handlers.end()) {
            this->_handlers.emplace(std::type_index(type),
                EventHandlers{
                    HandlerEntry{handler, origin}
                });
            return;
        }

        EventHandlers &handlers = handlerListIt->second;
        handlers.emplace_back(HandlerEntry{handler, origin});
    }

    void EventBus::unsubscribe(const std::type_index &type, EventHandlerFunction<Event> handler, void *origin) {
        std::lock_guard<std::mutex> lock(this->_handlerMutex);

        Map::iterator handlerListIt = this->_handlers.find(std::type_index(type));

        if (handlerListIt == this->_handlers.end())
            return;

        EventHandlers &handlers = handlerListIt->second;
        handlers.erase(std::remove_if(handlers.begin(), handlers.end(),
            [origin, &handler](const HandlerEntry &entry) {
                return (origin != nullptr && entry.origin == origin) ||
                       entry.handler == handler;
            }), handlers.end());
    }

    void EventBus::unsubscribe(void *origin) {
        std::lock_guard<std::mutex> lock(this->_handlerMutex);

        for (auto &handlerList : this->_handlers) {
            EventHandlers &handlers = handlerList.second;

            handlers.erase(std::remove_if(handlers.begin(), handlers.end(),
                [origin](const HandlerEntry &entry) {
                    return entry.origin == origin;
                }), handlers.end());
        }
    }

    void EventBus::emit(const std::type_info &type, std::unique_ptr<Event> &&event) {
        std::type_index typeIndex = std::type_index(type);

        {
            std::lock_guard<std::mutex> lock(this->_handlerMutex);

            if (!this->_handlers.contains(typeIndex) ||
                this->_handlers.at(typeIndex).empty())
                return;
        }

        {
            std::lock_guard<std::mutex> lock(this->_queueMutex);

            this->_eventQueue.emplace(typeIndex, std::move(event));
        }
    }

    void EventBus::process() {
        std::queue<QueueEntry> eventQueue;

        {
            std::lock_guard<std::mutex> lock(this->_queueMutex);
            eventQueue.swap(this->_eventQueue);
        }

        while (!eventQueue.empty()) {
            QueueEntry eventEntry = std::move(eventQueue.front());
            eventQueue.pop();

            EventHandlers handlers;
            {
                std::lock_guard<std::mutex> lock(this->_handlerMutex);
                Map::iterator handlerListIt = this->_handlers.find(eventEntry.type);

                if (handlerListIt == this->_handlers.end())
                    continue;

                std::copy(
                    handlerListIt->second.begin(), handlerListIt->second.end(),
                    std::back_inserter(handlers)
                );
            }

            for (const HandlerEntry &handlerEntry : handlers)
                handlerEntry.handler(*eventEntry.event);
        }
    }
};
