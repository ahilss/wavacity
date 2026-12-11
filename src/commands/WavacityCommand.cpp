/**********************************************************************

  Audacity: A Digital Audio Editor

  WavacityCommand.cpp

  James Crook

*******************************************************************//**

\class WavacityCommand
\brief Base class for command in Wavacity.

*//****************************************************************//**

\class WavacityCommandDialog
\brief Default dialog used for commands.  Is populated using
ShuttleGui.

*//*******************************************************************/


#include "WavacityCommand.h"
#include "MemoryX.h"

#include "CommandContext.h"

#include <algorithm>

#include <wx/defs.h>
#include <wx/frame.h>
#include <wx/log.h>
#include <wx/stockitem.h>
#include <wx/tglbtn.h>

#include "ConfigInterface.h"

#include "WavacityMessageBox.h"
#include "HelpSystem.h"
#include "ProgressDialog.h"
#include "ProjectWindows.h"
#include "ShuttleAutomation.h"
#include "ShuttleGui.h"

#include <unordered_map>

WavacityCommand::WavacityCommand()
{
   mProgress = NULL;
   mUIParent = NULL;
   mUIDialog = NULL;
   mIsBatch = false;
   mNeedsInit = true;
}

WavacityCommand::~WavacityCommand()
{
   if (mUIDialog)
      mUIDialog->Close();
}


PluginPath WavacityCommand::GetPath() const {        return BUILTIN_GENERIC_COMMAND_PREFIX + GetSymbol().Internal(); }
VendorSymbol WavacityCommand::GetVendor() const {      return XO("Wavacity");}
wxString WavacityCommand::GetVersion()  const {     return WAVACITY_VERSION_STRING;}


bool WavacityCommand::Init(){
   if( !mNeedsInit )
      return true;
   mNeedsInit = false;
   ShuttleDefaults DefaultSettingShuttle;
   return VisitSettings( DefaultSettingShuttle );
}

bool WavacityCommand::ShowInterface(wxWindow *parent, bool WXUNUSED(forceModal), std::function<void (bool)> callback)
{
   if (mUIDialog)
   {
      if ( mUIDialog->Close(true) )
         mUIDialog = nullptr;
      return false;
   }

   // mUIDialog is null
   auto cleanup = valueRestorer( mUIDialog );

   mUIDialog = CreateUI(parent, this);
   if (!mUIDialog)
      return false;

   mUIDialog->Layout();
   mUIDialog->Fit();
   mUIDialog->SetMinSize(mUIDialog->GetSize());

   mUIDialog->ShowModal([callback](int retCode) {
      if (callback) {
        callback(retCode != 0);
      }
   });
   return true;
}

wxDialog *WavacityCommand::CreateUI(wxWindow *parent, WavacityCommand * WXUNUSED(client))
{
   Destroy_ptr<WavacityCommandDialog> dlg { safenew WavacityCommandDialog{
      parent, GetName(), this}};

   if (dlg->Init())
   {
      // release() is safe because parent will own it
      return dlg.release();
   }
   return NULL;
}

bool WavacityCommand::SaveSettingsAsString(wxString & parms)
{
   CommandParameters eap;

   if (mUIDialog && !TransferDataFromWindow())
   {
      return false;
   }

   ShuttleGetAutomation S;
   S.mpEap = &eap;
   bool bResult = VisitSettings( S );
   wxASSERT_MSG( bResult, "You did not define DefineParameters() for this command" );
   static_cast<void>(bResult); // fix unused variable warning in release mode

   return eap.GetParameters(parms);
}

bool WavacityCommand::LoadSettingsFromString(const wxString & parms)
{
   wxString preset = parms;

   CommandParameters eap(parms);
   ShuttleSetAutomation S;

   S.SetForWriting( &eap );
   bool bResult = VisitSettings( S );
   wxASSERT_MSG( bResult, "You did not define DefineParameters() for this command" );
   static_cast<void>(bResult); // fix unused variable warning in release mode
   if (!S.bOK)
   {
      WavacityCommand::MessageBox(
         XO(
"%s: Could not load settings below. Default settings will be used.\n\n%s")
            .Format( GetName(), preset ) );

      // fror now always succeed, so that we can prompt the user.
      return true;
   }

   return TransferDataToWindow();
}

