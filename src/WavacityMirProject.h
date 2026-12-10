/*  SPDX-License-Identifier: GPL-2.0-or-later */
/*!********************************************************************

  Audacity: A Digital Audio Editor

  WavacityMirProject.h

  Matthieu Hodgkinson

**********************************************************************/
#pragma once

#include "MirProjectInterface.h"
#include <memory>

class WavacityProject;

class WavacityMirProject final : public MIR::ProjectInterface,
   public std::enable_shared_from_this<WavacityMirProject>
{
public:
   explicit WavacityMirProject(WavacityProject& project);
   ~WavacityMirProject() override;

   bool ViewIsBeatsAndMeasures() const override;

   void ReconfigureMusicGrid(
      double newTempo,
      std::optional<MIR::TimeSignature> timeSignature) override;

   double GetTempo() const override;

   void RequestReconfiguration(
      double newTempo,
      bool isSingleFileImport,
      std::function<void(bool)> respond) override;

   void OnClipsSynchronized() override;

private:
   enum class ModificationType
   {
      Automatic,
      Manual,
   };

   WavacityProject& mProject;
   const double mProjectTempo;
   const bool mImportedOnEmptyProject;
   std::optional<ModificationType> mMostSignificantModification;
   bool mProjectWasModified = false;
};
