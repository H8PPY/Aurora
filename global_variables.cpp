#include <windows.h>
#include "include/global_variables.h"
#include <iostream>
#include <thread>
#include "include/api.h"

namespace GlobalVariables {

	// sub_6C0D10 is INITIALIZER, which potentially contains game ptr
    uintptr_t gamePtr = 0x212A3A0; // (23B2FB0) 0000000002F96BD8 from IDADump (Corrected from: 2402D40)
    __int64 Game;

    //thx to Trinity for helping me with this (i passed by this blindly several times </3)
	uintptr_t lua_loadstringPtr = 0x80850; // (1C3690) 0000000001C3690 from IDADump
	uintptr_t ICaptureLuaStatePtr = 0x0; // Will be calculated via gamePtr + offset

    // add new variables to above line
    uintptr_t end = -1;

    template <typename T>
    T GetValue(uintptr_t pointer, size_t offset) {
        // Check if pointer is not null
        if (pointer == 0) {
            std::cout << std::hex << "Pointer " << pointer << "is 0" << std::endl;
            return T{}; // Return default value for the type T if pointer is null
        }

        uintptr_t address = pointer + offset;

        // Loop until address is not null
        while (*reinterpret_cast<uintptr_t*>(address) == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Sleep for 100ms
        }

        return *reinterpret_cast<T*>(address);
    }

	void PatternScanForVariables() {
		// Scan for lua_loadstring (lua_debugdostring)
        try
        {
            const char* pattern = "\x55\x56\x57\x53\x48\x81\xEC\x00\x00\x00\x00\x48\x8D\xAC\x24\x00\x00\x00\x00\x48\x89\xD6\x48\x89\xCB\xE8";
            const char* mask = "xxxxxxx????xxxx????xxxxxxx";
            uintptr_t addr = ModApi::Instance().ScanPattern((lm_bytearr_t)pattern, mask);
            if (addr) {
                lua_loadstringPtr = addr;
                printf("[GlobalVariables] lua_loadstringPtr found at: 0x%p\n", (void*)lua_loadstringPtr);
            }
            else printf("[GlobalVariables] lua_loadstringPtr NOT found!\n");
        }
        catch (...) { printf("[Aurora] Exception occurred while scanning for lua_loadstringPtr!\n"); }

        // TODO: Scan for SSL ptr for SSL pinning and other features.

        // Scan for gamePtr
        try 
        {
            const char* pattern = "\x55\x41\x57\x41\x56\x41\x54\x56\x57\x53\x48\x83\xEC\x00\x48\x8D\x6C\x24\x00\x48\x89\xD6\x48\x89\xCF\x48\x8D\x15\x00\x00\x00\x00\x48\x89\xF1\xE8\x00\x00\x00\x00\x48\x8D\x15";
			const char* mask = "xxxxxxxxxxxxx?xxxx?xxxxxxxxx????xxxx????xxx";
			uintptr_t addr = ModApi::Instance().ScanPattern((lm_bytearr_t)pattern, mask);
			if (addr) {
                ICaptureLuaStatePtr = addr;
				printf("[GlobalVariables] LSH found at: 0x%p\n", (void*)ICaptureLuaStatePtr);
			}
			else printf("[GlobalVariables] LSH NOT found!\n");
		}
		catch (...) { printf("[Aurora] Exception occurred while scanning for LSH!\n"); }

        //Game = GetValue<__int64>(ModApi::Instance().GetSkyBase() + 0x212A3A0, 0); // temporary hardcoded offset until I can figure out patternscan for it
		printf("[GlobalVariables] ICaptureLuaStatePtr calculated at: 0x%p\n", (void*)ICaptureLuaStatePtr);
	}
}