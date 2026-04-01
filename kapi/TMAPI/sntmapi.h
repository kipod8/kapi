#pragma once
#include <Windows.h>
#include <cstdint>

#include "tmapi_types.h"


class sntmapi
{
public:
	static bool load(std::wstring basePath);
	static bool isLoaded();
	static void unload();

	using SNPS3GetStatus_t              = long (*)(int, uint32_t, long*, long*);
	using SNPS3InitTargetComms_t        = long (*)(void);
	using SNPS3GetConnectionInfo_t      = long (*)(int, tmapi::TMAPI_TCPIP_CONNECT_PROP*);
	using SNPS3GetConnectStatus_t       = long (*)(int, tmapi::ECONNECTSTATUS*, char**);
	using SNPS3Connect_t                = long (*)(int, const char*);
	using SNPS3Disconnect_t             = long (*)(int);
	using SNPS3ProcessList_t            = long (*)(int, uint32_t*, uint32_t*);
	using SNPS3ProcessAttach_t          = long (*)(int, uint32_t, uint32_t);
	using SNPS3ProcessContinue_t        = long (*)(int, uint32_t);
	using SNPS3GetTargetFromName_t		= long (*)(const char*, int*);
	using SNPS3GetAPIVersion_t			= long (*)(char**);
	using SNPS3GetTMVersion_t			= long (*)(char**);
	using SNPS3GetCPVersion_t			= long (*)(int, uint64_t*);
	using SNPS3GetSDKVersion_t			= long (*)(int, uint64_t*);
	using SNPS3Reset_t					= long (*)(int, uint64_t);
	using SNPS3PowerOff_t				= long(*)(int, uint32_t);
	using SNPS3ProcessGetMemory_t       = long (*)(int, uint32_t, uint32_t, uint64_t, uint64_t, int, unsigned char*);
	using SNPS3ProcessSetMemory_t       = long (*)(int, uint32_t, uint32_t, uint64_t, uint64_t, int, const char*);

	static SNPS3GetStatus_t				GetStatus;
	static SNPS3InitTargetComms_t		InitTargetComms;
	static SNPS3GetConnectionInfo_t		GetConnectionInfo;
	static SNPS3GetConnectStatus_t		GetConnectStatus;
	static SNPS3Connect_t				Connect;
	static SNPS3Disconnect_t			Disconnect;
	static SNPS3ProcessList_t			ProcessList;
	static SNPS3ProcessAttach_t			ProcessAttach;
	static SNPS3ProcessContinue_t		ProcessContinue;
	static SNPS3GetTargetFromName_t		GetTargetFromName;
	static SNPS3GetAPIVersion_t			GetAPIVersion;
	static SNPS3GetTMVersion_t			GetTMVersion;
	static SNPS3GetCPVersion_t			GetCPVersion;
	static SNPS3GetSDKVersion_t			GetSDKVersion;
	static SNPS3Reset_t					Reset;
	static SNPS3PowerOff_t				PowerOff;
	static SNPS3ProcessGetMemory_t		ProcessGetMemory;
	static SNPS3ProcessSetMemory_t		ProcessSetMemory;

private:
	static HMODULE dll;
};