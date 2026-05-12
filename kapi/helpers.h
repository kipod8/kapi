#pragma once

#include <string>
#include <filesystem>

#include "imgui.h"

namespace kapi_helpers
{
	std::string wstringToUtf8(const std::wstring& wstr);
	std::wstring utf8ToWstring(const std::string& str);
	std::string pathToUtf8(const std::filesystem::path& p);

	int IpInputCallback(ImGuiInputTextCallbackData* data);
}