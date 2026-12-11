/**********************************************************************

  Audacity: A Digital Audio Editor

  ImportRaw.h

  Dominic Mazzoni

**********************************************************************/

#ifndef __WAVACITY_IMPORT_RAW__
#define __WAVACITY_IMPORT_RAW__

#include <memory>

class WavacityProject;
class Track;
class WaveTrackFactory;
class wxString;
class wxWindow;

#include <vector>

using TrackHolders = std::vector<std::shared_ptr<Track>>;

void ImportRaw(const WavacityProject &project, wxWindow *parent, const wxString &fileName,
   WaveTrackFactory *trackFactory, TrackHolders &outTracks);

#endif
