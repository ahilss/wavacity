/*!********************************************************************

  Audacity: A Digital Audio Editor

  @file ProjectWindows.cpp

  Paul Licameli split from Project.cpp

**********************************************************************/

#include "ProjectWindows.h"
#include "Project.h"

#include <wx/frame.h>

namespace {
struct ProjectWindows final : ClientData::Base
{
   static ProjectWindows &Get( WavacityProject &project );
   static const ProjectWindows &Get( const WavacityProject &project );
   explicit ProjectWindows(WavacityProject &project)
      : mAttachedWindows{project}
   {}

   wxWeakRef< wxWindow > mPanel{};
   wxWeakRef< wxFrame > mFrame{};

   AttachedWindows mAttachedWindows;
};

const WavacityProject::AttachedObjects::RegisteredFactory key{
   [](WavacityProject &project) {
      return std::make_unique<ProjectWindows>(project);
   }
};

ProjectWindows &ProjectWindows::Get( WavacityProject &project )
{
   return project.AttachedObjects::Get< ProjectWindows >( key );
}

const ProjectWindows &ProjectWindows::Get( const WavacityProject &project )
{
   return Get( const_cast< WavacityProject & >( project ) );
}
}

WAVACITY_DLL_API wxWindow &GetProjectPanel( WavacityProject &project )
{
   auto ptr = ProjectWindows::Get(project).mPanel;
   if ( !ptr )
      THROW_INCONSISTENCY_EXCEPTION;
   return *ptr;
}

WAVACITY_DLL_API const wxWindow &GetProjectPanel(
   const WavacityProject &project )
{
   auto ptr = ProjectWindows::Get(project).mPanel;
   if ( !ptr )
      THROW_INCONSISTENCY_EXCEPTION;
   return *ptr;
}

WAVACITY_DLL_API void SetProjectPanel(
   WavacityProject &project, wxWindow &panel )
{
   ProjectWindows::Get(project).mPanel = &panel;
}

WAVACITY_DLL_API wxFrame &GetProjectFrame( WavacityProject &project )
{
   auto ptr = ProjectWindows::Get(project).mFrame;
   if ( !ptr )
      THROW_INCONSISTENCY_EXCEPTION;
   return *ptr;
}

WAVACITY_DLL_API const wxFrame &GetProjectFrame( const WavacityProject &project )
{
   auto ptr = ProjectWindows::Get(project).mFrame;
   if ( !ptr )
      THROW_INCONSISTENCY_EXCEPTION;
   return *ptr;
}

wxFrame *FindProjectFrame( WavacityProject *project ) {
   if (!project)
      return nullptr;
   return ProjectWindows::Get(*project).mFrame;
}

const wxFrame *FindProjectFrame( const WavacityProject *project ) {
   if (!project)
      return nullptr;
   return ProjectWindows::Get(*project).mFrame;
}

void SetProjectFrame(WavacityProject &project, wxFrame &frame )
{
   ProjectWindows::Get(project).mFrame = &frame;
}

WAVACITY_DLL_API AttachedWindows &GetAttachedWindows(WavacityProject &project)
{
   return ProjectWindows::Get(project).mAttachedWindows;
}
