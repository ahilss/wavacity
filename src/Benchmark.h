/**********************************************************************

  Audacity: A Digital Audio Editor

  Benchmark.h

  Dominic Mazzoni

**********************************************************************/

#ifndef __WAVACITY_BENCHMARK__
#define __WAVACITY_BENCHMARK__

class wxWindow;
class WavacityProject;

WAVACITY_DLL_API
void RunBenchmark( wxWindow *parent, WavacityProject &project );

#endif // define __WAVACITY_BENCHMARK__
