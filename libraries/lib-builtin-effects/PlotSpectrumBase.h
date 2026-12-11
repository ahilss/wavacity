/**********************************************************************

  Audacity: A Digital Audio Editor

  PlotSpectrumBase.h

  Dominic Mazzoni
  Matthieu Hodgkinson split from FreqWindow.h

**********************************************************************/
#pragma once

#include "MemoryX.h"
#include "SpectrumAnalyst.h"
#include <memory>

class WavacityProject;

class BUILTIN_EFFECTS_API PlotSpectrumBase
{
public:
   PlotSpectrumBase(WavacityProject& project);

protected:
   bool GetAudio();

   WavacityProject* mProject;
   std::unique_ptr<SpectrumAnalyst> mAnalyst;

   bool mDrawGrid;
   int mSize;
   SpectrumAnalyst::Algorithm mAlg;
   int mFunc;
   int mAxis;
   int dBRange;
   double mRate;
   size_t mDataLen;
   ArrayOf<float> mData;
   size_t mWindowSize;
};
