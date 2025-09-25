PropulsorLaser = Actor:extend()

function PropulsorLaser:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 126, y = 694, width = 129, height = 32 },
            { x = 257, y = 694, width = 129, height = 32 },
        },
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 200, vecrect, "SHIP_SPRITESHEET", true)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 129, height = 32 },
    }
    local offsets = {
        { x = 0, y = 0 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end

    self.delta = 0

    self.dead = false

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", PropulsorLaser.collisionBoxEvent)
end

function PropulsorLaser:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and event.actor1:getUID() ~= bigShip:getUID()) then
    end 
end

function PropulsorLaser:updateState(delta)
    self.delta += delta

    if (self.delta >= 5000) then
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
        self.dead = true
    end
end

function PropulsorLaser:isDead()
    return self.dead
end