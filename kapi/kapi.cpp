#include <iostream>
#include <iomanip>
#include <array>
#include <filesystem>
#include <sstream>
#include <regex>
#include <thread>
#include <chrono>

#include "kapi.h"
#include "helpers.h"
#include "TMAPI/tmapi.h"
#include "TMAPI/tmapi_types.h"
#include "PS3MAPI/ps3mapi.h"
#include "PS3MAPI/ps3mapi_types.h"
#include "CCAPI/ccapi.h"
#include "CCAPI/ccapi_types.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shlobj.h>

#include "imgui.h"
#include "imgui_stdlib.h"


void kapi::setAPI(const int api)
{
	if (api > 4)
	{
		kapi::apiNum = 0;
		throw std::invalid_argument("Invalid API type");
	}
	else
	{
		kapi::apiNum = api;
	}
}

int kapi::getAPI()
{
	return kapi::apiNum;
}

void kapi::setDLLPath(const std::string& path)
{
	switch (kapi::apiNum)
	{
	case none:
		throw std::runtime_error("An API must be selected first");
	case tmapi:
		kapi::tmapiPath = path;
		break;
	case ps3mapi:
		break;
	case ccapi:
		kapi::ccapiPath = path;
		break;
	default:
		throw std::out_of_range("Invalid API value: "  + std::to_string(kapi::apiNum));
	}
}

bool kapi::init()
{
	switch (kapi::apiNum)
	{
		case none:
			throw std::runtime_error("An API must be selected first");
		case tmapi:
			return tmapi::initialize(kapi::tmapiPath);
		case ps3mapi:
			return true;
		case ccapi:
			return ccapi::initialize(kapi::ccapiPath);
		default:
			throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
	}
}

bool kapi::easyInit()
{
	switch (kapi::apiNum)
	{
	case kapi::none:
		return kapi::init();
	case kapi::tmapi:
		return kapi::init();
	case kapi::ps3mapi:
		return kapi::init();
	case kapi::ccapi:
		if (kapi::ccapiPath.empty())
		{
			kapi::setDLLPath(kapi_helpers::pathToUtf8(getCcapiPath()));
		}
		return kapi::init();
		break;
	}
}

void kapi::setTmapi(const uint32_t tid)
{
	kapi::tmapiTid = tid;
}
void kapi::setPs3mapi(const std::string& ip, const uint16_t port)
{
	kapi::ps3mapiCtx.ip = ip;
	kapi::ps3mapiCtx.port = port;
}
void kapi::setPs3mapi(const std::string& ip)
{
	kapi::ps3mapiCtx.ip = ip;
}
void kapi::setCcapi(const std::string& ip)
{
	kapi::ccapiIp = ip;
}
std::filesystem::path kapi::getCcapiPath()
{
	PWSTR path = nullptr;
	if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, NULL, &path)))
	{
		std::filesystem::path roamingPath(path);
		CoTaskMemFree(path);
				
		return roamingPath / "ControlConsoleAPI";
	}

	return {};
}


// Connection
bool kapi::connection::checkIP(const std::string& ip)
{
	static const std::regex pattern(R"(^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$)");

	return std::regex_match(ip, pattern);
}

