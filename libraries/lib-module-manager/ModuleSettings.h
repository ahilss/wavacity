/**********************************************************************

  Audacity: A Digital Audio Editor

  @file ModuleSettings.h

  Paul Licameli split from ModulePrefs.h

**********************************************************************/

#ifndef __WAVACITY_MODULE_SETTINGS__
#define __WAVACITY_MODULE_SETTINGS__

#include "Identifier.h"

enum {
   kModuleDisabled = 0,
   kModuleEnabled = 1,
   kModuleAsk = 2,     // Will ask, each time, when wavacity starts.
   kModuleFailed = 3,  // Wavacity thinks this is a bad module.
   kModuleNew = 4      // Wavacity will ask once, and remember the answer.
};

namespace ModuleSettings {

MODULE_MANAGER_API int GetModuleStatus( const FilePath &fname );
MODULE_MANAGER_API void SetModuleStatus( const FilePath &fname, int iStatus );

}

#endif
