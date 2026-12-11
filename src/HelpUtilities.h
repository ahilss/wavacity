/**********************************************************************

Audacity: A Digital Audio Editor

@file HelpUtilities.cpp

Paul Licameli split from HelpMenus.cpp

**********************************************************************/

#ifndef __WAVACITY_HELP_UTILITIES__
#define __WAVACITY_HELP_UTILITIES__

class WavacityProject;
class wxString;
class TranslatableString;

void WAVACITY_DLL_API ShowDiagnostics(
   WavacityProject &project, const wxString &info,
   const TranslatableString &description, const wxString &defaultPath,
   bool fixedWidth = false);

#endif
