#pragma once

#include "godot_cpp/classes/file_access.hpp"
#include "godot_cpp/classes/resource_loader.hpp"
#include "godot_cpp/classes/image_texture.hpp"
#include "godot_cpp/classes/video_stream.hpp"
#include "godot_cpp/classes/video_stream_playback.hpp"

#include <theora/theoradec.h>
#include <vorbis/codec.h>

using namespace godot;

namespace theora_gdextension {

class VideoStreamPlaybackTheoraExt : public VideoStreamPlayback {
	GDCLASS(VideoStreamPlaybackTheoraExt, VideoStreamPlayback);

	Image::Format format = Image::Format::FORMAT_L8;
	PackedByteArray frame_data;
	int frames_pending = 0;
	Ref<FileAccess> file;
	String file_name;
	Point2i size;
	Rect2i region;

	PackedFloat32Array audio_buffer;
	int audio_ptr_start = 0;
	int audio_ptr_end = 0;

	int buffer_data();
	int queue_page(ogg_page *page);
	int read_page(ogg_page *page);
	int feed_pages();
	double get_page_time(ogg_page *page);
	int64_t seek_streams(double p_time, int64_t &video_granulepos, int64_t &audio_granulepos);
	void find_streams(th_setup_info *&ts);
	void read_headers(th_setup_info *&ts);
	void video_write(th_ycbcr_buffer yuv);
	double get_time() const;

	bool theora_eos = false;
	bool vorbis_eos = false;

	ogg_sync_state oy;
	ogg_stream_state vo;
	ogg_stream_state to;
	th_info ti;
	th_comment tc;
	th_dec_ctx *td = nullptr;
	vorbis_info vi = {};
	vorbis_dsp_state vd;
	vorbis_block vb;
	vorbis_comment vc;
	th_pixel_fmt px_fmt;
	double frame_duration = 0;
	double stream_length = 0;
	int64_t stream_data_offset = 0;
	int64_t stream_data_size = 0;

	int pp_level_max = 0;
	int pp_level = 0;
	int pp_inc = 0;

	bool playing = false;
	bool paused = false;

	bool dup_frame = false;
	bool has_video = false;
	bool has_audio = false;
	bool video_ready = false;
	bool video_done = false;
	bool audio_done = false;

	double time = 0;
	double next_frame_time = 0;
	double current_frame_time = 0;
	double delay_compensation = 0;

	Ref<ImageTexture> texture;

	int audio_track = 0;

protected:
	void clear();

	_FORCE_INLINE_ bool send_audio() {
		if (audio_ptr_end > 0) {
			int mixed = mix_audio(audio_ptr_end - audio_ptr_start, audio_buffer, audio_ptr_start * vi.channels);
			audio_ptr_start += mixed;
			if (audio_ptr_start == audio_ptr_end) {
				audio_ptr_start = 0;
				audio_ptr_end = 0;
			} else {
				return false;
			}
		}
		return true;
	}

	static void _bind_methods() {}

public:
	virtual void _play() override;
	virtual void _stop() override;
	virtual bool _is_playing() const override;

	virtual void _set_paused(bool p_paused) override;
	virtual bool _is_paused() const override;

	virtual double _get_length() const override;

	virtual double _get_playback_position() const override;
	virtual void _seek(double p_time) override;

	void set_file(const String &p_file);

	virtual Ref<Texture2D> _get_texture() const override;
	virtual void _update(double p_delta) override;

	virtual int _get_channels() const override;
	virtual int _get_mix_rate() const override;

	virtual void _set_audio_track(int p_idx) override;

	VideoStreamPlaybackTheoraExt();
	~VideoStreamPlaybackTheoraExt();
};

class VideoStreamTheoraExt : public VideoStream {
	GDCLASS(VideoStreamTheoraExt, VideoStream);

protected:
	int audio_track = 0;

	static void _bind_methods();

public:
	Ref<VideoStreamPlayback> _instantiate_playback() override {
		Ref<VideoStreamPlaybackTheoraExt> pb = memnew(VideoStreamPlaybackTheoraExt);
		pb->_set_audio_track(audio_track);
		pb->set_file(get_file());
		return pb;
	}

	virtual void set_audio_track(int p_track) { audio_track = p_track; }

	VideoStreamTheoraExt() { audio_track = 0; }
};

};
