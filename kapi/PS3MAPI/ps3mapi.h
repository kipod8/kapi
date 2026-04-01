#pragma once

#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <vector>


#include "ps3mapi_types.h"
#include "socket.h"

namespace ps3mapi
{
	struct context;

	namespace internal
	{
		bool ParsePasvResponse(const std::string& response, std::string& outIp, int& outPort);
		int setupDataSocket(context& ctx);
		template<typename... Args> int sendCommand(context& ctx, const std::string& cmd, std::string& response, bool keepResponseCode, Args&&... args);
		std::string find_replace(const std::string& str, const std::string& find, const std::string& replace);
		std::vector<std::string>split_string(const std::string& str, char split);
	}

	class ps3socket
	{
	public:
		ps3socket();
		~ps3socket();

		ps3socket(const ps3socket&) = delete;
		ps3socket& operator=(const ps3socket&) = delete;

		int connect(const char* ip, uint16_t port);
		int connectData(const char* ip, uint16_t port);
		int disconnect();

		int sendText(const std::string& text);
		int recvText(std::string& out);

		int sendRaw(const void* data, std::size_t size);
		int recvRaw(void* data, std::size_t size, std::size_t& received);

		bool isConnected() const;
		SOCKET native() const;

	private:
		SOCKET m_socket{};
	};

	struct context
	{
		std::string ip;
		uint16_t port{ 7887 };
		uint32_t pid{ 0 };

	private:
		ps3socket ctrl;
		ps3socket data;

		// ---- Connection ---- //
		friend int connect(context&);
		friend int disconnect(context&);

		// ---- Process ---- //
		friend int getCurrentProcess(context&, uint32_t&);
		friend int getProcessName(context&, uint32_t, std::string&);
		friend int getAllProcesses(context&, std::vector<uint32_t>&);
		friend int getAllProcesses(context&, std::vector<ProcessInfo>&);
		friend void attachProcess(context&, uint32_t);

		// ---- Info ---- //
		friend int getTemperature(context&, int*, int*);
		friend int getFirmware(context&, uint32_t&);
		friend int getCoreVersion(context&, uint32_t&);

		// ---- Commands ---- //
		friend int shutdown(context&, ShutdownAction);
		friend int ringBuzzer(context&, BuzzerType);
		friend int setLed(context&, LedColor, LedState);
		friend int vshNotify(context&, NotifyIcon, const std::string&);

		// ---- Memory ---- //
		friend int readMemory(context&, uint64_t, void*, uint32_t);
		friend int writeMemory(context&, uint64_t, const void*, uint32_t);

		friend int internal::setupDataSocket(context&);
		template<typename... Args> friend int internal::sendCommand(context&, const std::string&, std::string&,	bool, Args&&...);
	};

	// ---- Connection ---- //
	int connect(context& ctx);
	int disconnect(context& ctx);

	// ---- Process ---- //
	int getCurrentProcess(context& ctx, uint32_t& pid);
	int getProcessName(context& ctx, uint32_t pid, std::string& name);
	int getAllProcesses(context& ctx, std::vector<uint32_t>& out);
	int getAllProcesses(context& ctx, std::vector<ProcessInfo>& out);
	void attachProcess(context& ctx, uint32_t pid);

	// ---- Info ---- //
	int getTemperature(context& ctx, int* cell, int* rsx);
	int getFirmware(context& ctx, uint32_t& fw);
	int getCoreVersion(context& ctx, uint32_t& ver);

	// ---- Commands ---- //
	int shutdown(context& ctx, ShutdownAction action);
	int ringBuzzer(context& ctx, BuzzerType type);
	int setLed(context& ctx, LedColor color, LedState state);
	int vshNotify(NotifyIcon icon, const std::string& message);

	// ---- Memory ---- //
	int readMemory(context& ctx, uint64_t address, void* buffer, uint32_t size);
	int writeMemory(context& ctx, uint64_t address, const void* buffer, uint32_t size);

	// ---- Formatting ---- //
	std::string firmwareToString(const uint32_t firmware);
}