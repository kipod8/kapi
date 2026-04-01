#pragma once

#include <cstdint>
#include <vector>
#include <string>

namespace tmapi
{
	int initialize(const std::string tmPath);
	void unload();

	// ---- Connection ---- //
	int connectTarget(int index);
	void disconnectTarget(int index);

	// ---- Process ---- //
	int getProcessList(const int tid, std::vector<uint32_t>& outProcesses);
	int attachProcess(const int tid, uint32_t& pid);

	// ---- Info ---- //
	int getAPIVersion(std::string& version);
	int getTMVersion(std::string& version);
	int getCPVersion(const int tid, uint64_t& version);
	int getSDKVersion(const int tid, uint64_t& version);

	// ---- Commands ---- //
	int reset(const int tid, int resetType);
	int powerOff(const int tid, bool force);

	// ---- Memory ---- //
	void readMemory(const int tid, const int pid, uint64_t address, void* buffer, uint32_t size);
	void writeMemory(const int tid, const int pid, uint64_t address, const void* buffer, uint32_t size);

	// ---- Formatting ---- //
	std::string firmwareToString(const uint64_t firmware);
}