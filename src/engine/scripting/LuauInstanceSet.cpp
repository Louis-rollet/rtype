#include "bboc/engine/scripting/LuauInstanceSet.hpp"

namespace BBOC {
    LuauInstanceSet::LuauInstanceSet(Luau &context) :
        _context(context) {}

    void LuauInstanceSet::getTable() {
        this->_context.pushLightUserPtr(const_cast<char *>(LuauInstanceSet::INSTANCE_SET_TABLE));
        this->_context.getTable(LUA_REGISTRYINDEX);

        bool isDefined = !this->_context.isNil(-1);

        if (!isDefined) {
            this->_context.pop(1);

            this->_context.pushLightUserPtr(const_cast<char *>(LuauInstanceSet::INSTANCE_SET_TABLE));
            this->_context.createTable(0, 0);
            this->_context.setTable(LUA_REGISTRYINDEX);

            this->getTable();
        }
    }

    bool LuauInstanceSet::hasObject(void *ptr) {
        this->getTable();                       // -3: instance_set_table

        this->_context.pushLightUserPtr(ptr);   // -2: ptr
        this->_context.getTable(-2);            // -1: associated_object

        bool isDefined = !this->_context.isNil(-1);

        this->_context.pop(2);
        return isDefined;
    }

    void LuauInstanceSet::getObject(void *ptr) {
        this->getTable();                       // -3: instance_set_table

        this->_context.pushLightUserPtr(ptr);   // -2: ptr
        this->_context.getTable(-2);            // -1: associated_object
        
        this->_context.remove(-2);
    }

    void LuauInstanceSet::setObject(void *ptr) {
        this->getTable();                       // -3: instance_set_table

        this->_context.pushLightUserPtr(ptr);   // -2: ptr
        this->_context.pushValue(-3);           // -1: associated_object
        this->_context.setTable(-3);

        this->_context.pop(2);
    }

    void LuauInstanceSet::resetObject(void *ptr) {
        this->_context.pushNil();
        this->setObject(ptr);
    }
};
