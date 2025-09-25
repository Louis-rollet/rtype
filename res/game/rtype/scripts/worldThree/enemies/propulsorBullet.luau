PropulsorBullet = Actor:extend()

function PropulsorBullet:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 250, y = 743, width = 17, height = 15 },
            { x = 269, y = 743, width = 17, height = 15 },
            { x = 288, y = 743, width = 17, height = 15 },
            { x = 307, y = 743, width = 17, height = 15 },
        },
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 100, vecrect, "SHIP_SPRITESHEET", true)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 17, height = 15 },
    }
    local offsets = {
        { x = 0, y = 0 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end

    self.delta = 0

    self.dead = false

    local vec = {
        x = 0, y = 0
    }
    self.movement = self:addComponent("PhysicsComponent", vec, 1.0, 0.0, false)

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", PropulsorBullet.collisionBoxEvent)
end

function PropulsorBullet:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and event.actor1:getUID() ~= worldThree:getBigShip():getUID()
    and (worldThree:getBigShip():getPropulsor() and event.actor1:getUID() ~= worldThree:getBigShip():getPropulsor():getUID()
        and worldThree:getBigShip():getPropulsor():getPropulsorLaser():getUID() ~= event.actor1:getUID())) then
        -- print("uid actor1", event.actor1:getUID(), "propulsor:", worldThree:getBigShip():getPropulsor():getUID())
        -- engine.getGame():getActiveWorld():deleteActor(self:getUID())
        -- local eventBus = engine:getEventBus("physics")
        -- eventBus:unsubscribe(self)
        -- self.dead = true
        -- worldThree:getBigShip():getPropulsor():deleteBullet(event.actor1:getUID())
    end 
end

function PropulsorBullet:updateState(delta)
    self.delta += delta

    x, y = self:getWorldPosition()
    if (x < 0) then
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
        self.dead = true
    end
end

function PropulsorBullet:isDead()
    return self.dead
end

function PropulsorBullet:setVelocity(a, b)
    self.movement:setVelocity{x = a, y = b}
end