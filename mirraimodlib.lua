package.preload["mirrai"] = function()
    local mirrai = {}
    
    function mirrai.loadlevel(name)
        print("Loading level: " .. name)

        local e = game:eventBarn():AddEventByMetaName( "ChangeLevel" )
        e:levelName( levelName )
        e:Start()
    end

    function mirrai.reloadlevel()
        print("Reloading current level: " .. game:levelName())

        local e = game:eventBarn():AddEventByMetaName( "ChangeLevel" )
        e:levelName( game:levelName() )
        e:Start()
    end

    function mirrai.showtext(text, scale, duration)
        print("Showing text: '" .. text .. "'")

        if ( scale == nil ) then scale = 24 end
        if ( duration == nil ) then duration = 10 end

        local e = game:eventBarn():AddEventByMetaName( "DisplayText" )
        e:duration( duration )
        e:text( text )
        e:scale( scale )
        e:color( { 1.0, 0.7, 1.0 } )
        e:alpha( 0.5 )
        e:usePixelSizeFont( true )
        e:Start()
    end


    function mirrai.killmsg(msg)
        if ( msg == nil ) then msg = "NOPE" end
        ShowText( msg, 24 )

        local e = game:eventBarn():AddEventByMetaName( "Delay" )
        e:delay( 0.5 )
        e:events( nil )
        e:Start()
    end
    
    local function dumpFunctionsWithMeta(t, file, indent, visited)
        visited = visited or {}
        indent = indent or ""

        if visited[t] then return end
        visited[t] = true

        -- Dump metamethods first, if any
        local mt = getmetatable(t)
        if mt then
            file:write(indent .. "__metatable: (table)\n")
            for mk, mv in pairs(mt) do
                local linePrefix = indent .. "  " .. tostring(mk) .. ": "
                if type(mv) == "function" then
                    file:write(linePrefix .. "function: " .. tostring(mv) .. "\n")
                elseif type(mv) == "table" then
                    file:write(linePrefix .. "(table)\n")
                    dumpFunctionsWithMeta(mv, file, indent .. "    ", visited)
                else
                    file:write(linePrefix .. "(" .. type(mv) .. ")\n")
                end
            end
        end

        -- Dump table entries
        for k, v in pairs(t) do
            local keyName = tostring(k)
            local linePrefix = indent .. keyName .. ": "

            if type(v) == "function" then
                file:write(linePrefix .. "function: " .. tostring(v) .. "\n")
            elseif type(v) == "table" then
                file:write(linePrefix .. "(table)\n")
                dumpFunctionsWithMeta(v, file, indent .. "  ", visited)
            else
                file:write(linePrefix .. "(" .. type(v) .. ")\n")
            end
        end
    end

    function mirrai.dumpfunctions()
        local f = io.open("MirraiLuaDump.txt", "w")
        dumpFunctionsWithMeta(_G, f)
        f:close()
        print("Lua function + metamethod dump complete! Saved to MirraiLuaDump.txt")
    end

    function mirrai.dumpevents()
        local f = io.open("eventdump.txt", "w")
        local i = 0
        local function writeParam(name, data, nullable)
	        f:write(data.__type or data.__ctype)
	        if data.__metadata.Tool_ClumpType ~= nil then f:write(("<%s>"):format(data.__metadata.Tool_ClumpType)) end
	        f:write(" " .. name)
	        local default = data.__metadata.Tool_DefaultValue
	        if default=="null" or default=="NULL" then default=false end
	        if nullable and not default then f:write(" (optional)") end
	        if default and not nullable then f:write((" (%s)"):format(default)) end
	        if default and nullable then f:write((" (%s, optional)"):format(default)) end
	        if not default and not nullable then f:write(" (no default)") end
	        if data.__metadata.Tool_Description ~= nil then f:write(" //" .. data.__metadata.Tool_Description:sub(2, -2)) end
	        f:write("\n")
        end
        for k, v in pairs(_ENV) do
	        if type(v) == "table" and v.Start ~= nil and v. SetEnabled ~= nil then
		        i=i+1
		        f:write("+++ " .. k .. " +++\n")
		        local required, nullable = {}, {}
		        for kk, vv in pairs(v.__vars) do
			        if vv.__metadata.Tool_Nullable and tostring(vv.__metadata.Tool_Nullable):lower() ~= "false" then
				        nullable[kk] = vv
			        else
				        required[kk] = vv
			        end
		        end
		        for kk, vv in pairs(required) do
			        writeParam(kk, vv, false)
		        end
		        for kk, vv in pairs(nullable) do
			        writeParam(kk, vv, true)
		        end
		        f:write("\n")
		        f:close()
		        f = io.open("eventdump.txt", "a") --if I don't do this it won't write every line to the file for some reason, yes I tried calling :flush()
	        end
        end
        f:write("Total: " .. tostring(i) .. " events\n")
        f:flush()
        f:close()
    end

    return mirrai
end 