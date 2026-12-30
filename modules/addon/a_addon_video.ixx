export module allegro.video_addon;

import <allegro5/allegro_video.h>;
import allegro;
import allegro.audio_addon;
import std;

namespace al
{
	namespace video_addon
	{
		export inline bool init()
		{
			return al_init_video_addon();
		}

		export inline bool is_initialized()
		{
			return al_is_video_addon_initialized();
		}

		export inline auto shutdown()
		{
			al_shutdown_video_addon();
		}

		export inline std::uint32_t get_version()
		{
			return al_get_allegro_video_version();
		}
	}
}

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using VIDEO_DATA = typename ALLEGRO_VIDEO;
	}

	export using VIDEO = typename al::ptr<ALLEGRO::INTERNAL::VIDEO_DATA>;

	export using VIDEO_POSITION_TYPE = typename ALLEGRO_VIDEO_POSITION_TYPE;

	export constexpr std::int32_t EVENT_TYPE_VIDEO_FRAME_SHOW{ ALLEGRO_EVENT_VIDEO_FRAME_SHOW };
	export constexpr std::int32_t EVENT_TYPE_VIDEO_FINISHED{ ALLEGRO_EVENT_VIDEO_FINISHED };

	export constexpr std::int32_t VIDEO_POSITION_ACTUAL{ ALLEGRO_VIDEO_POSITION_ACTUAL };
	export constexpr std::int32_t VIDEO_POSITION_VIDEO_DECODE{ ALLEGRO_VIDEO_POSITION_VIDEO_DECODE };
	export constexpr std::int32_t VIDEO_POSITION_AUDIO_DECODE{ ALLEGRO_VIDEO_POSITION_AUDIO_DECODE };
}

namespace al
{
	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::VIDEO_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::VIDEO_DATA* ptr) const noexcept
		{
			al_close_video(ptr);
		}
	};

	export inline auto open_video(const char* filename) -> ALLEGRO::VIDEO
	{
		return wrap_ptr<ALLEGRO::INTERNAL::VIDEO_DATA>(al_open_video(filename));
	}

	export inline auto start_video(ALLEGRO::VIDEO& video, ALLEGRO::MIXER& mixer) -> void
	{
		al_start_video(video.get(), mixer.get());
	}

	export inline auto start_video_with_voice(ALLEGRO::VIDEO& video, ALLEGRO::VOICE& voice) -> void
	{
		al_start_video_with_voice(video.get(), voice.get());
	}

	export inline auto get_video_event_source(ALLEGRO::VIDEO& video) -> ALLEGRO::EVENT_SOURCE
	{
		return wrap_ptr<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>(al_get_video_event_source(video.get()));
	}

	export inline auto set_video_playing(ALLEGRO::VIDEO& video, bool playing) -> void
	{
		al_set_video_playing(video.get(), playing);
	}

	export inline auto is_video_playing(ALLEGRO::VIDEO& video) -> bool
	{
		return al_is_video_playing(video.get());
	}

	export inline auto get_video_audio_rate(ALLEGRO::VIDEO& video) -> double
	{
		return al_get_video_audio_rate(video.get());
	}

	export inline auto get_video_fps(ALLEGRO::VIDEO& video) -> double
	{
		return al_get_video_fps(video.get());
	}

	export inline auto get_video_scaled_width(ALLEGRO::VIDEO& video) -> float
	{
		return al_get_video_scaled_width(video.get());
	}

	export inline auto get_video_scaled_height(ALLEGRO::VIDEO& video) -> float
	{
		return al_get_video_scaled_height(video.get());
	}

	export inline auto get_video_frame(ALLEGRO::VIDEO& video) -> ALLEGRO::BITMAP
	{
		return non_owning_ptr<ALLEGRO::INTERNAL::BITMAP_DATA>(al_get_video_frame(video.get()), noop_deleter{});
	}

	export inline auto get_video_position(ALLEGRO::VIDEO& video, ALLEGRO::VIDEO_POSITION_TYPE which) -> double
	{
		return al_get_video_position(video.get(), which);
	}

	export inline auto seek_video(ALLEGRO::VIDEO& video, double pos_in_seconds) -> bool
	{
		return al_seek_video(video.get(), pos_in_seconds);
	}

	export inline auto identify_video_f(ALLEGRO::FILE& fp) -> const char*
	{
		return al_identify_video_f(fp.get());
	}

	export inline auto identify_video(const char* filename) -> const char*
	{
		return al_identify_video(filename);
	}
}
