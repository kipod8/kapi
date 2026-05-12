#include <iostream>

#include "helpers.h"
#include "tmapi.h"
#include "sntmapi.h"
#include "tmapi_types.h"

namespace tmapi
{
	int initialize(const std::string tmPath)
	{
		std::wstring wTmPath = kapi_helpers::utf8ToWstring(tmPath);
		if (!sntmapi::load(wTmPath))
		{
			return -1000;
		}

		int ret = sntmapi::InitTargetComms();
		if (ret != SN_S_OK)	
		{
			return ret;
		}
		return SN_S_OK;
	}

	void unload()
	{
		sntmapi::unload();
	}


	//            //
	// Connection //
	//            //
	int connectTarget(int index)
	{
		ECONNECTSTATUS status;
		char* usageStr = nullptr;
		int ret = sntmapi::GetConnectStatus(index, &status, &usageStr);
		if (ret != SN_S_OK)	
		{
			return ret;
		}
		if (status == CS_CONNECTED || status == CS_CONNECTING) 
		{
			return SN_S_OK;
		}

		ret = sntmapi::Connect(index, nullptr);
		if (ret != SN_S_OK)	
		{
			return ret;
		}
		return SN_S_OK;
	}

	void disconnectTarget(int index)
	{
		sntmapi::Disconnect(index);
	}


	//         //
	// Process //
	//         //
	int attachProcess(const int tid, uint32_t& pid)
	{
		std::vector<uint32_t> processIds;

		uint32_t count = 0;
		int ret = sntmapi::ProcessList(tid, &count, nullptr);
		if (ret != SN_S_OK || count == 0) 
		{
			return ret;
		}

		processIds.resize(count);
		ret = sntmapi::ProcessList(tid, &count, processIds.data());
		if (ret != SN_S_OK) 
		{
			return ret;
		}

		pid = processIds[0];

		ret = sntmapi::ProcessAttach(tid, 0, pid);
		if (ret != SN_S_OK) 
		{
			return ret;
		}

		ret = sntmapi::ProcessContinue(tid, pid);
		if (ret != SN_S_OK) 
		{
			return ret;
		}

		char buffer[64];
		snprintf(buffer, sizeof(buffer), "The Process 0x%08X Has Been Attached !", pid);

		return SN_S_OK;
	}

	int getProcessList(const int tid, std::vector<uint32_t>& outProcesses)
	{
		std::vector<uint32_t> processIds;
		uint32_t count = 0;

		int ret = sntmapi::ProcessList(tid, &count, processIds.data());
		if (ret != SN_S_OK) 
		{
			return ret;
		}
		outProcesses = processIds;

		return SN_S_OK;
	}


	//      //
	// Info //
	//      //
	int getAPIVersion(std::string& version)
	{
		version.clear();
		char* versionChar = nullptr;

		int ret = sntmapi::GetAPIVersion(&versionChar);
		if (ret != SN_S_OK || versionChar == nullptr) 
		{
			return ret;
		}
		version = versionChar;

		return SN_S_OK;
	}

	int getTMVersion(std::string& version)
	{
		version.clear();
		char* versionChar = nullptr;
		int ret = sntmapi::GetAPIVersion(&versionChar);
		if (ret != SN_S_OK || versionChar == nullptr) 
		{
			return ret;
		}
		version = versionChar;

		return SN_S_OK;
	}

	int getCPVersion(const int tid, uint64_t& version)
	{
		int ret = sntmapi::GetCPVersion(tid, &version);
		if (ret != SN_S_OK)	
		{
			return ret;
		}

		return SN_S_OK;
	}

	int getSDKVersion(const int tid, uint64_t& version)
	{
		int ret = sntmapi::GetSDKVersion(tid, &version);
		if (ret != SN_S_OK)
		{
			return ret;
		}

		return SN_S_OK;
	}


	//          //
	// Commands //
	//          //
	int reset(const int tid, int resetType)
	{
		return sntmapi::Reset(tid, static_cast<uint64_t>(resetType));
	}

	int powerOff(const int tid, bool force)
	{
		if (force)
		{
			return sntmapi::PowerOff(tid, 0);
		}
		return sntmapi::PowerOff(tid, 1);
	}


	//        //
	// Memory //
	//        //
	void readMemory(const int tid, const int pid, uint64_t address, void* buffer, uint32_t size)
	{
		sntmapi::ProcessGetMemory(tid, 0, pid, 0, address, size, reinterpret_cast<unsigned char*>(buffer));
	}

	void writeMemory(const int tid, const int pid, uint64_t address, const void* buffer, uint32_t size)
	{
		sntmapi::ProcessSetMemory(tid, 0, pid, 0, address, static_cast<int>(size), reinterpret_cast<const char*>(buffer));
	}

	//			  //
	// Formatting //
	//			  //
	std::string firmwareToString(const uint64_t firmware)
	{
		unsigned int formatVersion = (firmware & 0xFFFFFF);
		unsigned int major = (formatVersion >> 16) & 0xFF;
		unsigned int minor = (formatVersion >> 8) & 0xFF;
		unsigned int patch = formatVersion & 0xFF;

		return std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
	}
}