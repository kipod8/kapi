#include <string>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "helpers.h"

namespace kapi_helpers
{
	std::string wstringToUtf8(const std::wstring& wstr)
	{
		if (wstr.empty())
		{
			return {};
		}

		int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), (int)wstr.size(), nullptr, 0, nullptr, nullptr);
		std::string str(sizeNeeded, 0);
		WideCharToMultiByte(CP_UTF8, 0, wstr.data(), (int)wstr.size(), str.data(), sizeNeeded, nullptr, nullptr);

		return str;
	}
	std::wstring utf8ToWstring(const std::string& str)
	{
		if (str.empty())
		{
			return {};
		}

		int sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, str.data(), (int)str.size(), nullptr, 0);
		std::wstring wstr(sizeNeeded, 0);
		MultiByteToWideChar(CP_UTF8, 0, str.data(), (int)str.size(), wstr.data(), sizeNeeded);

		return wstr;
	}

	std::string pathToUtf8(const std::filesystem::path& p)
	{
		auto u8 = p.u8string();
		return std::string(u8.begin(), u8.end());
	}

	int IpInputCallback(ImGuiInputTextCallbackData* data)
	{
		if (data->EventFlag == ImGuiInputTextFlags_CallbackCharFilter)
		{
			if (!isdigit(data->EventChar) && data->EventChar != '.')
			{
				return 1;
			}

			if (data->EventChar == '.')
			{
				int dotCount = 0;
				for (int i = 0; i < data->BufTextLen; i++)
				{
					if (data->Buf[i] == '.') dotCount++;
				}

				if (dotCount >= 3)
				{
					return 1;
				}
			}
		}

		if (data->EventFlag == ImGuiInputTextFlags_CallbackEdit)
		{
			int segmentLen = 0;
			int lastDot = -1;

			for (int i = data->CursorPos - 1; i >= 0; i--)
			{
				if (data->Buf[i] == '.')
				{
					lastDot = i;
					break;
				}
				segmentLen++;
			}

			if (segmentLen > 3)
			{
				int insertPos = lastDot + 4;
				char digit = data->Buf[insertPos];

				data->DeleteChars(insertPos, 1);
				data->InsertChars(insertPos, ".");
				data->InsertChars(insertPos + 1, &digit, &digit + 1);
			}
		}

		return 0;
	}
}