#include <iostream>



//				//
// Memory Class //
//				//
template<typename T> T kapi::memory::reverseEndianness(T value)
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


template<typename T> T kapi::memory::read(uint64_t address)
{
	T value{};
	kapi::getMemory(address, &value, sizeof(T));

	if (kapi::memory::isLittleEndian())
	{
		value = kapi::memory::reverseEndianness(value);
	}
	return value;
}
template<typename T> void kapi::memory::write(uint64_t address, T input)
{
	if (kapi::memory::isLittleEndian())
	{
		input = kapi::memory::reverseEndianness(input);
	}

	kapi::setMemory(address, &input, sizeof(T));
}


template<typename T> void kapi::memory::readArray(uint64_t address, T* output, size_t count)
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
template<typename T> void kapi::memory::writeArray(uint64_t address, const T* input, size_t count)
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
template<typename T, size_t N> void kapi::memory::readArray(uint64_t address, std::array<T, N>& output)
{
	kapi::memory::readArray(address, output.data(), N);
}
template<typename T, size_t N> void kapi::memory::writeArray(uint64_t address, const std::array<T, N>& input)
{
	kapi::memory::writeArray(address, input.data(), N);
}


template<typename T> std::vector<T> kapi::memory::readVector(uint64_t address, size_t count)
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
template<typename T> void kapi::memory::writeVector(uint64_t address, const std::vector<T>& input)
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



//			   //
// Local Class //
//			   //
template<typename T> T kapi::local::read(const std::vector<uint8_t>& bytes, size_t offset, bool handleEndianness)
{
	if (offset + sizeof(T) > bytes.size())
	{
		std::cerr << "kapi::local - read was out of bounds\n";
		return T{};
	}

	T value{};
	std::memcpy(&value, bytes.data() + offset, sizeof(T));

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		value = kapi::memory::reverseEndianness(value);
	}

	return value;
}
template<typename T> void kapi::local::write(std::vector<uint8_t>& bytes, size_t offset, T input, bool handleEndianness)
{
	if (offset + sizeof(T) > bytes.size())
	{
		std::cerr << "kapi::local - write was out of bounds\n";
		return;
	}

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		input = kapi::memory::reverseEndianness(input);
	}

	std::memcpy(bytes.data() + offset, &input, sizeof(T));
}


template<typename T> void kapi::local::readArray(const std::vector<uint8_t>& bytes, size_t offset, T* output, size_t count, bool handleEndianness)
{
	size_t size = sizeof(T) * count;
	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - readArray out of bounds\n";
		return;
	}

	std::memcpy(output, bytes.data() + offset, size);

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		for (size_t i = 0; i < count; ++i)
		{
			output[i] = kapi::memory::reverseEndianness(output[i]);
		}
	}
}
template<typename T> void kapi::local::writeArray(std::vector<uint8_t>& bytes, size_t offset, const T* input, size_t count, bool handleEndianness)
{
	size_t size = sizeof(T) * count;

	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - writeArray out of bounds\n";
		return;
	}

	uint8_t* dest = bytes.data() + offset;

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		for (size_t i = 0; i < count; ++i)
		{
			T temp = kapi::memory::reverseEndianness(input[i]);
			std::memcpy(dest + i * sizeof(T), &temp, sizeof(T));
		}
	}
	else
	{
		std::memcpy(dest, input, size);
	}

}
template<typename T, size_t N> void kapi::local::readArray(const std::vector<uint8_t>& bytes, size_t offset, std::array<T, N>& output, bool handleEndianness)
{
	kapi::local::readArray(bytes, offset, output.data(), N, handleEndianness);
}
template<typename T, size_t N> void kapi::local::writeArray(std::vector<uint8_t>& bytes, size_t offset, std::array<T, N>& input, bool handleEndianness)
{
	kapi::local::writeArray(bytes, offset, input.data(), N, handleEndianness);
}


template<typename T> std::vector<T> kapi::local::readVector(const std::vector<uint8_t>& bytes, size_t offset, size_t count, bool handleEndianness)
{
	size_t size = sizeof(T) * count;
	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - readVector out of bounds\n";
		return {};
	}

	std::vector<T> vec(count);
	std::memcpy(vec.data(), bytes.data() + offset, size);

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		for (size_t i = 0; i < count; ++i)
		{
			vec[i] = kapi::memory::reverseEndianness(vec[i]);
		}
	}

	return vec;
}
template<typename T> void kapi::local::writeVector(std::vector<uint8_t>& bytes, size_t offset, const std::vector<T>& vec, bool handleEndianness)
{
	size_t size = sizeof(T) * vec.size();

	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - writeVector out of bounds\n";
		return;
	}

	uint8_t* dest = bytes.data() + offset;

	if (handleEndianness && kapi::memory::isLittleEndian())
	{
		for (size_t i = 0; i < vec.size(); ++i)
		{
			T temp = kapi::memory::reverseEndianness(vec[i]);
			std::memcpy(dest + i * sizeof(T), &temp, sizeof(T));
		}
	}
	else
	{
		std::memcpy(dest, vec.data(), size);
	}
}