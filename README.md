# kapi

kapi is a wrapper for TMAPI, PS3MAPI and CCAPI written in C++ 20.



## Setup
If using Visual Studio 2022, simply download and open the .sln file.

You may also setup manually:
 - Include /kapi
 - Include /ImGui



### Example
To setup the example without Visual Studio:
 - Include /kapi
 - Include /ImGui
 - Include /example
 - Add Library Directory /Debug or /Release (wherever your kapi.lib is)
 - Add Libraries: d3d11.lib, d3dcompiler.lib, dxgi.lib, kapi.lib  


  
## Usage
To use kapi in your own project, the setup is similar to the example:
 - Include /kapi
 - Do `#include "kapi.h"`
 - Add Library Directory /Debug or /Release (wherever your kapi.lib is)
 - Add kapi.lib

Look at the example program for a small demo on using kapi.  

If you intend to connect manually without the use of the connection popup:
 - Call `setAPI`
 - Call `setDLLPath` `if (kapi::getAPI() == kapi::tmapi || kapi::getAPI() == kapi::ccapi)`
 - Call `initAPI` `if (kapi::getAPI() == kapi::tmapi || kapi::getAPI() == kapi::ccapi)`
 - Call `setTmapi`/`setPs3mapi`/`setCcapi` depending on the selected api.

Should you decide to do this, I recommend you read through the showConnectionPopup() function for an example.  



## Notes:
This API is intended for use in x86. x64 should work for TMAPI and PS3MAPI but not CCAPI.

The TMAPI and CCAPI implementations are not thread safe, they will fail silently if you try to run them asynchronously.  
The PS3MAPI implementation is thread safe.  



## Special Thanks
Soul - Massive help across the board with PS3 and PS3 API programming  
Overwall - CCAPI tester  
Bad Luck Brian - TMAPI C++ example implementation  
Vali - PS3MAPI C++ example implementation  

SN Systems - TMAPI  
NzV - PS3MAPI  
Enstone/French Modding Team - CCAPI  
ocornut - ImGui  
