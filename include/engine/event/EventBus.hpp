#pragma once

#include "bboc/engine/event/Event.hpp"
#include "bboc/engine/event/EventHandler.hpp"

#include <queue>
#include <vector>
#include <typeindex>
#include <unordered_map>
#include <mutex>
#include <memory>

namespace BBOC {
    class EventBus final {
        struct HandlerEntry {
            EventHandlerFunction<Event> handler;
            void *origin;
        };

        struct QueueEntry {
            std::type_index type;
            std::unique_ptr<Event> event;
        };

        using EventHandlers = std::vector<HandlerEntry>;
        using Map = std::unordered_map<std::type_index, EventHandlers>;

    public:
        void subscribe(const std::type_index &type, EventHandlerFunction<Event> handler, void *origin = nullptr);
        void unsubscribe(const std::type_index &type, EventHandlerFunction<Event> handler, void *origin = nullptr);
        void unsubscribe(void *origin);
        void emit(const std::type_info &type, std::unique_ptr<Event> &&event);

        template<typename T, EventLike<T> = 0>
        void subscribe(EventHandlerFunction<T> handler) {
            std::type_index type(typeid(T));
            this->subscribe(type, reinterpret_cast<EventHandlerFunction<Event>>(handler));
        }

        template<typename T, typename U, EventLike<T> = 0>
        void subscribe(U *self, EventHandlerMethod<T, U> handler) {
            std::type_index type(typeid(T));
            this->subscribe(type, [self, handler](const Event &event) {
                (self->*handler)(static_cast<const T &>(event));
            }, self);
        }

        template<typename T, EventLike<T> = 0,
                 typename U>
        void unsubscribe(T *self) {
            this->unsubscribe(typeid(T), self);
        }

        template<typename T>
        void unsubscribe(T *self) {
            this->unsubscribe(static_cast<void *>(self));
        }
       
        template<typename T, EventLike<T> = 0>
        void emit(T &&event) {
            this->emit(typeid(T), std::make_unique<T>(event));
        }

        template<typename T, EventLike<T> = 0, typename... Args>
        void emit(Args &&...args) {
            T event(std::forward<Args>(args)...);

            this->emit(typeid(T), std::make_unique<T>(std::move(event)));
        }

        void process();

    private:
        Map _handlers;
        std::mutex _handlerMutex;

        std::queue<QueueEntry> _eventQueue;
        std::mutex _queueMutex;
    };
}
