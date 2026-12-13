# touch WavacityApp.cpp && time make -j4

TOOLS_ROOT=../../tools

WAVACITY_ROOT=$(abspath ../../..)
EMSCRIPTEN_VERSION := $(shell cat $(TOOLS_ROOT)/emscripten-version.txt)
WAVACITY_OUT ?= $(WAVACITY_ROOT)/build/emscripten/out/$(EMSCRIPTEN_VERSION)
WAVACITY_BUILD=$(WAVACITY_OUT)/build/wavacity/$(BUILD_SUBDIR)
OUTBASE ?= $(WAVACITY_OUT)/browser

include $(TOOLS_ROOT)/common.mk
include $(TOOLS_ROOT)/wxwasm.mk
-include $(WAVACITY_BUILD)/wasm-libraries.mk
-include $(WAVACITY_BUILD)/wasm-modules.mk

TARGET=wavacity

ENGINE_OBJECT_DIR=$(WAVACITY_BUILD)/src/CMakeFiles/Wavacity.dir
LABEL_OBJECT_DIR=$(WAVACITY_BUILD)/libraries/lib-label-track/CMakeFiles/lib-label-track.dir
APP_OBJECT=$(ENGINE_OBJECT_DIR)/WavacityApp.cpp.o \
  $(ENGINE_OBJECT_DIR)/effects/LegacyCompressor.cpp.o \
  $(ENGINE_OBJECT_DIR)/effects/nyquist/Nyquist.cpp.o \
  $(ENGINE_OBJECT_DIR)/effects/Limiter.cpp.o \
  $(ENGINE_OBJECT_DIR)/export/ExportAudioDialog.cpp.o \
  $(ENGINE_OBJECT_DIR)/MouseWheelHandler.cpp.o \
  $(ENGINE_OBJECT_DIR)/ProjectTempoListener.cpp.o \
  $(ENGINE_OBJECT_DIR)/ExportLabelTrack.cpp.o \
  $(LABEL_OBJECT_DIR)/LabelTrackEditing.cpp.o \
  $(ENGINE_OBJECT_DIR)/TimeTrackEditing.cpp.o
FORMAT_OBJECT_DIR=$(WAVACITY_BUILD)/libraries/lib-numeric-formats/CMakeFiles/lib-numeric-formats.dir
# Beat format registration reads the converter types during initialization.
FORMAT_OBJECTS=$(addprefix $(FORMAT_OBJECT_DIR)/, NumericConverterType.cpp.o \
  formatters/BeatsNumericConverterFormatter.cpp.o)
SNAP_OBJECT_DIR=$(WAVACITY_BUILD)/libraries/lib-snapping/CMakeFiles/lib-snapping.dir/details
SNAP_OBJECTS=$(addprefix $(SNAP_OBJECT_DIR)/, BeatsSnapFunctions.cpp.o \
  FrameSnapFunctions.cpp.o TimeSnapFunctions.cpp.o)
# Each theme registers itself during static initialization.
THEME_OBJECT_DIR=$(WAVACITY_BUILD)/libraries/lib-theme-resources/CMakeFiles/lib-theme-resources.dir
THEME_OBJECTS=$(addprefix $(THEME_OBJECT_DIR)/, \
  ClassicThemeAsCeeCode.cpp.o DarkThemeAsCeeCode.cpp.o \
  HighContrastThemeAsCeeCode.cpp.o LightThemeAsCeeCode.cpp.o)

EXPORTS='[ \
"_main", \
"_malloc", \
"_emscripten_stack_set_limits", \
"_ProcessEvents", \
"_GetSampleBuffer", \
"_AudioCallback", \
"_OpenFileCallback", \
"_ShowJavascriptError" \
]'

PTHREAD_FLAGS=-pthread

EXTRA_INC_PATHS=-I$(WAVACITY_ROOT)/include -I$(WAVACITY_ROOT)/src -I$(WAVACITY_BUILD)/src/private
CXXFLAGS=$(WX_CXXFLAGS) -fexceptions

WAVACITY_LIBS= \
avcodec \
avformat \
avutil \
expat \
flac \
flac++ \
id3tag \
libnyquist \
mpg123 \
mp3lame \
opusfile \
opus \
ogg \
portaudio \
sndfile \
soundtouch \
soxr \
sqlite \
vorbis \
vorbisenc \
vorbisfile \
uuid \
wavpack \
Wavacity

