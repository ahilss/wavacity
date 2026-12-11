/**********************************************************************

  Audacity: A Digital Audio Editor

  @file WaveClipUIUtilities.h

  Paul Licameli split from WaveClip.h

*******************************************************************/

#ifndef __WAVACITY_WAVE_CLIP_UI_UTILITIES__
#define __WAVACITY_WAVE_CLIP_UI_UTILITIES__

#include <cstddef>
#include <vector>

#include "../../../ui/CommonTrackPanelCell.h"
#include "WaveTrack.h"
#include <wx/frame.h>

class sampleCount;
class WavacityProject;
enum class PitchAndSpeedDialogFocus;

namespace WaveClipUIUtilities
{
WAVACITY_DLL_API
void findCorrection(
   const std::vector<sampleCount>& oldWhere, size_t oldLen, size_t newLen,
   double t0, double sampleRate, double stretchRatio, double samplesPerPixel,
   int& oldX0, double& correction);

WAVACITY_DLL_API
void fillWhere(
   std::vector<sampleCount>& where, size_t len, bool addBias, double correction,
   double t0, double sampleRate, double stretchRatio, double samplesPerPixel);

std::vector<CommonTrackPanelCell::MenuItem> GetWaveClipMenuItems();

void PushClipSpeedChangedUndoState(
   WavacityProject& project, double speedInPercent);

void SelectClip(WavacityProject& project, const WaveTrack::Interval& clip);
} // namespace WaveClipUtilities
#endif