bool kapi::connection::connect()
{
	try
	{
		switch (kapi::apiNum)
		{
		case none:
			throw std::runtime_error("An API must be selected first");
		case tmapi:
			if (tmapi::connectTarget(kapi::tmapiTid) == tmapi::SN_S_OK)
			{
				kapi::connection::connected = true;
				return true;
			}
			throw std::runtime_error("Error connecting to target");
		case ps3mapi:
			if (checkIP(kapi::ps3mapiCtx.ip))
			{
				if (ps3mapi::connect(kapi::ps3mapiCtx) == ps3mapi::MAN_OK)
				{
					kapi::connection::connected = true;
					return true;
				}
			}
			throw std::runtime_error("Error connecting to PS3 at \"" + kapi::ps3mapiCtx.ip + '\"');
		case ccapi:
			if (ccapi::connect(kapi::ccapiIp) == ccapi::FMT_OK)
			{
				kapi::connection::connected = true;
				return true;
			}
			throw std::runtime_error("Error connecting to PS3 at \"" + kapi::ccapiIp + '\"');
		default:
			throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return false;
	}
}

void kapi::connection::disconnect()
{
	try
	{
		if (kapi::connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
				kapi::connection::connected = false;
				break;
			case tmapi:
				tmapi::disconnectTarget(kapi::tmapiTid);
				kapi::connection::connected = false;
				break;
			case ps3mapi:
				ps3mapi::disconnect(kapi::ps3mapiCtx);
				kapi::connection::connected = false;
				break;
			case ccapi:
				ccapi::disconnect();
				kapi::connection::connected = false;
				break;
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}

bool kapi::connection::isConnected()
{
	return kapi::connection::connected;
}

// Process
bool kapi::connection::attachProcess()
{
	try
	{
		if (kapi::connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
			{
				throw std::runtime_error("An API must be selected first");
			}
			case tmapi:
			{
				if (tmapi::attachProcess(kapi::tmapiTid, kapi::tmapiPid) == tmapi::SN_S_OK)
				{
					return true;
				}
				throw std::runtime_error("Failed to attach to game process.");
			}
			case ps3mapi:
			{
				std::vector <ps3mapi::ProcessInfo> pList;
				if (ps3mapi::getAllProcesses(kapi::ps3mapiCtx, pList) != ps3mapi::MAN_OK)
				{
					throw std::runtime_error("Failed to get process list.");
				}
				kapi::ps3mapiCtx.pid = pList[0].pid;
				return true;
				break;
			}
			case ccapi:
			{
				bool processFound;
				ccapi::attachGameProcess(&processFound, kapi::ccapiPid);
				if (processFound) 
				{
					return true;
				}
				throw std::runtime_error("Failed to attach to game process.");
			}
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}


void kapi::connection::saveState(bool saveAPI)
{
	HKEY hKey;
	if (RegCreateKeyExW(HKEY_CURRENT_USER, kapi::connection::regPath, 0, nullptr, 0, KEY_WRITE, nullptr, &hKey, nullptr) == ERROR_SUCCESS)
	{
		if (saveAPI)
		{
			RegSetValueExW(hKey, L"apiNum", 0, REG_DWORD, (BYTE*)&kapi::apiNum, sizeof(kapi::apiNum));
		}

		switch (kapi::apiNum)
		{
		case kapi::none:
		{
			RegCloseKey(hKey);
			return;
		}
		case kapi::tmapi:
		{
			RegSetValueExW(hKey, L"tmapiTid", 0, REG_DWORD, (BYTE*)&kapi::tmapiTid, sizeof(kapi::tmapiTid));
			std::wstring wPath = kapi_helpers::utf8ToWstring(kapi::tmapiPath);
			RegSetValueExW(hKey, L"tmapiPath", 0, REG_SZ, (BYTE*)wPath.c_str(), (DWORD)((wPath.size() + 1) * sizeof(wchar_t)));
			break;
		}
		case kapi::ps3mapi:
		{
			RegSetValueExW(hKey, L"ps3mapiIp", 0, REG_DWORD, (BYTE*)&kapi::ps3mapiCtx.ip, sizeof(kapi::ps3mapiCtx.ip));
			RegSetValueExW(hKey, L"ps3mapiPort", 0, REG_DWORD, (BYTE*)&kapi::ps3mapiCtx.port, sizeof(kapi::ps3mapiCtx.port));
			break;
		}
		case kapi::ccapi:
		{
			RegSetValueExW(hKey, L"ccapiIp", 0, REG_DWORD, (BYTE*)&kapi::ccapiIp, sizeof(kapi::ccapiIp));
			std::wstring wPath = kapi_helpers::utf8ToWstring(kapi::ccapiPath);
			RegSetValueExW(hKey, L"ccapiPath", 0, REG_SZ, (BYTE*)wPath.c_str(), (DWORD)((wPath.size() + 1) * sizeof(wchar_t)));
			break;
		}
		}		

		RegCloseKey(hKey);
	}
}
void kapi::connection::loadState(bool loadAPI)
{
	HKEY hKey;
	if (RegOpenKeyExW(HKEY_CURRENT_USER, kapi::connection::regPath, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		DWORD size;

		if (loadAPI)
		{
			size = sizeof(kapi::apiNum);
			RegGetValueW(hKey, nullptr, L"apiNum", RRF_RT_REG_DWORD, nullptr, &kapi::apiNum, &size);
		}

		switch (kapi::apiNum)
		{
		case kapi::none:
		{
			RegCloseKey(hKey);
			return;
		}
		case kapi::tmapi:
		{
			size = sizeof(kapi::tmapiTid);
			RegGetValueW(hKey, nullptr, L"tmapiTid", RRF_RT_REG_DWORD, nullptr, &kapi::tmapiTid, &size);
			wchar_t buffer[512];
			size = sizeof(buffer);
			if (RegGetValueW(hKey, nullptr, L"tmapiPath", RRF_RT_REG_SZ, nullptr, buffer, &size) == ERROR_SUCCESS)
			{
				kapi::tmapiPath = kapi_helpers::wstringToUtf8(buffer);
			}
			break;
		}
		case kapi::ps3mapi:
		{
			size = sizeof(kapi::ps3mapiCtx.ip);
			RegGetValueW(hKey, nullptr, L"ps3mapiIp", RRF_RT_REG_DWORD, nullptr, &kapi::ps3mapiCtx.ip, &size);
			size = sizeof(kapi::ps3mapiCtx.port);
			RegGetValueW(hKey, nullptr, L"ps3mapiPort", RRF_RT_REG_DWORD, nullptr, &kapi::ps3mapiCtx.port, &size);
			break;
		}
		case kapi::ccapi:
		{
			size = sizeof(kapi::ccapiIp);
			RegGetValueW(hKey, nullptr, L"ccapiIp", RRF_RT_REG_DWORD, nullptr, &kapi::ccapiIp, &size);
			wchar_t buffer[512];
			size = sizeof(buffer);
			if (RegGetValueW(hKey, nullptr, L"ccapiPath", RRF_RT_REG_SZ, nullptr, buffer, &size) == ERROR_SUCCESS)
			{
				kapi::ccapiPath = kapi_helpers::wstringToUtf8(buffer);
			}
			break;
		}
		}

		RegCloseKey(hKey);
	}
}

void kapi::connection::resetTmapiState()
{
	kapi::tmapiTid = 0;
	kapi::tmapiPath = "C:\\Program Files (x86)\\SN Systems\\PS3\\bin";
}
void kapi::connection::resetPs3mapiState()
{
	kapi::ps3mapiCtx.port = 7887;
}
void kapi::connection::resetCcapiState()
{
	kapi::ccapiPath = kapi_helpers::pathToUtf8(kapi::getCcapiPath());
}

bool kapi::connection::showConnectionPopup(bool* p_open, bool dockable)
{
	ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize;
	if (!dockable)
	{
		windowFlags |= ImGuiWindowFlags_NoDocking;
	}

	static int selectedAPI;
	static char ipAddr[16];
	static bool firstFrame = true;
	static int state;
	static std::string switchLabel;
	static bool showIp;
	static bool tmapiLoaded = false;
	static bool ps3mapiLoaded = false;
	static bool ccapiLoaded = false;


	bool open = false;
	if (ImGui::BeginPopupModal("Connect", p_open, windowFlags))
	{
		if (firstFrame)
		{
			state = general;
			switchLabel = "Advanced";
			kapi::connection::loadState(true);
			selectedAPI = kapi::apiNum;
			switch (selectedAPI)
			{
			case kapi::none:
				break;
			case kapi::tmapi:
				break;
			case kapi::ps3mapi:
				strncpy_s(ipAddr, kapi::ps3mapiCtx.ip.c_str(), sizeof(ipAddr));
				break;
			case kapi::ccapi:
				strncpy_s(ipAddr, kapi::ccapiIp.c_str(), sizeof(ipAddr));
				break;
			}

			ImVec2 windowSize(300, 185);
			ImVec2 parentPos = ImGui::GetWindowPos();
			ImVec2 parentSize = ImGui::GetWindowSize();
			ImVec2 center = ImVec2(parentPos.x + parentSize.x * 0.5f, parentPos.y + parentSize.y * 0.5f);
			ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
			ImGui::SetNextWindowSize(windowSize, ImGuiCond_Appearing);
		}

		open = true;
		ImVec2 windowSize = ImGui::GetContentRegionMax();
		ImVec2 spacing = ImGui::GetStyle().ItemSpacing;

		ImGui::AlignTextToFramePadding();
		ImGui::Text("Select API");
		if (state == advanced)
		{
			ImGui::SameLine(windowSize.x - 70 - 50 * 2 - (spacing.x * 2));
			if (ImGui::Button("Save##APIParams", ImVec2(50, 0)))
			{
				kapi::connection::saveState(true);
			}
			ImGui::SameLine();
			if (ImGui::Button("Reset##APIParams", ImVec2(50, 0)))
			{
				switch (selectedAPI)
				{
				case kapi::none:
					break;
				case kapi::tmapi:
					kapi::connection::resetTmapiState();
					break;
				case kapi::ps3mapi:
					kapi::connection::resetPs3mapiState();
					break;
				case kapi::ccapi:
					kapi::connection::resetCcapiState();
					break;
				}
			}
		}
		ImGui::SameLine(windowSize.x - 70);
		if (ImGui::Button(switchLabel.c_str(), ImVec2(70, 0)))
		{
			if (state != advanced)
			{
				state = advanced;
				switchLabel = "General";
			}
			else
			{
				state = general;
				switchLabel = "Advanced";
			}
		}

		float tmapiWidth = ImGui::CalcTextSize("TMAPI").x + ImGui::GetFrameHeight();
		float ps3mapiWidth = ImGui::CalcTextSize("PS3MAPI").x + ImGui::GetFrameHeight();
		float ccapiWidth = ImGui::CalcTextSize("CCAPI").x + ImGui::GetFrameHeight();
		float totalWidth = tmapiWidth + ps3mapiWidth + ccapiWidth + spacing.x * 2;

		ImGui::SetCursorPosX((windowSize.x - totalWidth) * 0.5f);

		if (ImGui::RadioButton("TMAPI", &selectedAPI, kapi::tmapi))
		{
			if (kapi::apiNum == selectedAPI)
			{
				kapi::apiNum = kapi::none;
				selectedAPI = kapi::none;
			}

			kapi::setAPI(selectedAPI);
			if (!tmapiLoaded)
			{
				kapi::connection::loadState(false);
				tmapiLoaded = true;
			}
		}
		ImGui::SameLine();
		if (ImGui::RadioButton("PS3MAPI", &selectedAPI, kapi::ps3mapi))
		{
			if (kapi::apiNum == selectedAPI)
			{
				kapi::apiNum = kapi::none;
				selectedAPI = kapi::none;
			}

			kapi::setAPI(selectedAPI);
			if (!ps3mapiLoaded)
			{
				kapi::connection::loadState(false);
				ps3mapiLoaded = true;
			}
			strncpy_s(ipAddr, kapi::ps3mapiCtx.ip.c_str(), sizeof(ipAddr));
		}
		ImGui::SameLine();
		if (ImGui::RadioButton("CCAPI", &selectedAPI, kapi::ccapi))
		{
			if (kapi::apiNum == selectedAPI)
			{
				kapi::apiNum = kapi::none;
				selectedAPI = kapi::none;
			}

			kapi::setAPI(selectedAPI);
			if (!ccapiLoaded)
			{
				kapi::connection::loadState(false);
				ccapiLoaded = true;
			}
			strncpy_s(ipAddr, kapi::ccapiIp.c_str(), sizeof(ipAddr));
		}

		switch (selectedAPI)
		{
		case kapi::none:
			showIp = false;
			break;
		case kapi::tmapi:
			showIp = false;
			break;
		case kapi::ps3mapi:
			showIp = true;
			kapi::setPs3mapi(ipAddr);
			break;
		case kapi::ccapi:
			showIp = true;
			kapi::setCcapi(ipAddr);
			break;
		}
		float ipHeight = showIp ? ImGui::GetFrameHeightWithSpacing() + spacing.y + ImGui::CalcTextSize("IP Address").y : 0.0f;
		float buttonWidth = (ImGui::GetContentRegionAvail().x - spacing.x) * 0.5f;

		switch (state)
		{
		case general:
		{
			/*	// Alternative IP Input Display //
			float ipWidth = showIp ? 120.0f : 0.0f;
			float remainingWidth = windowSize.x - ipWidth - (showIp ? spacing : 0.0f);
			float buttonWidth = (remainingWidth - spacing) * 0.5f;

			if (showIp)
			{
				ImGui::SetCursorPosY(ImGui::GetContentRegionMax().y - ImGui::GetFrameHeightWithSpacing() - ImGui::CalcTextSize("IP Address").y);
				ImGui::Text("IP Address");
				ImGui::SetNextItemWidth(ipWidth);
				ImGui::InputText("##IP", ipAddr, sizeof(ipAddr), ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_CallbackEdit, kapi_helpers::IpInputCallback);
			}
			else
			{
				ImGui::SetCursorPosY(ImGui::GetContentRegionMax().y - ImGui::GetFrameHeightWithSpacing());
			}
			*/

			ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing()) - ipHeight);
			if (showIp)
			{
				ImGui::Text("IP Address");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
				ImGui::InputText("##IP", ipAddr, sizeof(ipAddr), ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_CallbackEdit, kapi_helpers::IpInputCallback);
			}
			else
			{
				ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing()));
			}

			break;
		}
		case advanced:
		{
			uint32_t step = 1;
			ImGui::NewLine();
			switch (selectedAPI)
			{
			case kapi::none:
				ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing()) - spacing.y - ImGui::CalcTextSize("Select an API to proceed.").y);
				ImGui::Text("Select an API to proceed.");
				break;
			case kapi::tmapi:
				ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing() * 3) - (spacing.y * 2) - ImGui::CalcTextSize("Target ID").y - ImGui::CalcTextSize("TM Path").y);
				ImGui::Text("Target ID");
				ImGui::InputScalar("##TargetID", ImGuiDataType_U32, &kapi::tmapiTid, &step);
				ImGui::Text("TM Path");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
				ImGui::InputText("##TMPath", &kapi::tmapiPath);
				break;
			case kapi::ps3mapi:
				ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing() * 3) - (spacing.y * 2) - ImGui::CalcTextSize("Port").y - ImGui::CalcTextSize("IP Address").y);
				ImGui::Text("Port");
				ImGui::InputScalar("##Port", ImGuiDataType_U16, &kapi::ps3mapiCtx.port, &step);
				break;
			case kapi::ccapi:
				ImGui::SetCursorPosY(windowSize.y - (ImGui::GetFrameHeightWithSpacing() * 3) - (spacing.y * 2) - ImGui::CalcTextSize("CCAPI Path").y - ImGui::CalcTextSize("IP Address").y);
				ImGui::Text("CCAPI Path");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
				ImGui::InputText("##CCAPIPath", &kapi::ccapiPath);
				break;
			}

			if (showIp)
			{
				ImGui::Text("IP Address");
				ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x);
				ImGui::InputText("##IP", ipAddr, sizeof(ipAddr), ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_CallbackEdit, kapi_helpers::IpInputCallback);
			}

			break;
		}
		}

		if (ImGui::Button("Connect", ImVec2(buttonWidth, 0)))
		{
			kapi::easyInit();
			kapi::connection::connect();
		}
		ImGui::SameLine();
		if (ImGui::Button("Attach", ImVec2(buttonWidth, 0)))
		{
			if (kapi::connection::attachProcess())
			{
				*p_open = false;
				ImGui::EndPopup();
				kapi::connection::saveState(true);
				return true;
			}
		}

		firstFrame = false;
		ImGui::EndPopup();
	}

	return open;
}

