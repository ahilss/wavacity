/**********************************************************************
 
 Audacity: A Digital Audio Editor
 
 SelectUtilities.h
 
 Paul Licameli split from SelectMenus.h
 
 **********************************************************************/

#ifndef __WAVACITY_SELECT_UTILITIES__
#define __WAVACITY_SELECT_UTILITIES__

class WavacityProject;
class Track;
class TranslatableString;

/// Namespace for functions for Select menu
namespace SelectUtilities {

WAVACITY_DLL_API void DoSelectTimeAndTracks(
   WavacityProject &project, bool bAllTime, bool bAllTracks);
WAVACITY_DLL_API void SelectAllIfNone( WavacityProject &project );
WAVACITY_DLL_API bool SelectAllIfNoneAndAllowed( WavacityProject &project );
WAVACITY_DLL_API void SelectNone( WavacityProject &project );
WAVACITY_DLL_API void DoListSelection(WavacityProject &project, Track &t,
   bool shift, bool ctrl, bool modifyState);
WAVACITY_DLL_API void DoSelectAll( WavacityProject &project );
WAVACITY_DLL_API void DoSelectAllAudio( WavacityProject &project );
WAVACITY_DLL_API void DoSelectSomething( WavacityProject &project );

WAVACITY_DLL_API void ActivatePlayRegion(WavacityProject &project);
WAVACITY_DLL_API void InactivatePlayRegion(WavacityProject &project);
WAVACITY_DLL_API void TogglePlayRegion(WavacityProject &project);
WAVACITY_DLL_API void ClearPlayRegion(WavacityProject &project);
WAVACITY_DLL_API void SetPlayRegionToSelection(WavacityProject &project);

//! Adjust left or right of selection or play region
/*! Pop up a dialog if not playing or recording, else use the current
   play position */
WAVACITY_DLL_API void OnSetRegion(WavacityProject &project,
   bool left, bool selection, const TranslatableString &dialogTitle);
}

#endif
