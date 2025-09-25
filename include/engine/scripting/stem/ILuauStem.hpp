#pragma once

#include "bboc/engine/scripting/bridge/ILuauBridge.hpp"

#include "bboc/engine/scripting/LuauArgChecker.hpp"

namespace BBOC {
    class ILuauStem : virtual public ILuauBridge {
    public:
        static constexpr char BASE_CLASS_NAME[] = "Class";
        static constexpr char CONSTRUCTOR_FIELD[] = "__init__";
        static constexpr char USERDATA_FIELD[] = "__userdata__";

        virtual ~ILuauStem() = default;

        virtual void __init__() = 0;

        virtual void pushSelf() = 0;
    };

    namespace Detail {
        template<>
        struct LuauTypeCheckerModel<ILuauStem &> {
            static constexpr std::string name() { return "object-like"; }

            static bool checkType(Luau &luau, int argIndex) {
                if (!(luau.isTable(argIndex) &&
                      luau.hasField(argIndex, ILuauStem::USERDATA_FIELD)))
                    return false;

                luau.getField(argIndex, ILuauStem::USERDATA_FIELD);
                bool isUserPtr = luau.isUserPtr(-1);
                bool isTargetUserData = false;

                if (isUserPtr) {
                    void *userDataRaw = luau.toUserPtr<void *>(-1);
                    isTargetUserData = reinterpret_cast<ILuauStem *>(userDataRaw) != nullptr;
                }
                luau.pop(1);

                return isUserPtr && isTargetUserData;
            }

            static ILuauStem & getValue(Luau &luau, int argIndex) {
                luau.getField(argIndex, ILuauStem::USERDATA_FIELD);
                ILuauStem &userData = luau.toUserPtr<ILuauStem>(-1);
                luau.pop(1);

                return userData;
            }
        };
    }
}
