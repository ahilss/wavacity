/**********************************************************************

Audacity: A Digital Audio Editor

CommonTrackPanelCell.cpp

Paul Licameli split from TrackPanel.cpp

**********************************************************************/

#include "CommonTrackPanelCell.h"

#include <optional>
#include <wx/app.h>
#include <wx/cursor.h>
#include <wx/event.h>
#include <wx/menu.h>

#include "../../widgets/BasicMenu.h"
#include "BasicUI.h"
#include "CommandContext.h"
#include "CommandManager.h"
#include "Project.h"
#include "../../HitTestResult.h"
#include "../../RefreshCode.h"
#include "../../TrackPanelMouseEvent.h"
#include "Track.h"
#include "ViewInfo.h"
#include "wxWidgetsWindowPlacement.h"

#ifdef __WXWASM__
extern wxMenu *wxCurrentPopupMenu;
#endif

CommonTrackPanelCell::~CommonTrackPanelCell()
{
}

HitTestPreview CommonTrackPanelCell::DefaultPreview
(const TrackPanelMouseState &, const WavacityProject *)
{
   static wxCursor defaultCursor{ wxCURSOR_ARROW };
   return { {}, &defaultCursor, {} };
}

auto CommonTrackPanelCell::GetMenuItems(
   const wxRect&, const wxPoint *, WavacityProject * )
      -> std::vector<MenuItem>
{
   return {};
}

unsigned CommonTrackPanelCell::DoContextMenu( const wxRect &rect,
   wxWindow *pParent, const wxPoint *pPoint, WavacityProject *const pProject)
{
   auto items = GetMenuItems(rect, pPoint, pProject);
   if (items.empty())
      return RefreshCode::RefreshNone;

   auto &commandManager = CommandManager::Get(*pProject);
   commandManager.UpdateMenus();

   std::optional<SelectedRegion> region;
   BasicUI::Point point;

   if (pPoint) {
      const auto time =
         ViewInfo::Get(*pProject).PositionToTime(pPoint->x, rect.x);
      region.emplace(time, time);
      point = { pPoint->x, pPoint->y };
   }

   const auto track = FindTrack();
   const auto flags = commandManager.GetUpdateFlags();
   auto menu = std::make_shared<wxMenu>();
   int id = 1;

   for (const auto &item : items) {
      const auto &commandID = item.symbol.Internal();

      if (commandID.empty()) {
         menu->AppendSeparator();
      }
      else {
         const auto label =
            commandManager.FormatLabelForMenu(commandID, &item.symbol.Msgid());
         menu->Append(id, label);
         const bool enabled =
            item.enabled &&
            (item.action || commandManager.GetEnabled(commandID));
         menu->Enable(id, enabled);
      }

      ++id;
   }

   menu->Bind(wxEVT_COMMAND_MENU_SELECTED,
      [items = std::move(items), weakProject = pProject->weak_from_this(),
       weakTrack = std::weak_ptr<Track>{track}, hasTrack = bool(track),
       region, flags](wxCommandEvent &event) mutable {
         const auto project = weakProject.lock();
         const auto index = event.GetId() - 1;

         if (project && index >= 0 && static_cast<size_t>(index) < items.size()) {
            const auto target = TrackList::Get(*project).Lock(weakTrack);

            if (target || !hasTrack) {
               CommandContext context{ *project };
               context.temporarySelection.pSelectedRegion =
                  region ? &*region : nullptr;
               context.temporarySelection.pTrack = target.get();
               const auto &item = items[index];

               if (item.action)
                  item.action(context);
               else
                  CommandManager::Get(*project).HandleTextualCommand(
                     item.symbol.Internal(), context, flags, false);
            }
         }
      });

#ifdef __WXWASM__
   pParent->PopupMenu(menu.get(), { point.x, point.y }, [menu](bool) {
      wxTheApp->CallAfter([menu] {
         if (wxCurrentPopupMenu == menu.get())
            wxCurrentPopupMenu = nullptr;
      });
   });
#else
   BasicMenu::Handle{ menu.get() }.Popup(
      wxWidgetsWindowPlacement{ pParent }, point);
#endif

   return RefreshCode::RefreshNone;
}

unsigned CommonTrackPanelCell::HandleWheelRotation
(const TrackPanelMouseEvent &evt, WavacityProject *pProject)
{
   auto &hook = MouseWheelHook::Get();
   return hook ? hook( evt, pProject ) : RefreshCode::Cancelled;
}

CommonTrackCell::CommonTrackCell(const std::shared_ptr<Track> &parent)
   : mwTrack{ parent }
{
}

CommonTrackCell::~CommonTrackCell() = default;

void CommonTrackCell::Reparent(const std::shared_ptr<Track> &parent)
{
   mwTrack = parent;
}

std::shared_ptr<Track> CommonTrackCell::DoFindTrack()
{
   return mwTrack.lock();
}

CommonChannelCell::CommonChannelCell(const std::shared_ptr<Channel> &parent)
   : mwChannel{ parent }
{
}

CommonChannelCell::~CommonChannelCell() = default;

void CommonChannelCell::Reparent(
   const std::shared_ptr<Track> &parent, size_t iChannel)
{
   mwChannel = parent->NthChannel(iChannel);
}

std::shared_ptr<Track> CommonChannelCell::DoFindTrack()
{
   Track *pTrack{};
   if (const auto pChannel = mwChannel.lock())
      pTrack = dynamic_cast<Track *>(&pChannel->GetChannelGroup());
   return pTrack ? pTrack->SharedPointer() : nullptr;
}

std::shared_ptr<Channel> CommonChannelCell::DoFindChannel()
{
   return mwChannel.lock();
}

std::shared_ptr<const Channel> CommonChannelCell::DoFindChannel() const
{
   return const_cast<CommonChannelCell*>(this)->FindChannel();
}
