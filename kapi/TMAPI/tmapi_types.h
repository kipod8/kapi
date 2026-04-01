#pragma once
#include <string>
#include <cstdint>

namespace tmapi
{
	struct TMAPI_TCPIP_CONNECT_PROP
	{
		/// IP Address
		char    szIPAddress[255];
		/// Port number
		uint32_t  uPort;
	};

	enum ECONNECTSTATUS
	{
		/// Connected State
		CS_CONNECTED,
		/// Attempting to connect.     
		CS_CONNECTING,
		/// Not connected, available for use.
		CS_NOT_CONNECTED,
		/// In use by another user.
		CS_IN_USE,
		/// Unavailable, could be offline.
		CS_UNAVAILABLE
	};

	enum RESETPARAMETERS
	{
		SNPS3TM_RESETP_SOFT_RESET	= 0,
		SNPS3TM_RESETP_HARD_RESET	= 1,
		SNPS3TM_RESETP_QUICK_RESET	= 2
	};

	using SNRESULT = long;

	//////////////////////////////////////////////////////////////////////////////
	///
	///  @brief			Macro defined for testing the success of a function
	///  @details		Returns TRUE if snr contains a success code\n
	///                 Returns FALSE if snr contains a failure code.
	///   

	#define SN_SUCCEEDED(snr)   ((SNRESULT)(snr) >= 0)

	//////////////////////////////////////////////////////////////////////////////
	///
	///  @brief			Macro defined for testing the success of a function
	///
	///  @details	       Returns TRUE if snr contains a failure code.
	///                    Returns FALSE if snr contains a success code.
	///

	#define SN_FAILED(snr)      ((SNRESULT)(snr) < 0)

	////////////////////////////////////////////////////////////////////////////////
	// ERROR CODES
	////////////////////////////////////////////////////////////////////////////////
	enum SNRESULTCODE : SNRESULT
	{
		/// SN_S_OK
		/// @brief The operation completed successfully.
		SN_S_OK                             = 0,

		/// SN_S_PENDING
		/// @brief The operation is pending completion.
		SN_S_PENDING                        = 1,

		/// SN_S_NO_MSG
		/// @brief No message in queue.
		SN_S_NO_MSG                         = 3,

		/// SN_S_TM_VERSION
		/// @brief WARNING: Different version of Target Manager.
		SN_S_TM_VERSION                     = 4,

		/// SN_S_REPLACED
		/// @brief   Previous callback or user replaced.
		SN_S_REPLACED                       = 5,

		/// SN_S_NO_ACTION
		/// @brief   No action was necessary.
		SN_S_NO_ACTION                      = 6,

		/// SN_S_TARGET_STILL_REGISTERED
		/// @brief   Custom protocol was unregistered, but not cleared from the target.
		SN_S_TARGET_STILL_REGISTERED        = 7,

		/// SN_E_NOT_IMPL
		/// @brief Function is not implemented.
		SN_E_NOT_IMPL                       = -1,

		/// SN_E_TM_NOT_RUNNING
		/// @brief Initialisation of DLL failed because the TM could not be started or the server shutdown while connected.
		SN_E_TM_NOT_RUNNING                 = -2,

		/// SN_E_BAD_TARGET
		/// @brief Specified target does not exist.
		SN_E_BAD_TARGET                     = -3,

		/// SN_E_NOT_CONNECTED
		/// @brief Function failed because target was not connected.
		SN_E_NOT_CONNECTED                  = -4,

		/// SN_E_COMMS_ERR
		/// @brief Function failed because of a communications error with the target.        
		SN_E_COMMS_ERR                      = -5,

		/// SN_E_TM_COMMS_ERR
		/// @brief		Function failed because of a communications error with the Target 
		///             Manager.
		///		        When this error occurs, you should call \PS3Docs SNPS3CloseTargetComms() 
		///             \endPS3Docs \PSPDocs SNPSPCloseTargetComms() \endPSPDocs and then 
		///		        \PS3Docs SNPS3InitTargetComms() \endPS3Docs \PSPDocs 
		///             SNPSPInitTargetComms() \endPSPDocs to reinitialize target communications
		SN_E_TM_COMMS_ERR                   = -6,

		/// SN_E_TIMEOUT
		/// @brief Timeout occurred during the execution of the function.
		SN_E_TIMEOUT                        = -7,

		/// SN_E_HOST_NOT_FOUND
		/// @brief During a connect operation, the host could not be found.
		SN_E_HOST_NOT_FOUND                 = -8,

		/// SN_E_TARGET_IN_USE
		/// @brief Connect operation failed because the specified target was in use.
		SN_E_TARGET_IN_USE                  = -9,

		/// SN_E_LOAD_ELF_FAILED
		/// @brief Failed to load ELF file.
		SN_E_LOAD_ELF_FAILED                = -10,

