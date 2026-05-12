#include <iomanip>
#include <iostream>
#include <sstream>

#include "helpers.h"
#include "ccapi.h"
#include "ccapi_types.h"

namespace ccapi
{
	bool initialize(const std::string& ccapiPath)
	{
		std::wstring wCcapiPath = kapi_helpers::utf8ToWstring(ccapiPath);
		return fmtccapi::load(wCcapiPath);
	}
	bool getLibraryState()
	{
		return fmtccapi::isLoaded();
	}
	int getDllVersion()
	{
		return fmtccapi::GetDllVersion();
	}


	//            //
	// Connection //
	//            //
	int connect(const std::string& ip)
	{
		return fmtccapi::ConnectConsole(ip.c_str());
	}
	bool isConnected()
	{
		int state;
		int res = fmtccapi::GetConnectionStatus(&state);
		return (res == FMT_OK) && state;
	}
	int disconnect()
	{
		return fmtccapi::DisconnectConsole();
	}
	std::vector<ConsoleInfo> getConsoleList()
	{
		std::vector<ConsoleInfo> list;
		list.reserve(fmtccapi::GetNumberOfConsoles());

		for (int i = 0; i < fmtccapi::GetNumberOfConsoles(); i++)
		{
			ConsoleName name;
			ConsoleIp ip;
			fmtccapi::GetConsoleInfo(i, &name, &ip);
			ConsoleInfo c = { name.value,ip.value };
			list.push_back(c);
		}
		return list;
	}


	//         //
	// Process //
	//         //
	std::vector<ProcessInfo> getProcessList()
	{
		std::vector<ProcessInfo> list;

		uint32_t ProcessIds[32];
		uint32_t NProcessIds = sizeof(ProcessIds) / sizeof(ProcessIds[0]);
		int ret = fmtccapi::GetProcessList(&NProcessIds, ProcessIds);
		if (ret != FMT_OK)
		{
			return list;
		}
		else
		{
			for (uint32_t i = 0; i < NProcessIds; i++)
			{
				ProcessName name;
				int ret = fmtccapi::GetProcessName(ProcessIds[i], &name);
				if (ret != FMT_OK)
				{
					return list;
				}
				else
				{
					ProcessInfo info = { ProcessIds[i],name.value };
					list.push_back(info);
				}
			}

			return list;
		}
	}
	int attachGameProcess(bool* found, uint32_t& pid)
	{
		*found = false;

		uint32_t processIds[32];
		uint32_t nprocessIds = sizeof(processIds) / sizeof(processIds[0]);
		int ret = fmtccapi::GetProcessList(&nprocessIds, processIds);
		if (ret != FMT_OK)
		{
			pid = ~0;
			return ret;
		}
		else
		{
			for (uint32_t i = 0; i < nprocessIds; i++)
			{
				ProcessName name;
				int ret = fmtccapi::GetProcessName(processIds[i], &name);
				if (ret != FMT_OK)
				{
					pid = ~0;
					return ret;
				}
				else
				{
					if (std::string(name.value).find("dev_flash") == std::string::npos)
					{
						pid = processIds[i];
						*found = true;
						return ret;
					}
				}
			}
			pid = ~0;
			return ret;
		}
	}
	int getProcessName(uint32_t processId, std::string& processName)
	{
		ProcessName retName;
		int ret = fmtccapi::GetProcessName(processId, &retName);
		processName = retName.value;
		return ret;
	}


	//      //
	// Info //
	//      //
	int getTemperature(int* cell, int* rsx)
	{
		return fmtccapi::GetTemperature(cell, rsx);
	}

	int getVersion(uint32_t* version)
	{
		return fmtccapi::GetFirmwareInfo(NULL, version, NULL);
	}

	int getFirmware(uint32_t* firmware)
	{
		return fmtccapi::GetFirmwareInfo(firmware, NULL, NULL);
	}

	int getConsoleType(ConsoleType* ctype)
	{
		return fmtccapi::GetFirmwareInfo(NULL, NULL, ctype);
	}


	//          //
	// Commands //
	//          //
	int shutdown(ShutdownAction mode)
	{
		return fmtccapi::Shutdown(mode);
	}

	int ringBuzzer(BuzzerType type)
	{
		return fmtccapi::RingBuzzer(type);
	}

	int setConsoleLed(LedColor color, LedState status)
	{
		return fmtccapi::SetConsoleLed(color, status);
	}

	int setConsoleIds(ConsoleIdType idType, const ConsoleId* id)
	{
		return fmtccapi::SetConsoleIds(idType, id);
	}

	int setConsoleIds(ConsoleIdType idType, const std::string& id)
	{
		if (id.length() != 32)
		{
			return FMT_ERROR;
		}
		ConsoleId cid;
		stringToArray(id, cid.value);
		return setConsoleIds(idType, &cid);
	}

	int ccapi::setBootConsoleIds(ConsoleIdType idType, const ConsoleId* id)
	{
		return fmtccapi::SetBootConsoleIds(idType, 1, id);
	}

	int setBootConsoleIds(ConsoleIdType idType, const std::string& id)
	{
		if (id.length() != 32) 
		{
			return FMT_ERROR;
		}

		ConsoleId cid;
		stringToArray(id, cid.value);
		return setBootConsoleIds(idType, &cid);
	}

	int resetBootConsoleIds(ConsoleIdType idType)
	{
		return fmtccapi::SetBootConsoleIds(idType, 0, NULL);
	}

	int vshNotify(NotifyIcon icon, const std::string& msg)
	{
		return fmtccapi::VshNotify(icon, msg.c_str());
	}
	
	
	//        //
	// Memory //
	//        //
	int readMemory(uint32_t pid, uint64_t address, void* data, uint32_t size)
	{
		return fmtccapi::GetMemory(pid, address, size, data);
	}

	int writeMemory(uint32_t pid, uint64_t address, const void* data, uint32_t size)
	{
		return fmtccapi::SetMemory(pid, address, size, data);
	}

	//			  //
	// Formatting //
	//			  //
	std::string firmwareToString(const uint32_t firmware)
	{
		unsigned int major = (firmware >> 24) & 0xFF;
		unsigned int minor = (firmware >> 12) & 0xFF;

		return std::to_string(major) + "." + std::to_string(minor);
	}

	inline std::string consoleTypeToString(ConsoleType cType)
	{
		std::string s("UNK");

		switch (cType)
		{
		case CEX:
			s = "CEX";
			break;

		case DEX:
			s = "DEX";
			break;

		case TOOL:
			s = "TOOL";
			break;

		default:
			break;
		}

		return s;
	}

	uint8_t* stringToArray(std::string s, uint8_t* id)
	{
		if (!s.length()) 
		{
			return id;
		}
		if (s.length() % 2)	
		{
			s += '0';
		}

		int j = 0;
		for (uint32_t i = 0; i < s.length(); i += 2)
		{
			std::string b = s.substr(i, 2);
			id[j++] = strtoul(b.c_str(), NULL, 16);
		}

		return id;
	}
}