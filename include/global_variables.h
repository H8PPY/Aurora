#pragma once

#include <stdint.h>

namespace GlobalVariables {
    extern uintptr_t gamePtr;
    extern uintptr_t candleBarnPtr;
    // add new variables blow this line

	extern uintptr_t lua_loadstringPtr;
    extern uintptr_t ICaptureLuaStatePtr;
    extern uintptr_t CAPTURE_FuncPtr;

    extern uintptr_t lua_RF_CPtr;
    extern uintptr_t lua_CTPtr;
    extern uintptr_t lua_SRFPtr;

    // add new variables above this line
    extern uintptr_t end;


    void InitGlobalVariables(uintptr_t);
	void PatternScanForVariables();
}


