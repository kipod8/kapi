#pragma once

#include <windows.h>

#include "ccapi_types.h"

class fmtccapi
{
public:
	static bool load(const std::wstring& basePath);
	static bool isLoaded();
	static void unload();

	using FMTConnectConsole_t       = int (__cdecl*)(const char*);
	using FMTDisconnectConsole_t	= int(__cdecl*)();
	using FMTGetConnectionStatus_t  = int(__cdecl*)(int*);
	using FMTSetBootConsoleIds_t    = int(__cdecl*)(ccapi::ConsoleIdType, int, const ccapi::ConsoleId*);
	using FMTSetConsoleIds_t        = int(__cdecl*)(ccapi::ConsoleIdType, const ccapi::ConsoleId*);
	using FMTSetMemory_t            = int(__cdecl*)(uint32_t, uint64_t, uint32_t, const void*);
	using FMTGetMemory_t            = int(__cdecl*)(uint32_t, uint64_t, uint32_t, void*);
	using FMTGetProcessList_t       = int(__cdecl*)(uint32_t*, uint32_t*);
	using FMTGetProcessName_t       = int(__cdecl*)(uint32_t, ccapi::ProcessName*);
	using FMTGetTemperature_t       = int(__cdecl*)(int*, int*);
	using FMTShutdown_t             = int(__cdecl*)(ccapi::ShutdownAction);
	using FMTRingBuzzer_t           = int(__cdecl*)(ccapi::BuzzerType);
	using FMTSetConsoleLed_t        = int(__cdecl*)(ccapi::LedColor, ccapi::LedState);
	using FMTGetFirmwareInfo_t      = int(__cdecl*)(uint32_t*, uint32_t*, ccapi::ConsoleType*);
	using FMTVshNotify_t            = int(__cdecl*)(ccapi::NotifyIcon, const char*);
	using FMTGetNumberOfConsoles_t  = int(__cdecl*)();
	using FMTGetConsoleInfo_t       = void(__cdecl*)(int, ccapi::ConsoleName*, ccapi::ConsoleIp*);
	using FMTGetDllVersion_t        = int(__cdecl*)();

	static FMTConnectConsole_t         ConnectConsole;
	static FMTDisconnectConsole_t      DisconnectConsole;
	static FMTGetConnectionStatus_t    GetConnectionStatus;
	static FMTSetBootConsoleIds_t      SetBootConsoleIds;
	static FMTSetConsoleIds_t          SetConsoleIds;
	static FMTSetMemory_t              SetMemory;
	static FMTGetMemory_t              GetMemory;
	static FMTGetProcessList_t         GetProcessList;
	static FMTGetProcessName_t         GetProcessName;
	static FMTGetTemperature_t         GetTemperature;
	static FMTShutdown_t               Shutdown;
	static FMTRingBuzzer_t             RingBuzzer;
	static FMTSetConsoleLed_t          SetConsoleLed;
	static FMTGetFirmwareInfo_t        GetFirmwareInfo;
	static FMTVshNotify_t              VshNotify;
	static FMTGetNumberOfConsoles_t    GetNumberOfConsoles;
	static FMTGetConsoleInfo_t         GetConsoleInfo;
	static FMTGetDllVersion_t          GetDllVersion;

private:
	static HMODULE dll;
};