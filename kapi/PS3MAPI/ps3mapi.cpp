#include <stdexcept>
#include <cstring>
#include <iostream>
#include <utility>
#include <format>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#endif

#include "ps3mapi.h"

namespace ps3mapi
{
	namespace internal
	{
		bool ParsePasvResponse(const std::string& response, std::string& outIp, int& outPort)
		{
			constexpr std::string_view prefix = "227 Entering Passive Mode (";

			auto pos = response.find(prefix);
			if (pos == std::string::npos)
			{
				std::cout << "PASV response did not fit\n";
				std::cout << response;
				return false;
			}

			std::string data = response.substr(pos + prefix.size());
			data.erase(data.find(')'));

			auto parts = split_string(data, ',');
			if (parts.size() < 6) 
			{
				return false;
			}

			outIp = std::format("{}.{}.{}.{}", parts[0], parts[1], parts[2], parts[3]);

			int p1 = std::stoi(parts[4]);
			int p2 = std::stoi(parts[5]);
			outPort = (p1 << 8) | p2;

			return true;
		}

		template<typename... Args>int sendCommand(context& ctx, const std::string& cmd, std::string& response, bool keepResponseCode, Args&&... args)
		{
			if (!ctx.ctrl.isConnected()) 
			{
				return MAN_ERROR;
			}

			std::string fmt = std::vformat(cmd, std::make_format_args(args...)) + "\r\n";

			int ret = ctx.ctrl.sendText(fmt);
			if (ret != MAN_OK) 
			{
				return ret;
			}

			ret = ctx.ctrl.recvText(response);
			if (ret != MAN_OK) 
			{
				return ret;
			}

			if (!keepResponseCode)
			{
				if (response.size() >= 4 && std::isdigit(response[0]) && std::isdigit(response[1]) && std::isdigit(response[2]) && response[3] == ' ')
				{
					response.erase(0, 4);
				}
			}

			return MAN_OK;
		}

		int setupDataSocket(context& ctx)
		{
			std::string response;
			int ret = internal::sendCommand(ctx, "PASV", response, true);
			if (ret != MAN_OK)
			{
				std::cout << "PASV command failed\n";
				return ret;
			}

			std::string ip;
			int port = 0;

			if (!ParsePasvResponse(response, ip, port))
			{
				std::cout << "PASV parse failed\n";
				return MAN_INVALIDRESPONSE;
			}

			ctx.data.disconnect();

			ret = ctx.data.connectData(ip.c_str(), static_cast<uint16_t>(port));
			if (ret != MAN_OK)
			{
				std::cout << "Data socket connection failed\n";
				return ret;
			}

			return MAN_OK;
		}

		std::string find_replace(const std::string& str, const std::string& find, const std::string& replace)
		{
			std::string result{ str }; size_t pos{}; 
			while ((pos = result.find(find, pos)) != std::string::npos)
			{
				result.replace(pos, find.length(), replace);
				pos += replace.length();
			}
			return result;
		}
		std::vector<std::string>split_string(const std::string& str, char split)
		{
			std::vector<std::string> strings{};
			std::string current{}; 
			for (size_t i{}; i != str.length(); ++i)
			{
				if (str[i] == split)
				{
					strings.push_back(current);
					current.clear();
				}
				else
				{
					current += str[i]; 
					if (i == str.length() - 1)
					{
						strings.push_back(current);
					}
				}
			}
			return strings;
		}
	}


	ps3socket::ps3socket()
		: m_socket(0)
	{
	#ifdef _WIN32
		WSADATA wsa;
		WSAStartup(MAKEWORD(2, 2), &wsa);
	#endif
	}

	ps3socket::~ps3socket()
	{
		disconnect();
	#ifdef _WIN32
		WSACleanup();
	#endif
	}

	int ps3socket::connect(const char* ip, uint16_t port)
	{
		disconnect();

		m_socket = ::socket(AF_INET, SOCK_STREAM, 0);
		if (m_socket == INVALID_SOCKET) 
		{
			return -1;
		}

		sockaddr_in addr{};
		addr.sin_family = AF_INET;
		addr.sin_port = htons(port);

	#ifdef _WIN32
		if (InetPtonA(AF_INET, ip, &addr.sin_addr) != 1)
		{
			disconnect();
			return -3;
		}
	#else
		if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1)
		{
			disconnect();
			return -3;
		}
	#endif