		/// SN_E_BAD_UNIT
		/// @brief Specified unit is not valid.
		SN_E_BAD_UNIT                       = -11,

		/// SN_E_OUT_OF_MEM
		/// @brief Internal memory allocation failure.
		SN_E_OUT_OF_MEM                     = -12,

		/// SN_E_NOT_LISTED
		/// @brief		Not currently registered for notifications.
		SN_E_NOT_LISTED                     = -13,

		/// SN_E_TM_VERSION
		/// @brief  Version of Target Manager is incorrect. Contact SN Systems Support for the latest version (www.snsys.com).
		SN_E_TM_VERSION                     = -14,

		/// SN_E_DLL_NOT_INITIALISED
		/// @brief The DLL has not been successfully initialised. Call \PS3Docs SNPS3InitTargetComms() 
		///             \endPS3Docs \PSPDocs SNPSPInitTargetComms() \endPSPDocs.
		SN_E_DLL_NOT_INITIALISED            = -15,

		/// SN_E_TARGET_RUNNING
		/// @brief Operation could not be completed because specified unit is running.
		SN_E_TARGET_RUNNING                 = -17,

		/// SN_E_BAD_MEMSPACE
		/// @brief Specified memory space was not valid.
		SN_E_BAD_MEMSPACE                   = -18,

		/// SN_E_NO_TARGETS
		/// @brief Operation failed because there are no targets in the Target Manager.
		SN_E_NO_TARGETS                     = -19,

		/// SN_E_NO_SEL
		/// @brief  Pick Target operation failed because no target was selected *or* the user 
		/// pressed cancel.
		SN_E_NO_SEL                         = -20,

		/// SN_E_BAD_PARAM
		/// @brief An invalid parameter was passed to the function.
		SN_E_BAD_PARAM                      = -21,

		/// SN_E_BUSY
		/// @brief   An command is still pending completion. You must wait for this command to 
		/// complete before issuing another.
		SN_E_BUSY                           = -22,

		/// SN_E_DECI_ERROR
		/// @brief	The Debug Agent returned an error.
		SN_E_DECI_ERROR                     = -23,

		/// SN_E_INSUFFICIENT_DATA
		/// @brief   Insufficient parameters for command.
		SN_E_INSUFFICIENT_DATA              = -25,

		/// SN_E_DATA_TOO_LONG
		/// @brief   Too much data passed to command (often due to restrictions on communications).
		SN_E_DATA_TOO_LONG                  = -26,

		/// SN_E_DEPRECATED
		/// @brief	 Command no longer supported.
		SN_E_DEPRECATED                     = -27,

		/// SN_E_FILE_ERROR
		/// @brief	 Error generated by a file operation.
		SN_E_BAD_ALIGN                      = -28,

		/// SN_E_FILE_ERROR
		/// @brief	 Error generated by a file operation.
		SN_E_FILE_ERROR                     = -29,

		/// SN_E_NOT_SUPPORTED_IN_SDK_VERSION
		/// @brief   Feature is not supported by target SDK version.
		SN_E_NOT_SUPPORTED_IN_SDK_VERSION   = -30,

		/// SN_E_LOAD_MODULE_FAILED
		/// @brief   Module load failed.
		SN_E_LOAD_MODULE_FAILED             = -31,

		/// SN_E_CHECK_TARGET_CONFIGURATION
		/// @brief   Command failed due to target configuration error.
		SN_E_CHECK_TARGET_CONFIGURATION     = -33,

		/// SN_E_MODULE_NOT_FOUND
		/// @brief   Specified module ID could not be found.
		SN_E_MODULE_NOT_FOUND				= -34,

		/// SN_E_CONNECT_TO_GAMEPORT_FAILED
		/// @brief   Failed to connect to target game ethernet port.
		SN_E_CONNECT_TO_GAMEPORT_FAILED		= -35,

		/// SN_E_COMMAND_CANCELLED
		/// @brief   Command has been cancelled.
		SN_E_COMMAND_CANCELLED				= -36,

		/// SN_E_PROTOCOL_ALREADY_REGISTERED
		/// @brief   Tried to register a second protocol on a debug station.
		SN_E_PROTOCOL_ALREADY_REGISTERED	= -37,

		/// SN_E_CONNECTED
		/// @brief Function failed because target was already connected.
		SN_E_CONNECTED						= -38,

		/// SN_E_COMMS_EVENT_MISMATCHED_ERR
		/// @brief Error when parsing an event due to an incompatible client and server API version.
		SN_E_COMMS_EVENT_MISMATCHED_ERR		= -39,

		/// SN_E_TARGET_IS_POWERED_OFF
		/// @brief Error when we send and event that requires the target to be on but it is off 
		SN_E_TARGET_IS_POWERED_OFF			= -40,

		/// SN_E_ERROR
		/// @brief Internal error.
		SN_E_ERROR							= 0x80000000
	};
}