bool kapi::connection::quickConnect(bool reloadState)
{
	if (reloadState)
	{
		kapi::connection::loadState(true);
	}

	if (!kapi::easyInit())
	{
		std::cerr << "Quick Connect - easyInit failed\n";
		return false;
	}
	if (!kapi::connection::connect())
	{
		std::cerr << "Quick Connect - could not establish connection\n";
		return false;
	}


	for (int i = 0; i < 10; ++i)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(50));
		if (kapi::connection::attachProcess())
		{
			return true;
		}
	}

	std::cerr << "Quick Connect - could not attach to game\n";
	return false;
}



// Information
std::string kapi::getFirmware()
{
	try
	{
		if (connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
				throw std::runtime_error("An API must be selected first");
			case tmapi:
			{
				uint64_t rawVer;
				tmapi::getSDKVersion(kapi::tmapiTid, rawVer);
				return tmapi::firmwareToString(rawVer);
			}
			case ps3mapi:
			{
				uint32_t rawVer;
				ps3mapi::getFirmware(kapi::ps3mapiCtx, rawVer);
				return ps3mapi::firmwareToString(rawVer);
			}
			case ccapi:
			{
				uint32_t rawVer;
				ccapi::getFirmware(&rawVer);
				return ccapi::firmwareToString(rawVer);
			}
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}

// Commands
void kapi::shutdown()
{
	try
	{
		if (connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
				throw std::runtime_error("An API must be selected first");
				break;
			case tmapi:
				tmapi::powerOff(kapi::tmapiTid, false);
				break;
			case ps3mapi:
				ps3mapi::shutdown(kapi::ps3mapiCtx, ps3mapi::ShutdownAction_Shutdown);
				break;
			case ccapi:
				ccapi::shutdown(ccapi::ShutdownAction_Shutdown);
				break;
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}

void kapi::reset(resetType type)
{
	try
	{
		if (connection::isConnected())
		{
			switch (type)
			{
			case soft:
			{
				switch (kapi::apiNum)
				{
				case none:
					throw std::runtime_error("An API must be selected first");
					break;
				case tmapi:
					tmapi::reset(kapi::tmapiTid, tmapi::SNPS3TM_RESETP_SOFT_RESET);
					break;
				case ps3mapi:
					ps3mapi::shutdown(kapi::ps3mapiCtx, ps3mapi::ShutdownAction_SoftReboot);
					break;
				case ccapi:
					ccapi::shutdown(ccapi::ShutdownAction_SoftReboot);
					break;
				default:
					throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
				}
				break;
			}
			case hard:
			{
				switch (kapi::apiNum)
				{
				case none:
					throw std::runtime_error("An API must be selected first");
					break;
				case tmapi:
					tmapi::reset(kapi::tmapiTid, tmapi::SNPS3TM_RESETP_HARD_RESET);
					break;
				case ps3mapi:
					ps3mapi::shutdown(kapi::ps3mapiCtx, ps3mapi::ShutdownAction_HardReboot);
					break;
				case ccapi:
					ccapi::shutdown(ccapi::ShutdownAction_HardReboot);
					break;
				default:
					throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
				}
				break;
			}
			case quickTM:
			{
				switch (kapi::apiNum)
				{
				case none:
					throw std::runtime_error("An API must be selected first");
					break;
				case tmapi:
					tmapi::reset(kapi::tmapiTid, tmapi::SNPS3TM_RESETP_QUICK_RESET);
					break;
				case ps3mapi:
					ps3mapi::shutdown(kapi::ps3mapiCtx, ps3mapi::ShutdownAction_SoftReboot);
					break;
				case ccapi:
					ccapi::shutdown(ccapi::ShutdownAction_SoftReboot);
					break;
				default:
					throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
				}
			}
			break;
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}

void kapi::getMemory(uint64_t address, void* buffer, uint32_t size)
{
	try 
	{
		if (connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
				throw std::runtime_error("An API must be selected first");
				break;
			case tmapi:
				tmapi::readMemory(kapi::tmapiTid, kapi::tmapiPid, address, buffer, size);
				break;
			case ps3mapi:
				ps3mapi::readMemory(kapi::ps3mapiCtx, address, buffer, size);
				break;
			case ccapi:
				ccapi::readMemory(kapi::ccapiPid, address, buffer, size);
				break;
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}

void kapi::setMemory(uint64_t address, const void* buffer, uint32_t size)
{
	try
	{
		if (connection::isConnected())
		{
			switch (kapi::apiNum)
			{
			case none:
				throw std::runtime_error("An API must be selected first");
				break;
			case tmapi:
				tmapi::writeMemory(kapi::tmapiTid, kapi::tmapiPid, address, buffer, size);
				break;
			case ps3mapi:
				ps3mapi::writeMemory(kapi::ps3mapiCtx, address, buffer, size);
				break;
			case ccapi:
				ccapi::writeMemory(kapi::ccapiPid, address, buffer, size);
				break;
			default:
				throw std::out_of_range("Invalid API value: " + std::to_string(kapi::apiNum));
			}
		}
		else
		{
			throw std::runtime_error("Must be connected to PS3");
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
}


//				//
// Memory Class //
//				//
std::vector<unsigned char> kapi::memory::readChars(uint64_t address, int length)
{
	std::vector<unsigned char> buffer(length);
	getMemory(address, buffer.data(), static_cast<uint32_t>(length));
	return buffer;
}
void kapi::memory::writeChars(uint64_t address, const std::vector<unsigned char>& input)
{
	kapi::setMemory(address, input.data(), input.size());
}

std::vector<uint8_t> kapi::memory::readBytes(uint64_t address, int length)
{
	std::vector<uint8_t> buffer(length);
	kapi::getMemory(address, buffer.data(), static_cast<uint32_t>(length));
	return buffer;
}
void kapi::memory::writeBytes(uint64_t address, const std::vector<uint8_t>& input)
{
	kapi::setMemory(address, input.data(), input.size());
}

std::string kapi::memory::readHexString(uint64_t address, int length)
{
	std::vector<unsigned char> buffer = readChars(address, length);
	
	std::ostringstream oss;
	oss << std::hex << std::uppercase;
	for (auto byte : buffer)
	{
		oss << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
	}

	return oss.str();
}
void kapi::memory::writeHexString(uint64_t address, const std::string& input)
{
	if (input.size() % 2 != 0)
	{
		throw std::invalid_argument("Hex string length must be even");
	}

	std::vector<unsigned char> buffer;
	buffer.reserve(input.size() / 2);
	auto hexChar = [](char c) -> unsigned char
	{
		c = std::toupper(c);
		if ('0' <= c && c <= '9') return c - '0';
		if ('A' <= c && c <= 'F') return 10 + (c - 'A');
		throw std::invalid_argument("Invalid hex character");
	};

	for (size_t i = 0; i < input.size(); i += 2)
	{
		unsigned char first = hexChar(input[i]);
		unsigned char second = hexChar(input[i + 1]);
		buffer.push_back((first << 4) | second);
	}
	
	writeChars(address, buffer);
}

std::string kapi::memory::readString(uint64_t address)
{
	constexpr uint32_t maxSize = 0x1000;
	char buffer[maxSize];

	getMemory(address, buffer, maxSize);
	size_t length = strnlen(buffer, maxSize);

	return std::string(buffer, length);
}
void kapi::memory::writeString(uint64_t address, const std::string& input)
{
	setMemory(address, input.c_str(), (input.size() + 1));
}

std::string kapi::memory::readAsc16String(uint64_t address)
{
	constexpr uint32_t maxSize = 0x1000;
	uint8_t buffer[maxSize];
	size_t end = maxSize;

	getMemory(address, buffer, maxSize);
	for (size_t i = 0; i + 1 < maxSize; i += 2)
	{
		if (buffer[i] == 0 && buffer[i + 1] == 0)
		{
			end = i;
			break;
		}
	}

	std::string result;
	result.reserve(end / 2);

	for (size_t i = 0; i < end; i += 2)
	{
		result.push_back(buffer[i + 1]);
	}

	return result;
}
void kapi::memory::writeAsc16String(uint64_t address, const std::string& input, bool nullTerminate)
{
	std::vector<uint8_t> buffer;
	buffer.reserve(input.size() * 2 + (nullTerminate ? 2 : 0));

	for (char c : input)
	{
		buffer.push_back(0x00);
		buffer.push_back(static_cast<uint8_t>(c));
	}

	if (nullTerminate)
	{
		buffer.push_back(0x00);
		buffer.push_back(0x00);
	}

	setMemory(address, buffer.data(), static_cast<uint32_t>(buffer.size()));
}

void kapi::memory::enableRPC(uint64_t address, bool clearBuffer)
{
	setMemory(address, std::array<uint8_t, 4>
	{ 
		0x4E, 0x80, 0x00, 0x20 
	}.data(), 4);
	std::this_thread::sleep_for(std::chrono::milliseconds(20));

	setMemory(address + 4, std::array<uint8_t, 136>
	{ 
		0x7C, 0x08, 0x02, 0xA6,
		0xF8, 0x01, 0x00, 0x80,
		0x3C, 0x60, 0x10, 0x05,
		0x81, 0x83, 0x00, 0x4C,
		0x2C, 0x0C, 0x00, 0x00,
		0x41, 0x82, 0x00, 0x64,
		0x80, 0x83, 0x00, 0x04,
		0x80, 0xA3,	0x00, 0x08,
		0x80, 0xC3,	0x00, 0x0C,
		0x80, 0xE3,	0x00, 0x10,
		0x81, 0x03,	0x00, 0x14,
		0x81, 0x23,	0x00, 0x18,
		0x81, 0x43,	0x00, 0x1C,
		0x81, 0x63,	0x00, 0x20,
		0xC0, 0x23,	0x00, 0x24,
		0xC0, 0x43,	0x00, 0x28,
		0xC0, 0x63,	0x00, 0x2C,
		0xC0, 0x83,	0x00, 0x30,
		0xC0, 0xA3,	0x00, 0x34,
		0xC0, 0xC3,	0x00, 0x38,
		0xC0, 0xE3,	0x00, 0x3C,
		0xC1, 0x03,	0x00, 0x40,
		0xC1, 0x23,	0x00, 0x48,
		0x80, 0x63,	0x00, 0x00,
		0x7D, 0x89,	0x03, 0xA6,
		0x4E, 0x80,	0x04, 0x21,
		0x3C, 0x80,	0x10, 0x05,
		0x38, 0xA0,	0x00, 0x00,
		0x90, 0xA4,	0x00, 0x4C,
		0x80, 0x64, 0x00, 0x50, 
		0xE8, 0x01,	0x00, 0x80,
		0x7C, 0x08,	0x03, 0xA6,
		0x38, 0x21,	0x00, 0x70,
		0x4E, 0x80,	0x00, 0x20 
	}.data(), 136);

	if (clearBuffer)
	{
		setMemory(0x10050000, std::array<uint8_t, 10324>{}.data(), 10324);
	}
	setMemory(address, std::array<uint8_t, 4>
	{
		0xF8, 0x21,	0xFF, 0x91
	}.data(), 4);
}

int kapi::memory::call(uint64_t funcAddr, const std::vector<param>& parameters)
{
	uint32_t num = static_cast<uint32_t>(parameters.size());
	uint32_t num2 = 0;

	for (uint32_t i = 0; i < num; ++i)
	{
		const auto& p = parameters[i];

		std::visit([&](auto&& arg)
			{
				using T = std::decay_t<decltype(arg)>;
				if constexpr (std::is_same_v<T, int32_t> || std::is_same_v<T, uint32_t>)
				{
					uint32_t addr = 0x10050000 + (i + num2) * 4;
					kapi::memory::write(addr, arg);
				}
				else if constexpr (std::is_same_v<T, float>)
				{
					num2 += 1;
					uint32_t addr = 0x10050024 + (num2 - 1) * 4;
					kapi::memory::write(addr, arg);
				}
				else if constexpr (std::is_same_v<T, std::string>)
				{
					uint32_t strAddr = 0x10050054 + i * 1024;
					kapi::memory::writeString(strAddr, arg);
					uint32_t paramAddr = 0x10050000 + (i + num2) * 4;
					kapi::memory::write(paramAddr, strAddr);
				}
			}, p);
	}

	kapi::memory::write(0x10050048, funcAddr);
	std::this_thread::sleep_for(std::chrono::milliseconds(20));
	return kapi::memory::read<int32_t>(0x10050050);
}

uint64_t kapi::memory::scan(uint64_t address, const std::vector<uint8_t>& pattern, uint32_t length)
{
	std::vector<uint8_t> buffer;
	kapi::getMemory(address, &buffer, length);

	if (pattern.empty() || buffer.size() < pattern.size())
	{
		return 0;
	}

	size_t limit = buffer.size() - pattern.size() + 1;

	for (size_t i = 0; i < limit; i++)
	{
		if (buffer[i] == pattern[0])
		{
			size_t j = pattern.size() - 1;
			
			while (j > 0 && buffer[i + j] == pattern[j])
			{
				j--;
			}

			if (j == 0)
			{
				return address + i;
			}
		}
	}

	return 0;
}



//			   //
// Local Class //
//			   //
std::string kapi::local::readString(const std::vector<uint8_t>& bytes, size_t offset)
{
	if (offset >= bytes.size())
	{
		return {};
	}

	std::string result;

	while (offset < bytes.size())
	{
		uint8_t byte = bytes[offset++];

		if (byte == 0)
		{
			break;
		}

		result += static_cast<char>(byte);
	}

	return result;
}
void kapi::local::writeString(std::vector<uint8_t>& bytes, size_t offset, const std::string& input)
{
	size_t size = input.size() + 1;

	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - writeString out of bounds\n";
		return;
	}

	std::memcpy(bytes.data() + offset, input.data(), input.size());
	bytes[offset + input.size()] = 0;
}

std::string kapi::local::readAsc16String(const std::vector<uint8_t>& bytes, size_t offset, bool handleEndianness)
{
	constexpr uint32_t maxSize = 0x1000;
	uint8_t buffer[maxSize];
	size_t end = maxSize;

	if (offset + maxSize > bytes.size()) {
		std::cerr << "kapi::local - readUtf16String out of bounds\n";
		return "";
	}

	std::memcpy(buffer, bytes.data() + offset, maxSize);

	for (size_t i = 0; i + 1 < maxSize; i += 2)
	{
		if (buffer[i] == 0 && buffer[i + 1] == 0)
		{
			end = i;
			break;
		}
	}

	std::string result;
	result.reserve(end / 2);

	for (size_t i = 0; i < end; i += 2)
	{
		uint16_t utf16_char = (buffer[i] << 8) | buffer[i + 1];

		if (handleEndianness && kapi::memory::isLittleEndian())
		{
			utf16_char = kapi::memory::reverseEndianness(utf16_char);
		}

		result.push_back(static_cast<char>(utf16_char));
	}

	return result;
}
void kapi::local::writeAsc16String(std::vector<uint8_t>& bytes, size_t offset, const std::string& input, bool nullTerminate, bool handleEndianness)
{
	size_t size = (input.size()) * sizeof(uint16_t);
	if (nullTerminate) size += sizeof(uint16_t);

	if (offset + size > bytes.size())
	{
		std::cerr << "kapi::local - writeUtf16String out of bounds\n";
		return;
	}

	bool swapE = handleEndianness && kapi::memory::isLittleEndian();
	uint8_t* dest = bytes.data() + offset;

	for (size_t i = 0; i < input.size(); ++i)
	{
		uint16_t utf16_char = static_cast<uint8_t>(input[i]);

		if (swapE)
		{
			utf16_char = kapi::memory::reverseEndianness(utf16_char);
		}

		std::memcpy(dest + i * 2, &utf16_char, sizeof(uint16_t));
	}

	if (nullTerminate)
	{
		uint16_t nullTerminator = 0;
		std::memcpy(dest + input.size() * 2, &nullTerminator, sizeof(uint16_t));
	}
}

std::string kapi::local::readHexString(const std::vector<uint8_t>& bytes, size_t offset, int length)
{
	if (offset + length > bytes.size())
	{
		std::cerr << "kapi::local - readHexString out of bounds\n";
		return "";
	}

	std::vector<unsigned char> buffer(length);
	std::memcpy(buffer.data(), bytes.data() + offset, length);

	std::ostringstream oss;
	oss << std::hex << std::uppercase;
	for (auto byte : buffer)
	{
		oss << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
	}

	return oss.str();
}
void kapi::local::writeHexString(std::vector<uint8_t>& bytes, size_t offset, const std::string& input)
{
	if (input.size() % 2 != 0)
	{
		throw std::invalid_argument("kapi::local - Hex string length must be even");
	}

	size_t count = input.size() / 2;

	if (offset + count > bytes.size())
	{
		throw std::out_of_range("kapi::local - writeHexString out of bounds");
	}

	auto hexChar = [](char c) -> uint8_t
		{
			c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

			if ('0' <= c && c <= '9') return c - '0';
			if ('A' <= c && c <= 'F') return 10 + (c - 'A');

			throw std::invalid_argument("kapi::local - Invalid hex character");
		};

	for (size_t i = 0; i < count; ++i)
	{
		uint8_t first = hexChar(input[i * 2]);
		uint8_t second = hexChar(input[i * 2 + 1]);

		bytes[offset + i] = (first << 4) | second;
	}
}