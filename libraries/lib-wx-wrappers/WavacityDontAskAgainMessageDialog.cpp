/**********************************************************************

  Audacity: A Digital Audio Editor

  WavacityDontAskAgainMessageDialog.cpp

  A yes-no dialog with a don't-ask-again checkbox.

**********************************************************************/

#include "WavacityDontAskAgainMessageDialog.h"

#include <wx/checkbox.h>
#include <wx/sizer.h>
#include <wx/stattext.h>

namespace
{
constexpr auto style = wxDEFAULT_DIALOG_STYLE | wxCENTRE;
}

BEGIN_EVENT_TABLE(WavacityDontAskAgainMessageDialog, wxDialogWrapper)
EVT_CHECKBOX(wxID_ANY, WavacityDontAskAgainMessageDialog::OnCheckBoxEvent)
EVT_CLOSE(WavacityDontAskAgainMessageDialog::OnClose)
END_EVENT_TABLE()

WavacityDontAskAgainMessageDialog::WavacityDontAskAgainMessageDialog(
   wxWindow* parent, const TranslatableString& caption,
   const TranslatableString& message)
    : wxDialogWrapper(
         parent, wxID_ANY, caption, wxDefaultPosition, wxDefaultSize, style)
{
   wxStaticText* messageText =
      new wxStaticText(this, wxID_ANY, message.Translation());

   // Add a checkbox
   wxCheckBox* checkBox =
      new wxCheckBox(this, wxID_ANY, XO("Don't ask me again").Translation());

   // Add sizers to arrange controls
   wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);
   constexpr auto border = 10;
   mainSizer->Add(messageText, 0, wxALL | wxALIGN_CENTER, border);

   // This is where you specified wxOK | wxCANCEL buttons which you saw in your
   // dialog wxOK had no effect because this flag isn't handled by the wxDialog,
   // but even if it did, then you would likely got two rows of buttons
   wxStdDialogButtonSizer* buttonSizer =
      CreateStdDialogButtonSizer(wxYES | wxNO);

   // Add checkbox to the sizer so that it shows first
   buttonSizer->Insert(0, checkBox, 0, wxALL | wxALIGN_CENTER, border);
   mainSizer->Add(buttonSizer, 0, wxALL | wxALIGN_CENTER, border);

   SetSizerAndFit(mainSizer);
   // Manually implement wxCENTRE flag behavior
   if ((style | wxCENTRE) != 0)
      CentreOnParent();

   SetEscapeId(wxID_NO);
}

bool WavacityDontAskAgainMessageDialog::ShowDialog()
{
   return ShowModal() == wxID_YES;
}

bool WavacityDontAskAgainMessageDialog::IsChecked() const
{
   return mChecked;
}

void WavacityDontAskAgainMessageDialog::OnCheckBoxEvent(wxCommandEvent& evt)
{
   mChecked = evt.IsChecked();
}

void WavacityDontAskAgainMessageDialog::OnClose(wxCloseEvent& event)
{
   EndModal(wxID_NO);
}
