--[[
print(Class)

NewClass = Class:extend()

function NewClass.__init__(self)
    self.value = 0
end

local myNewClass = NewClass()
print(`My class' value is {myNewClass.value}`) -- '

print("Actor mt:", getmetatable(Actor))

local myActor = Actor()
print("Actor obj: ", myActor)
print("Actor obj.__userdata__", myActor.__userdata__)

print()

print("-----------------------------------------------------------")

local myOtherActor = Actor()
print("Actor obj: ", myOtherActor)
print("Actor obj.__userdata__", myOtherActor.__userdata__)
print(`Actor UID: {myOtherActor:getUID()}`)

local myComponent = myOtherActor:addComponent("CollisionBoxComponent", {x = 0, y = 0, width = 100, height = 100}, {x = 10, y = 20})
print("component set", #myOtherActor)
print("apagnan", myComponent, myComponent:getOffset())
print("Add component is a sssssuccess!")

local returnedComponent = myOtherActor:getComponent("CollisionBoxComponent")
print("component get", returnedComponent)

myOtherActor:addComponent("CollisionBoxComponent", {x = 20, y = 40, width = 50, height = 90}, {x = 3, y = 2})

local returnedComponents = myOtherActor:getComponents("CollisionBoxComponent")
print("component get", returnedComponents, #returnedComponents)

print("------------------------------------------------------------")

local rec = {x = 0, y = 0, width = 100, height = 100}
local vec = {x = 10, y = 20}

local component = CollisionBoxComponent(rec, vec)

print(component, component.__userdata__)

local rectangleTable = component:getRectangle()

print(rectangleTable, rectangleTable.__userdata__)

local x = rectangleTable.x
local y = rectangleTable.y
local width = rectangleTable.width
local height = rectangleTable.height

print("x:", x)
print("y:", y)
print("width:", width)
print("height:", height)

local comp = PhysicsComponent(vec, 10.0, 20.0, true)
local vec = comp:getVelocity()
print("Velocity x:", vec.x)
print("Velocity y:", vec.y)
print("Mass:", comp:getMass())
print("Drag:", comp:getDrag())

print("-------------------------------------")

local a, b, c = engine.server(function()
    print("Hello, we're on server")
    return 0, false, "hi"
end)
print("Values on server: ", a, b, c)

local a, b, c = engine.client(function()
    print("Hello, we're on client")
    return 1, true, "hello"
end)
print("Values on client: ", a, b, c)

print("Overrall report:")
print("Client?", engine.isClient())
print("Server?", engine.isServer())
]]--

--[[
local actor = Actor()
print(`Actor: {actor}`)
actor:addComponent("CollisionBoxComponent", {x = 0, y = 0, width = 100, height = 100}, {x = 10, y = 20})
print(`Getting component from actor: {actor:getComponent("CollisionBoxComponent")}`)

actor:setWorldPosition(100, 100)
print(`Actor UID: {actor:getUID()}`)

local world = World()
print(`World: {world}`)
world:addActor(actor)
print(`World UID: {world:getUID()}`)

print(`World has actor? {world:hasActor(actor:getUID())}`)
]]--

-- local game = engine.getGame()
-- print("game", game.__userdata__)
-- if (engine.isServer()) then
--     print(game:getActiveWorld())

--     local worldThree = WorldThree()

--     print(worldThree:getUID())

--     game:addWorld(worldThree)

--     game:setActiveWorld(worldThree:getUID())
-- end

-- local vecvecrect = {
--     {
--         { x = 0, y = 0, width = 0, height = 0 },
--         { x = 1, y = 1, width = 1, height = 1 }
--     },
-- }
-- local anima = AnimatedDrawableComponent(4, vecvecrect, "PATAPATA_SPRITESHEET", true)

-- local eventBus = engine:getEventBus()
-- print("eventBus", eventBus.__userdata__)

-- MyNewActor = Actor:extend()

-- function MyNewActor.__init__(self)
--     super(self).__init__(self)

--     self.abc = 1234

    -- eventBus:subscribe(self, "EngineStartEvent", function(self, event)
    --     print("Engine start event received!")
    -- end)

    -- eventBus:subscribe(self, "EngineStopEvent", function(self, event)
    --     print("Self object: ", self)
    --     print("Self object abc value: ", self.abc)

    --     print("Event object: ", event)
    --     print("Engine stop event received!")
    -- end)
    
    -- eventBus:subscribe(self, "EngineStopEvent", function(self, event)
    --     print("Another engine stop event!")
    -- end)

    -- eventBus:unsubscribe(self, "EngineStartEvent")
-- end

-- function MyNewActor.updateState()
--     -- print("test")
-- end

-- local myActor = MyNewActor()

-- print("myActor", myActor.updateState)
-- myActor:setWorldPosition(100, 100)

-- game:getActiveWorld():addActor(myActor)


function tableContains(table, element)
    for _, value in pairs(table) do
        if value == element then
            return true
        end
    end
    return false
end

game = engine.getGame()

worldThree = WorldThree()

game:addWorld(worldThree)

-- game:setActiveWorld(worldThree:getUID())
