#pragma once
#include "../include/api.h"
#include "../include/global_variables.h"
#include <string>
#include <thread>

namespace LH 
{
	// old method pulled from some random function.
	//using Sub_1C7F50_t = __int64(__fastcall*)(__int64 context, __int64 luaState);
	//inline Sub_1C7F50_t g_Sub_1C7F50_Original = nullptr;
	//inline __int64 __fastcall hkSub_1C7F50(__int64 context, __int64 luaState);
	
	using LUARegisterBinds = __int64(__fastcall*)(void* engineCtx, void* luaState);
	inline LUARegisterBinds g_RegisterBinds_Original = nullptr;
	inline __int64 __fastcall hk_LuaState(void* engineCtx, void* luaState);

	inline void ExecuteLuaScript(const std::string& script);
}