type BBOC = {
    hello_lua: (number, string) -> nil
}

type MyGenericType<T> = {name: string, value: T}

local stringTest: MyGenericType<string> = {name = "hello",  value = "world"}
local numberTest: MyGenericType<number> = {name = "number", value = 123}

print(stringTest.name, stringTest.value)
print(numberTest.name, numberTest.value)
print(`Hello, {stringTest.name}!`)

local function test(): nil
    for i = 1, 10 do
        print(i)
    end

    print("Hello, world!")
    bboc.hello_lua(23, "Leo")

    return nil
end

test()
print("---")

-------------------------------------------------------------------------------

type Structure = { [string]: any }

type Object<T> = Structure & {
    __class__: T
} & T

type Class = Structure & {
    extend: (Class) -> nil,

    __parent__: Class?,
    __init__:   nil | (Object<Class>, ...any) -> Object<Class>
}

local Class: Class = {
    extend = function(self)
        local newClass: Class = {
            extend = self.extend,

            __parent__ = self
        }

        setmetatable(newClass, {
            __index = self,
            __call  = function(self, ...)
                local new_object: Object<Class> = {
                    __class__ = newClass
                }

                setmetatable(new_object, {
                    __index = newClass
                })

                self.__init__(new_object, ...)
                return new_object
            end
        })

        return newClass
    end,

    __parent__ = nil,
    __init__   = nil
}

-------------------------------------------------------------------------------

type Person = Class & {
    helloWorld: () -> nil
} 

local Person: Person = Class:extend()

function Person:__init__()
    print("Hello, welcome to my constructor")
end

function Person:helloWorld()
    print(`Hello, world! I am UwU {self}`)
end

local person: Object<Person> = Person()
person:helloWorld()
