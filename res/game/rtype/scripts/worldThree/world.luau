WorldThree = World:extend()

function WorldThree:__init__()
    super(self).__init__(self)
    bigShip = BigShip()
    self.ship = self:addActor(bigShip)
    self.ship:setWorldPosition(350, 10)
    self.ship.movement:setVelocity{x=-30, y=0}
end

function WorldThree:getBigShip()
    return self.ship
end

function WorldThree:updateState()
end
