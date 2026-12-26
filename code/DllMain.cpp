#include "UnionAfx.h"
#include <crtversion.h>
#include "src/app/Restart.h"


extern "C"
int __stdcall DllMain( HPLUGIN hModule, DWORD fdwReason, LPVOID lpvReserved )
{
  if( fdwReason == DLL_PROCESS_ATTACH )
  {
#ifndef __G1A
    RestartIfNeeded(); // the launcher of the Sequel does all this itself
#endif
    Union.DefineCRTVersion( _VC_CRT_MAJOR_VERSION, _VC_CRT_MINOR_VERSION, _VC_CRT_BUILD_VERSION, _VC_CRT_RBUILD_VERSION );
  }
  if( fdwReason == DLL_PROCESS_DETACH )
  {

  }
  return True;
}