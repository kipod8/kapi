#pragma once
// #ifndef CCAPI_H
// #define CCAPI_H

#include <string>
#include <vector>
#include <algorithm>

#include "fmtccapi.h"
#include "ccapi_types.h"
namespace ccapi 
{
	bool initialize(const std::string& ccapiPath);
	bool getLibraryState();
	int getDllVersion();

	// ---- Connection ---- //
	int connect(const std::string& ip);
	int disconnect();
	bool isConnected();

	// ---- Process ---- //
	std::vector<ConsoleInfo> getConsoleList();
	std::vector<ProcessInfo> getProcessList();
	int attachGameProcess(bool* found, uint32_t& pid);
	int getProcessName(uint32_t processId, std::string& processName);


	// ---- Info ---- //
	int getTemperature(int* cell, int* rsx);
	int getVersion(uint32_t* version);
	int getFirmware(uint32_t* firmware);
	int getConsoleType(ConsoleType* ctype);

	// ---- Commands ---- //
	int shutdown(ShutdownAction mode);
	int ringBuzzer(BuzzerType type);
	int setConsoleLed(LedColor led, LedState status);
	int setConsoleIds(ConsoleIdType idType, const std::string& id);
	int setConsoleIds(ConsoleIdType idType, const ConsoleId* id);
	int setBootConsoleIds(ConsoleIdType idType, const std::string& id);
	int setBootConsoleIds(ConsoleIdType idType, const ConsoleId* id);
	int resetBootConsoleIds(ConsoleIdType idType);
	int vshNotify(NotifyIcon icon, const std::string& msg);

	// ---- Memory ---- //
	int readMemory(uint32_t pid, uint64_t address, void* data, uint32_t size);
	int writeMemory(uint32_t pid, uint64_t address, const void* data, uint32_t size);

	// ---- Formatting ---- //
	std::string firmwareToString(const uint32_t firmware);
	inline std::string consoleTypeToString(ConsoleType cType);
	uint8_t* stringToArray(std::string s, uint8_t* id);
}