/**********************************************************************

   Audacity: A Digital Audio Editor

   ExportFFmpegOptions.cpp

   Audacity(R) is copyright (c) 1999-2010 Audacity Team.
   License: GPL v2 or later.  See License.txt.

   LRN

   Vitaly Sverchinsky split from ExportFFmpegDialogs.cpp

**********************************************************************/

#include "ExportFFmpegOptions.h"

#include <wx/listbox.h>
#include <wx/combobox.h>
#include <wx/stattext.h>

#include "ShuttleGui.h"
#include "FFmpegPresets.h"
#include "FFmpegDefines.h"
#include "WavacityMessageBox.h"
#include "HelpSystem.h"

#if wxUSE_ACCESSIBILITY
#include "WindowAccessible.h"
#endif

BEGIN_EVENT_TABLE(ExportFFmpegOptions, wxDialogWrapper)
   EVT_BUTTON(wxID_OK,ExportFFmpegOptions::OnOK)
   EVT_BUTTON(wxID_HELP,ExportFFmpegOptions::OnGetURL)
   EVT_LISTBOX(FEFormatID,ExportFFmpegOptions::OnFormatList)
   EVT_LISTBOX(FECodecID,ExportFFmpegOptions::OnCodecList)
   EVT_BUTTON(FEAllFormatsID,ExportFFmpegOptions::OnAllFormats)
   EVT_BUTTON(FEAllCodecsID,ExportFFmpegOptions::OnAllCodecs)
   EVT_BUTTON(FESavePresetID,ExportFFmpegOptions::OnSavePreset)
   EVT_BUTTON(FELoadPresetID,ExportFFmpegOptions::OnLoadPreset)
   EVT_BUTTON(FEDeletePresetID,ExportFFmpegOptions::OnDeletePreset)
   EVT_BUTTON(FEImportPresetsID,ExportFFmpegOptions::OnImportPresets)
   EVT_BUTTON(FEExportPresetsID,ExportFFmpegOptions::OnExportPresets)
END_EVENT_TABLE()

/// Format-codec compatibility list
/// Must end with NULL entry
CompatibilityEntry ExportFFmpegOptions::CompatibilityList[] =
{
   { wxT("adts"), WAVACITY_AV_CODEC_ID_AAC },

   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_S8 },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_S24BE },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_S32BE },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_MACE3 },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_MACE6 },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_GSM },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_QT },
   { wxT("aiff"), WAVACITY_AV_CODEC_ID_QDM2 },

   { wxT("amr"), WAVACITY_AV_CODEC_ID_AMR_NB },
   { wxT("amr"), WAVACITY_AV_CODEC_ID_AMR_WB },

   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_MS },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_WMAVOICE },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_WAV },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_TRUESPEECH },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_GSM_MS },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   //{ wxT("asf"), WAVACITY_AV_CODEC_ID_MP2 }, Bug 59
   { wxT("asf"), WAVACITY_AV_CODEC_ID_MP3 },
#if LIBAVCODEC_VERSION_MAJOR < 58
   { wxT("asf"), WAVACITY_AV_CODEC_ID_VOXWARE },
#endif
   { wxT("asf"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_WMAV1 },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_WMAPRO },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_CT },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ATRAC3 },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_IMC },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("asf"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("au"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("au"), WAVACITY_AV_CODEC_ID_PCM_S8 },
   { wxT("au"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   { wxT("au"), WAVACITY_AV_CODEC_ID_PCM_ALAW },

   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_MS },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_WMAVOICE },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_WAV },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_TRUESPEECH },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_GSM_MS },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   // { wxT("avi"), WAVACITY_AV_CODEC_ID_MP2 }, //Bug 59
   { wxT("avi"), WAVACITY_AV_CODEC_ID_MP3 },
#if LIBAVCODEC_VERSION_MAJOR < 58
   { wxT("avi"), WAVACITY_AV_CODEC_ID_VOXWARE },