LIBS=$(WAVACITY_LIBS)
RUNTIME_EXPORTS=ccall,cwrap,stackRestore,HEAP8,HEAP32,HEAPU8,stringToUTF8
LDFLAGS=$(PTHREAD_FLAGS) $(WX_LDFLAGS) -s INITIAL_MEMORY=512MB \
  -s STACK_SIZE=5MB -s DEFAULT_PTHREAD_STACK_SIZE=2MB \
  -s EXCEPTION_STACK_TRACES=1 \
  -s EXPORTED_FUNCTIONS=$(EXPORTS) \
  -s EXPORTED_RUNTIME_METHODS=$(RUNTIME_EXPORTS) \
  -Wl,--no-check-features -fexceptions

EFFECT_MENU_GROUPS=$(WAVACITY_ROOT)/resources/EffectsMenuDefaults.xml
UPSTREAM_NYQUIST_PLUGINS= \
  legacy-limiter.ny \
  ShelfFilter.ny \
  SpectralEditMulti.ny \
  SpectralEditParametricEQ.ny \
  SpectralEditShelves.ny \
  vocoder.ny
UPSTREAM_NYQUIST_FILES=$(addprefix $(WAVACITY_ROOT)/plug-ins/,$(UPSTREAM_NYQUIST_PLUGINS))
LDFLAGS += --preload-file $(EFFECT_MENU_GROUPS)@res/EffectsMenuDefaults.xml
LDFLAGS += $(foreach plugin,$(UPSTREAM_NYQUIST_FILES),--preload-file $(plugin)@share/wavacity/plug-ins/$(notdir $(plugin)))

JS_SOURCES=wx.js js/audio.js

ASSETS= \
privacy.html \
support.html \
wavacity.html \
favicon.ico \
css/wavacity.css \
fonts/OpenSans-Light.ttf \
fonts/OpenSans-Regular.ttf \
fonts/OpenSans-SemiBold.ttf \
fonts/OpenSans-Bold.ttf \
images/screenshot.png \
images/loading-screenshot.jpg \
js/gtag.js \
js/crash.js \
js/amplitude-8.1.0-min.js

