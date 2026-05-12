#include "imgui.h"

#include "kapi.h"
#include "UI/cvars.h"
#include "UI/menu.h"

namespace menu
{
	void render()
	{
		if (firstFrame)
		{
			ImGui::SetNextWindowSize(size);
			firstFrame = false;

			if (!cvars::showConsole)
			{
				HWND consoleWnd = GetConsoleWindow();
				ShowWindow(consoleWnd, cvars::showConsole ? SW_SHOW : SW_HIDE);
			}
		}		

		if (ImGui::Begin("kapi example", &open, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize))
		{
			ImVec2 spacing = ImGui::GetStyle().ItemSpacing;
			float buttonOffset = ImGui::GetContentRegionMax().x - (50 * 2) - spacing.x - 30;

			if (kapi::connection::isConnected())
			{
				ImGui::Text("Connected to PS3, Firmware:");
				ImGui::SameLine();
				ImGui::Text(kapi::getFirmware().c_str());
			}
			else
			{
				ImGui::Text("Not Connected to PS3");
			}
			ImGui::Separator();


			ImGui::Text("Test Memory Functions");
			ImGui::NewLine();


			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputInt("Address (hex)", &cvars::memAddr, 1, 100, ImGuiInputTextFlags_CharsHexadecimal);
			ImGui::NewLine();
			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputInt("Integer (hex)", &cvars::memVal, 1, 100, ImGuiInputTextFlags_CharsHexadecimal);
			ImGui::SameLine(buttonOffset);
			if (ImGui::Button("Read##intTest", ImVec2(50, 0)))
			{
				cvars::memVal = kapi::memory::read<unsigned int>(cvars::memAddr);
			}
			ImGui::SameLine();
			if (ImGui::Button("Write##intTest", ImVec2(50, 0)))
			{
				kapi::memory::write<unsigned int>(cvars::memAddr, cvars::memVal);
			}
			ImGui::NewLine();


			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputInt("Length", &cvars::hexLength);
			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputText("Hex String", cvars::hexBuffer, sizeof(cvars::hexBuffer));
			ImGui::SameLine(buttonOffset);
			if (ImGui::Button("Read##hexStrTest", ImVec2(50, 0)))
			{
				std::string result = kapi::memory::readHexString(cvars::memAddr, cvars::hexLength);
				strncpy_s(cvars::hexBuffer, result.c_str(), sizeof(cvars::hexBuffer));
			}
			ImGui::SameLine();
			if (ImGui::Button("Write##hexStrTest", ImVec2(50, 0)))
			{
				kapi::memory::writeHexString(cvars::memAddr, std::string(cvars::hexBuffer));
			}
			ImGui::NewLine();


			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputText("String", cvars::strBuffer, sizeof(cvars::strBuffer));
			ImGui::SameLine(buttonOffset);
			if (ImGui::Button("Read##strTest", ImVec2(50, 0)))
			{
				std::string result = kapi::memory::readString(cvars::memAddr);
				//strncpy_s(cvars::strBuffer, result.c_str(), sizeof(cvars::strBuffer));
				strncpy_s(cvars::strBuffer, sizeof(cvars::strBuffer), result.c_str(), _TRUNCATE);
			}
			ImGui::SameLine();
			if (ImGui::Button("Write##strTest", ImVec2(50, 0)))
			{
				kapi::memory::writeString(cvars::memAddr, std::string(cvars::strBuffer));
			}
			ImGui::NewLine();


			ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x * 0.50f);
			ImGui::InputText("UTF16", cvars::utf16Buffer, sizeof(cvars::utf16Buffer));
			ImGui::SameLine(buttonOffset);
			if (ImGui::Button("Read##asc16Test", ImVec2(50, 0)))
			{
				std::string result = kapi::memory::readAsc16String(cvars::memAddr);
				//strncpy_s(cvars::utf16Buffer, result.c_str(), sizeof(cvars::utf16Buffer));
				strncpy_s(cvars::utf16Buffer, sizeof(cvars::utf16Buffer), result.c_str(), _TRUNCATE);
			}
			ImGui::SameLine();
			if (ImGui::Button("Write##asc16Test", ImVec2(50, 0)))
			{
				kapi::memory::writeAsc16String(cvars::memAddr, std::string(cvars::utf16Buffer), true);
			}
			ImGui::NewLine();


			ImVec2 max = ImGui::GetContentRegionMax();
			ImGui::SetCursorPosY(max.y - ImGui::GetFrameHeightWithSpacing());
			if (ImGui::Checkbox("Show Console", &cvars::showConsole))
			{
				HWND consoleWnd = GetConsoleWindow();
				ShowWindow(consoleWnd, cvars::showConsole ? SW_SHOW : SW_HIDE);
			}

			ImGui::SameLine();
			ImGui::SetCursorPosX(max.x - 110 * 2 - ImGui::GetStyle().ItemSpacing.x);

			if (ImGui::Button("Quick Connect", ImVec2(110, 0)))
			{
				kapi::connection::quickConnect();
			}
			
			ImGui::SameLine();
			if (ImGui::Button("Connect", ImVec2(110, 0)))
			{
				cvars::openConnectWindow = true;
			}
			if (cvars::openConnectWindow)
			{
				ImGui::OpenPopup("Connect");
				cvars::showConnectWindow = true;
				cvars::openConnectWindow = false;
			}
			if (cvars::showConnectWindow)
			{
				kapi::connection::showConnectionPopup(&cvars::showConnectWindow, false);
			}
		}

		ImGui::End();

		if (!open)
		{
			PostQuitMessage(0);
		}
	}
}