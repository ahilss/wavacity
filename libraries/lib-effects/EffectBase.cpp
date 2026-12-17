/**********************************************************************

  Audacity: A Digital Audio Editor

  EffectBase.cpp

  Dominic Mazzoni
  Vaughan Johnson
  Martyn Shaw

  Paul Licameli split from Effect.cpp

*******************************************************************//**

\class EffectBase
\brief Base class for many of the effects in Wavacity.

*//*******************************************************************/
#include "EffectBase.h"

#include <thread>
#include "BasicUI.h"
#include "ConfigInterface.h"
#include "EffectOutputTracks.h"
#include "PluginManager.h"
#include "QualitySettings.h"
#include "TransactionScope.h"
#include "ViewInfo.h"
#include "WaveTrack.h"
#include "NumericConverterFormats.h"

EffectBase::EffectBase()
{
   // PRL:  I think this initialization of mProjectRate doesn't matter
   // because it is always reassigned in DoEffect before it is used
   // STF: but can't call AudioIOBase::GetOptimalSupportedSampleRate() here.
   // (Which is called to compute the default-default value.)  (Bug 2280)
   mProjectRate = QualitySettings::DefaultSampleRate.ReadWithDefault(44100);
}

EffectBase::~EffectBase() = default;

void EffectBase::SetTracks(TrackList *pTracks)
{
   mTracks = pTracks ? pTracks->shared_from_this() : nullptr;
}

double EffectBase::GetDefaultDuration()
{
   return 30.0;
}

