/*!********************************************************************
*
 Audacity: A Digital Audio Editor

 WaveClipAdjustBorderHandle.h

 Vitaly Sverchinsky

 **********************************************************************/

#pragma once 

#include "UIHandle.h"
#include "WaveClip.h"

class WaveChannelView;
class WaveTrack;

class WaveClipAdjustBorderHandle final : public UIHandle
{
public:
   class AdjustPolicy;
private:

    static constexpr int BoundaryThreshold = 5;

    static HitTestPreview HitPreviewTrim(const WavacityProject*, bool unsafe, bool isLeftBorder);
    static HitTestPreview HitPreviewStretch(const WavacityProject*, bool unsafe, bool isLeftBorder);

    std::unique_ptr<AdjustPolicy> mAdjustPolicy{};
    std::shared_ptr<const WaveTrack> mpTrack;
    bool mIsStretchMode;
    bool mIsLeftBorder;
    
public:
    WaveClipAdjustBorderHandle(std::unique_ptr<AdjustPolicy>& adjustPolicy,
        std::shared_ptr<const WaveTrack> pTrack,
        bool stretchMode, bool leftBorder);
    ~WaveClipAdjustBorderHandle() override;

   std::shared_ptr<const Track> FindTrack() const override;

    WaveClipAdjustBorderHandle(WaveClipAdjustBorderHandle&&) noexcept;
    WaveClipAdjustBorderHandle& operator = (WaveClipAdjustBorderHandle&&) noexcept;

    static UIHandlePtr HitAnywhere(std::weak_ptr<WaveClipAdjustBorderHandle>& holder,
        const std::shared_ptr<WaveTrack>& waveTrack,
        const WavacityProject* pProject,
        const TrackPanelMouseState& state);

    static UIHandlePtr HitTest(std::weak_ptr<WaveClipAdjustBorderHandle>& holder,
        WaveChannelView& view, const WavacityProject* pProject,
        const TrackPanelMouseState& state);

    HitTestPreview Preview(const TrackPanelMouseState& mouseState, WavacityProject* pProject) override;

    Result Click
    (const TrackPanelMouseEvent& event, WavacityProject* pProject) override;

    Result Drag
    (const TrackPanelMouseEvent& event, WavacityProject* pProject) override;

    Result Release
    (const TrackPanelMouseEvent& event, WavacityProject* pProject,
        wxWindow* pParent) override;

    Result Cancel(WavacityProject* pProject) override;

    // TrackPanelDrawable implementation

    void Draw(TrackPanelDrawingContext &context,
        const wxRect &rect,
        unsigned iPass ) override;

    wxRect DrawingArea(TrackPanelDrawingContext&,
        const wxRect &rect,
        const wxRect &panelRect,
        unsigned iPass) override;
};
