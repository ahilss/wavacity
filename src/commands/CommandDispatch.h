/**********************************************************************

  Audacity: A Digital Audio Editor

  @file CommandDispatch.h
  @brief Interpret text as a command or effect name

  Paul Licameli split from BatchCommands.h

**********************************************************************/

#ifndef __WAVACITY_COMMAND_DISPATCH
#define __WAVACITY_COMMAND_DISPATCH

#include "CommandFlag.h"
#include "Identifier.h" // for CommandID

class CommandContext;

using PluginID = wxString;

namespace CommandDispatch {
WAVACITY_DLL_API bool HandleTextualCommand(
   const CommandID & Str,
   const CommandContext & context, CommandFlag flags, bool alwaysEnabled);

WAVACITY_DLL_API bool DoWavacityCommand(
   const PluginID & ID, const CommandContext & context, unsigned flags );

WAVACITY_DLL_API void OnWavacityCommand(const CommandContext & ctx);
}

#endif
