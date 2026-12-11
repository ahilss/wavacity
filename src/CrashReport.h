/**********************************************************************
 
 Audacity: A Digital Audio Editor
 
 CrashReport.h
 
 Paul Licameli
 split from WavacityApp.h
 
 **********************************************************************/

#ifndef __WAVACITY_CRASH_REPORT__
#define __WAVACITY_CRASH_REPORT__

#undef HAS_CRASH_REPORT

#include <wx/setup.h> // for wxUSE* macros
#if wxUSE_DEBUGREPORT && !defined(__WXWASM__)
   #define HAS_CRASH_REPORT
   #include <wx/debugrpt.h>

   namespace CrashReport
   {
      WAVACITY_DLL_API
      void Generate(wxDebugReport::Context ctx);
   }

#endif

#endif
