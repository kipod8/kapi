#pragma once

#include <cstdint>

namespace ps3mapi
{
	constexpr std::size_t RECV_SIZE = 2048;
	constexpr std::size_t CMD_LEN = 19;
	constexpr std::size_t MAX_LEN = 383;
	constexpr std::size_t MAX_PID = 16;

	enum PS3MAPIRESULT : int
	{
		MAN_ERROR                     = -1,
		MAN_OK                        = 0,   
		MAN_INVALIDRESPONSE           = 1,
		MAN_INVALIDRESPONSECODE       = 2,
		MAN_CONNECTIONFAILED          = 3,
		MAN_ALREADYCONNECTED          = 4,
		MAN_CONNECTIONCLOSUREFAILED   = 5,
		MAN_SOCKETSENDFAILED          = 6,
		MAN_COMMANDTOOLONG            = 7,
		MAN_BUFFERTOOLARGE            = 8,
		MAN_BUFFERTOOSMALL            = 9,
		MAN_SOCKETBUFFEREMPTY         = 10,
		MAN_SOCKETRECEIVEFAILED       = 11,
		MAN_SOCKETPREMATURELYCLOSED   = 12
	};

	enum ResponseCode : int
	{
		ResponseCode_RequestSuccessful      = 200,
		ResponseCode_CommandOk              = 150,
		ResponseCode_ConnectionClosed       = 221,
		ResponseCode_SyntaxError            = 501,
		ResponseCode_CommandNotImplemented  = 502,
		ResponseCode_LocalError             = 451
	};

	enum ConsoleIdType
	{
		IDPS = 0,
		PSID = 1
	};

	enum ShutdownAction
	{
		ShutdownAction_Shutdown		= 0,
		ShutdownAction_SoftReboot   = 1,
		ShutdownAction_HardReboot	= 2,
		ShutdownAction_ForceReboot	= 3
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
		LedColor_None   = 0,
		LedColor_Green  = 1,
		LedColor_Red    = 2
	};

	enum LedState
	{
		LedState_Off        = 0,
		LedState_On         = 1,
		LedState_BlinkSlow  = 2,
		LedState_BlinkFast  = 3
	};

	enum NotifyIcon
	{
		NotifyIcon_Info             = 0,
		NotifyIcon_Caution          = 1,
		NotifyIcon_Friend           = 2,
		NotifyIcon_Slider           = 3,
		NotifyIcon_WrongWay         = 4,
		NotifyIcon_Dialog           = 5,
		NotifyIcon_DialogShadow     = 6,
		NotifyIcon_Text             = 7,
		NotifyIcon_Pointer          = 8,
		NotifyIcon_Grab             = 9,
		NotifyIcon_Hand             = 10,
		NotifyIcon_Pen              = 11,
		NotifyIcon_Finger           = 12,
		NotifyIcon_Arrow            = 13,
		NotifyIcon_RightArrow       = 14,
		NotifyIcon_Progress         = 15,
		NotifyIcon_Trophy           = 16,
		NotifyIcon_Trophy2          = 17,
		NotifyIcon_Trophy3          = 18,
		NotifyIcon_Trophy4          = 19
	};

	struct ConsoleId
	{
		std::uint8_t value[16];
	};

	struct ConsoleInfo
	{
		char name[32];
		char ip[17];
	};

	struct ProcessInfo
	{
		std::uint32_t pid;
		std::string name;
	};
}