		if (::connect(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0)
		{
			disconnect();
			return -2;
		}

		std::string response;
		recvText(response);
		if (response.find("220 OK") == std::string::npos) 
		{
			return MAN_INVALIDRESPONSE;
		}
	
		recvText(response);
		if (response.find("230 OK") == std::string::npos) 
		{
			return MAN_INVALIDRESPONSE;
		}

		return MAN_OK;
	}

	int ps3socket::connectData(const char* ip, uint16_t port)
	{
		disconnect();

		m_socket = ::socket(AF_INET, SOCK_STREAM, 0);
		if (m_socket == INVALID_SOCKET) 
		{
			return -1;
		}

		sockaddr_in addr{};
		addr.sin_family = AF_INET;
		addr.sin_port = htons(port);

	#ifdef _WIN32
		if (InetPtonA(AF_INET, ip, &addr.sin_addr) != 1) 
		{
			return -3;
		}
	#else
		if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) 
		{
			return -3;
		}
	#endif

		if (::connect(m_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) != 0) 
		{
			return -2;
		}

		return MAN_OK;
	}

	bool ps3socket::isConnected() const
	{
		return m_socket != 0;
	}

	int ps3socket::disconnect()
	{
		if (m_socket)
		{

	#ifdef _WIN32
			closesocket(m_socket);
	#else
			::close(m_socket);
	#endif
			m_socket = 0;
		}
		return MAN_OK;
	}


	int ps3socket::sendText(const std::string& text)
	{
		return sendRaw(text.data(), text.size());
	}

	int ps3socket::recvText(std::string& out)
	{
		char buffer[RECV_SIZE] = {};
		std::size_t received = 0;
		int ret = recvRaw(buffer, sizeof(buffer), received);

		if (ret != 0) 
		{
			return ret;
		}
		out.assign(buffer, received);

		return MAN_OK;
	}

	int ps3socket::sendRaw(const void* data, std::size_t size)
	{
		if (!m_socket) 
		{
			return -1;
		}

		const char* ptr = static_cast<const char*>(data);
		std::size_t sent = 0;
		while (sent < size)
		{
			int n = ::send(m_socket, ptr + sent, static_cast<int>(size - sent), 0);
			if (n <= 0) 
			{
				return -2;
			}
			sent += n;
		}

		return MAN_OK;
	}

	int ps3socket::recvRaw(void* data, std::size_t size, std::size_t& received)
	{
		if (!m_socket) 
		{
			return -1;
		}

		received = 0;
		char* ptr = static_cast<char*>(data);
		int n = ::recv(m_socket, ptr, static_cast<int>(size), 0);
		if (n <= 0) 
		{
			return -2;
		}
		received = static_cast<std::size_t>(n);

		return MAN_OK;
	}

	SOCKET ps3socket::native() const
	{
		return m_socket;
	}


	//            //
	// Connection //
	//            //
	int connect(context& ctx)
	{
		return ctx.ctrl.connect(ctx.ip.c_str(), ctx.port);
	}

	int disconnect(context& ctx)
	{
		return ctx.ctrl.disconnect();
	}


	//         //
	// Process //
	//         //
	int getCurrentProcess(context& ctx, uint32_t& pid)
	{
		std::string resp;
		int ret = internal::sendCommand(ctx, "PROCESS GETCURRENTPID", resp, true);
		if (ret != 0) 
		{
			return ret;
		}

		try
		{
			pid = std::stoul(resp);
		}
		catch (...)
		{
			return MAN_ERROR;
		}

		return MAN_OK;
	}

	int getProcessName(context& ctx, uint32_t pid, std::string& name)
	{
		int ret = internal::sendCommand(ctx, "PROCESS GETNAME " + std::to_string(pid), name, true);
		if (ret != 0) 
		{
			return ret;
		}

		return MAN_OK;
	}

	int getAllProcesses(context& ctx, std::vector<uint32_t>& out)
	{
		out.clear();
		std::string resp;
		int ret = internal::sendCommand(ctx, "PROCESS GETALLPID", resp, false);
		if (ret != MAN_OK) 
		{
			return ret;
		}

		resp.erase(std::remove(resp.begin(), resp.end(), '\r'), resp.end());
		resp.erase(std::remove(resp.begin(), resp.end(), '\n'), resp.end());

		auto pids = internal::split_string(resp, '|');

		for (const auto& pidStr : pids)
		{
			if (pidStr.empty()) 
			{
				continue;
			}

			try
			{
				uint32_t pid = static_cast<uint32_t>(std::stoul(pidStr));
				if (pid != 0)
				{
					out.push_back(pid);
				}
			}
			catch (...)
			{
			}
		}

		return MAN_OK;
	}

	int getAllProcesses(context& ctx, std::vector<ProcessInfo>& out)
	{
		std::string resp;
		int ret = internal::sendCommand(ctx, "PROCESS GETALLPID", resp, false);
		if (ret != MAN_OK) 
		{
			return ret;
		}

		resp.erase(std::remove(resp.begin(), resp.end(), '\r'), resp.end());
		resp.erase(std::remove(resp.begin(), resp.end(), '\n'), resp.end());

		auto pids = internal::split_string(resp, '|');
		for (const auto& pidStr : pids)
		{
			if (pidStr.empty()) 
			{
				continue;
			}

			uint32_t pid = static_cast<uint32_t>(std::stoul(pidStr));
			if (pid == 0) 
			{
				continue;
			}

			ProcessInfo info{};
			info.pid = pid;

			std::string nameResp;
			if (internal::sendCommand(ctx, "PROCESS GETNAME {}", nameResp, false, pid) == MAN_OK)
			{
				nameResp.erase(std::remove(nameResp.begin(), nameResp.end(), '\r'), nameResp.end());
				nameResp.erase(std::remove(nameResp.begin(), nameResp.end(), '\n'), nameResp.end());
				info.name = nameResp;
			}
			else
			{
				info.name = "unknown";
			}

			out.push_back(info);
		}

		return MAN_OK;
	}

	void attachProcess(context& ctx, uint32_t pid)
	{
		ctx.pid = pid;
	}

	//      //
	// Info //
	//      //
	int getTemperature(context& ctx, int* cell, int* rsx)
	{
		if (!cell || !rsx) 
		{
			return MAN_INVALIDRESPONSE;
		}

		std::string response;
		int ret = internal::sendCommand(ctx, "PS3 GETTEMP", response, false);
		if (ret != 0) 
		{
			return ret;
		}

		auto parts = internal::split_string(response, '|');
		if (parts.size() < 2) 
		{
			return MAN_INVALIDRESPONSE;
		}

		try
		{
			*cell = std::stoi(parts[0]);
			*rsx = std::stoi(parts[1]);
		}
		catch (...)
		{
			return MAN_INVALIDRESPONSE;
		}

		return MAN_OK;
	}

	int getFirmware(context& ctx, uint32_t& fw)
	{
		std::string resp;
		int ret = internal::sendCommand(ctx, "PS3 GETFWVERSION", resp, false);
		if (ret != 0) 
		{
			return ret;
		}

		fw = std::stoul(resp);
		return MAN_OK;
	}

	int getCoreVersion(context& ctx, uint32_t& ver)
	{
		std::string resp;
		int ret = internal::sendCommand(ctx, "CORE GETVERSION", resp, false);
		if (ret != 0) 
		{
			return ret;
		}

		ver = std::stoul(resp);
		return MAN_OK;
	}


	//          //
	// Commands //
	//          //
	int shutdown(context& ctx, ShutdownAction action)
	{
		std::string response;
		switch (action)
		{
		case ShutdownAction_Shutdown:
			return internal::sendCommand(ctx, "PS3 SHUTDOWN " + std::to_string(static_cast<int>(action)), response, false);

		case ShutdownAction_SoftReboot:
			return internal::sendCommand(ctx, "PS3 PS3REBOOT " + std::to_string(static_cast<int>(action)), response, false);

		case ShutdownAction_ForceReboot:
			return internal::sendCommand(ctx, "PS3 REBOOT " + std::to_string(static_cast<int>(action)), response, false);
		}
	}

	int ringBuzzer(context& ctx, BuzzerType type)
	{
		std::string response;
		return internal::sendCommand(ctx, "PS3 RINGBUZZER " + std::to_string(static_cast<int>(type)), response, false);
	}

	int setLed(context& ctx, LedColor color, LedState state)
	{
		std::string response;
		return internal::sendCommand(ctx, "PS3 LED " + std::to_string(color) + " " + std::to_string(state), response, false);
	}

	int vshNotify(context& ctx, NotifyIcon icon, const std::string& message)
	{
		std::string response;
		return internal::sendCommand(ctx, "PS3 NOTIFY " + std::to_string(icon) + " " + message, response, false);
	}


	//        //
	// Memory //
	//        //
	int readMemory(context& ctx, uint64_t address, void* buffer, uint32_t size)
	{
		if (!address || !buffer || !size || !ctx.pid) 
		{
			return MAN_ERROR;
		}

		int ret = internal::setupDataSocket(ctx);
		if (ret != MAN_OK)
		{
			std::cout << "Data socket setup failed\n";
			return ret;
		}

		std::string response;
		ret = internal::sendCommand(ctx, "MEMORY GET {} {:X} {}", response, false,
			std::to_string(ctx.pid), address, size);
		if (ret != MAN_OK)
		{
			ctx.data.disconnect();
			std::cout << "Control command failed\n";
			return ret;
		}

		std::size_t totalReceived = 0;
		char* ptr = static_cast<char*>(buffer);
		while (totalReceived < size)
		{
			std::size_t received = 0;
			ret = ctx.data.recvRaw(ptr + totalReceived, size - totalReceived, received);
			if (ret != MAN_OK)
			{
				ctx.data.disconnect();
				std::cout << "Data socket recv failed\n";
				return ret;
			}
			totalReceived += received;
		}
		ctx.data.disconnect();
		ret = ctx.ctrl.recvText(response);
		if (ret != MAN_OK)
		{
			std::cout << "Final control response failed\n";
			return ret;
		}

		if (response.find("226 OK") == std::string::npos)
		{
			std::cout << "Invalid final response: " << response << "\n";
			return MAN_INVALIDRESPONSECODE;
		}

		return ret;
	}

	int writeMemory(context& ctx, uint64_t address, const void* buffer, uint32_t size)
	{
		if (!address || !buffer || !size || !ctx.pid) 
		{
			return ERROR;
		}

		int ret = internal::setupDataSocket(ctx);
		if (ret != MAN_OK) 
		{
			return ret;
		}

		std::string response;
		ret = internal::sendCommand(ctx, "MEMORY SET {} {:X}", response, false, std::to_string(ctx.pid), address);
		if (ret != MAN_OK)
		{
			ctx.data.disconnect();
			return ret;
		}

		ret = ctx.data.sendRaw(buffer, size);
		ctx.data.disconnect();
		ret = ctx.ctrl.recvText(response);
		if (ret != MAN_OK)
		{
			std::cout << "Final control response failed\n";
			return ret;
		}

		if (response.find("226 OK") == std::string::npos)
		{
			std::cout << "Invalid final response: " << response << "\n";
			return MAN_INVALIDRESPONSECODE;
		}

		return ret;    
	}

	//			  //
	// Formatting //
	//			  //
	std::string firmwareToString(const uint32_t firmware)
	{
		std::string fwVersion;
		bool first = true;

		for (int shift = 24; shift >= 0; shift -= 8)
		{
			unsigned int byte = (firmware >> shift) & 0xFF;
			if (byte == 0 && first) 
			{
				continue;
			}

			if (!first)	
			{
				fwVersion += ".";
			}
			first = false;

			char high = (byte >> 4) & 0xF;
			char low = byte & 0xF;

			fwVersion += (high < 10 ? '0' + high : 'A' + (high - 10));
			fwVersion += (low < 10 ? '0' + low : 'A' + (low - 10));
		}

		return fwVersion;
	}
}