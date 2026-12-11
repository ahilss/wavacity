/**********************************************************************
 
 Audacity: A Digital Audio Editor
 
 TrackUtilities.h
 
 Paul Licameli split from TrackMenus.h
 
 **********************************************************************/

#ifndef __WAVACITY_TRACK_UTILITIES__
#define __WAVACITY_TRACK_UTILITIES__

class WavacityProject;
class Track;

namespace TrackUtilities {

   enum MoveChoice {
      OnMoveUpID, OnMoveDownID, OnMoveTopID, OnMoveBottomID
   };
   //! Move a track up, down, to top or to bottom.
   WAVACITY_DLL_API void DoMoveTrack(
      WavacityProject &project, Track &target, MoveChoice choice);
   //! "exclusive" mute means mute the chosen track and unmute all others.
   WAVACITY_DLL_API
   void DoTrackMute(WavacityProject &project, Track &track, bool exclusive);
   //! Type of solo (standard or simple) follows the set preference, unless
   //! exclusive == true, which causes the opposite behavior.
   WAVACITY_DLL_API
   void DoTrackSolo(WavacityProject &project, Track &track, bool exclusive);
   WAVACITY_DLL_API
   void DoRemoveTrack(WavacityProject &project, Track &toRemove);
   WAVACITY_DLL_API
   void DoRemoveTracks(WavacityProject &);

}

#endif
