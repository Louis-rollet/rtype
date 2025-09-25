#pragma once

#include "bboc/engine/scripting/stem/impl/event/IEventBusStem.hpp"

#include "bboc/engine/scripting/stem/LuauStem.hpp"

#include "bboc/engine/event/EventBus.hpp"

namespace BBOC {
    class EventBusStem : public LuauStem<EventBusStem>, virtual public IEventBusStem {
        friend class EngineBridge;

    private:
        static constexpr char CONTEXTS_TABLE_FIELD[] = "_contexts";
        static constexpr char ROOT_TABLE_FIELD[] = "_callbacks";

        static constexpr char CALLBACK_TABLE_LUAU_FIELD[] = "luauHandler";
        static constexpr char CALLBACK_TABLE_NATIVE_FIELD[] = "nativeHandler";

    public:
        EventBusStem(Luau &context);
        virtual ~EventBusStem() = default;

    protected:
        void setEventBus(EventBus *eventBus) { this->_eventBus = eventBus; }

    public:
        virtual EventBus * getEventBus() override { return this->_eventBus; }

    private:
        void __init__() override;

        void assertState();

        void getContextTable(int selfIndex);
        void getRootTable(int selfIndex);
        void getCallbackTable(int selfIndex, int originIndex);
        void getEventHandlerSet(int callbacksTableIndex, int typeNameIndex);

        int subscribe();

        int unsubscribe();
        int unsubscribeOrigin();
        int unsubscribeOriginWithTypeName();

        // int emit();
        
        // ---
        
        void * encodeHandlerId(int handlerId);

    private:
        EventBus *_eventBus;

        int _handlerIdCounter{1};
    };
};
