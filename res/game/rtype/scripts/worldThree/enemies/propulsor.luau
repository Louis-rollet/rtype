Propulsor = Actor:extend()

function Propulsor:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 458, y = 694, width = 97, height = 33 }
        },
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 0, vecrect, "SHIP_SPRITESHEET", true)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 97, height = 33 },
    }
    local offsets = {
        { x = 0, y = 0 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end

    self.life = 3

    self.delta = 0

    self.spawn = false

    self.move = false

    local vec = {
        x = 0, y = 0
    }
    self.movement = self:addComponent("PhysicsComponent", vec, 1.0, 0.0, false)

    self.bullets = {}
    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", Propulsor.collisionBoxEvent)
end

function Propulsor:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and 
        event.actor1:getUID() ~= worldThree:getBigShip():getUID() and
        event.actor1:getUID() ~= self.propulsorLaser:getUID() and 
        not tableContains(self.bullets, event.actor1:getUID())) then
        self.life -= 1
        if (self.life <= 0) then
            engine.getGame():getActiveWorld():deleteActor(self:getUID())
            local eventBus = engine:getEventBus("physics")
            eventBus:unsubscribe(self)
        end
    end
    
end

function Propulsor:updateState(delta)
    self.delta += delta

    x, y = self:getWorldPosition()
    if (x < -100) then
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
    end

    if (self.delta >= 3000) then
        self.delta = 0
        local bullet = PropulsorBullet()
        local createdbullet = engine.getGame():getActiveWorld():addActor(bullet)
        x, y = self:getWorldPosition()
        createdbullet:setWorldPosition(x + 16, y - 16)
        createdbullet:setVelocity(-50, -50)
        self.bullets[#self.bullets + 1] = createdbullet:getUID()
        local bullet2 = PropulsorBullet()
        local createdbullet2 = engine.getGame():getActiveWorld():addActor(bullet2)
        createdbullet2:setWorldPosition(x + 16, y + 16)
        createdbullet2:setVelocity(-50, 50)
        self.bullets[#self.bullets + 1] = createdbullet2:getUID()
        local bullet3 = PropulsorBullet()
        local createdbullet3 = engine.getGame():getActiveWorld():addActor(bullet3)
        createdbullet3:setWorldPosition(x, y + 8)
        createdbullet3:setVelocity(-100, 0)
        self.bullets[#self.bullets + 1] = createdbullet3:getUID()
    end

    if (self.delta >= 2000 and not self.spawn) then
        self.spawn = true
        local propulsorLaser = PropulsorLaser()
        self.propulsorLaser = engine.getGame():getActiveWorld():addActor(propulsorLaser)

    end
    if (self.propulsorLaser) then
        x, y = self:getWorldPosition()
        x -= 128
        self.propulsorLaser:setWorldPosition(x, y)
    end

    if (self.spawn and self.propulsorLaser and self.propulsorLaser:isDead()) then
        self.move = true
        self.movement:setVelocity{x=-50, y=0}
    end
end

function Propulsor:hasToMove()
    return self.move
end

function Propulsor:deleteBullet(bullet)
    for i, value in ipairs(self.bullets) do
        if (value == bullet) then
            table.remove(self.bullets, i)
            break
        end
    end
end

function Propulsor:getBullets()
    return self.bullets
end

function Propulsor:getPropulsorLaser()
    return self.propulsorLaser
end