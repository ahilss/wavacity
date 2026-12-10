/*!********************************************************************
*
 Audacity: A Digital Audio Editor

 AffordanceHandle.h

 Vitaly Sverchinsky

 **********************************************************************/

#pragma once

#include "TimeShiftHandle.h"

class WAVACITY_DLL_API AffordanceHandle : public TimeShiftHandle
{
    constexpr static double MoveThreshold { 5.0 };

    static HitTestPreview HitPreview(const WavacityProject*, bool unsafe, bool moving);

    bool mMoving { false };
    wxPoint mClickPosition { };
public:

    void Enter(bool forward, WavacityProject* pProject) override;
    HitTestPreview Preview(const TrackPanelMouseState& mouseState, WavacityProject* pProject) override;

    AffordanceHandle(const std::shared_ptr<Track>& track);

    Result Click(const TrackPanelMouseEvent& evt, WavacityProject* pProject) override;
    Result Drag(const TrackPanelMouseEvent& event, WavacityProject* pProject) override;
    Result Release(const TrackPanelMouseEvent& event, WavacityProject* pProject, wxWindow* pParent) override;

protected:
    virtual Result SelectAt(const TrackPanelMouseEvent& event, WavacityProject* pProject) = 0;

private:
    Result UpdateTrackSelection(
       const TrackPanelMouseEvent& event, WavacityProject* pProject);
};