bool WavacityCommand::DoWavacityCommand(
   const CommandContext& context, bool shouldPrompt /* = true */)
{
   // Note: Init may read parameters from preferences
   if (!Init())
   {
      return false;
   }

   // Prompting will be bypassed when applying a command that has already
   // been configured, e.g. repeating the last effect on a different selection.
   // Prompting may call WavacityCommand::Preview
   if (shouldPrompt && /*IsInteractive() && */!PromptUser(context.project))
   {
      return false;
   }

   auto cleanup = finally( [&] {
      End();
   } );

   bool returnVal = true;
   bool skipFlag = CheckWhetherSkipWavacityCommand();
   if (skipFlag == false)
   {
      auto name = GetName();
      ProgressDialog progress{
         name,
         XO("Applying %s...").Format( name ),
         pdlgHideStopButton
      };
      auto vr = valueRestorer( mProgress, &progress );

      returnVal = Apply(context);
   }
   return returnVal;
}

// This is used from Macros.
bool WavacityCommand::PromptUser(WavacityProject& project, std::function<void (bool)> callback)
{
   return ShowInterface(&GetProjectFrame(project), IsBatchProcessing(), callback);
}

bool WavacityCommand::TransferDataToWindow()
{
   if (mUIParent && !mUIParent->TransferDataToWindow())
      return false;
   return true;
}

bool WavacityCommand::TransferDataFromWindow()
{
   if (mUIParent && (!mUIParent->Validate() || !mUIParent->TransferDataFromWindow()))
      return false;
   return true;
}

bool WavacityCommand::VisitSettings( SettingsVisitor & )
{
   return false;
}

bool WavacityCommand::VisitSettings( ConstSettingsVisitor & )
{
   return false;
}

int WavacityCommand::MessageBox(
   const TranslatableString& message, long style,
   const TranslatableString &titleStr)
{
   auto title = titleStr.empty()
      ? GetName()
      : XO("%s: %s").Format( GetName(), titleStr );
   return WavacityMessageBox(message, title, style, mUIParent);
}

BEGIN_EVENT_TABLE(WavacityCommandDialog, wxDialogWrapper)
   EVT_BUTTON(wxID_OK, WavacityCommandDialog::OnOk)
   EVT_BUTTON(wxID_HELP, WavacityCommandDialog::OnHelp)
   EVT_BUTTON(wxID_CANCEL, WavacityCommandDialog::OnCancel)
END_EVENT_TABLE()

WavacityCommandDialog::WavacityCommandDialog(wxWindow * parent,
                           const TranslatableString & title,
                           WavacityCommand * pCommand,
                           int type,
                           int flags,
                           int additionalButtons)
: wxDialogWrapper(parent, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, flags)
{
   mType = type;
   wxASSERT( pCommand );
   mpCommand = pCommand;
   mAdditionalButtons = additionalButtons |eCancelButton;
   if( !pCommand->ManualPage().empty() )
      mAdditionalButtons |= eHelpButton;
}

bool WavacityCommandDialog::Init()
{
   ShuttleGui S(this, eIsCreating);

   S.SetBorder(5);
   S.StartVerticalLay(true);
   {
      PopulateOrExchange(S);

      long buttons = eOkButton;
      S.AddStandardButtons(buttons|mAdditionalButtons);
   }
   S.EndVerticalLay();

   Layout();
   Fit();
   SetMinSize(GetSize());
   Center();
   return true;
}

/// This is a virtual function which will be overridden to
/// provide the actual parameters that we want for each
/// kind of dialog.
void WavacityCommandDialog::PopulateOrExchange(ShuttleGui & S)
{
   wxASSERT( mpCommand );
   mpCommand->PopulateOrExchange( S );
}

bool WavacityCommandDialog::TransferDataToWindow()
{
   ShuttleGui S(this, eIsSettingToDialog);
   PopulateOrExchange(S);
   return true;
}

bool WavacityCommandDialog::TransferDataFromWindow()
{
   ShuttleGui S(this, eIsGettingFromDialog);
   PopulateOrExchange(S);
   return true;
}

bool WavacityCommandDialog::Validate()
{
   return true;
}

void WavacityCommandDialog::OnOk(wxCommandEvent & WXUNUSED(evt))
{
   // On wxGTK (wx2.8.12), the default action is still executed even if
   // the button is disabled.  This appears to affect all wxDialogs, not
   // just our WavacityCommands dialogs.  So, this is a only temporary workaround
   // for legacy effects that disable the OK button.  Hopefully this has
   // been corrected in wx3.
   if (FindWindow(wxID_OK)->IsEnabled() && Validate() && TransferDataFromWindow())
   {
      EndModal(true);
   }
}


void WavacityCommandDialog::OnCancel(wxCommandEvent & WXUNUSED(evt))
{
   EndModal(false);
}

void WavacityCommandDialog::OnHelp(wxCommandEvent & WXUNUSED(event))
{
   if( mpCommand )
   {
      // otherwise use ShowHelp
      HelpSystem::ShowHelp(FindWindow(wxID_HELP), mpCommand->ManualPage(), true);
   }
}


