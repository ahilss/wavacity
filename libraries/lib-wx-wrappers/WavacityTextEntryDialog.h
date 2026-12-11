/*!********************************************************************
 
 Audacity: A Digital Audio Editor
 
 @file WavacityTextEntryDialog.h
 
 Paul Licameli split from ErrorDialog.h
 
 **********************************************************************/

#ifndef __WAVACITY_TEXT_ENTRY_DIALOG__
#define __WAVACITY_TEXT_ENTRY_DIALOG__

#include <wx/textdlg.h> // to inherit
#include "wxPanelWrapper.h" // to inherit

/**************************************************************************//**
\class WavacityTextEntryDialog
\brief Wrap wxTextEntryDialog so that caption IS translatable.
********************************************************************************/
class WX_WRAPPERS_API WavacityTextEntryDialog
   : public wxTabTraversalWrapper< wxTextEntryDialog >
{
public:
    WavacityTextEntryDialog(
         wxWindow *parent,
         const TranslatableString& message,
         const TranslatableString& caption, // don't use = wxGetTextFromUserPromptStr,
         const wxString& value = {},
         long style = wxTextEntryDialogStyle,
         const wxPoint& pos = wxDefaultPosition)
   : wxTabTraversalWrapper< wxTextEntryDialog>(
      parent,
      message.Translation(), caption.Translation(), value, style, pos )
   {}
   
   void SetInsertionPointEnd();
   bool Show(bool show = true) override;

private:
   bool mSetInsertionPointEnd{};
};

#endif // __WAVACITY_ERRORDIALOG__
