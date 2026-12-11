/*!********************************************************************
 
 Audacity: A Digital Audio Editor
 
 @file ActiveProject.h
 @brief Handle changing of active project and keep global project pointer
 
 Paul Licameli split from Project.h
 
 **********************************************************************/

#ifndef __WAVACITY_ACTIVE_PROJECT__
#define __WAVACITY_ACTIVE_PROJECT__

#include <wx/event.h> // to declare custom event type
#include <memory>

class WavacityProject;

WAVACITY_DLL_API std::weak_ptr<WavacityProject> GetActiveProject();
// For use by ProjectManager only:
WAVACITY_DLL_API void SetActiveProject(WavacityProject * project);

#endif
