/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  WavacityApplicationLogicTypes.h

  Matthieu Hodgkinson

**********************************************************************/
#pragma once

#include "EffectPlugin.h"
#include "TranslatableString.h"
#include <functional>
#include <memory>

class Effect;
class EffectInstance;
class SimpleEffectSettingsAccess;

namespace WavacityApplicationLogic
{
using ShowEffectHostInterfaceCb = std::function<bool(
   Effect&, std::shared_ptr<EffectInstance>&, SimpleEffectSettingsAccess&)>;

using ShowEffectHostInterfaceAsyncCb = std::function<void(
   Effect&, SimpleEffectSettingsAccess&, EffectPlugin::InstanceCallback)>;

using StopPlaybackCb = std::function<void()>;

using SelectAllIfNoneCb = std::function<void()>;
} // namespace WavacityApplicationLogic
