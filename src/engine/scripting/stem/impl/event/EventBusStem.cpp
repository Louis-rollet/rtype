#include "bboc/engine/scripting/stem/impl/event/EventBusStem.hpp"

#include "bboc/engine/scripting/stem/ILuauStem.hpp"
#include "bboc/engine/scripting/bridge/LuauBridgeException.hpp"

#include "bboc/engine/Engine.hpp"

#include <format>
#include <typeindex>

namespace BBOC {
    EventBusStem::EventBusStem(Luau &context) :
        LuauStem(context, "EventBus") {
        this->map("subscribe", &EventBusStem::subscribe);
        this->map("unsubscribe", &EventBusStem::unsubscribe);
        // this->map("emit", &EventBusStem::emit);

        this->seal();
    }

    void EventBusStem::__init__() {
        BBOC_LUAU_STEM_ARGCHECK(EventBusStem);
    }

    void EventBusStem::assertState() {
        if (!this->_eventBus) {
            throw LuauBridgeException(
                std::format(
                    "EventBus '{}' has not set its internal C++ representation in __event_bus__",
                    this->getTypeName()
                )
            );
        }
    }

    void EventBusStem::getContextTable(int selfIndex) {
        this->l().getField(selfIndex, EventBusStem::CONTEXTS_TABLE_FIELD);
        if (this->l().isNil(-1)) {
            this->l().pop(1);
            this->l().createTable(0, 1);
            this->l().pushValue(-1);
            this->l().setField(selfIndex < 0 ? selfIndex - 2 : selfIndex, EventBusStem::CONTEXTS_TABLE_FIELD);
        }
    }

    void EventBusStem::getRootTable(int selfIndex) {
        this->l().getField(selfIndex, EventBusStem::ROOT_TABLE_FIELD);
        if (this->l().isNil(-1)) {
            this->l().pop(1);
            this->l().createTable(0, 1);
            this->l().pushValue(-1);
            this->l().setField(selfIndex < 0 ? selfIndex - 2 : selfIndex, EventBusStem::ROOT_TABLE_FIELD);
        }
    }

    void EventBusStem::getCallbackTable(int selfIndex, int originIndex) {
        // Gets the table of callbacks for the given origin object
        // Returns the corresponding table @ -1

        this->getRootTable(selfIndex);

        int callbacksTableIndex = this->l().getTop();

        this->l().pushValue(originIndex < 0 ? originIndex - 1 : originIndex);
        this->l().getTable(callbacksTableIndex);

        // callbacksTable[ origin ]?
        if (this->l().isNil(-1)) {
            // Pop the nil
            this->l().pop(1);

            this->l().createTable(0, 0);

            // callbacksTable[origin] = T
            this->l().pushValue(originIndex < 0 ? originIndex - 2 : originIndex);
            this->l().pushValue(-2);
            this->l().setTable(callbacksTableIndex);
        }

        // Now top-of-stack is guaranteed to be callbacksTable[origin].
        // We remove the callbacksTable itself so only [origin]-table remains.
        this->l().remove(callbacksTableIndex);
        // So final top-of-stack == the table that belongs to `origin`.
    }

    void EventBusStem::getEventHandlerSet(int callbacksTableIndex, int typeNameIndex) {
        // Gets the set of event handlers for the given event type
        // Returns the corresponding set @ -1

        int absoluteCallbackTableIndex = this->l().absIndex(callbacksTableIndex);
        int absoluteTypeNameIndex      = this->l().absIndex(typeNameIndex);

        // callbackTable[typeName]?
        this->l().pushValue(absoluteTypeNameIndex);
        this->l().getTable(absoluteCallbackTableIndex);

        if (this->l().isNil(-1)) {
            this->l().pop(1); // pop nil

            // Create a new handler-set table
            this->l().createTable(0, 0);

            // callbackTable[typeName] = <new set table>
            this->l().pushValue(absoluteTypeNameIndex);
            this->l().pushValue(-2);
            this->l().setTable(absoluteCallbackTableIndex);
        } else
            this->l().remove(absoluteCallbackTableIndex);
    }

