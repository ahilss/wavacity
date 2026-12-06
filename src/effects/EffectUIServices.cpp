/*!********************************************************************

  Audacity: A Digital Audio Editor

  @file EffectUIServices.cpp

  Paul Licameli split from EffectPlugin.cpp

**********************************************************************/
#include "EffectUIServices.h"
#include "EffectBase.h"
#include "AudacityMessageBox.h"
#ifdef __WXWASM__
#include "widgets/VetoDialogHook.h"
#include <wx/dialog.h>
#endif

EffectUIServices::~EffectUIServices() = default;

int EffectUIServices::ShowHostInterface(EffectBase &plugin,
   wxWindow &parent,
   const EffectDialogFactory &factory,
   std::shared_ptr<EffectInstance> &pInstance, EffectSettingsAccess &access,
   bool forceModal)
{
   if (!plugin.IsInteractive())
      // Effect without UI just proceeds quietly to apply it destructively.
      return wxID_APPLY;

   // Create the dialog
   auto results = factory(parent, plugin, *this, access);
   auto pDialog = results.pDialog;
   pInstance = results.pInstance;
   if (!pDialog)
      return 0;

   // Let the derived class show the dialog and decide whether to keep it open
   auto result = ShowClientInterface(plugin, parent, *pDialog,
      results.pEditor, forceModal);
   if (pDialog && !pDialog->IsShown())
      // Derived class didn't show it, or showed it modally and closed it
      // So destroy it.
      pDialog->Destroy();

   return result;
}

#ifdef __WXWASM__
void EffectUIServices::ShowInterfaceAsync(
   EffectBase &plugin,
   wxWindow &parent,
   const EffectDialogFactory &factory,
   EffectSettingsAccess &access,
   EffectPlugin::InstanceCallback callback)
{
   const auto result = factory(parent, plugin, *this, access);
   auto dialog = result.pDialog;
   auto instance = std::dynamic_pointer_cast<EffectInstanceEx>(result.pInstance);

   if (dialog && instance) {
      dialog->Layout();
      dialog->Fit();
      dialog->SetMinSize(dialog->GetSize());
   }

   if (!dialog || !instance || VetoDialogHook::Call(dialog)) {
      if (dialog)
         dialog->Destroy();
      callback(nullptr);
   }
   else {
      auto settings = access.shared_from_this();
      dialog->ShowModal(
         [callback, settings, instance, before = access.Get()](int code) mutable {
            if (!code) {
               settings->Set(std::move(before));
               settings->Flush();
            }
            callback(code ? instance : nullptr);
         });
   }
}
#endif

int EffectUIServices::DoMessageBox(const EffectPlugin &plugin,
   const TranslatableString& message,
   long style, const TranslatableString &titleStr)
{
   auto title = titleStr.empty()
      ? plugin.GetName()
      : XO("%s: %s").Format(plugin.GetName(), titleStr);
   return AudacityMessageBox(message, title, style);
}

