#include "LuaHandler.h"
#include <mutex>
namespace gv = GlobalVariables;

struct LuaTask
{
    uint64_t executeAt;
    std::string code;
};
static std::mutex g_TaskMutex;
static std::vector<LuaTask> g_LuaTasks;

// sub_1C3690(L, str) luaL_dostring
// sub_1C33E0(L, 0, -1) lua_pcall
// sub_1E15AE0(L, name) lua_pushstring / setglobal
// sub_1E15270(L, fn, up) lua_pushcclosure
// sub_1E13850(L, -2) lua_pop
// sub_1E13830() lua_gettop

inline uintptr_t g_LuaState = 0;

__int64 __fastcall LH::hk_LuaState(void* engineCtx, void* luaState) {
	if (luaState && g_LuaState != (__int64)luaState)
	{
		g_LuaState = (__int64)luaState;
		printf("[Lua] Captured LUA_State: 0x%p\n", (void*)g_LuaState);
	}
	// Call original function
    return g_RegisterBinds_Original(engineCtx, luaState);
}

void LH::ExecuteLuaScript(const std::string& script) {
    if (!g_LuaState) {
        printf("[Lua] ERROR: lua_State not captured yet, cannot execute script!\n");
        return;
    }

    using LuaDebugDoStringFn = __int64(*)(uintptr_t, const char*);
    auto luaDebugDoString =
        reinterpret_cast<LuaDebugDoStringFn>(gv::lua_loadstringPtr);

    luaDebugDoString(g_LuaState, script.c_str());
    printf("[Lua] Executed script successfully!\n");
}