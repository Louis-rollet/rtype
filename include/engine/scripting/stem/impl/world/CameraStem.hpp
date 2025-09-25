#pragma once

#include "bboc/engine/scripting/stem/LuauStem.hpp"

#include "bboc/engine/world/Camera.hpp"

namespace BBOC
{
    class CameraStem : public LuauStem<CameraStem>
    {
        friend class WorldStem;

    public:
        CameraStem(Luau &context);

        void __init__() override;

    protected:
        void setCamera(Camera *camera) { this->_camera = camera; }

    public:
        Camera *getCamera() { return _camera; }

    private:
        int setPosition();
        int setSize();

        int getPosition();
        int getSize();

    private:
        Camera *_camera = nullptr;
    };
} // BBOC
