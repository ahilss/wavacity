/**********************************************************************
 
 Audacity: A Digital Audio Editor
 
 @file UndoTracks.h
 
 Paul Licameli
 
 **********************************************************************/
#ifndef __WAVACITY_UNDO_TRACKS__
#define __WAVACITY_UNDO_TRACKS__

class TrackList;
struct UndoStackElem;

namespace UndoTracks {
TRACK_API TrackList *Find(const UndoStackElem &state);
}

#endif
