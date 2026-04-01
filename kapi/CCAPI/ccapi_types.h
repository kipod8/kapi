#pragma once

#include <string>
#include <cstdint>

namespace ccapi
{
	enum CCAPIRESULT : int
	{
		FMT_ERROR = -1,
		FMT_OK	= 0
	};

	enum ConsoleIdType
	{
		IDPS = 0,
		PSID = 1
	};

	enum ShutdownAction
	{
		ShutdownAction_Shutdown      = 1,
		ShutdownAction_SoftReboot    = 2,
		ShutdownAction_HardReboot    = 3
	};

	enum BuzzerType
	{
		BuzzerType_Continuous   = 0,
		BuzzerType_Single       = 1,
		BuzzerType_Double       = 2,
		BuzzerType_Triple       = 3
	};
	
	enum LedColor
	{
		LedColor_None	= 0,
		LedColor_Green	= 1,
		LedColor_Red	= 2
	};

	enum LedState
	{
		LedState_Off	= 0,
		LedState_On		= 1,
		LedState_Blink	= 2
	};

	enum NotifyIcon
	{
		NotifyIcon_Info				= 0,
		NotifyIcon_Caution			= 1,
		NotifyIcon_Friend			= 2,
		NotifyIcon_Slider			= 3,
		NotifyIcon_Wrongway			= 4,
		NotifyIcon_Dialog			= 5,
		NotifyIcon_Dialogshadow		= 6,
		NotifyIcon_Text				= 7,
		NotifyIcon_Pointer			= 8,
		NotifyIcon_Grab				= 9,
		NotifyIcon_Hand				= 10,
		NotifyIcon_Pen				= 11,
		NotifyIcon_Finger			= 12,
		NotifyIcon_Arrow			= 13,
		NotifyIcon_Arrowright		= 14,
		NotifyIcon_Progress			= 15,
		NotifyIcon_Trophy1			= 16,
		NotifyIcon_Trophy2			= 17,
		NotifyIcon_Trophy3			= 18,
		NotifyIcon_Trophy4			= 19
	};

	enum ConsoleType
	{
		UNK		= 0,
		CEX		= 1,
		DEX		= 2,
		TOOL	= 3
	};


	struct ProcessInfo
	{
		uint32_t pid;
		std::string name;
	};

	struct ConsoleInfo
	{
		std::string name;
		std::string ip;
	};

	struct ConsoleId
	{
		uint8_t value[16];
	};

	struct ProcessName
	{
		char value[512];
	};

	struct ConsoleName
	{
		char value[256];
	};

	struct ConsoleIp
	{
		char value[256];
	};
}