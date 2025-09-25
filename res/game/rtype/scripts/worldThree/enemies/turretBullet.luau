TurretBullet = Actor:extend()

function TurretBullet:__init__(direction)
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 292, y = 971, width = 10, height = 32 },
        },
        {
            { x = 292, y = 1012, width = 10, height = 32 },
        }
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 0, vecrect, "SHIP_SPRITESHEET", true)
    self.animations:setAnimationState(direction)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 10, height = 32 },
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
    if (direction == 0) then
        vec.y = -80
    elseif (direction == 1) then
        vec.y = 80
    end
    self.movement = self:addComponent("PhysicsComponent", vec, 1.0, 0.0, false)

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", TurretBullet.collisionBoxEvent)
end

function TurretBullet:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and event.actor1:getUID() ~= worldThree:getBigShip():getUID()) then
        -- print("uid actor1", event.actor1:getUID(), "propulsor:", worldThree:getBigShip():getPropulsor():getUID())
        -- engine.getGame():getActiveWorld():deleteActor(self:getUID())
        -- local eventBus = engine:getEventBus("physics")
        -- eventBus:unsubscribe(self)
        -- self.dead = true
        -- worldThree:getBigShip():getPropulsor():deleteBullet(event.actor1:getUID())
    end 
end

function TurretBullet:updateState(delta)
    self.delta += delta

    x, y = self:getWorldPosition()
    xcame, ycame = engine.getGame():getActiveWorld():getCamera():getSize()
    if (x < 0 - 10 or y < 0 - 32 or y > ycame or x > xcame) then
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
        self.dead = true
    end
end

function TurretBullet:isDead()
    return self.dead
end

function TurretBullet:setVelocity(a, b)
    self.movement:setVelocity{x = a, y = b}
end