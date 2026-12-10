/**********************************************************************

  Audacity: A Digital Audio Editor

  WavacityMessageBox.h

  Paul Licameli split this out of ErrorDialog.h

**********************************************************************/

#ifndef __WAVACITY_MESSAGE_BOX__
#define __WAVACITY_MESSAGE_BOX__

#include <wx/msgdlg.h>
#include "Internat.h"

extern WX_INIT_API TranslatableString WavacityMessageBoxCaptionStr();

// Do not use wxMessageBox!!  Its default window title does not translate!
WX_INIT_API int WavacityMessageBox(const TranslatableString& message,
   const TranslatableString& caption = XO("Message"),
   long style = wxOK | wxCENTRE,
   wxWindow *parent = NULL,
   int x = wxDefaultCoord, int y = wxDefaultCoord);

#endif
