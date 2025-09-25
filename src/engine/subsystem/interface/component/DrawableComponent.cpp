#include "bboc/engine/subsystem/interface/component/DrawableComponent.hpp"
#include "bboc/engine/Engine.hpp"

namespace BBOC
{
    DrawableComponent::DrawableComponent(BBOC::UID id)
        : Component(id), _textureRect(0.)
    {
        this->getState().loop = false;
        this->getState().centered = false;
    }

    DrawableComponent::DrawableComponent(
            const std::string &resource,
            bool isRepeated,
            bool isCentered
    ) : Component(), _textureRect(0.)
    {
        this->getState().loop = isRepeated;
        this->getState().centered = isCentered;
        this->getState().resource = resource;
        initialize();
    }

    void DrawableComponent::update(std::shared_ptr<Actor>, double)
    {
        this->_textureRect.x() = static_cast<int>(this->getState().offsetX);
        this->_textureRect.y() = static_cast<int>(this->getState().offsetY);
    }

    void DrawableComponent::initialize()
    {
        if (this->_initialized || this->getState().resource.empty())
            return;
#if defined(BBOC_CLIENT)
        std::shared_ptr<Game> game = engine->getGame();
        IResource &res = game->getResourceManager().get(this->getState().resource);
        this->_texture.loadFromMemory(res.data(), res.size());
        this->_texture.setRepeated(this->getState().loop);

        _textureRect.width() = this->_texture.getSize().x;
        _textureRect.height() = this->_texture.getSize().y;

        this->getState().textureRect.width = this->_texture.getSize().x;
        this->getState().textureRect.height = this->_texture.getSize().y;
#endif
        this->_initialized = true;
    }
}