#endif
   { wxT("avi"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_WMAV1 },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_WMAPRO },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_CT },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ATRAC3 },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_IMC },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("avi"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("crc"), WAVACITY_AV_CODEC_ID_NONE },

   { wxT("dv"), WAVACITY_AV_CODEC_ID_PCM_S16LE },

   { wxT("ffm"), WAVACITY_AV_CODEC_ID_NONE },

   { wxT("flv"), WAVACITY_AV_CODEC_ID_MP3 },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_PCM_S8 },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("flv"), WAVACITY_AV_CODEC_ID_NELLYMOSER },

   { wxT("framecrc"), WAVACITY_AV_CODEC_ID_NONE },

   { wxT("gxf"), WAVACITY_AV_CODEC_ID_PCM_S16LE },

   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_MS },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_WMAVOICE },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_WAV },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_TRUESPEECH },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_GSM_MS },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   // { wxT("matroska"), WAVACITY_AV_CODEC_ID_MP2 }, // Bug 59
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_MP3 },
#if LIBAVCODEC_VERSION_MAJOR < 58
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_VOXWARE },
#endif
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_WMAV1 },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_WMAPRO },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_CT },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ATRAC3 },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_IMC },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("matroska"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("mmf"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },

   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S32BE }, //mov
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S24BE },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_S8 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_QT },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_MACE3 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_MACE6 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_MP3 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_AMR_NB },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_AMR_WB },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_GSM },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_ALAC },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_QCELP },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_QDM2 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_DVAUDIO },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("mov"), WAVACITY_AV_CODEC_ID_ALAC },

   { wxT("mp4"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("mp4"), WAVACITY_AV_CODEC_ID_QCELP },
   { wxT("mp4"), WAVACITY_AV_CODEC_ID_MP3 },
   { wxT("mp4"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("psp"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("psp"), WAVACITY_AV_CODEC_ID_QCELP },
   { wxT("psp"), WAVACITY_AV_CODEC_ID_MP3 },
   { wxT("psp"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("ipod"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("ipod"), WAVACITY_AV_CODEC_ID_QCELP },
   { wxT("ipod"), WAVACITY_AV_CODEC_ID_MP3 },
   { wxT("ipod"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("3gp"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("3gp"), WAVACITY_AV_CODEC_ID_AMR_NB },
   { wxT("3gp"), WAVACITY_AV_CODEC_ID_AMR_WB },

   { wxT("3g2"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("3g2"), WAVACITY_AV_CODEC_ID_AMR_NB },
   { wxT("3g2"), WAVACITY_AV_CODEC_ID_AMR_WB },

   { wxT("mp3"), WAVACITY_AV_CODEC_ID_MP3 },

   { wxT("mpeg"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("mpeg"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("mpeg"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   //{ wxT("mpeg"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59

   { wxT("vcd"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("vcd"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("vcd"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   //{ wxT("vcd"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59

   { wxT("vob"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("vob"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("vob"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   //{ wxT("vob"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59

   { wxT("svcd"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("svcd"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("svcd"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   //{ wxT("svcd"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59

   { wxT("dvd"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("dvd"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("dvd"), WAVACITY_AV_CODEC_ID_PCM_S16BE },
   //{ wxT("dvd"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59

   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_MS },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_WMAVOICE },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_WAV },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_TRUESPEECH },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_GSM_MS },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   //{ wxT("nut"), WAVACITY_AV_CODEC_ID_MP2 },// Bug 59
   { wxT("nut"), WAVACITY_AV_CODEC_ID_MP3 },
 #if LIBAVCODEC_VERSION_MAJOR < 58
   { wxT("nut"), WAVACITY_AV_CODEC_ID_VOXWARE },
 #endif
   { wxT("nut"), WAVACITY_AV_CODEC_ID_AAC },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_WMAV1 },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_WMAPRO },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_CT },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ATRAC3 },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_IMC },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_AC3 },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("nut"), WAVACITY_AV_CODEC_ID_VORBIS },

   { wxT("ogg"), WAVACITY_AV_CODEC_ID_VORBIS },
   { wxT("ogg"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("ogg"), WAVACITY_AV_CODEC_ID_OPUS },

   { wxT("ac3"), WAVACITY_AV_CODEC_ID_AC3 },

   { wxT("dts"), WAVACITY_AV_CODEC_ID_DTS },

   { wxT("flac"), WAVACITY_AV_CODEC_ID_FLAC },

   { wxT("RoQ"), WAVACITY_AV_CODEC_ID_ROQ_DPCM },

   { wxT("rm"), WAVACITY_AV_CODEC_ID_AC3 },

   { wxT("swf"), WAVACITY_AV_CODEC_ID_MP3 },

   { wxT("avm2"), WAVACITY_AV_CODEC_ID_MP3 },

   { wxT("voc"), WAVACITY_AV_CODEC_ID_PCM_U8 },

   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_S16LE },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_U8 },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_S24LE },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_S32LE },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_MS },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_ALAW },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_PCM_MULAW },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_WMAVOICE },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_IMA_WAV },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_YAMAHA },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_TRUESPEECH },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_GSM_MS },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_G726 },
   //{ wxT("wav"), WAVACITY_AV_CODEC_ID_MP2 }, Bug 59 - It crashes.
   { wxT("wav"), WAVACITY_AV_CODEC_ID_MP3 },
#if LIBAVCODEC_VERSION_MAJOR < 58
   { wxT("wav"), WAVACITY_AV_CODEC_ID_VOXWARE },
#endif
   { wxT("wav"), WAVACITY_AV_CODEC_ID_AAC },
   // { wxT("wav"), WAVACITY_AV_CODEC_ID_WMAV1 },
   // { wxT("wav"), WAVACITY_AV_CODEC_ID_WMAV2 },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_WMAPRO },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_CT },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ATRAC3 },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_IMC },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_AC3 },
   //{ wxT("wav"), WAVACITY_AV_CODEC_ID_DTS },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_FLAC },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_ADPCM_SWF },
   { wxT("wav"), WAVACITY_AV_CODEC_ID_VORBIS },

   { NULL, WAVACITY_AV_CODEC_ID_NONE }
};

/// AAC profiles
// The FF_PROFILE_* enumeration is defined in the ffmpeg library
// PRL:  I can't find where this preference is used!
ChoiceSetting AACProfiles { wxT("/FileFormats/FFmpegAACProfile"),
   {
      {wxT("1") /*FF_PROFILE_AAC_LOW*/, XO("LC")},
      {wxT("0") /*FF_PROFILE_AAC_MAIN*/, XO("Main")},
      // {wxT("2") /*FF_PROFILE_AAC_SSR*/, XO("SSR")}, //SSR is not supported
      {wxT("3") /*FF_PROFILE_AAC_LTP*/, XO("LTP")},
   },
   0, // "1"
};

/// List of export types
ExposedFormat ExportFFmpegOptions::fmts[] =
{
   {FMT_M4A,   wxT("M4A"),    wxT("m4a"),  wxT("ipod"), 48,  AV_CANMETA,              true,  XO("M4A (AAC) Files (FFmpeg)"),         WAVACITY_AV_CODEC_ID_AAC,    true},
   {FMT_AC3,   wxT("AC3"),    wxT("ac3"),  wxT("ac3"),  7,   AV_VERSION_INT(0,0,0),   false, XO("AC3 Files (FFmpeg)"),               WAVACITY_AV_CODEC_ID_AC3,    true},
   {FMT_AMRNB, wxT("AMRNB"),  wxT("amr"),  wxT("amr"),  1,   AV_VERSION_INT(0,0,0),   false, XO("AMR (narrow band) Files (FFmpeg)"), WAVACITY_AV_CODEC_ID_AMR_NB, true},
   #ifdef SHOW_FFMPEG_OPUS_EXPORT
   {FMT_OPUS,  wxT("OPUS"),   wxT("opus"), wxT("opus"), 255, AV_CANMETA,              true,  XO("Opus (OggOpus) Files (FFmpeg)"),    WAVACITY_AV_CODEC_ID_OPUS,   true},
   #endif
   {FMT_WMA2,  wxT("WMA"),    wxT("wma"),  wxT("asf"),  2,   AV_VERSION_INT(52,53,0), false, XO("WMA (version 2) Files (FFmpeg)"),   WAVACITY_AV_CODEC_ID_WMAV2,  true},
   {FMT_OTHER, wxT("FFMPEG"), wxT(""),     wxT(""),     255, AV_CANMETA,              true,  XO("Custom FFmpeg Export"),             WAVACITY_AV_CODEC_ID_NONE,   true}
};

/// Some controls (parameters they represent) are only applicable to a number
/// of codecs and/or formats.
/// Syntax: first, enable a control for each applicable format-codec combination
/// then disable it for anything else
/// "any" - any format
/// WAVACITY_AV_CODEC_ID_NONE - any codec
/// This list must end with {FALSE,FFmpegExportCtrlID(0),WAVACITY_AV_CODEC_ID_NONE,NULL}
ApplicableFor ExportFFmpegOptions::apptable[] =
{
   {TRUE,FEQualityID,WAVACITY_AV_CODEC_ID_AAC,"any"},
   {TRUE,FEQualityID,WAVACITY_AV_CODEC_ID_MP3,"any"},
   {TRUE,FEQualityID,WAVACITY_AV_CODEC_ID_VORBIS,"any"},
   {FALSE,FEQualityID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FECutoffID,WAVACITY_AV_CODEC_ID_AC3,"any"},
   {TRUE,FECutoffID,WAVACITY_AV_CODEC_ID_AAC,"any"},
   {TRUE,FECutoffID,WAVACITY_AV_CODEC_ID_VORBIS,"any"},
   {FALSE,FECutoffID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEFrameSizeID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEFrameSizeID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEProfileID,WAVACITY_AV_CODEC_ID_AAC,"any"},
   {FALSE,FEProfileID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FECompLevelID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FECompLevelID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEUseLPCID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEUseLPCID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FELPCCoeffsID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FELPCCoeffsID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEMinPredID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEMinPredID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEMaxPredID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEMaxPredID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEPredOrderID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEPredOrderID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEMinPartOrderID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEMinPartOrderID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEMaxPartOrderID,WAVACITY_AV_CODEC_ID_FLAC,"any"},
   {FALSE,FEMaxPartOrderID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"mpeg"},
   {TRUE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"vcd"},
   {TRUE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"vob"},
   {TRUE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"svcd"},
   {TRUE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"dvd"},
   {FALSE,FEMuxRateID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"mpeg"},
   {TRUE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"vcd"},
   {TRUE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"vob"},
   {TRUE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"svcd"},
   {TRUE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"dvd"},
   {FALSE,FEPacketSizeID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"matroska"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"mov"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"3gp"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"mp4"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"psp"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"3g2"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"ipod"},
   {TRUE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"mpegts"},
   {FALSE,FELanguageID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEBitReservoirID,WAVACITY_AV_CODEC_ID_MP3,"any"},
   {TRUE,FEBitReservoirID,WAVACITY_AV_CODEC_ID_WMAV1,"any"},
   {TRUE,FEBitReservoirID,WAVACITY_AV_CODEC_ID_WMAV2,"any"},
   {FALSE,FEBitReservoirID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {TRUE,FEVariableBlockLenID,WAVACITY_AV_CODEC_ID_WMAV1,"any"},
   {TRUE,FEVariableBlockLenID,WAVACITY_AV_CODEC_ID_WMAV2,"any"},
   {FALSE,FEVariableBlockLenID,WAVACITY_AV_CODEC_ID_NONE,"any"},

   {FALSE,FFmpegExportCtrlID(0),WAVACITY_AV_CODEC_ID_NONE,NULL}
};

namespace {

/// Prediction order method - names.
const TranslatableStrings PredictionOrderMethodNames {
   XO("Estimate"),
   XO("2-level"),
   XO("4-level"),
   XO("8-level"),
   XO("Full search"),
   XO("Log search"),
};

}



ExportFFmpegOptions::~ExportFFmpegOptions()
{
}

ExportFFmpegOptions::ExportFFmpegOptions(wxWindow *parent)
:  wxDialogWrapper(parent, wxID_ANY,
            XO("Configure custom FFmpeg options"))
{
   SetName();
   ShuttleGui S(this, eIsCreatingFromPrefs);
   mFFmpeg = FFmpegFunctions::Load();
   //FFmpegLibsInst()->LoadLibs(NULL,true); //Loaded at startup or from Prefs now

   mPresets = std::make_unique<FFmpegPresets>();
   mPresets->GetPresetList(mPresetNames);

   if (mFFmpeg)
   {
      FetchFormatList();
      FetchCodecList();

      PopulateOrExchange(S);

      //Select the format that was selected last time this dialog was closed
      mFormatList->Select(mFormatList->FindString(gPrefs->Read(wxT("/FileFormats/FFmpegFormat"))));
      DoOnFormatList();

      //Select the codec that was selected last time this dialog was closed
      auto codec = mFFmpeg->CreateEncoder(gPrefs->Read(wxT("/FileFormats/FFmpegCodec")).ToUTF8());

      if (codec != nullptr)
         mCodecList->Select(mCodecList->FindString(wxString::FromUTF8(codec->GetName())));

      DoOnCodecList();
   }

}

///
///
void ExportFFmpegOptions::FetchFormatList()
{
   if (!mFFmpeg)
      return;

   for (auto ofmt : mFFmpeg->GetOutputFormats())
   {
      // Any audio-capable format has default audio codec.
      // If it doesn't, then it doesn't supports any audio codecs
      if (ofmt->GetAudioCodec() != WAVACITY_AV_CODEC_ID_NONE)
      {
         mFormatNames.push_back(wxString::FromUTF8(ofmt->GetName()));
         mFormatLongNames.push_back(wxString::Format(wxT("%s - %s"),mFormatNames.back(),wxString::FromUTF8(ofmt->GetLongName())));
      }
   }
   // Show all formats
   mShownFormatNames = mFormatNames;
   mShownFormatLongNames =  mFormatLongNames;
}

///
///
void ExportFFmpegOptions::FetchCodecList()
{
   if (!mFFmpeg)
      return;
   // Enumerate all codecs
   std::unique_ptr<AVCodecWrapper> codec;
   for (auto codec : mFFmpeg->GetCodecs())
   {
      // We're only interested in audio and only in encoders
      if (codec->IsAudio() && mFFmpeg->av_codec_is_encoder(codec->GetWrappedValue()))
      {
         // MP2 Codec is broken.  Don't allow it.
         if( codec->GetId() == mFFmpeg->GetAVCodecID(WAVACITY_AV_CODEC_ID_MP2))
            continue;

         mCodecNames.push_back(wxString::FromUTF8(codec->GetName()));
         mCodecLongNames.push_back(wxString::Format(wxT("%s - %s"),mCodecNames.back(),wxString::FromUTF8(codec->GetLongName())));
      }
   }
   // Show all codecs
   mShownCodecNames = mCodecNames;
   mShownCodecLongNames = mCodecLongNames;
}

///
///
void ExportFFmpegOptions::PopulateOrExchange(ShuttleGui & S)
{
   IntSetting PredictionOrderSetting{ L"/FileFormats/FFmpegPredOrderMethod",
      4 };  // defaults to Full search

   S.StartVerticalLay(1);
   S.StartMultiColumn(1, wxEXPAND);
   {
      S.SetStretchyRow(3);
      S.StartMultiColumn(7, wxEXPAND);
      {
         S.SetStretchyCol(1);
         mPresetCombo = S.Id(FEPresetID).AddCombo(XXO("Preset:"), gPrefs->Read(wxT("/FileFormats/FFmpegPreset"),wxEmptyString), mPresetNames);
         S.Id(FELoadPresetID).AddButton(XXO("Load Preset"));
         S.Id(FESavePresetID).AddButton(XXO("Save Preset"));
         S.Id(FEDeletePresetID).AddButton(XXO("Delete Preset"));
         S.Id(FEImportPresetsID).AddButton(XXO("Import Presets"));
         S.Id(FEExportPresetsID).AddButton(XXO("Export Presets"));
      }
      S.EndMultiColumn();
      S.StartMultiColumn(4, wxALIGN_LEFT);
      {
         S.SetStretchyCol(1);
         S.SetStretchyCol(3);
         S.Id(FEFormatLabelID).AddFixedText(XO("Format:"));
         mFormatName = S.Id(FEFormatNameID).AddVariableText( {} );
         /* i18n-hint: "codec" is short for a "coder-decoder" algorithm */
         S.Id(FECodecLabelID).AddFixedText(XO("Codec:"));
         mCodecName = S.Id(FECodecNameID).AddVariableText( {} );
      }
      S.EndMultiColumn();
      S.AddVariableText(XO(
"Not all formats and codecs are compatible. Nor are all option combinations compatible with all codecs."),
         false);
      S.StartMultiColumn(2, wxEXPAND);
      {
         S.StartMultiColumn(2, wxEXPAND);
         {
            S.SetStretchyRow(1);
            S.Id(FEAllFormatsID).AddButton(XXO("Show All Formats"));
            S.Id(FEAllCodecsID).AddButton(XXO("Show All Codecs"));
            mFormatList = S.Id(FEFormatID).Name(XO("Formats")).
               AddListBox(mFormatNames);
            mFormatList->DeselectAll();
            mCodecList = S.Id(FECodecID).Name(XO("Codecs")).
               AddListBox(mCodecNames);
            mCodecList->DeselectAll();
#if wxUSE_ACCESSIBILITY
            // so that names can be set on standard controls
            safenew WindowAccessible(mFormatList);
            safenew WindowAccessible(mCodecList);
#endif
         }
         S.EndMultiColumn();
         S.StartVerticalLay();
         {
            //S.StartScroller( );
            S.SetBorder( 3 );
            S.StartStatic(XO("General Options"), 0);
            {
               S.StartMultiColumn(8, wxEXPAND);
               {
                  S.Id(FELanguageID)
                     .ToolTip(XO("ISO 639 3-letter language code\nOptional\nempty - automatic"))
                     .TieTextBox(XXO("Language:"), {wxT("/FileFormats/FFmpegLanguage"), wxEmptyString}, 9);

                  S.AddSpace( 20,0 );
                  S.AddVariableText(XO("Bit Reservoir"));
                  S.Id(FEBitReservoirID).TieCheckBox( {}, {wxT("/FileFormats/FFmpegBitReservoir"), true});

                  S.AddSpace( 20,0 );
                  S.AddVariableText(XO("VBL"));
                  S.Id(FEVariableBlockLenID).TieCheckBox( {}, {wxT("/FileFormats/FFmpegVariableBlockLen"), true});
               }
               S.EndMultiColumn();
               S.StartMultiColumn(4, wxALIGN_LEFT);
               {
                  S.Id(FETagID)
                     /* i18n-hint: "codec" is short for a "coder-decoder" algorithm */
                     .ToolTip(XO("Codec tag (FOURCC)\nOptional\nempty - automatic"))
                     .TieTextBox(XXO("Tag:"), {wxT("/FileFormats/FFmpegTag"), wxEmptyString}, 4);

                  S.Id(FEBitrateID)
                     .ToolTip(XO("Bit Rate (bits/second) - influences the resulting file size and quality\nSome codecs may only accept specific values (128k, 192k, 256k etc)\n0 - automatic\nRecommended - 192000"))
                     .TieSpinCtrl(XXO("Bit Rate:"), {wxT("/FileFormats/FFmpegBitRate"), 0}, 1000000, 0);

                  S.Id(FEQualityID)
                     .ToolTip(XO("Overall quality, used differently by different codecs\nRequired for vorbis\n0 - automatic\n-1 - off (use bitrate instead)"))
                     .TieSpinCtrl(XXO("Quality:"), {wxT("/FileFormats/FFmpegQuality"), 0}, 500, -1);

                  S.Id(FESampleRateID)
                     .ToolTip(XO("Sample rate (Hz)\n0 - don't change sample rate"))
                     .TieSpinCtrl(XXO("Sample Rate:"), {wxT("/FileFormats/FFmpegSampleRate"), 0}, 200000, 0);

                  S.Id(FECutoffID)
                     .ToolTip(XO("Audio cutoff bandwidth (Hz)\nOptional\n0 - automatic"))
                     .TieSpinCtrl(XXO("Cutoff:"), {wxT("/FileFormats/FFmpegCutOff"), 0}, 10000000, 0);

                  // PRL:  As commented elsewhere, this preference does nothing
                  S.Id(FEProfileID)
                     .ToolTip(XO("AAC Profile\nLow Complexity - default\nMost players won't play anything other than LC"))
                     .MinSize( { 100, -1 } )
                     .TieChoice(XXO("Profile:"), AACProfiles);
               }
               S.EndMultiColumn();
            }
            S.EndStatic();
            S.StartStatic(XO("FLAC options"),0);
            {
               S.StartMultiColumn(4, wxALIGN_LEFT);
               {
                  S
                     .ToolTip(XO("Compression level\nRequired for FLAC\n-1 - automatic\nmin - 0 (fast encoding, large output file)\nmax - 10 (slow encoding, small output file)"))
                     .Id(FECompLevelID).TieSpinCtrl(XXO("Compression:"), {wxT("/FileFormats/FFmpegCompLevel"), 0}, 10, -1);

                  S.Id(FEFrameSizeID)
                     .ToolTip(XO("Frame size\nOptional\n0 - default\nmin - 16\nmax - 65535"))
                     .TieSpinCtrl(XXO("Frame:"), {wxT("/FileFormats/FFmpegFrameSize"), 0}, 65535, 0);

                  S.Id(FELPCCoeffsID)
                     .ToolTip(XO("LPC coefficients precision\nOptional\n0 - default\nmin - 1\nmax - 15"))
                     .TieSpinCtrl(XXO("LPC"), {wxT("/FileFormats/FFmpegLPCCoefPrec"), 0}, 15, 0);

                  S.Id(FEPredOrderID)
                     .ToolTip(XO("Prediction Order Method\nEstimate - fastest, lower compression\nLog search - slowest, best compression\nFull search - default"))
                     .MinSize( { 100, -1 } )
                     .TieNumberAsChoice(
                        XXO("PdO Method:"),
                        PredictionOrderSetting,
                        PredictionOrderMethodNames
                     );

                  S.Id(FEMinPredID)
                     .ToolTip(XO("Minimal prediction order\nOptional\n-1 - default\nmin - 0\nmax - 32 (with LPC) or 4 (without LPC)"))
                     .TieSpinCtrl(XXO("Min. PdO"), {wxT("/FileFormats/FFmpegMinPredOrder"), -1}, 32, -1);

                  S.Id(FEMaxPredID)
                     .ToolTip(XO("Maximal prediction order\nOptional\n-1 - default\nmin - 0\nmax - 32 (with LPC) or 4 (without LPC)"))
                     .TieSpinCtrl(XXO("Max. PdO"), {wxT("/FileFormats/FFmpegMaxPredOrder"), -1}, 32, -1);

                  S.Id(FEMinPartOrderID)
                     .ToolTip(XO("Minimal partition order\nOptional\n-1 - default\nmin - 0\nmax - 8"))
                     .TieSpinCtrl(XXO("Min. PtO"), {wxT("/FileFormats/FFmpegMinPartOrder"), -1}, 8, -1);

                  S.Id(FEMaxPartOrderID)
                     .ToolTip(XO("Maximal partition order\nOptional\n-1 - default\nmin - 0\nmax - 8"))
                     .TieSpinCtrl(XXO("Max. PtO"), {wxT("/FileFormats/FFmpegMaxPartOrder"), -1}, 8, -1);

                  /* i18n-hint:  Abbreviates "Linear Predictive Coding",
                     but this text needs to be kept very short */
                  S.AddVariableText(XO("Use LPC"));
                  // PRL:  This preference is not used anywhere!
                  S.Id(FEUseLPCID).TieCheckBox( {}, {wxT("/FileFormats/FFmpegUseLPC"), true});
               }
               S.EndMultiColumn();
            }
            S.EndStatic();
            S.StartStatic(XO("MPEG container options"),0);
            {
               S.StartMultiColumn(4, wxALIGN_LEFT);
               {
                  S.Id(FEMuxRateID)
                     .ToolTip(XO("Maximum bit rate of the multiplexed stream\nOptional\n0 - default"))
                     /* i18n-hint: 'mux' is short for multiplexor, a device that selects between several inputs
                       'Mux Rate' is a parameter that has some bearing on compression ratio for MPEG
                       it has a hard to predict effect on the degree of compression */
                     .TieSpinCtrl(XXO("Mux Rate:"), {wxT("/FileFormats/FFmpegMuxRate"), 0}, 10000000, 0);

                  S.Id(FEPacketSizeID)
                     /* i18n-hint: 'Packet Size' is a parameter that has some bearing on compression ratio for MPEG
                       compression.  It measures how big a chunk of audio is compressed in one piece. */
                     .ToolTip(XO("Packet size\nOptional\n0 - default"))
                     /* i18n-hint: 'Packet Size' is a parameter that has some bearing on compression ratio for MPEG
                       compression.  It measures how big a chunk of audio is compressed in one piece. */
                     .TieSpinCtrl(XXO("Packet Size:"), {wxT("/FileFormats/FFmpegPacketSize"), 0}, 10000000, 0);
               }
               S.EndMultiColumn();
            }
            S.EndStatic();
            //S.EndScroller();
            S.SetBorder( 5 );
            S.AddStandardButtons(eOkButton | eCancelButton | eHelpButton );
         }
         S.EndVerticalLay();
      }
      S.EndMultiColumn();
   }
   S.EndMultiColumn();
   S.EndVerticalLay();

   Layout();
   Fit();
   SetMinSize(GetSize());
   Center();

   return;
}

///
///
void ExportFFmpegOptions::FindSelectedFormat(wxString **name, wxString **longname)
{
   // Get current selection
   wxArrayInt selections;
   int n = mFormatList->GetSelections(selections);
   if (n <= 0) return;

   // Get selected format short name
   wxString selfmt = mFormatList->GetString(selections[0]);

   // Find its index
   int nFormat = make_iterator_range( mFormatNames ).index( selfmt );
   if (nFormat == wxNOT_FOUND) return;

   // Return short name and description
   if (name != NULL) *name = &mFormatNames[nFormat];
   if (longname != NULL) *longname = &mFormatLongNames[nFormat];
   return;
}
///
///
void ExportFFmpegOptions::FindSelectedCodec(wxString **name, wxString **longname)
{
   // Get current selection
   wxArrayInt selections;
   int n = mCodecList->GetSelections(selections);
   if (n <= 0) return;

   // Get selected codec short name
   wxString selcdc = mCodecList->GetString(selections[0]);

   // Find its index
   int nCodec = make_iterator_range( mCodecNames ).index( selcdc );
   if (nCodec == wxNOT_FOUND) return;

   // Return short name and description
   if (name != NULL) *name = &mCodecNames[nCodec];
   if (longname != NULL) *longname = &mCodecLongNames[nCodec];
}

///
///
int ExportFFmpegOptions::FetchCompatibleCodecList(const wxChar *fmt, WavacityAVCodecID id)
{
   const auto ffmpegId = mFFmpeg->GetAVCodecID(id);

   // By default assume that id is not in the list
   int index = -1;
   // By default no codecs are compatible (yet)
   mShownCodecNames.clear();
   mShownCodecLongNames.clear();
   // Clear the listbox
   mCodecList->Clear();
   // Zero - format is not found at all
   int found = 0;
   wxString str(fmt);
   for (int i = 0; CompatibilityList[i].fmt != NULL; i++)
   {
      if (str == CompatibilityList[i].fmt)
      {
         // Format is found in the list
         found = 1;
         if (CompatibilityList[i].codec.value == WAVACITY_AV_CODEC_ID_NONE)
         {
            // Format is found in the list and it is compatible with WAVACITY_AV_CODEC_ID_NONE (means that it is compatible to anything)
            found = 2;
            break;
         }
         // Find the codec, that is claimed to be compatible
         std::unique_ptr<AVCodecWrapper> codec = mFFmpeg->CreateEncoder(mFFmpeg->GetAVCodecID(CompatibilityList[i].codec));
         // If it exists, is audio and has encoder
         if (codec != NULL && codec->IsAudio() && mFFmpeg->av_codec_is_encoder(codec->GetWrappedValue()))
         {
            // If it was selected - remember its NEW index
            if ((ffmpegId >= 0) && codec->GetId() == ffmpegId)
               index = mShownCodecNames.size();

            mShownCodecNames.push_back(wxString::FromUTF8(codec->GetName()));
            mShownCodecLongNames.push_back(wxString::Format(wxT("%s - %s"),mShownCodecNames.back(),wxString::FromUTF8(codec->GetLongName())));
         }
      }
   }
   // All codecs are compatible with this format
   if (found == 2)
   {
      std::unique_ptr<AVCodecWrapper> codec;
      for (auto codec : mFFmpeg->GetCodecs())
      {
         if (codec->IsAudio() && mFFmpeg->av_codec_is_encoder(codec->GetWrappedValue()))
         {
            // MP2 is broken.
            if( codec->GetId() == mFFmpeg->GetAVCodecID(WAVACITY_AV_CODEC_ID_MP2) )
               continue;

            if (! make_iterator_range( mShownCodecNames )
               .contains( wxString::FromUTF8(codec->GetName()) ) )
            {
               if ((ffmpegId >= 0) && codec->GetId() == ffmpegId)
                  index = mShownCodecNames.size();

               mShownCodecNames.push_back(wxString::FromUTF8(codec->GetName()));
               mShownCodecLongNames.push_back(wxString::Format(wxT("%s - %s"),mShownCodecNames.back(),wxString::FromUTF8(codec->GetLongName())));
            }
         }
      }
   }
   // Format is not found - find format in libavformat and add its default audio codec
   // This allows us to provide limited support for NEW formats without modifying the compatibility list
   else if (found == 0)
   {
      wxCharBuffer buf = str.ToUTF8();
      auto format = mFFmpeg->GuessOutputFormat(buf, nullptr, nullptr);

      if (format != nullptr)
      {
         auto codec = mFFmpeg->CreateEncoder(format->GetAudioCodec());

         if (
            codec != nullptr && codec->IsAudio() && mFFmpeg->av_codec_is_encoder(codec->GetWrappedValue()))
         {
            if ((ffmpegId >= 0) && codec->GetId() == ffmpegId)
               index = mShownCodecNames.size();

            mShownCodecNames.push_back(wxString::FromUTF8(codec->GetName()));
            mShownCodecLongNames.push_back(wxString::Format(wxT("%s - %s"),mShownCodecNames.back(),wxString::FromUTF8(codec->GetLongName())));
         }
      }
   }
   // Show NEW codec list
   mCodecList->Append(mShownCodecNames);

   return index;
}

///
///
int ExportFFmpegOptions::FetchCompatibleFormatList(
   WavacityAVCodecID id, wxString* selfmt)
{
   int index = -1;
   mShownFormatNames.clear();
   mShownFormatLongNames.clear();
   mFormatList->Clear();

   wxArrayString FromList;
   // Find all formats compatible to this codec in compatibility list
   for (int i = 0; CompatibilityList[i].fmt != NULL; i++)
   {
      if (CompatibilityList[i].codec == id || (CompatibilityList[i].codec.value == WAVACITY_AV_CODEC_ID_NONE) )
      {
         if ((selfmt != NULL) && (*selfmt == CompatibilityList[i].fmt)) index = mShownFormatNames.size();
         FromList.push_back(CompatibilityList[i].fmt);
         mShownFormatNames.push_back(CompatibilityList[i].fmt);
         auto tofmt = mFFmpeg->GuessOutputFormat(
            wxString(CompatibilityList[i].fmt).ToUTF8(), nullptr, nullptr);

         if (tofmt != NULL)
         {
            mShownFormatLongNames.push_back(wxString::Format(
               wxT("%s - %s"), CompatibilityList[i].fmt,
               wxString::FromUTF8(tofmt->GetLongName())));
         }
      }
   }
   bool found = false;
   if (selfmt != NULL)
   {
      for (int i = 0; CompatibilityList[i].fmt != NULL; i++)
      {
         if (*selfmt == CompatibilityList[i].fmt)
         {
            found = true;
            break;
         }
      }
   }
   // Format was in the compatibility list
   if (found)
   {
      // Find all formats which have this codec as default and which are not in the list yet and add them too
      for (auto ofmt  : mFFmpeg->GetOutputFormats())
      {
         if (ofmt->GetAudioCodec() == mFFmpeg->GetAVCodecID(id))
         {
            wxString ofmtname = wxString::FromUTF8(ofmt->GetName());
            found = false;
            for (unsigned int i = 0; i < FromList.size(); i++)
            {
               if (ofmtname == FromList[i])
               {
                  found = true;
                  break;
               }
            }
            if (!found)
            {
               if ((selfmt != NULL) &&
                  (*selfmt == wxString::FromUTF8(ofmt->GetName())))
                  index = mShownFormatNames.size();

               mShownFormatNames.push_back(wxString::FromUTF8(ofmt->GetName()));

               mShownFormatLongNames.push_back(wxString::Format(
                  wxT("%s - %s"), mShownFormatNames.back(),
                  wxString::FromUTF8(ofmt->GetLongName())));
            }
         }
      }
   }
   mFormatList->Append(mShownFormatNames);
   return index;
}

///
///
void ExportFFmpegOptions::OnDeletePreset(wxCommandEvent& WXUNUSED(event))
{
   wxComboBox *preset = dynamic_cast<wxComboBox*>(FindWindowById(FEPresetID,this));
   wxString presetname = preset->GetValue();
   if (presetname.empty())
   {
      WavacityMessageBox( XO("You can't delete a preset without name") );
      return;
   }

   auto query = XO("Delete preset '%s'?").Format( presetname );
   int action = WavacityMessageBox(
      query,
      XO("Confirm Deletion"),
      wxYES_NO | wxCENTRE);
   if (action == wxNO) return;

   mPresets->DeletePreset(presetname);
   long index = preset->FindString(presetname);
   preset->SetValue(wxEmptyString);
   preset->Delete(index);
   mPresetNames.erase(
      std::find( mPresetNames.begin(), mPresetNames.end(), presetname )
   );
}

///
///
void ExportFFmpegOptions::OnSavePreset(wxCommandEvent& WXUNUSED(event))
{  const bool kCheckForOverwrite = true;
   SavePreset(kCheckForOverwrite);
}

// Return false if failed to save.
bool ExportFFmpegOptions::SavePreset(bool bCheckForOverwrite)
{
   wxComboBox *preset = dynamic_cast<wxComboBox*>(FindWindowById(FEPresetID,this));
   wxString name = preset->GetValue();
   if (name.empty())
   {
      WavacityMessageBox( XO("You can't save a preset without a name") );
      return false;
   }
   if( bCheckForOverwrite && !mPresets->OverwriteIsOk(name))
      return false;
   if( !mPresets->SavePreset(this,name) )
      return false;
   int index = mPresetNames.Index(name,false);
   if (index == -1)
   {
      mPresetNames.push_back(name);
      mPresetCombo->Clear();
      mPresetCombo->Append(mPresetNames);
      mPresetCombo->Select(mPresetNames.Index(name,false));
   }
   return true;
}

///
///
void ExportFFmpegOptions::OnLoadPreset(wxCommandEvent& WXUNUSED(event))
{
   wxComboBox *preset = dynamic_cast<wxComboBox*>(FindWindowById(FEPresetID,this));
   wxString presetname = preset->GetValue();

   mShownFormatNames = mFormatNames;
   mShownFormatLongNames = mFormatLongNames;
   mFormatList->Clear();
   mFormatList->Append(mFormatNames);

   mShownCodecNames = mCodecNames;
   mShownCodecLongNames = mCodecLongNames;
   mCodecList->Clear();
   mCodecList->Append(mCodecNames);

   mPresets->LoadPreset(this,presetname);

   DoOnFormatList();
   DoOnCodecList();
}

static const FileNames::FileTypes &FileTypes()
{
   static const FileNames::FileTypes result{
      FileNames::XMLFiles, FileNames::AllFiles };
   return result;
};

///
///
void ExportFFmpegOptions::OnImportPresets(wxCommandEvent& WXUNUSED(event))
{
   wxString path;
   FileDialogWrapper dlg(this,
      XO("Select xml file with presets to import"),
      gPrefs->Read(wxT("/FileFormats/FFmpegPresetDir")),
      wxEmptyString,
      FileTypes(),
      wxFD_OPEN);
   if (dlg.ShowModal() == wxID_CANCEL) return;
   path = dlg.GetPath();
   mPresets->ImportPresets(path);
   mPresets->GetPresetList(mPresetNames);
   mPresetCombo->Clear();
   mPresetCombo->Append(mPresetNames);
}

///
///
void ExportFFmpegOptions::OnExportPresets(wxCommandEvent& WXUNUSED(event))
{
   const bool kCheckForOverwrite = true;
   // Bug 1180 save any pending preset before exporting the lot.
   // If saving fails, don't try to export.
   if( !SavePreset(!kCheckForOverwrite) )
      return;

   wxArrayString presets;
   mPresets->GetPresetList( presets);
   if( presets.Count() < 1)
   {
      WavacityMessageBox( XO("No presets to export") );
      return;
   }

   wxString path;
   FileDialogWrapper dlg(this,
      XO("Select xml file to export presets into"),
      gPrefs->Read(wxT("/FileFormats/FFmpegPresetDir")),
      wxEmptyString,
      FileTypes(),
      wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
   if (dlg.ShowModal() == wxID_CANCEL) return;
   path = dlg.GetPath();
   mPresets->ExportPresets(path);
}

///
///
void ExportFFmpegOptions::OnAllFormats(wxCommandEvent& WXUNUSED(event))
{
   mShownFormatNames = mFormatNames;
   mShownFormatLongNames = mFormatLongNames;
   mFormatList->Clear();
   mFormatList->Append(mFormatNames);
}

///
///
void ExportFFmpegOptions::OnAllCodecs(wxCommandEvent& WXUNUSED(event))
{
   mShownCodecNames = mCodecNames;
   mShownCodecLongNames = mCodecLongNames;
   mCodecList->Clear();
   mCodecList->Append(mCodecNames);
}

/// ReportIfBadCombination will trap
/// bad combinations of format and codec and report
/// using a message box.
/// We may later extend it to catch bad parameters too.
/// @return true iff a bad combination was reported
/// At the moment we don't trap unrecognised format
/// or codec.  (We do not expect them to happen ever).
bool ExportFFmpegOptions::ReportIfBadCombination()
{
   wxString *selcdc = nullptr;
   wxString* selcdclong = nullptr;

   FindSelectedCodec(&selcdc, &selcdclong);

   if (selcdc == nullptr)
      return false; // unrecognised codec. Treated as OK

   auto cdc = mFFmpeg->CreateEncoder(selcdc->ToUTF8());

   if (cdc == nullptr)
      return false; // unrecognised codec. Treated as OK

   wxString* selfmt = nullptr;
   wxString* selfmtlong = nullptr;

   FindSelectedFormat(&selfmt, &selfmtlong);

   if (selfmt == nullptr)
      return false; // unrecognised format; Treated as OK

   // This is intended to test for illegal combinations.
   // However, the list updating now seems to be working correctly
   // making it impossible to select illegal combinations
   bool bFound = false;
   for (int i = 0; CompatibilityList[i].fmt != NULL; i++)
   {
      if (*selfmt == CompatibilityList[i].fmt)
      {
         if (CompatibilityList[i].codec == mFFmpeg->GetWavacityCodecID(cdc->GetId()) || (CompatibilityList[i].codec == WAVACITY_AV_CODEC_ID_NONE) ){
            bFound = true;
            break;
         }
      }
   }

   // We can put extra code in here, to disallow combinations
   // We could also test for illegal parameters, and deliver
   // custom error messages in that case.
   // The below would make AAC codec disallowed.
   //if( cdc->id == WAVACITY_AV_CODEC_ID_AAC)
   //   bFound = false;

   // Valid combination was found, so no reporting.
   if( bFound )
      return false;

   WavacityMessageBox(
      /* i18n-hint: "codec" is short for a "coder-decoder" algorithm */
      XO("Format %s is not compatible with codec %s.")
         .Format( *selfmt, *selcdc ),
      /* i18n-hint: "codec" is short for a "coder-decoder" algorithm */
      XO("Incompatible format and codec"));

   return true;
}



void ExportFFmpegOptions::EnableDisableControls(AVCodecWrapper *cdc, wxString *selfmt)
{
   int handled = -1;
   for (int i = 0; apptable[i].control != 0; i++)
   {
      if (apptable[i].control != handled)
      {
         bool codec = false;
         bool format = false;
         if (apptable[i].codec == WAVACITY_AV_CODEC_ID_NONE)
         {
            codec = true;
         }
         else if (
            cdc != NULL &&
            apptable[i].codec == mFFmpeg->GetWavacityCodecID(cdc->GetId()))
         {
            codec = true;
         }

         if (wxString::FromUTF8(apptable[i].format) == wxT("any")) format = true;
         else if (selfmt != NULL &&
            *selfmt == wxString::FromUTF8(apptable[i].format)) format = true;
         if (codec && format)
         {
            handled = apptable[i].control;
            wxWindow *item = FindWindowById(apptable[i].control,this);
            if (item != NULL) item->Enable(apptable[i].enable);
         }
      }
   }
}

void ExportFFmpegOptions::DoOnFormatList()
{
   wxString *selfmt = NULL;
   wxString *selfmtlong = NULL;
   FindSelectedFormat(&selfmt, &selfmtlong);
   if (selfmt == NULL)
   {
      return;
   }

   wxString *selcdc = NULL;
   wxString *selcdclong = NULL;
   FindSelectedCodec(&selcdc, &selcdclong);

   auto fmt = mFFmpeg->GuessOutputFormat(selfmt->ToUTF8(),NULL,NULL);
   if (fmt == NULL)
   {
      //This shouldn't really happen
      mFormatName->SetLabel(wxString(_("Failed to guess format")));
      return;
   }
   mFormatName->SetLabel(wxString::Format(wxT("%s"), *selfmtlong));

   WavacityAVCodecID selcdcid = WAVACITY_AV_CODEC_ID_NONE;

   if (selcdc != nullptr)
   {
      auto cdc = mFFmpeg->CreateEncoder(selcdc->ToUTF8());

      if (cdc != nullptr)
      {
         selcdcid = mFFmpeg->GetWavacityCodecID(cdc->GetId());
      }
   }
   int newselcdc =
      FetchCompatibleCodecList(*selfmt, selcdcid);

   if (newselcdc >= 0) mCodecList->Select(newselcdc);

   std::unique_ptr<AVCodecWrapper> cdc;

   if (selcdc != nullptr)
      cdc = mFFmpeg->CreateEncoder(selcdc->ToUTF8());

   EnableDisableControls(cdc.get(), selfmt);
   Layout();
   Fit();
   return;
}

void ExportFFmpegOptions::DoOnCodecList()
{
   wxString *selcdc = nullptr;
   wxString* selcdclong = nullptr;

   FindSelectedCodec(&selcdc, &selcdclong);

   if (selcdc == nullptr)
   {
      return;
   }

   wxString* selfmt = nullptr;
   wxString* selfmtlong = nullptr;

   FindSelectedFormat(&selfmt, &selfmtlong);

   auto cdc = mFFmpeg->CreateEncoder(selcdc->ToUTF8());
   if (cdc == nullptr)
   {
      //This shouldn't really happen
      /* i18n-hint: "codec" is short for a "coder-decoder" algorithm */
      mCodecName->SetLabel(wxString(_("Failed to find the codec")));
      return;
   }

   mCodecName->SetLabel(wxString::Format(wxT("[%d] %s"), (int) mFFmpeg->GetWavacityCodecID(cdc->GetId()).value, *selcdclong));

   if (selfmt != nullptr)
   {
      auto fmt = mFFmpeg->GuessOutputFormat(selfmt->ToUTF8(), nullptr, nullptr);
      if (fmt == nullptr)
      {
         selfmt = nullptr;
         selfmtlong = nullptr;
      }
   }

   int newselfmt = FetchCompatibleFormatList(
      mFFmpeg->GetWavacityCodecID(cdc->GetId()), selfmt);

   if (newselfmt >= 0)
      mFormatList->Select(newselfmt);

   EnableDisableControls(cdc.get(), selfmt);
   Layout();
   Fit();
   return;
}

///
///
void ExportFFmpegOptions::OnFormatList(wxCommandEvent& WXUNUSED(event))
{
   DoOnFormatList();
}

///
///
void ExportFFmpegOptions::OnCodecList(wxCommandEvent& WXUNUSED(event))
{
   DoOnCodecList();
}


///
///
void ExportFFmpegOptions::OnOK(wxCommandEvent& WXUNUSED(event))
{
   if( ReportIfBadCombination() )
      return;

   int selcdc = mCodecList->GetSelection();
   int selfmt = mFormatList->GetSelection();
   if (selcdc > -1) gPrefs->Write(wxT("/FileFormats/FFmpegCodec"),mCodecList->GetString(selcdc));
   if (selfmt > -1) gPrefs->Write(wxT("/FileFormats/FFmpegFormat"),mFormatList->GetString(selfmt));
   gPrefs->Flush();

   ShuttleGui S(this, eIsSavingToPrefs);
   PopulateOrExchange(S);

   gPrefs->Flush();

   EndModal(wxID_OK);

   return;
}

void ExportFFmpegOptions::OnGetURL(wxCommandEvent & WXUNUSED(event))
{
   HelpSystem::ShowHelp(this, L"Custom_FFmpeg_Export_Options");
}

