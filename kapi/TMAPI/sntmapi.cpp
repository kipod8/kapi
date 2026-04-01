#include <iostream>
#include <filesystem>

#include "sntmapi.h"
#include "tmapi_types.h"

HMODULE sntmapi::dll = nullptr;

sntmapi::SNPS3GetStatus_t               sntmapi::GetStatus = nullptr;
sntmapi::SNPS3InitTargetComms_t         sntmapi::InitTargetComms = nullptr;
sntmapi::SNPS3GetConnectionInfo_t       sntmapi::GetConnectionInfo = nullptr;
sntmapi::SNPS3GetConnectStatus_t        sntmapi::GetConnectStatus = nullptr;
sntmapi::SNPS3Connect_t                 sntmapi::Connect = nullptr;
sntmapi::SNPS3Disconnect_t              sntmapi::Disconnect = nullptr;
sntmapi::SNPS3ProcessList_t             sntmapi::ProcessList = nullptr;
sntmapi::SNPS3ProcessAttach_t           sntmapi::ProcessAttach = nullptr;
sntmapi::SNPS3GetTargetFromName_t		sntmapi::GetTargetFromName = nullptr;
sntmapi::SNPS3ProcessContinue_t         sntmapi::ProcessContinue = nullptr;
sntmapi::SNPS3GetAPIVersion_t			sntmapi::GetAPIVersion = nullptr;
sntmapi::SNPS3GetTMVersion_t			sntmapi::GetTMVersion = nullptr;
sntmapi::SNPS3GetCPVersion_t			sntmapi::GetCPVersion = nullptr;
sntmapi::SNPS3GetSDKVersion_t			sntmapi::GetSDKVersion = nullptr;
sntmapi::SNPS3Reset_t					sntmapi::Reset = nullptr;
sntmapi::SNPS3PowerOff_t				sntmapi::PowerOff = nullptr;
sntmapi::SNPS3ProcessGetMemory_t        sntmapi::ProcessGetMemory = nullptr;
sntmapi::SNPS3ProcessSetMemory_t        sntmapi::ProcessSetMemory = nullptr;

bool sntmapi::load(std::wstring basePath)
{
	if (dll)
	{
		return true;
	}


#ifdef _WIN64
	std::filesystem::path fullPath = std::filesystem::path(basePath) / L"ps3tmapix64.dll";
#else
	std::filesystem::path fullPath = std::filesystem::path(basePath) / L"ps3tmapi.dll";
#endif
	dll = LoadLibraryW(fullPath.c_str());

	if (!dll)
	{ 
		DWORD err = GetLastError();

		wchar_t buffer[512]{};
		FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, err, 0, buffer, _countof(buffer), nullptr);
		
		OutputDebugStringW(L"LoadLibraryW failed: ");
		OutputDebugStringW(buffer);

		std::wcout << L"LoadLibraryW failed with error " << err << L": " << buffer << L"\n";

		return false;
	}
#define LOAD_FN(member, exportName) \
	member = reinterpret_cast<decltype(member)>(GetProcAddress(dll, exportName)); \
	if (!member) { \
		std::cerr << "Failed to load function: " << exportName << "\n"; \
		return false; \
	}


	LOAD_FN(GetStatus, "SNPS3GetStatus")
	LOAD_FN(InitTargetComms, "SNPS3InitTargetComms")
	LOAD_FN(Connect, "SNPS3Connect")
	LOAD_FN(GetConnectionInfo, "SNPS3GetConnectionInfo")
	LOAD_FN(GetConnectStatus, "SNPS3GetConnectStatus")
	LOAD_FN(Disconnect, "SNPS3Disconnect")
	LOAD_FN(ProcessList, "SNPS3ProcessList")
	LOAD_FN(ProcessAttach, "SNPS3ProcessAttach")
	LOAD_FN(GetTargetFromName, "SNPS3GetTargetFromName")
	LOAD_FN(ProcessContinue, "SNPS3ProcessContinue")
	LOAD_FN(GetAPIVersion, "SNPS3GetAPIVersion")
	LOAD_FN(GetTMVersion, "SNPS3GetTMVersion")
	LOAD_FN(GetCPVersion, "SNPS3GetCPVersion")
	LOAD_FN(GetSDKVersion, "SNPS3GetSDKVersion")
	LOAD_FN(Reset, "SNPS3Reset")
	LOAD_FN(ProcessGetMemory, "SNPS3ProcessGetMemory")
	LOAD_FN(ProcessSetMemory, "SNPS3ProcessSetMemory")


#undef LOAD_FN
		return true;
}

bool sntmapi::isLoaded()
{
	return dll != nullptr;
}

void sntmapi::unload()
{
	if (dll)
	{
		FreeLibrary(dll);
		dll = nullptr;
	}

	GetStatus = nullptr;
	InitTargetComms = nullptr;
	GetConnectionInfo = nullptr;
	GetConnectStatus = nullptr;
	Connect = nullptr;
	Disconnect = nullptr;
	ProcessList = nullptr;
	ProcessAttach = nullptr;
	ProcessContinue = nullptr;
	ProcessGetMemory = nullptr;
	ProcessSetMemory = nullptr;
}