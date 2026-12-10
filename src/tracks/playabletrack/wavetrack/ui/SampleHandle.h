/**********************************************************************

Audacity: A Digital Audio Editor

SampleHandle.h

Paul Licameli

**********************************************************************/

#ifndef __WAVACITY_SAMPLE_HANDLE__
#define __WAVACITY_SAMPLE_HANDLE__

#include "../../../../UIHandle.h"
#include "SampleCount.h"

class wxMouseEvent;
class wxMouseState;

class Track;
class ViewInfo;
class WaveChannel;
class WaveClipChannel;

class SampleHandle final : public UIHandle
{
   SampleHandle(const SampleHandle&) = delete;
   static HitTestPreview HitPreview
      (const wxMouseState &state, const WavacityProject *pProject, bool unsafe);

public:
   explicit SampleHandle(const std::shared_ptr<WaveChannel> &pTrack);

   SampleHandle &operator=(const SampleHandle&) = default;

   static UIHandlePtr HitAnywhere(
      std::weak_ptr<SampleHandle> &holder,
      const wxMouseState &state, const std::shared_ptr<WaveChannel> &pChannel);
   static UIHandlePtr HitTest(
      std::weak_ptr<SampleHandle> &holder,
      const wxMouseState &state, const wxRect &rect,
      const WavacityProject *pProject,
      const std::shared_ptr<WaveChannel> &pChannel);

   virtual ~SampleHandle();

   std::shared_ptr<const Track> FindTrack() const override;

   void Enter(bool forward, WavacityProject *) override;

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

   Result Cancel(WavacityProject *pProject) override;

   bool StopsOnKeystroke() override { return true; }

private:
   float FindSampleEditingLevel
      (const wxMouseEvent &event, const ViewInfo &viewInfo, double t0);

   std::shared_ptr<WaveChannel> mClickedTrack;
   std::shared_ptr<WaveClipChannel> mClickedClip {};
   wxRect mRect{};

   int mClickedStartPixel {};
   int mLastDragPixel {};
   float mLastDragSampleValue{};
   bool mAltKey{};
};

#endif
