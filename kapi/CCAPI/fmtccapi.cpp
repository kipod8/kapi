#include <iostream>
#include <filesystem>

#include "fmtccapi.h"

HMODULE fmtccapi::dll = nullptr;

fmtccapi::FMTConnectConsole_t			fmtccapi::ConnectConsole = nullptr;
fmtccapi::FMTDisconnectConsole_t		fmtccapi::DisconnectConsole = nullptr;
fmtccapi::FMTGetConnectionStatus_t		fmtccapi::GetConnectionStatus = nullptr;
fmtccapi::FMTSetBootConsoleIds_t		fmtccapi::SetBootConsoleIds = nullptr;
fmtccapi::FMTSetConsoleIds_t			fmtccapi::SetConsoleIds = nullptr;
fmtccapi::FMTSetMemory_t				fmtccapi::SetMemory = nullptr;
fmtccapi::FMTGetMemory_t				fmtccapi::GetMemory = nullptr;
fmtccapi::FMTGetProcessList_t			fmtccapi::GetProcessList = nullptr;
fmtccapi::FMTGetProcessName_t			fmtccapi::GetProcessName = nullptr;
fmtccapi::FMTGetTemperature_t			fmtccapi::GetTemperature = nullptr;
fmtccapi::FMTShutdown_t					fmtccapi::Shutdown = nullptr;
fmtccapi::FMTRingBuzzer_t				fmtccapi::RingBuzzer = nullptr;
fmtccapi::FMTSetConsoleLed_t			fmtccapi::SetConsoleLed = nullptr;
fmtccapi::FMTGetFirmwareInfo_t			fmtccapi::GetFirmwareInfo = nullptr;
fmtccapi::FMTVshNotify_t				fmtccapi::VshNotify = nullptr;
fmtccapi::FMTGetNumberOfConsoles_t		fmtccapi::GetNumberOfConsoles = nullptr;
fmtccapi::FMTGetConsoleInfo_t			fmtccapi::GetConsoleInfo = nullptr;
fmtccapi::FMTGetDllVersion_t			fmtccapi::GetDllVersion = nullptr;

bool fmtccapi::isLoaded()
{
	return dll != nullptr;
}

bool fmtccapi::load(const std::wstring& basePath)
{
	if (dll) return true;

	std::filesystem::path fullPath = std::filesystem::path(basePath) / L"CCAPI.dll";
	dll = LoadLibraryW(fullPath.c_str());
	if (!dll)
	{
		DWORD err = GetLastError();
		std::cerr << "Failed to load CCAPI.dll, error " << err << "\n";
		return false;
	}

#define LOAD_FN(member, exportName) \
	member = reinterpret_cast<decltype(member)>(GetProcAddress(dll, exportName)); \
	if (!member) { std::cerr << "Failed to load function: " << exportName << "\n"; return false; }

	LOAD_FN(ConnectConsole, "CCAPIConnectConsole")
	LOAD_FN(DisconnectConsole, "CCAPIDisconnectConsole")
	LOAD_FN(GetConnectionStatus, "CCAPIGetConnectionStatus")
	LOAD_FN(SetBootConsoleIds, "CCAPISetBootConsoleIds")
	LOAD_FN(SetConsoleIds, "CCAPISetConsoleIds")
	LOAD_FN(SetMemory, "CCAPISetMemory")
	LOAD_FN(GetMemory, "CCAPIGetMemory")
	LOAD_FN(GetProcessList, "CCAPIGetProcessList")
	LOAD_FN(GetProcessName, "CCAPIGetProcessName")
	LOAD_FN(GetTemperature, "CCAPIGetTemperature")
	LOAD_FN(Shutdown, "CCAPIShutdown")
	LOAD_FN(RingBuzzer, "CCAPIRingBuzzer")
	LOAD_FN(SetConsoleLed, "CCAPISetConsoleLed")
	LOAD_FN(GetFirmwareInfo, "CCAPIGetFirmwareInfo")
	LOAD_FN(VshNotify, "CCAPIVshNotify")
	LOAD_FN(GetNumberOfConsoles, "CCAPIGetNumberOfConsoles")
	LOAD_FN(GetConsoleInfo, "CCAPIGetConsoleInfo")
	LOAD_FN(GetDllVersion, "CCAPIGetDllVersion")

#undef LOAD_FN

		return true;
}

void fmtccapi::unload()
{
	if (dll)
	{
		FreeLibrary(dll);
		dll = nullptr;
	}

	ConnectConsole = nullptr;
	DisconnectConsole = nullptr;
	GetConnectionStatus = nullptr;
	SetBootConsoleIds = nullptr;
	SetConsoleIds = nullptr;
	SetMemory = nullptr;
	GetMemory = nullptr;
	GetProcessList = nullptr;
	GetProcessName = nullptr;
	GetTemperature = nullptr;
	Shutdown = nullptr;
	RingBuzzer = nullptr;
	SetConsoleLed = nullptr;
	GetFirmwareInfo = nullptr;
	VshNotify = nullptr;
	GetNumberOfConsoles = nullptr;
	GetConsoleInfo = nullptr;
	GetDllVersion = nullptr;
}