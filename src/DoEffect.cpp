/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  DoEffect.cpp

  Matthieu Hodgkinson

**********************************************************************/
#include "DoEffect.h"
#include "WavacityMessageBox.h"
#include "Effect.h"
#include "WavacityApplicationLogic.h"
#include "ProjectAudioManager.h"
#include "ProjectWindows.h"
#include "SelectUtilities.h"
#include "effects/EffectUI.h"
#include "effects/EffectUIServices.h"
#include <wx/frame.h>
#ifdef __WXWASM__
#include <wx/utils.h>
#endif

namespace
{
WavacityApplicationLogic::StopPlaybackCb StopPlaybackCb(WavacityProject& project)
{
   return [&]() { ProjectAudioManager::Get(project).Stop(); };
}
} // namespace

bool EffectUI::DoEffect(
   const PluginID& ID, WavacityProject& project, unsigned flags)
{
   auto getShowEffectHostInterfaceCb =
      [window = &GetProjectFrame(project)](
         Effect& effect, std::shared_ptr<EffectInstance>& pInstance,
         SimpleEffectSettingsAccess& access) {
         const auto pServices = dynamic_cast<EffectUIServices*>(&effect);
         return pServices && pServices->ShowHostInterface(
                                effect, *window, EffectUI::DialogFactory,
                                pInstance, access, true);
      };
   WavacityApplicationLogic::ShowEffectHostInterfaceAsyncCb showAsync;
#ifdef __WXWASM__
   showAsync = [window = &GetProjectFrame(project)](
      Effect& effect,
      SimpleEffectSettingsAccess& access,
      EffectPlugin::InstanceCallback done) {
      if (auto services = dynamic_cast<EffectUIServices*>(&effect)) {
         // wxWASM's asynchronous ShowModal leaves the project interactive.
         services->ShowInterfaceAsync(
            effect,
            *window,
            EffectUI::DialogFactory,
            access,
            [blocker = std::make_shared<wxWindowDisabler>(),
             done = std::move(done)](
               EffectPlugin::InstancePointer instance) mutable {
               blocker.reset();
               done(std::move(instance));
            });
      }
      else
         done(nullptr);
   };
#endif
   auto selectAllIfNoneCb = [&]() {
      SelectUtilities::SelectAllIfNone(project);
   };
   return WavacityApplicationLogic::DoEffect(
      ID, project, flags, std::move(getShowEffectHostInterfaceCb),
      StopPlaybackCb(project), std::move(selectAllIfNoneCb), std::move(showAsync));
}
