/**********************************************************************

  Audacity: A Digital Audio Editor

  NoiseReduction.h

  Dominic Mazzoni
  Vaughan Johnson (Preview)
  Paul Licameli

**********************************************************************/

#ifndef __WAVACITY_EFFECT_NOISE_REDUCTION__
#define __WAVACITY_EFFECT_NOISE_REDUCTION__

#include "NoiseReductionBase.h"
#include "StatefulEffectUIServices.h"

class EffectNoiseReduction final :
    public NoiseReductionBase,
    public StatefulEffectUIServices
{
public:
   int ShowHostInterface(EffectBase &plugin, wxWindow &parent,
      const EffectDialogFactory &factory,
      std::shared_ptr<EffectInstance> &pInstance, EffectSettingsAccess &access,
      bool forceModal = false) override;
#ifdef __WXWASM__
   void ShowInterfaceAsync(
      EffectBase &plugin,
      wxWindow &parent,
      const EffectDialogFactory &factory,
      EffectSettingsAccess &access,
      EffectPlugin::InstanceCallback callback) override;
#endif

   class Dialog;
private:
   friend class Dialog;
};

#endif
