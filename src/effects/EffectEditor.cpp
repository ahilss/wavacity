/**********************************************************************

  Audacity: A Digital Audio Editor

  EffectEditor.cpp

  Dominic Mazzoni
  Vaughan Johnson
  Martyn Shaw

  Paul Licameli split from EffectPlugin.cpp

**********************************************************************/
#include "EffectEditor.h"
#include "EffectPlugin.h"
#include "EffectUIServices.h"
#include <wx/window.h>

EffectEditor::EffectEditor(
   const EffectUIServices &services, EffectSettingsAccess &access)
   : mUIServices{ services }
   , mAccess{ access }
{}

EffectEditor::~EffectEditor() = default;

bool EffectEditor::UpdateUI()
{
   return true;
}

bool EffectEditor::IsGraphicalUI()
{
   return false;
}

void EffectEditor::Disconnect()
{
}

void EffectEditor::OnClose()
{
   if (!mUIClosed)
   {
      mUIServices.CloseUI();
      mUIClosed = true;
   }
}

namespace {
void EnableEffectButton(wxWindow &dialog, wxWindowID id, bool enable)
{
   // The host may still be creating the buttons during initialization.
   if (auto button = dialog.FindWindow(id)) {
      if (!enable && button == wxWindow::FindFocus()) {
         if (auto cancel = dialog.FindWindow(wxID_CANCEL))
            cancel->SetFocus();
         else if (auto close = dialog.FindWindow(wxID_CLOSE))
            close->SetFocus();
      }

      button->Enable(enable);
   }
}
}

bool EffectEditor::EnableApply(wxWindow *parent, bool enable)
{
   if (auto dlg = wxGetTopLevelParent(parent)) {
      EnableEffectButton(*dlg, wxID_APPLY, enable);
      EnableEffectButton(*dlg, kPlayID, enable);
   }

   return enable;
}

bool EffectEditor::EnablePreview(wxWindow *parent, bool enable)
{
   if (auto dlg = wxGetTopLevelParent(parent))
      EnableEffectButton(*dlg, kPlayID, enable);

   return enable;
}
