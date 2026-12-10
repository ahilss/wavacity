/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  WavacityApplicationLogic.h

  Matthieu Hodgkinson

**********************************************************************/
#pragma once

#include "CommandFlag.h"
#include "WavacityApplicationLogicTypes.h"
#include "PluginProvider.h"

class WavacityProject;

namespace WavacityApplicationLogic
{
/** Run an effect given the plugin ID */
// Returns true on success.  Will only operate on tracks that
// have the "selected" flag set to true, which is consistent with
// Wavacity's standard UI.
WAVACITY_APPLICATION_LOGIC_API bool DoEffect(
   const PluginID& ID, WavacityProject& project, unsigned flags,
   ShowEffectHostInterfaceCb, StopPlaybackCb, SelectAllIfNoneCb,
   ShowEffectHostInterfaceAsyncCb showAsync = {});
} // namespace WavacityApplicationLogic
