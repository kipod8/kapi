#pragma once

#include <cstdint>
#include <string>

#if defined(_WIN32) || defined(WIN32)
	#define SOCKET_WINDOWS
#endif

#ifdef SOCKET_WINDOWS
	#ifndef WIN32_LEAN_AND_MEAN
		#define WIN32_LEAN_AND_MEAN
	#endif
	
	#include <winsock2.h>
	#include <ws2tcpip.h>
	
	#pragma comment(lib, "ws2_32.lib")
#else
	#include <arpa/inet.h>
	#include <sys/socket.h>
	#include <netinet/in.h>
	#include <unistd.h>

	using SOCKET = int;
	constexpr SOCKET INVALID_SOCKET = -1;
#endif

namespace ps3net
{
	inline bool socket_valid(SOCKET s)
	{
#ifdef SOCKET_WINDOWS 
			return s != INVALID_SOCKET;
#else
			return s >= 0;
#endif
	}
	inline void socket_close(SOCKET s)
	{
#ifdef SOCKET_WINDOWS 
		closesocket(s);
#else
		::close(s);
#endif
	}

}