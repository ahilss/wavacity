/**********************************************************************

Audacity: A Digital Audio Editor

SelectHandle.h

Paul Licameli split from TrackPanel.cpp

**********************************************************************/

#ifndef __WAVACITY_SELECT_HANDLE__
#define __WAVACITY_SELECT_HANDLE__

#include "../../UIHandle.h"
#include "SelectedRegion.h"
#include "Snap.h"

#include <vector>

class SelectionStateChanger;
class SnapManager;
class SpectrumAnalyst;
class Track;
class Channel;
class ChannelView;
class TrackList;
class ViewInfo;
class WaveChannel;
class WaveTrack;
class wxMouseState;

class WAVACITY_DLL_API SelectHandle : public UIHandle
{
   SelectHandle(const SelectHandle&);

public:
   SelectHandle(
      const std::shared_ptr<ChannelView> &pChannelView, bool useSnap,
      const TrackList &trackList,
      const TrackPanelMouseState &st, const ViewInfo &viewInfo);

   // This always hits, but details of the hit vary with mouse position and
   // key state.
   static UIHandlePtr HitTest(
      std::weak_ptr<SelectHandle> &holder,
      const TrackPanelMouseState &state, const WavacityProject *pProject,
      const std::shared_ptr<ChannelView> &pChannelView);

   SelectHandle &operator=(const SelectHandle&) = default;
   
   virtual ~SelectHandle();

   std::shared_ptr<const Track> FindTrack() const override;

   bool IsDragging() const override;

   void SetUseSnap(bool use, WavacityProject *pProject);
   void Enter(bool forward, WavacityProject *pProject) override;

   bool HasSnap() const;
   bool HasEscape(WavacityProject *pProject) const override;

   bool Escape(WavacityProject *pProject) override;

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

   static UIHandle::Result NeedChangeHighlight
      (const SelectHandle &oldState,
       const SelectHandle &newState);

private:
   std::shared_ptr<Channel> FindChannel();
   static Track *FindTrack(Channel *);
   Track *FindTrack();

   void Connect(WavacityProject *pProject);

   void StartSelection(WavacityProject *pProject);
   void AdjustSelection(
      WavacityProject *pProject,
      ViewInfo &viewInfo, int mouseXCoordinate, int trackLeftEdge,
      Track *pTrack);
   void AssignSelection(ViewInfo &viewInfo, double selend);

   void StartFreqSelection(
      ViewInfo &viewInfo, int mouseYCoordinate, int trackTopEdge,
      int trackHeight, ChannelView &channelView);
   void AdjustFreqSelection(const WaveChannel &wc,
      ViewInfo &viewInfo, int mouseYCoordinate, int trackTopEdge,
      int trackHeight);

   void HandleCenterFrequencyClick(
      const ViewInfo &viewInfo, bool shiftDown,
      const std::shared_ptr<const WaveChannel> &pWc, double value);
   static void StartSnappingFreqSelection(SpectrumAnalyst &analyst,
      const ViewInfo &viewInfo, const WaveChannel &wc);
   void MoveSnappingFreqSelection(
      WavacityProject *pProject, ViewInfo &viewInfo, int mouseYCoordinate,
      int trackTopEdge,
      int trackHeight, ChannelView &channelView, Track *pTrack);
public:
   // This is needed to implement a command assignable to keystrokes
   static void SnapCenterOnce(SpectrumAnalyst &analyst,
      ViewInfo &viewInfo, const WaveChannel &wc, bool up);
private:

   // TrackPanelDrawable implementation
   void Draw(
      TrackPanelDrawingContext &context,
      const wxRect &rect, unsigned iPass ) override;

   wxRect DrawingArea(
      TrackPanelDrawingContext &,
      const wxRect &rect, const wxRect &panelRect, unsigned iPass ) override;

   //void ResetFreqSelectionPin
   //   (const ViewInfo &viewInfo, double hintFrequency, bool logF);


   std::weak_ptr<ChannelView> mpView;
   wxRect mRect{};
   SelectedRegion mInitialSelection{};

   std::shared_ptr<SnapManager> mSnapManager;
   SnapResults mSnapStart, mSnapEnd;
   bool mUseSnap{ true };

   bool mSelStartValid{};
   double mSelStart{ 0.0 };

   int mSelectionBoundary{ 0 };

   enum eFreqSelMode {
      FREQ_SEL_INVALID,

      FREQ_SEL_SNAPPING_CENTER,
      FREQ_SEL_PINNED_CENTER,
      FREQ_SEL_DRAG_CENTER,

      FREQ_SEL_FREE,
      FREQ_SEL_TOP_FREE,
      FREQ_SEL_BOTTOM_FREE,
   }  mFreqSelMode{ FREQ_SEL_INVALID };
   std::weak_ptr<const WaveChannel> mFreqSelTrack;
   // Following holds:
   // the center for FREQ_SEL_PINNED_CENTER,
   // the ratio of top to center (== center to bottom) for FREQ_SEL_DRAG_CENTER,
   // a frequency boundary for FREQ_SEL_FREE, FREQ_SEL_TOP_FREE, or
   // FREQ_SEL_BOTTOM_FREE,
   // and is ignored otherwise.
   double mFreqSelPin{ -1.0 };
   std::shared_ptr<SpectrumAnalyst> mFrequencySnapper;

   int mMostRecentX{ -1 }, mMostRecentY{ -1 };

   bool mAutoScrolling{};

   std::shared_ptr<SelectionStateChanger> mSelectionStateChanger;

   class TimerHandler;
   friend TimerHandler;
   std::shared_ptr<TimerHandler> mTimerHandler;
};
#endif
