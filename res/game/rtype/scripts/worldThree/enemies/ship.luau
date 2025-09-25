BigShip = Actor:extend()

function BigShip:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 0, y = 0, width = 637, height = 177 }
        },
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 0, vecrect, "SHIP_SPRITESHEET", true)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 80, height = 32 },
        { x = 0, y = 0, width = 49, height = 33 },
        { x = 0, y = 0, width = 49, height = 74 },
        { x = 0, y = 0, width = 48, height = 91 },
        { x = 0, y = 0, width = 52, height = 71 },
        { x = 0, y = 0, width = 60, height = 9 },
        { x = 0, y = 0, width = 29, height = 37 },
        { x = 0, y = 0, width = 111, height = 64 },
        { x = 0, y = 0, width = 80, height = 16 },
        { x = 0, y = 0, width = 47, height = 104 },
        { x = 0, y = 0, width = 104, height = 56 },
        { x = 0, y = 0, width = 22, height = 30 },
        { x = 0, y = 0, width = 227, height = 22 },
        { x = 0, y = 0, width = 202, height = 12 },
        { x = 0, y = 0, width = 136, height = 10 },
        { x = 0, y = 0, width = 86, height = 15 },
        { x = 0, y = 0, width = 206, height = 18 },
        { x = 0, y = 0, width = 189, height = 20 },
        { x = 0, y = 0, width = 164, height = 17 },
        { x = 0, y = 0, width = 142, height = 5 },
        { x = 0, y = 0, width = 15, height = 13 },
        { x = 0, y = 0, width = 63, height = 33 },
        { x = 0, y = 0, width = 14, height = 36 },
    }
    local offsets = {
        { x = 17, y = 145 },
        { x = 0, y = 80 },
        { x = 46, y = 72 },
        { x = 95, y = 70 },
        { x = 133, y = 0 },
        { x = 74, y = 63 },
        { x = 104, y = 27 },
        { x = 143, y = 72 },
        { x = 183, y = 56 },
        { x = 253, y = 72 },
        { x = 299, y = 122 },
        { x = 299, y = 93 },
        { x = 363, y = 67 },
        { x = 381, y = 55 },
        { x = 424, y = 47 },
        { x = 451, y = 33 },
        { x = 387, y = 86 },
        { x = 389, y = 104 },
        { x = 400, y = 124 },
        { x = 401, y = 140 },
        { x = 402, y = 144 },
        { x = 481, y = 144 },
        { x = 240, y = 136 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end
    
    local vec = {
        x = -30, y = 0
    }
    self.movement = self:addComponent("PhysicsComponent", vec, 1.0, 0.0, false)

    self.turrets = {
        {turret = nil, x = 0, y = 0},
        {turret = nil, x = 0, y = 0},
        {turret = nil, x = 0, y = 0},
        {turret = nil, x = 0, y = 0},
        {turret = nil, x = 0, y = 0},
        {turret = nil, x = 0, y = 0},
    }

    -- local eventBus = engine:getEventBus("physics")
    -- eventBus:subscribe(self, "CollisionEvent", BigShip.collisionBoxEvent)
    self.spawn = false

    self.delta = 0

end

function BigShip:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and (self.propulsor and self.propulsor:getUID() ~= event.actor1:getUID())) then
    end
    
end

function BigShip:updateState(delta)
    if (not self.spawn) then
        propulsorclass = Propulsor()
        self.propulsor = engine.getGame():getActiveWorld():addActor(propulsorclass)
        self.propulsor:setWorldPosition(0, 0)
        local turret = Turret(0)
        self.turrets[1].turret = engine.getGame():getActiveWorld():addActor(turret)
        self.turrets[1].x = 86
        self.turrets[1].y = 64 - 15
        self.turrets[1].turret:setWorldPosition(0, 0)
        local turret2 = Turret(1)
        self.turrets[2].turret = engine.getGame():getActiveWorld():addActor(turret2)
        self.turrets[2].x = 120
        self.turrets[2].y = 160 - 15
        self.turrets[2].turret:setWorldPosition(0, 0)
        local turret3 = Turret(1)
        self.turrets[3].turret = engine.getGame():getActiveWorld():addActor(turret3)
        self.turrets[3].x = 267
        self.turrets[3].y = 164 + 10
        self.turrets[3].turret:setWorldPosition(0, 0)
        -- local turret4 = Turret(1)
        -- self.turrets[4].turret = engine.getGame():getActiveWorld():addActor(turret4)
        -- self.turrets[4].x = 299
        -- self.turrets[4].y = 163 + 20
        -- self.turrets[4].turret:setWorldPosition(0, 0)
        -- local turret5 = Turret(1)
        -- self.turrets[5].turret = engine.getGame():getActiveWorld():addActor(turret5)
        -- self.turrets[5].x = 332
        -- self.turrets[5].y = 164 + 20
        -- self.turrets[5].turret:setWorldPosition(0, 0)
        -- local turret6 = Turret(1)
        -- self.turrets[6].turret = engine.getGame():getActiveWorld():addActor(turret6)
        -- self.turrets[6].x = 365
        -- self.turrets[6].y = 162 + 20
        -- self.turrets[6].turret:setWorldPosition(0, 0)
        eye = Eye()
        self.eye = engine.getGame():getActiveWorld():addActor(eye)
        x, y = self:getWorldPosition()
        self.eye:setWorldPosition(x + 365, y + 90)
        self.spawn = true
    end
    if (self.propulsor and not self.propulsor:hasToMove()) then
        x, y = self:getWorldPosition()
        y += 114
        self.propulsor:setWorldPosition(x, y)
    end
    for i, turret in ipairs(self.turrets) do
        if (turret.turret) then
            x, y = self:getWorldPosition()
            y += turret.y
            x += turret.x
            turret.turret:setWorldPosition(x, y)
        end
    end
    if (self.eye) then
        x, y = self:getWorldPosition()
        x += 365
        y += 90
        self.eye:setWorldPosition(x, y)
    end

    x, y = self:getWorldPosition()
    if (x < -637 / 2) then
        self.movement:setVelocity{x = 0, y = 0}
    end

    if self.eye:isDead() then
        self.eye = nil
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
        deadship = DeadShip()
        engine.getGame():getActiveWorld():addActor(deadship)
        x, y = self:getWorldPosition()
        deadship:setWorldPosition(x, y)
    end
    
end

function BigShip:getTurrets()
    return self.turrets
end

function BigShip:getPropulsor()
    return self.propulsor
end
