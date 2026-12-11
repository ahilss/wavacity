/*!********************************************************************
 
 Audacity: A Digital Audio Editor
 
 @file WavacityTextEntryDialog.cpp
 
 Paul Licameli split from ErrorDialog.cpp
 
 **********************************************************************/

#include "WavacityTextEntryDialog.h"

void WavacityTextEntryDialog::SetInsertionPointEnd()
{
   mSetInsertionPointEnd = true;
}

bool WavacityTextEntryDialog::Show(bool show)
{
   bool ret = wxTabTraversalWrapper< wxTextEntryDialog >::Show(show);

   if (show && mSetInsertionPointEnd) {
      // m_textctrl is protected member of wxTextEntryDialog
      m_textctrl->SetInsertionPointEnd();
   }

   return ret;
}