FILES= \
Drake_Stafford.ogg \
locale/de/LC_MESSAGES/wavacity.mo \
locale/de/LC_MESSAGES/wxstd-3.1.mo \
locale/es/LC_MESSAGES/wavacity.mo \
locale/es/LC_MESSAGES/wxstd-3.1.mo \
locale/fr/LC_MESSAGES/wavacity.mo \
locale/fr/LC_MESSAGES/wxstd-3.1.mo \
locale/it/LC_MESSAGES/wavacity.mo \
locale/it/LC_MESSAGES/wxstd-3.1.mo \
locale/ja/LC_MESSAGES/wavacity.mo \
locale/ja/LC_MESSAGES/wxstd-3.1.mo \
locale/nl/LC_MESSAGES/wavacity.mo \
locale/nl/LC_MESSAGES/wxstd-3.1.mo \
locale/pl/LC_MESSAGES/wavacity.mo \
locale/pl/LC_MESSAGES/wxstd-3.1.mo \
locale/pt/LC_MESSAGES/wavacity.mo \
locale/ru/LC_MESSAGES/wavacity.mo \
locale/ru/LC_MESSAGES/wxstd-3.1.mo \
locale/zh/LC_MESSAGES/wavacity.mo \
locale/zh/LC_MESSAGES/wxstd-3.1.mo \
share/wavacity/plug-ins/delay.ny \
share/wavacity/plug-ins/notch.ny \
share/wavacity/plug-ins/crossfadeclips.ny \
share/wavacity/plug-ins/spectral-delete.ny \
share/wavacity/plug-ins/adjustable-fade.ny \
share/wavacity/plug-ins/sample-data-export.ny \
share/wavacity/plug-ins/StudioFadeOut.ny \
share/wavacity/plug-ins/sample-data-import.ny \
share/wavacity/plug-ins/beat.ny \
share/wavacity/plug-ins/rhythmtrack.ny \
share/wavacity/plug-ins/rms.ny \
share/wavacity/plug-ins/rissetdrum.ny \
share/wavacity/plug-ins/highpass.ny \
share/wavacity/plug-ins/equalabel.ny \
share/wavacity/plug-ins/label-sounds.ny \
share/wavacity/plug-ins/clipfix.ny \
share/wavacity/plug-ins/nyquist-plug-in-installer.ny \
share/wavacity/plug-ins/pluck.ny \
share/wavacity/plug-ins/tremolo.ny \
share/wavacity/plug-ins/lowpass.ny \
share/wavacity/plug-ins/noisegate.ny \
share/wavacity/plug-ins/crossfadetracks.ny \
share/wavacity/EQDefaultCurves.xml \
share/wavacity/nyquist/init.lsp \
share/wavacity/nyquist/printrec.lsp \
share/wavacity/nyquist/rawwaves/mandpluk.raw \
share/wavacity/nyquist/rawwaves/mand8.raw \
share/wavacity/nyquist/rawwaves/mand9.raw \
share/wavacity/nyquist/rawwaves/mand10.raw \
share/wavacity/nyquist/rawwaves/mand11.raw \
share/wavacity/nyquist/rawwaves/mand12.raw \
share/wavacity/nyquist/rawwaves/sinewave.raw \
share/wavacity/nyquist/rawwaves/mand4.raw \
share/wavacity/nyquist/rawwaves/mand5.raw \
share/wavacity/nyquist/rawwaves/mand7.raw \
share/wavacity/nyquist/rawwaves/mand6.raw \
share/wavacity/nyquist/rawwaves/mand2.raw \
share/wavacity/nyquist/rawwaves/mand3.raw \
share/wavacity/nyquist/rawwaves/marmstk1.raw \
share/wavacity/nyquist/rawwaves/mand1.raw \
share/wavacity/nyquist/aud-do-support.lsp \
share/wavacity/nyquist/spectral-analysis.lsp \
share/wavacity/nyquist/seqmidi.lsp \
share/wavacity/nyquist/sndfnint.lsp \
share/wavacity/nyquist/sliders.lsp \
share/wavacity/nyquist/nyquist.lsp \
share/wavacity/nyquist/seqfnint.lsp \
share/wavacity/nyquist/nyqmisc.lsp \
share/wavacity/nyquist/system.lsp \
share/wavacity/nyquist/nyinit.lsp \
share/wavacity/nyquist/sal-parse.lsp \
share/wavacity/nyquist/velocity.lsp \
share/wavacity/nyquist/nyinit-dbg.lsp \
share/wavacity/nyquist/test.lsp \
share/wavacity/nyquist/profile.lsp \
share/wavacity/nyquist/evalenv.lsp \
share/wavacity/nyquist/fileio.lsp \
share/wavacity/nyquist/seq.lsp \
share/wavacity/nyquist/nyquist-plot.txt \
share/wavacity/nyquist/spec-plot.lsp \
share/wavacity/nyquist/stk.lsp \
share/wavacity/nyquist/xm.lsp \
share/wavacity/nyquist/equalizer.lsp \
share/wavacity/nyquist/xlinit.lsp \
share/wavacity/nyquist/sal.lsp \
share/wavacity/nyquist/envelopes.lsp \
share/wavacity/nyquist/misc.lsp \
share/wavacity/nyquist/dspprims.lsp

$(foreach asset,$(ASSETS),$(eval $(call COPY_RULE,$(asset))))
$(eval $(call LINKER_RULE,$(OUTDIR)/$(TARGET),$(APP_OBJECT) $(THEME_OBJECTS) $(FORMAT_OBJECTS) $(SNAP_OBJECTS) $(FORMAT_ARCHIVES) $(ENGINE_ARCHIVES),$(LIBS),$(LDFLAGS),$(LIB_PATHS),$(JS_SOURCES),$(ASSETS),$(FILES)))

$(OUTDIR)/$(TARGET).js: Makefile $(TOOLS_ROOT)/common.mk $(JS_SOURCES) $(FILES) $(EFFECT_MENU_GROUPS) $(UPSTREAM_NYQUIST_FILES) \
  $(wildcard $(EMSCRIPTEN)/system/local/lib/*.a)

$(eval $(call AUDIO_WORKLET_RULE,js/audioprocessor.js,wavacity.js))
