#include "bboc/engine/scripting/stem/impl/world/CameraStem.hpp"

namespace BBOC
{
    CameraStem::CameraStem(BBOC::Luau &context) :
        LuauStem(context, "Camera")
    {
        this->map("setPosition", &CameraStem::setPosition);
        this->map("setSize", &CameraStem::setSize);
        this->map("getPosition", &CameraStem::getPosition);
        this->map("getSize", &CameraStem::getSize);
     
        this->seal();
    }

    void CameraStem::__init__()
    {
        this->_camera = new Camera();
    }

    int CameraStem::setPosition()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(CameraStem, double, double);

        double x = std::get<1>(values);
        double y = std::get<2>(values);
        this->_camera->setPosition(Vector2d(x, y));
        return 0;
    }

    int CameraStem::setSize()
    {
        auto values = BBOC_LUAU_STEM_ARGCHECK(CameraStem, double, double);

        double x = std::get<1>(values);
        double y = std::get<2>(values);
        this->_camera->setSize(Vector2d(x, y));
        return 0;
    }

    int CameraStem::getPosition()
    {
        BBOC_LUAU_STEM_ARGCHECK(CameraStem);

        Vector2d position = this->_camera->getPosition();
        this->l().pushDouble(position.x());
        this->l().pushDouble(position.y());
        return 2;
    }

    int CameraStem::getSize()
    {
        BBOC_LUAU_STEM_ARGCHECK(CameraStem);

        Vector2d size = this->_camera->getSize();
        this->l().pushDouble(size.x());
        this->l().pushDouble(size.y());
        return 2;
    }
} // BBOC
