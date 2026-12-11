/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  CloudProjectOpenUtils.h

  Dmitry Vedenko

**********************************************************************/
#pragma once

#include <functional>
#include <string_view>

class WavacityProject;

enum class AudiocomTrace;

namespace audacity::cloud::audiocom::sync
{
WavacityProject* GetPotentialTarget();
WavacityProject* GetOpenedProject(std::string_view projectId);

WavacityProject* OpenProjectFromCloud(
   WavacityProject* potentialTarget, std::string_view projectId,
   std::string_view snapshotId, bool forceNew);

bool SyncCloudProject(
   WavacityProject& project, std::string_view path, AudiocomTrace,
   bool force = false);

bool HandleProjectLink(std::string_view link);

void ReopenProject(WavacityProject& project);
} // namespace audacity::cloud::audiocom::sync
