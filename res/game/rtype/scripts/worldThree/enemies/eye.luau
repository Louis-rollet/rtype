Eye = Actor:extend()

function Eye:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 231, y = 1086, width = 64, height = 33 },
            { x = 231, y = 1121, width = 64, height = 33 },
            { x = 231, y = 1155, width = 64, height = 33 },
            { x = 231, y = 1189, width = 64, height = 33 },

            { x = 298, y = 1086, width = 64, height = 33 },
            { x = 298, y = 1120, width = 64, height = 33 },
            { x = 298, y = 1155, width = 64, height = 33 },
            { x = 298, y = 1189, width = 64, height = 33 },

            { x = 298, y = 1189, width = 64, height = 33 },
            { x = 298, y = 1155, width = 64, height = 33 },
            { x = 298, y = 1120, width = 64, height = 33 },
            { x = 298, y = 1086, width = 64, height = 33 },

            { x = 231, y = 1189, width = 64, height = 33 },
            { x = 231, y = 1155, width = 64, height = 33 },
            { x = 231, y = 1121, width = 64, height = 33 },
            { x = 231, y = 1086, width = 64, height = 33 },
        },
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 400, vecrect, "SHIP_SPRITESHEET", true)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 64, height = 33 },
    }
    local offsets = {
        { x = 0, y = 0 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end

    self.life = 10

    self.delta = 0

    self.spawn = false

    self.dead = false

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", Eye.collisionBoxEvent)

    self.movement = self:addComponent("PhysicsComponent", { x = 0, y = 0 }, 1.0, 0.0, false)
end

function Eye:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and 
        event.actor1:getUID() ~= worldThree:getBigShip():getUID()) then
        self.life -= 1
        if (self.life <= 0) then
            engine.getGame():getActiveWorld():deleteActor(self:getUID())
            local eventBus = engine:getEventBus("physics")
            eventBus:unsubscribe(self)
            self.dead = true
        end
    end
    
end

function Eye:updateState(delta)
    self.delta += delta

    if self.delta >= 1000 then
        self.delta = 0
        local frameIndex = self.animations:getCurrentFrameIndex()

        self.movement:setVelocity{x = self.movement:getVelocity().x * -1, y = 0}
    end
end

function Eye:setVelocity(a, b)
    self.movement:setVelocity{x = a, y = b}
end

function Eye:isDead()
    return self.dead
end