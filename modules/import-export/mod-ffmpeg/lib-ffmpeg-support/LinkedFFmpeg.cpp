extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/channel_layout.h>
#include <libavutil/fifo.h>
}

#include <algorithm>
#include <cstring>
#include <numeric>
#include <wx/log.h>

#include "FFmpegFunctions.h"
#include "float_cast.h"
#include "impl/FFmpegAPIResolver.h"
#include "impl/FFmpegLog.h"

namespace {
#include "impl/AVCodecIDLookup.inl"
#include "impl/avcodec/AVCodecContextWrapperImpl.inl"
#include "impl/avcodec/AVCodecWrapperImpl.inl"
#include "impl/avcodec/AVPacketWrapperImpl.inl"
#include "impl/avformat/AVFormatContextWrapperImpl.inl"
#include "impl/avformat/AVInputFormatWrapperImpl.inl"
#include "impl/avformat/AVIOContextWrapperImpl.inl"
#include "impl/avformat/AVOutputFormatWrapperImpl.inl"
#include "impl/avformat/AVStreamWrapperImpl.inl"
#include "impl/avutil/AVFrameWrapperImpl.inl"
#include "impl/avutil/FFmpegLogImpl.inl"
}

void BindLinkedFFmpeg(
   FFmpegFunctions &functions,
   AVFormatFactories &format,
   AVCodecFactories &codec,
   AVUtilFactories &util)
{
   format = {CreateAVFormatContextWrapper, CreateAVInputFormatWrapper,
      CreateAVIOContextWrapper, CreateAVOutputFormatWrapper,
      CreateAVStreamWrapper};
   codec = {CreateAVCodecContextWrapper, CreateAVCodecContextWrapperFromCodec,
      CreateAVCodecWrapper, CreateAVPacketWrapper};
   util = {CreateAVFrameWrapper, CreateLogCallbackSetter};
   functions.GetAVCodecID = GetAVCodeID;
   functions.GetAudacityCodecID = GetAudacityCodecID;
   functions.AVFormatVersion = {LIBAVFORMAT_VERSION_MAJOR,
      LIBAVFORMAT_VERSION_MINOR, LIBAVFORMAT_VERSION_MICRO};
   functions.avformat_find_stream_info = ::avformat_find_stream_info;
   functions.av_read_frame = ::av_read_frame;
   functions.av_seek_frame = ::av_seek_frame;
   functions.avformat_close_input = ::avformat_close_input;
   functions.avformat_write_header = ::avformat_write_header;
   functions.av_interleaved_write_frame = ::av_interleaved_write_frame;
   functions.av_oformat_next = ::av_oformat_next;
   functions.avformat_new_stream = ::avformat_new_stream;
   functions.avformat_alloc_context = ::avformat_alloc_context;
   functions.av_write_trailer = ::av_write_trailer;
   functions.av_codec_get_tag = [](auto tags, int id) {
      return ::av_codec_get_tag(tags, static_cast<AVCodecID>(id));
   };
   functions.avformat_open_input = [](auto context, auto name, auto format,
      auto options) {
      return ::avformat_open_input(context, name,
         const_cast<AVInputFormat *>(format), options);
   };
   functions.avio_size = ::avio_size;
   functions.avio_alloc_context = ::avio_alloc_context;
   functions.av_guess_format = ::av_guess_format;
   functions.avformat_free_context = ::avformat_free_context;
   functions.av_register_all = ::av_register_all;
   functions.AVCodecVersion = {LIBAVCODEC_VERSION_MAJOR,
      LIBAVCODEC_VERSION_MINOR, LIBAVCODEC_VERSION_MICRO};
   functions.av_packet_ref = [](AVPacket *dst, const AVPacket *src) {
      ::av_packet_ref(dst, src);
   };
   functions.av_packet_unref = ::av_packet_unref;
   functions.av_init_packet = ::av_init_packet;
   functions.avcodec_find_encoder = [](int id) {
      return ::avcodec_find_encoder(static_cast<AVCodecID>(id));
   };
   functions.avcodec_find_encoder_by_name = ::avcodec_find_encoder_by_name;
   functions.avcodec_find_decoder = [](int id) {
      return ::avcodec_find_decoder(static_cast<AVCodecID>(id));
   };
   functions.avcodec_get_name = [](int id) {
      return ::avcodec_get_name(static_cast<AVCodecID>(id));
   };
   functions.avcodec_open2 = ::avcodec_open2;
   functions.avcodec_is_open = ::avcodec_is_open;
   functions.avcodec_close = ::avcodec_close;
   functions.avcodec_decode_audio4 = ::avcodec_decode_audio4;
   functions.avcodec_encode_audio2 = ::avcodec_encode_audio2;
   functions.avcodec_alloc_context3 = ::avcodec_alloc_context3;
   functions.avcodec_register_all = ::avcodec_register_all;
   functions.av_codec_next = ::av_codec_next;
   functions.av_codec_is_encoder = ::av_codec_is_encoder;
   functions.avcodec_fill_audio_frame = [](auto frame, int channels,
      int format, auto buffer, int size, int align) {
      return ::avcodec_fill_audio_frame(frame, channels,
         static_cast<AVSampleFormat>(format), buffer, size, align);
   };
   functions.avcodec_free_context = ::avcodec_free_context;
   functions.AVUtilVersion = {LIBAVUTIL_VERSION_MAJOR,
      LIBAVUTIL_VERSION_MINOR, LIBAVUTIL_VERSION_MICRO};
   functions.av_malloc = ::av_malloc;
   functions.av_free = ::av_free;
   functions.av_dict_free = ::av_dict_free;
   functions.av_dict_get = [](auto dict, auto key, auto prev, int flags) {
      auto entry = ::av_dict_get(dict, key,
         reinterpret_cast<const AVDictionaryEntry *>(prev), flags);
      return reinterpret_cast<AudacityAVDictionaryEntry *>(entry);
   };
   functions.av_dict_set = ::av_dict_set;
   functions.av_dict_copy = ::av_dict_copy;
   functions.av_get_bytes_per_sample = [](int format) {
      return ::av_get_bytes_per_sample(static_cast<AVSampleFormat>(format));
   };
   functions.av_log_set_callback = ::av_log_set_callback;
   functions.av_log_default_callback = ::av_log_default_callback;
   functions.av_fifo_alloc = ::av_fifo_alloc;
   functions.av_fifo_generic_read = ::av_fifo_generic_read;
   functions.av_fifo_realloc2 = ::av_fifo_realloc2;
   functions.av_fifo_free = ::av_fifo_free;
   functions.av_fifo_size = ::av_fifo_size;
   functions.av_fifo_generic_write = ::av_fifo_generic_write;
   functions.av_rescale_q = [](int64_t value, AudacityAVRational from,
      AudacityAVRational to) {
      return ::av_rescale_q(value, {from.num, from.den}, {to.num, to.den});
   };
   functions.av_frame_alloc = ::av_frame_alloc;
   functions.av_frame_free = ::av_frame_free;
   functions.av_samples_get_buffer_size = [](auto line, int channels,
      int samples, int format, int align) {
      return ::av_samples_get_buffer_size(line, channels, samples,
         static_cast<AVSampleFormat>(format), align);
   };
   functions.av_get_default_channel_layout = ::av_get_default_channel_layout;
   functions.av_strerror = ::av_strerror;
   functions.av_get_channel_layout_nb_channels = ::av_get_channel_layout_nb_channels;
}
