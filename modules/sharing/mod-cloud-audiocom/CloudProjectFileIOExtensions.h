/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  CloudProjectFileIOExtensions.cpp

  Dmitry Vedenko

**********************************************************************/

#pragma once

#include <functional>

#include "sync/ProjectUploadOperation.h"

#include "GlobalVariable.h"

class WavacityProject;

namespace audacity::cloud::audiocom::sync
{

struct OnCloseHook : GlobalHook<OnCloseHook, bool(WavacityProject&)>
{
};

struct CreateSnapshotResponse;
using CreateSnapshotCallback = std::function<void(const CreateSnapshotResponse&)>;

void SaveToCloud(
   WavacityProject& project, UploadMode mode,
   CreateSnapshotCallback snapshotCallback = {});

bool ResaveLocally(WavacityProject& project);
} // namespace audacity::cloud::audiocom::sync
