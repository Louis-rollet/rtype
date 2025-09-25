Turret = Actor:extend()

function Turret:__init__(state)
    super(self).__init__(self)

    self.state = state

    local vecrect = {
        {
            -- { x = 194, y = 211, width = 28, height = 13 },
            -- { x = 224, y = 209, width = 23, height = 16 },
            -- { x = 249, y = 206, width = 19, height = 19 },
            -- { x = 272, y = 204, width = 15, height = 20 },

            { x = 290, y = 202, width = 15, height = 21 },

            -- { x = 307, y = 204, width = 15, height = 19 },
            -- { x = 327, y = 207, width = 17, height = 18 },
            -- { x = 347, y = 210, width = 23, height = 15 },
            -- { x = 372, y = 212, width = 28, height = 13 },

            -- { x = 372, y = 212, width = 28, height = 13 },
            -- { x = 347, y = 210, width = 23, height = 15 },
            -- { x = 327, y = 207, width = 17, height = 18 },
            -- { x = 307, y = 204, width = 15, height = 19 },

            -- { x = 290, y = 202, width = 15, height = 21 },

            -- { x = 272, y = 204, width = 15, height = 20 },
            -- { x = 249, y = 206, width = 19, height = 19 },
            -- { x = 224, y = 209, width = 23, height = 16 },
            -- { x = 194, y = 211, width = 28, height = 13 },
        },
        {
            { x = 287, y = 228, width = 20, height = 23 },
        }
    }
    self.animations = self:addComponent("AnimatedDrawableComponent", 200, vecrect, "SHIP_SPRITESHEET", true)
    self.animations:setAnimationState(state)
    self.collisions = {}
    local colliders = {
        { x = 0, y = 0, width = 15, height = 13 },
    }
    local offsets = {
        { x = 0, y = 0 },
    }
    for i, collider in ipairs(colliders) do
        self.collisions[i] = self:addComponent("CollisionBoxComponent", collider, offsets[i])
    end

    self.life = 2

    self.delta = 0

    self.spawn = false

    self.bullets = {}

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", Turret.collisionBoxEvent)
end

function Turret:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and 
        event.actor1:getUID() ~= worldThree:getBigShip():getUID() and not tableContains(self.bullets, event.actor1:getUID())) then
        self.life -= 1
        if (self.life <= 0) then
            engine.getGame():getActiveWorld():deleteActor(self:getUID())
            local eventBus = engine:getEventBus("physics")
            eventBus:unsubscribe(self)
        end
    end
    
end

function Turret:updateState(delta)
    self.delta += delta

    x, y = self:getWorldPosition()
    camx, camy = engine.getGame():getActiveWorld():getCamera():getSize()
    if self.delta >= 2000 and x < camx then
        self.delta = 0
        local bullet = TurretBullet(self.state)
        self.bullets[#self.bullets + 1] = bullet:getUID()
        bullet:setWorldPosition(self:getWorldPosition())
        engine.getGame():getActiveWorld():addActor(bullet)
    end

    if (x < -15) then
        engine.getGame():getActiveWorld():deleteActor(self:getUID())
        local eventBus = engine:getEventBus("physics")
        eventBus:unsubscribe(self)
    end

end