    int EventBusStem::subscribe() {
        this->assertState();

        auto values = BBOC_LUAU_STEM_ARGCHECK(EventBusStem, AnyType, std::string_view, LuauFunction);
        
        std::string_view typeNameRaw = std::get<2>(values);
        std::string typeName(typeNameRaw);

        EventTranslator &translator = BBOC::engine->getGame()->getEventTranslator();

        if (!translator.hasType(typeName)) {
            this->l().error(
                std::format("Event type '{}' is not registered with the event translator", typeName)
            );
            return 0;
        }

        std::type_index typeIndex = translator.asTypeIndex(typeName);
        
        int handlerIndex = this->_handlerIdCounter++;

        this->getContextTable(1 /* self */);
        this->l().pushInteger(handlerIndex);
        this->l().pushValue(2 /* origin */);
        this->l().setTable(-3);
        this->l().pop(1); // 4

        this->getCallbackTable(1 /* self */, 2 /* origin */); // 5
        this->getEventHandlerSet(-1 /* callback table */, 3 /* event type name */); // 6

        this->l().pushInteger(handlerIndex);    // set[handlerIndex] = { nativeHandler = userdata, luauHandler = handler }
        
        EventHandlerFunction<Event> nativeHandler = 
            [this, typeName = std::move(typeName), handlerIndex](const Event &event) {
                this->pushSelf(); // 0

                this->getContextTable(-1);
                this->l().pushInteger(handlerIndex);
                this->l().getTable(-2);
                if (this->l().isNil(-1)) {
                    this->l().pop(3);
                    this->l().error("Handler has no associated Luau context, cannot execute event handler");
                    return;
                }
                this->l().remove(-2);

                int originAbsIndex = this->l().absIndex(-1);

                this->l().pushValue(-1); // 2
                this->getCallbackTable(-3, -1);
                this->l().pushString(typeName);
                this->getEventHandlerSet(-2, -1);

                this->l().pushInteger(handlerIndex);
                this->l().getTable(-2);

                if (!this->l().isTable(-1)) {
                    this->l().pop(4);
                    this->l().error("Native Luau event handler is non-existent, yet C++ event handler is still active");
                    return;
                }

                this->l().getField(-1, EventBusStem::CALLBACK_TABLE_LUAU_FIELD);
                this->l().pushValue(originAbsIndex);
                event.translate(this->l());
                this->l().call(2, 0);

                this->l().pop(6);
            };

        this->l().createTable(0, 2);

        this->l().pushValue(4);
        this->l().setField(-2, EventBusStem::CALLBACK_TABLE_LUAU_FIELD);

        EventHandlerFunction<Event> &nativeHandlerRef =
            this->l().pushUserData<EventHandlerFunction<Event>>(std::move(nativeHandler));
        this->l().setField(-2, EventBusStem::CALLBACK_TABLE_NATIVE_FIELD);

        this->l().setTable(-3);

        this->l().pop(2);

        void *handlerOrigin = this->encodeHandlerId(handlerIndex);
        this->_eventBus->subscribe(typeIndex, nativeHandlerRef, handlerOrigin);

        return 0;
    }

    int EventBusStem::unsubscribe() {
        this->assertState();

        // Two prototypes:
        // unsubscribe(origin)
        // unsubscribe(origin, typeName)

        switch (this->l().getTop()) {
            case 2: return this->unsubscribeOrigin();
            case 3: return this->unsubscribeOriginWithTypeName();
            default: {
                this->l().error(std::format("No matching prototype for {}", __func__));
                return 0;
            }
        }
    }
        
