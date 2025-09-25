DeadShip = Actor:extend()

function DeadShip:__init__()
    super(self).__init__(self)

    local vecrect = {
        {
            { x = 0, y = 1246, width = 637, height = 177 }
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
        x = 0, y = 10
    }
    self.movement = self:addComponent("PhysicsComponent", vec, 1.0, 0.0, false)

    self.turrets = {{turret = nil, x = 0, y = 0}}

    local eventBus = engine:getEventBus("physics")
    eventBus:subscribe(self, "CollisionEvent", DeadShip.collisionBoxEvent)
    self.spawn = false

    self.delta = 0

end

function DeadShip:collisionBoxEvent(event)
    if (event.actor2:getUID() == self:getUID() and (self.propulsor and self.propulsor:getUID() ~= event.actor1:getUID())) then
    end
    
end

function DeadShip:updateState(delta)
    
end
