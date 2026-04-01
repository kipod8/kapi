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

#include "imgui.h"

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

		static std::string readUtf16String(uint64_t address);
		static void writeUtf16String(uint64_t address, const std::string& input, bool nullTerminate);

		static void enableRPC(uint64_t address, bool clearBuffer);
		static int call(uint64_t funcAddr, const std::vector<param>& parameters);

		static uint64_t scan(uint64_t address, const std::vector<uint8_t>& pattern, uint32_t length);


		static constexpr bool isLittleEndian() noexcept
		{
			return static_cast<uint16_t>(1) == 0x0100 ? false : true;
		}

		template<typename T> static inline T reverseEndianness(T value)
		{
			if constexpr (std::is_integral_v<T>)
			{
				if constexpr (sizeof(T) == 2) return _byteswap_ushort(value);
				else if constexpr (sizeof(T) == 4) return _byteswap_ulong(value);
				else if constexpr (sizeof(T) == 8) return _byteswap_uint64(value);
			}
			else if constexpr (std::is_floating_point_v<T>)
			{
				if constexpr (sizeof(T) == 4)
				{
					uint32_t* ptr = reinterpret_cast<uint32_t*>(&value);
					*ptr = _byteswap_ulong(*ptr);
					return value;
				}
				else if constexpr (sizeof(T) == 8)
				{
					uint64_t* ptr = reinterpret_cast<uint64_t*>(&value);
					*ptr = _byteswap_ulong(*ptr);
					return value;
				}
			}

			return value;
		}

		template<typename T> static T read(uint64_t address)
		{
			T value{};
			kapi::getMemory(address, &value, sizeof(T));

			if (kapi::memory::isLittleEndian())
			{
				value = kapi::memory::reverseEndianness(value);
			}
			return value;
		}
		template<typename T> static void write(uint64_t address, const T& input)
		{
			T value = input;

			if (kapi::memory::isLittleEndian())
			{
				value = kapi::memory::reverseEndianness(value);
			}

			kapi::setMemory(address, &value, sizeof(T));
		}

		template<typename T> static void readArray(uint64_t address, T* output, size_t count)
		{
			if (output != nullptr && count != 0)
			{
				size_t size = sizeof(T) * count;
				std::memset(output, 0, size);
				kapi::getMemory(address, output, size);

				if (kapi::memory::isLittleEndian())
				{
					for (size_t i = 0; i < count; ++i) 
					{
						output[i] = kapi::memory::reverseEndianness(output[i]);
					}
				}
			}
		}
		template<typename T> static void writeArray(uint64_t address, const T* input, size_t count)
		{
			if (input != nullptr && count != 0)
			{
				if (kapi::memory::isLittleEndian())
				{
					std::vector<T> buffer(input, input + count);
					
					for (size_t i = 0; i < count; ++i) 
					{
						buffer[i] = kapi::memory::reverseEndianness(input[i]);
					}

					kapi::setMemory(address, buffer.data(), sizeof(T) * count);
					return;
				}
				
				kapi::setMemory(address, input, sizeof(T) * count);
			}
		}

		template<typename T, size_t N> static void readArray(uint64_t address, std::array<T, N>& output)
		{
			kapi::memory::readArray(address, output.data(), N);
		}
		template<typename T, size_t N> static void writeArray(uint64_t address, const std::array<T, N>& input)
		{
			kapi::memory::writeArray(address, input.data(), N);
		}

		template<typename T> static std::vector<T> readVector(uint64_t address, size_t count)
		{
			std::vector<T> vec(count);

			if (count > 0)
			{
				kapi::getMemory(address, vec.data(), sizeof(T) * count);

				if (kapi::memory::isLittleEndian())
				{
					for (auto& value : vec)	value = kapi::memory::reverseEndianness(value);
				}

				return vec;
			}

			return vec;
		}
		template<typename T> static void writeVector(uint64_t address, const std::vector<T>& input)
		{
			if (!input.empty())
			{
				std::vector<T> vec = input;

				if (kapi::memory::isLittleEndian())
				{
					for (auto& value : vec) value = kapi::memory::reverseEndianness(value);
				}

				kapi::setMemory(address, input.data(), sizeof(T) * input.size());
			}
		}
	};
	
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