    int EventBusStem::unsubscribeOrigin() {
        // unsubscribe(origin)
        BBOC_LUAU_STEM_ARGCHECK(EventBusStem, AnyType);

        // Get eventBus._callbacks[origin]
        this->getCallbackTable(1, 2);
        int originTableIndex = this->l().absIndex(-1);

        // For each event type in that table, unsubscribe all handlers
        this->l().pushNil();
        while (this->l().next(originTableIndex)) {
            int eventHandlerSetIndex = this->l().absIndex(-1);
            this->l().pushNil();
            while (this->l().next(eventHandlerSetIndex)) {
                this->l().getField(-1, EventBusStem::CALLBACK_TABLE_NATIVE_FIELD);
                void* handlerOrigin = this->encodeHandlerId(this->l().toInteger(-2));
                this->_eventBus->unsubscribe(&handlerOrigin);
                this->l().pop(1);  // pop nativeHandler
                this->l().pop(1);  // pop handler table
            }
            this->l().pop(1);  // pop eventHandlers set
        }

        // eventBus._callbacks[origin] = nil
        this->l().pushValue(2);
        this->l().pushNil();
        this->l().setTable(originTableIndex - 1);

        this->l().pop(1);  // pop the origin table
        return 0;
    }

    int EventBusStem::unsubscribeOriginWithTypeName() {
        // unsubscribe(origin, typeName)
        auto values = BBOC_LUAU_STEM_ARGCHECK(EventBusStem, AnyType, std::string_view);

        std::string_view typeNameRaw = std::get<2>(values);
        std::string typeName(typeNameRaw);
        
        EventTranslator &translator = BBOC::engine->getGame()->getEventTranslator();

        if (!translator.hasType(typeName)) {
            this->l().error(
                std::format("Event type '{}' is not registered with the event translator", typeName)
            );
            return 0;
        }

        std::type_index typeIndex = translator.asTypeIndex(typeName);

        // Get eventBus._callbacks[origin]
        this->getCallbackTable(1, 2);
        int originTableIndex = this->l().absIndex(-1);

        // Get eventBus._callbacks[origin][typeName]
        this->getEventHandlerSet(originTableIndex, 3);
        int eventHandlerSetIndex = this->l().absIndex(-1);

        // Unsubscribe all handlers in that set
        this->l().pushNil();
        while (this->l().next(eventHandlerSetIndex)) {
            this->l().getField(-1, EventBusStem::CALLBACK_TABLE_NATIVE_FIELD);
            EventHandlerFunction<Event> nativeHandler = this->l().toUserPtr<EventHandlerFunction<Event>>(-1);

            void* handlerOrigin = this->encodeHandlerId(this->l().toInteger(-2));

            this->_eventBus->unsubscribe(typeIndex, nativeHandler, handlerOrigin);
            this->l().pop(2);
        }

        this->l().pushValue(3); // typeName
        this->l().pushNil();
        this->l().setTable(originTableIndex);

        this->l().pop(2);
        return 0;
    }

    /*
    int EventBusStem::emit() {
        this->assertState();

        // TODO: Implement this
    }
    */

    // ---
    
    void * EventBusStem::encodeHandlerId(int handlerId) {
        constexpr std::uintptr_t EVENT_BUS_STEM_FINGERPRINT = 0x6d3759433841483ul;
        constexpr std::size_t    EVENT_BUS_STEM_FINGERPRINT_SIZE = sizeof(EVENT_BUS_STEM_FINGERPRINT) * 8;

        std::uintptr_t handlerIdPtr = static_cast<std::uintptr_t>(handlerId);
        std::uintptr_t thisPtr      = reinterpret_cast<std::uintptr_t>(this);

        return reinterpret_cast<void *>(
            EVENT_BUS_STEM_FINGERPRINT ^ (
                handlerIdPtr
              | (thisPtr >> (handlerId % EVENT_BUS_STEM_FINGERPRINT_SIZE))
              | (~(thisPtr << (EVENT_BUS_STEM_FINGERPRINT_SIZE - (handlerId % EVENT_BUS_STEM_FINGERPRINT_SIZE))))
            )
        );
    }
};
