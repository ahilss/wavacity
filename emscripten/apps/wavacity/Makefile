# touch AudacityApp.cpp && time make -j4

TOOLS_ROOT=../../tools

WAVACITY_ROOT=$(abspath ../../..)
WAVACITY_BUILD=$(WAVACITY_ROOT)/build/emscripten/out/build/wavacity/$(BUILD_SUBDIR)
OUTBASE ?= $(WAVACITY_ROOT)/build/emscripten/out/browser

include $(TOOLS_ROOT)/common.mk
include $(TOOLS_ROOT)/wxwasm.mk
-include $(WAVACITY_BUILD)/wasm-libraries.mk
-include $(WAVACITY_BUILD)/wasm-modules.mk

TARGET=wavacity

ENGINE_OBJECT_DIR=$(WAVACITY_BUILD)/src/CMakeFiles/Audacity.dir
LABEL_OBJECT_DIR=$(WAVACITY_BUILD)/libraries/lib-label-track/CMakeFiles/lib-label-track.dir
APP_OBJECT=$(ENGINE_OBJECT_DIR)/AudacityApp.cpp.o \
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
"_ProcessEvents", \
"_GetSampleBuffer", \
"_AudioCallback", \
"_OpenFileCallback", \
"_ShowJavascriptError" \
]'

PTHREAD_FLAGS=-s USE_PTHREADS=1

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
Audacity

LIBS=$(WAVACITY_LIBS)
LDFLAGS=$(PTHREAD_FLAGS) -s INITIAL_MEMORY=384MB $(WX_LDFLAGS) -s EXPORTED_FUNCTIONS=$(EXPORTS) -Wl,--no-check-features -fexceptions --profiling

EFFECT_MENU_GROUPS=$(WAVACITY_ROOT)/resources/EffectsMenuDefaults.xml
LEGACY_LIMITER=$(WAVACITY_ROOT)/plug-ins/legacy-limiter.ny
SHELF_FILTER=$(WAVACITY_ROOT)/plug-ins/ShelfFilter.ny
LDFLAGS += --preload-file $(EFFECT_MENU_GROUPS)@res/EffectsMenuDefaults.xml
LDFLAGS += --preload-file $(LEGACY_LIMITER)@share/audacity/plug-ins/legacy-limiter.ny
LDFLAGS += --preload-file $(SHELF_FILTER)@share/audacity/plug-ins/ShelfFilter.ny

JS_SOURCES=wx.js js/audio.js js/crash.js js/version.js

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
js/gtag.js \
js/amplitude-8.1.0-min.js

