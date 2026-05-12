#pragma once
#include <variant>
#include <string>
#include <vector>
#include <filesystem>

#include "TMAPI/tmapi.h"
#include "TMAPI/tmapi_types.h"
#include "PS3MAPI/ps3mapi.h"
#include "PS3MAPI/ps3mapi_types.h"
#include "CCAPI/ccapi.h"
#include "CCAPI/ccapi_types.h"

// tmapi: tid, pid, dll path
// ps3mapi: context struct (ip, port, pid, ctrl, data)
// ccapi: ip, pid, dll path

/*
* Usage order when starting an api instance:
* 
* 1. Create kapi object.
* 2. Call setAPI.
* 3. Call setDLLPath if (apiNum == tmapi || apiNum == ccapi).
* 4. Call initAPI if (apiNum == tmapi || apiNum == ccapi).
* 5. Call setTmapi/setPs3mapi/setCcapi.
* 
* After this we are ready to connect.
*/

class kapi
{
public:
	enum apiVal
	{
		none	= 0,
		tmapi	= 1,
		ps3mapi = 2,
		ccapi	= 3,
	};

	enum resetType
	{
		soft	= 0,
		hard	= 1,
		quickTM	= 2
	};

public:
	// ---- Initialization ---- //
	static void setAPI(const int api);
	static int getAPI();
	static void setDLLPath(const std::string& path);
	static bool init();
	static bool easyInit();
	static void setTmapi(const uint32_t tid);
	static void setPs3mapi(const std::string& ip, const uint16_t port);
	static void setPs3mapi(const std::string& ip);
	static void setCcapi(const std::string& ip);
	static std::filesystem::path getCcapiPath();
	
	

	// ---- Connection ---- //
	static class connection
	{
	public:
		static bool checkIP(const std::string& ip);
		static bool connect();
		static void disconnect();
		static bool isConnected();
		static bool attachProcess();
		static void saveState(bool saveAPI);
		static void loadState(bool loadAPI);
		static void resetTmapiState();
		static void resetPs3mapiState();
		static void resetCcapiState();
		static bool showConnectionPopup(bool* p_open, bool dockable);
		static bool quickConnect(bool reloadState = true);
	private:
		inline static bool connected = false;
		inline static const wchar_t* regPath = L"Software\\kapi";
		static enum connectWindowState
		{
			general = 0,
			advanced = 1
		};
	};

	// ---- Information ---- //
	static std::string getFirmware();


	// ---- Commands ---- //
	static void shutdown();
	static void reset(resetType);


	// ---- Memory ---- //
	static void getMemory(uint64_t address, void* buffer, uint32_t size);
	static void setMemory(uint64_t address, const void* buffer, uint32_t size);


	static class memory
	{
	public:
		using param = std::variant<int32_t, uint32_t, float, std::string>;

	public:
		static std::vector<unsigned char> readChars(uint64_t address, int length);
		static void writeChars(uint64_t address, const std::vector<unsigned char>& input);

		static std::vector<uint8_t> readBytes(uint64_t address, int length);
		static void writeBytes(uint64_t address, const std::vector<uint8_t>& input);

		static std::string readHexString(uint64_t address, int length);
		static void writeHexString(uint64_t address, const std::string& input);

		static std::string readString(uint64_t address);
		static void writeString(uint64_t address, const std::string& input);

		static std::string readAsc16String(uint64_t address);
		static void writeAsc16String(uint64_t address, const std::string& input, bool nullTerminate = true);

		static void enableRPC(uint64_t address, bool clearBuffer);
		static int call(uint64_t funcAddr, const std::vector<param>& parameters);

		static uint64_t scan(uint64_t address, const std::vector<uint8_t>& pattern, uint32_t length);


		static constexpr bool isLittleEndian() noexcept
		{
			return static_cast<uint16_t>(1) == 0x0100 ? false : true;
		}

		template<typename T> static inline T reverseEndianness(T value);

		template<typename T> static T read(uint64_t address);
		template<typename T> static void write(uint64_t address, T input);

		template<typename T> static void readArray(uint64_t address, T* output, size_t count);
		template<typename T> static void writeArray(uint64_t address, const T* input, size_t count);
		template<typename T, size_t N> static void readArray(uint64_t address, std::array<T, N>& output);
		template<typename T, size_t N> static void writeArray(uint64_t address, const std::array<T, N>& input);

		template<typename T> static std::vector<T> readVector(uint64_t address, size_t count);
		template<typename T> static void writeVector(uint64_t address, const std::vector<T>& input);
	};



	static class local
	{
	public:
		static std::string readString(const std::vector<uint8_t>& bytes, size_t offset);
		static void writeString(std::vector<uint8_t>& bytes, size_t offset, const std::string& input);

		static std::string readAsc16String(const std::vector<uint8_t>& bytes, size_t offset, bool handleEndianness = true);
		static void writeAsc16String(std::vector<uint8_t>& bytes, size_t offset, const std::string& input, bool nullTerminate = true, bool handleEndianness = true);

		static std::string readHexString(const std::vector<uint8_t>& bytes, size_t offset, int length);
		static void writeHexString(std::vector<uint8_t>& bytes, size_t offset, const std::string& input);

		template<typename T> static T read(const std::vector<uint8_t>& bytes, size_t offset, bool handleEndianness = true);
		template<typename T> static void write(std::vector<uint8_t>& bytes, size_t offset, T input, bool handleEndianness = true);

		template<typename T> static void readArray(const std::vector<uint8_t>& bytes, size_t offset, T* output, size_t count, bool handleEndianness = true);
		template<typename T> static void writeArray(std::vector<uint8_t>& bytes, size_t offset, const T* input, size_t count, bool handleEndianness = true);
		template<typename T, size_t N> static void readArray(const std::vector<uint8_t>& bytes, size_t offset, std::array<T, N>& output, bool handleEndianness = true);
		template<typename T, size_t N> static void writeArray(std::vector<uint8_t>& bytes, size_t offset, std::array<T, N>& input, bool handleEndianness = true);

		template<typename T> static std::vector<T> readVector(const std::vector<uint8_t>& bytes, size_t offset, size_t count, bool handleEndianness = true);
		template<typename T> static void writeVector(std::vector<uint8_t>& bytes, size_t offset, const std::vector<T>& vec, bool handleEndianness = true);
	};

	using con = connection;
	using mem = memory;
	using loc = local;
	
private:
	inline static int apiNum = 0;

	inline static uint32_t tmapiTid = 0;
	inline static uint32_t tmapiPid = 0;
	inline static std::string tmapiPath = "C:\\Program Files (x86)\\SN Systems\\PS3\\bin";
	
	inline static ps3mapi::context ps3mapiCtx;
	
	inline static uint32_t ccapiPid;
	inline static std::string ccapiIp;
	inline static std::string ccapiPath;
};

#include "kapi.tpp"