// TODO:  Lift the possible user-prompting part out of this function, so that
// the recursive paths into this function via Effect::Delegate are simplified,
// and we don't have both EffectSettings and EffectSettingsAccessPtr
// If pAccess is not null, settings should have come from its Get()
bool EffectBase::DoEffect(EffectSettings &settings,
   const InstanceFinder &finder,
   double projectRate,
   TrackList *list,
   WaveTrackFactory *factory,
   NotifyingSelectedRegion &selectedRegion,
   unsigned flags,
   const EffectSettingsAccessPtr &pAccess,
   const AsyncInstanceFinder &asyncFinder)
{
   auto cleanup0 = valueRestorer(mUIFlags, flags);
   wxASSERT(selectedRegion.duration() >= 0.0);

   mFactory = factory;
   mProjectRate = projectRate;

   SetTracks(list);

   // Update track/group counts
   CountWaveTracks();

   bool isSelection = false;

   auto duration = 0.0;
   if (GetType() == EffectTypeGenerate)
      GetConfig(GetDefinition(), PluginSettings::Private,
         CurrentSettingsGroup(),
         EffectSettingsExtra::DurationKey(), duration, GetDefaultDuration());

   std::shared_ptr<WaveTrack> newTrack;
   bool success = false;
   auto oldDuration = duration;

   auto finish = [this, oldDuration, list](
      bool applied, WaveTrack *created, EffectSettings &current) {
      auto clearTracks = finally([this] { SetTracks(nullptr); });

      if (!applied) {
         if (created && created->GetOwner().get() == list) {
            list->Remove(*created);
         }
         current.extra.SetDuration(oldDuration);
      }

      mPresetNames.clear();
   };
   bool deferred = false;
   auto cleanup = finally([&] {
      if (!deferred)
         finish(success, newTrack.get(), settings);
   });

   // We don't yet know the effect type for code in the Nyquist Prompt, so
   // assume it requires a track and handle errors when the effect runs.
   if ((GetType() == EffectTypeGenerate || GetPath() == NYQUIST_PROMPT_ID) && (mNumTracks == 0)) {
      newTrack = mFactory->Create();
      newTrack->SetName(mTracks->MakeUniqueTrackName(
         WaveTrack::GetDefaultAudioTrackNamePreference()));
      mTracks->Add(newTrack);
      newTrack->SetSelected(true);
   }

   mT0 = selectedRegion.t0();
   mT1 = selectedRegion.t1();
   if (mT1 > mT0)
   {
      // there is a selection: let's fit in there...
      // MJS: note that this is just for the TTC and is independent of the track rate
      // but we do need to make sure we have the right number of samples at the project rate
      double quantMT0 = QUANTIZED_TIME(mT0, mProjectRate);
      double quantMT1 = QUANTIZED_TIME(mT1, mProjectRate);
      duration = quantMT1 - quantMT0;
      isSelection = true;
      mT1 = mT0 + duration;
   }

   // This is happening inside EffectSettingsAccess::ModifySettings
   auto newFormat = (isSelection
         ? NumericConverterFormats::TimeAndSampleFormat()
         : NumericConverterFormats::DefaultSelectionFormat()
      ).Internal();
   auto updater = [&](EffectSettings &settings) {
      settings.extra.SetDuration(duration);
      settings.extra.SetDurationFormat(newFormat);
      return nullptr;
   };
   // Update our copy of settings; update the EffectSettingsAccess too,
   // if we are going to show a dialog
   updater(settings);
   if (pAccess)
      pAccess->ModifySettings(updater);

   mF0 = selectedRegion.f0();
   mF1 = selectedRegion.f1();
   if( mF0 != SelectedRegion::UndefinedFrequency )
      mPresetNames.push_back(L"control-f0");
   if( mF1 != SelectedRegion::UndefinedFrequency )
      mPresetNames.push_back(L"control-f1");

   CountWaveTracks();

   auto apply = [this, &selectedRegion, flags](
      EffectInstanceEx &instance, EffectSettings &current) {
      auto &project = *const_cast<WavacityProject *>(FindProject());
      TransactionScope transaction(project, "Effect");
      auto restoreFlags = valueRestorer(mUIFlags, flags);
      bool applied = true;

      if (!CheckWhetherSkipEffect(current)) {
         using namespace BasicUI;
         auto name = GetName();
         auto progress = MakeProgress(
            name, XO("Applying %s...").Format(name), ProgressShowCancel);
         auto restoreProgress = valueRestorer(mProgress, progress.get());
         applied = instance.Process(current);
      }

      if (applied) {
         if (mT1 >= mT0)
            selectedRegion.setTimes(mT0, mT1);
         transaction.Commit();
      }

      return applied;
   };

   if (IsInteractive() && asyncFinder) {
      deferred = true;
      asyncFinder([pAccess, apply, finish, newTrack, list](
         InstancePointer instance) {
         bool applied = false;
         pAccess->ModifySettings([&](EffectSettings &current) {
            auto cleanup = finally([&] {
               finish(applied, newTrack.get(), current);
            });

            if (instance && (!newTrack || newTrack->GetOwner().get() == list))
               applied = apply(*instance, current);

            return nullptr;
         });
         return applied;
      });
      return true;
   }

   InstancePointer instance;

   if (IsInteractive()) {
      if (!finder)
         return false;

      auto result = finder(settings);

      if (!result)
         return false;

      instance = *result;
   }

   if (!instance) {
      instance = std::dynamic_pointer_cast<EffectInstanceEx>(MakeInstance());

      if (!instance || !instance->Init())
         return false;
   }

   success = apply(*instance, settings);
   return success;
}

void EffectBase::SetLinearEffectFlag(bool linearEffectFlag)
{
   mIsLinearEffect = linearEffectFlag;
}

void EffectBase::SetPreviewFullSelectionFlag(bool previewDurationFlag)
{
   mPreviewFullSelection = previewDurationFlag;
}

const WavacityProject *EffectBase::FindProject() const
{
   if (!inputTracks())
      return nullptr;
   return inputTracks()->GetOwner();
}

void EffectBase::CountWaveTracks()
{
   const auto range = mTracks->Selected<const WaveTrack>();
   mNumTracks = range.sum(&WaveTrack::NChannels);
   mNumGroups = range.size();
}

std::any EffectBase::BeginPreview(const EffectSettings &)
{
   return {};
}

auto EffectBase::FindInstance(EffectPlugin &plugin)
   -> std::optional<InstancePointer>
{
   auto result = plugin.MakeInstance();
   if (auto pInstanceEx = std::dynamic_pointer_cast<EffectInstanceEx>(result)
      ; pInstanceEx && pInstanceEx->Init())
      return { pInstanceEx };
   return {};
}

auto EffectBase::DefaultInstanceFinder(EffectPlugin &plugin) -> InstanceFinder
{
   return [&plugin](auto&) { return FindInstance(plugin); };
}
