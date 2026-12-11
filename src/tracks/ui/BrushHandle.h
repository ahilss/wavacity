/**********************************************************************

Audacity: A Digital Audio Editor

BrushHandle.h

Paul Licameli split from TrackPanel.cpp

**********************************************************************/

#ifndef __WAVACITY_BRUSH_HANDLE__
#define __WAVACITY_BRUSH_HANDLE__

#include <vector>
#include "ProjectSettings.h"
#include "tracks/playabletrack/wavetrack/ui/SpectrumView.h"
#include "../../UIHandle.h"
#include "SelectedRegion.h"

class WavacityProject;
class SelectionStateChanger;
class SpectrumAnalyst;
class Track;
class ChannelView;
class TrackList;
class ViewInfo;
class WaveTrack;
class wxMouseState;

class WAVACITY_DLL_API BrushHandle : public UIHandle
{
   BrushHandle(const BrushHandle&);

public:
   /*! Callbacks from the brush handle */
   // Call Init() on click; Commit() on release; destroy on cancel
   class StateSaver {
   public:
      virtual ~StateSaver();
      virtual void Init( WavacityProject &project, bool clearAll ) = 0;

      void Commit()
      {
         mCommitted = true;
      }

   protected:
      bool mCommitted = false;
   };

   explicit BrushHandle(
      std::shared_ptr<StateSaver> pStateSaver,
      const std::shared_ptr<ChannelView> &pChannelView,
      const TrackList &trackList,
      const TrackPanelMouseState &st, const ViewInfo &viewInfo,
      const std::shared_ptr<SpectralData> &pSpectralData,
      const ProjectSettings &pSettings);

   BrushHandle &operator=(const BrushHandle&) = default;
   
   virtual ~BrushHandle();

   std::shared_ptr<const Track> FindTrack() const override;

   bool IsDragging() const override;

   void Enter(bool forward, WavacityProject *pProject) override;

   bool Escape(WavacityProject *pProject) override;

   void HandleHopBinData(int hopNum, int freqBinNum);

   Result Click
      (const TrackPanelMouseEvent &event, WavacityProject *pProject) override;

   Result Drag
      (const TrackPanelMouseEvent &event, WavacityProject *pProject) override;

   HitTestPreview Preview
      (const TrackPanelMouseState &state, WavacityProject *pProject)
      override;

   Result Release
      (const TrackPanelMouseEvent &event, WavacityProject *pProject,
       wxWindow *pParent) override;

   Result Cancel(WavacityProject*) override;

private:
   std::shared_ptr<StateSaver> mpStateSaver;
   std::shared_ptr<SpectralData> mpSpectralData;

   std::shared_ptr<WaveChannel> FindChannel();

   // TrackPanelDrawable implementation
   void Draw(
      TrackPanelDrawingContext &context,
      const wxRect &rect, unsigned iPass ) override;

   std::weak_ptr<ChannelView> mpView;
   wxRect mRect{};

   // Example: For window size of 1024, with ratio 0.01
   // It searches for (+-) 1024*0.01 = 10 bins
   double mFreqSnappingRatio { 0.01 };

   // Overtones bin will be selected according to the 0.999x of the dragged area
   double mOvertonesThreshold { 0.999 };

   bool mIsSmartSelection, mIsOvertones;
   long long mSampleCountUpperBound, mSampleCountLowerBound;
   wxInt64 mFreqUpperBound, mFreqLowerBound;
   int mMostRecentX{ -1 }, mMostRecentY{ -1 };
   int mBrushRadius;
   bool mbCtrlDown;

   std::shared_ptr<SelectionStateChanger> mSelectionStateChanger;
};
#endif