FILES= \
Drake_Stafford.ogg \
locale/de/LC_MESSAGES/audacity.mo \
locale/de/LC_MESSAGES/wxstd-3.1.mo \
locale/es/LC_MESSAGES/audacity.mo \
locale/es/LC_MESSAGES/wxstd-3.1.mo \
locale/fr/LC_MESSAGES/audacity.mo \
locale/fr/LC_MESSAGES/wxstd-3.1.mo \
locale/it/LC_MESSAGES/audacity.mo \
locale/it/LC_MESSAGES/wxstd-3.1.mo \
locale/ja/LC_MESSAGES/audacity.mo \
locale/ja/LC_MESSAGES/wxstd-3.1.mo \
locale/nl/LC_MESSAGES/audacity.mo \
locale/nl/LC_MESSAGES/wxstd-3.1.mo \
locale/pl/LC_MESSAGES/audacity.mo \
locale/pl/LC_MESSAGES/wxstd-3.1.mo \
locale/pt/LC_MESSAGES/audacity.mo \
locale/ru/LC_MESSAGES/audacity.mo \
locale/ru/LC_MESSAGES/wxstd-3.1.mo \
locale/zh/LC_MESSAGES/audacity.mo \
locale/zh/LC_MESSAGES/wxstd-3.1.mo \
share/audacity/plug-ins/delay.ny \
share/audacity/plug-ins/notch.ny \
share/audacity/plug-ins/crossfadeclips.ny \
share/audacity/plug-ins/spectral-delete.ny \
share/audacity/plug-ins/adjustable-fade.ny \
share/audacity/plug-ins/sample-data-export.ny \
share/audacity/plug-ins/StudioFadeOut.ny \
share/audacity/plug-ins/sample-data-import.ny \
share/audacity/plug-ins/beat.ny \
share/audacity/plug-ins/rhythmtrack.ny \
share/audacity/plug-ins/rms.ny \
share/audacity/plug-ins/rissetdrum.ny \
share/audacity/plug-ins/highpass.ny \
share/audacity/plug-ins/equalabel.ny \
share/audacity/plug-ins/label-sounds.ny \
share/audacity/plug-ins/vocoder.ny \
share/audacity/plug-ins/SpectralEditParametricEQ.ny \
share/audacity/plug-ins/clipfix.ny \
share/audacity/plug-ins/nyquist-plug-in-installer.ny \
share/audacity/plug-ins/pluck.ny \
share/audacity/plug-ins/SpectralEditShelves.ny \
share/audacity/plug-ins/tremolo.ny \
share/audacity/plug-ins/lowpass.ny \
share/audacity/plug-ins/SpectralEditMulti.ny \
share/audacity/plug-ins/noisegate.ny \
share/audacity/plug-ins/crossfadetracks.ny \
share/audacity/EQDefaultCurves.xml \
share/audacity/nyquist/init.lsp \
share/audacity/nyquist/printrec.lsp \
share/audacity/nyquist/rawwaves/mandpluk.raw \
share/audacity/nyquist/rawwaves/mand8.raw \
share/audacity/nyquist/rawwaves/mand9.raw \
share/audacity/nyquist/rawwaves/mand10.raw \
share/audacity/nyquist/rawwaves/mand11.raw \
share/audacity/nyquist/rawwaves/mand12.raw \
share/audacity/nyquist/rawwaves/sinewave.raw \
share/audacity/nyquist/rawwaves/mand4.raw \
share/audacity/nyquist/rawwaves/mand5.raw \
share/audacity/nyquist/rawwaves/mand7.raw \
share/audacity/nyquist/rawwaves/mand6.raw \
share/audacity/nyquist/rawwaves/mand2.raw \
share/audacity/nyquist/rawwaves/mand3.raw \
share/audacity/nyquist/rawwaves/marmstk1.raw \
share/audacity/nyquist/rawwaves/mand1.raw \
share/audacity/nyquist/aud-do-support.lsp \
share/audacity/nyquist/spectral-analysis.lsp \
share/audacity/nyquist/seqmidi.lsp \
share/audacity/nyquist/sndfnint.lsp \
share/audacity/nyquist/sliders.lsp \
share/audacity/nyquist/nyquist.lsp \
share/audacity/nyquist/seqfnint.lsp \
share/audacity/nyquist/nyqmisc.lsp \
share/audacity/nyquist/system.lsp \
share/audacity/nyquist/nyinit.lsp \
share/audacity/nyquist/sal-parse.lsp \
share/audacity/nyquist/velocity.lsp \
share/audacity/nyquist/nyinit-dbg.lsp \
share/audacity/nyquist/test.lsp \
share/audacity/nyquist/profile.lsp \
share/audacity/nyquist/evalenv.lsp \
share/audacity/nyquist/fileio.lsp \
share/audacity/nyquist/seq.lsp \
share/audacity/nyquist/nyquist-plot.txt \
share/audacity/nyquist/spec-plot.lsp \
share/audacity/nyquist/stk.lsp \
share/audacity/nyquist/xm.lsp \
share/audacity/nyquist/equalizer.lsp \
share/audacity/nyquist/xlinit.lsp \
share/audacity/nyquist/sal.lsp \
share/audacity/nyquist/envelopes.lsp \
share/audacity/nyquist/misc.lsp \
share/audacity/nyquist/dspprims.lsp

$(foreach asset,$(ASSETS),$(eval $(call COPY_RULE,$(asset))))
$(eval $(call LINKER_RULE,$(OUTDIR)/$(TARGET),$(APP_OBJECT) $(THEME_OBJECTS) $(FORMAT_OBJECTS) $(SNAP_OBJECTS) $(FORMAT_ARCHIVES) $(ENGINE_ARCHIVES),$(LIBS),$(LDFLAGS),$(LIB_PATHS),$(JS_SOURCES),$(ASSETS),$(FILES)))

$(OUTDIR)/$(TARGET).js: Makefile $(JS_SOURCES) $(FILES) $(EFFECT_MENU_GROUPS) $(SHELF_FILTER) $(LEGACY_LIMITER) \
  $(wildcard $(EMSCRIPTEN)/system/local/lib/*.a)

$(eval $(call AUDIO_WORKLET_RULE,js/audioprocessor.js,wavacity.js))
