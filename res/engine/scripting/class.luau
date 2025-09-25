Class = {
    extend = function(self)
        local newClass: Class = {
            extend = self.extend,

            __parent__ = self
        }

        setmetatable(newClass, {
            __index = self,
            __call  = function(self, ...)
                if not self.__init__ then
                    error("Class has no __init__ method")
                end

                local new_object: Object<Class> = {
                    __class__ = newClass
                }

                setmetatable(new_object, {
                    __index = self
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

export type Class = typeof(Class)

function super(cls: Class)
    return cls.__parent__
end
