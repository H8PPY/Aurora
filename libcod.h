#pragma once
#include <string>

std::string libcode = R"""(

-- START OF MIRRAI LIBRARY! --

package.preload["mirrai"] = function()
    local mirrai = {}
    
    function mirrai.loadlevel(name)
        print("Loading level: " .. name)

        local e = game:eventBarn():AddEventByMetaName( "ChangeLevel" )
        e:levelName( levelName )
        e:Start()
    end

    local seen = {}
    function mirrai.debugdumpfunctions()
        print("--- Listing all global functions ---")
        indent = indent or ""
        if seen[t] then return end
        seen[t] = true

        -- Collect keys and sort them for consistent output
        local keys = {}
        for k in pairs(t) do
            table.insert(keys, k)
        end
        table.sort(keys)

        for _, k in ipairs(keys) do
            local v = t[k]
            -- Check if the value is a function
            if type(v) == "function" then
                print(indent .. tostring(k) .. ": " .. tostring(v))
            -- Recursively dump nested tables (modules, etc.)
            elseif type(v) == "table" and not seen[v] then
                print(indent .. tostring(k) .. ": (table)")
                mirrai.debugdumpfunctions(v, indent .. "  ")
            end
        end
        
        print("--- End of list ---")
    end

    return mirrai
end

-- END OF MIRRAI LIBRARY! --

)""";