export module allegro:display;

import <allegro5/display.h>;
import std;
import :common;
import :color;
import :bitmap;
import :events;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using DISPLAY_DATA = typename ALLEGRO_DISPLAY;
	}

#ifdef USE_UNIQUE_PTR
	export using DISPLAY = al::unique_ptr<ALLEGRO::INTERNAL::DISPLAY_DATA, al_destroy_display>;
	export using CONST_DISPLAY = al::unique_ptr<const ALLEGRO::INTERNAL::DISPLAY_DATA, al::noop_deleter>;
#else
	export using DISPLAY = al::unique_ptr<ALLEGRO::INTERNAL::DISPLAY_DATA>;
	export using CONST_DISPLAY = al::unique_ptr<const ALLEGRO::INTERNAL::DISPLAY_DATA>;
#endif

	export constexpr std::int32_t DISPLAY_FLAG_WINDOWED{ ALLEGRO_WINDOWED };
	export constexpr std::int32_t DISPLAY_FLAG_FULLSCREEN{ ALLEGRO_FULLSCREEN };
	export constexpr std::int32_t DISPLAY_FLAG_OPENGL{ ALLEGRO_OPENGL };
	export constexpr std::int32_t DISPLAY_FLAG_DIRECT3D_INTERNAL{ ALLEGRO_DIRECT3D_INTERNAL };
	export constexpr std::int32_t DISPLAY_FLAG_RESIZABLE{ ALLEGRO_RESIZABLE };
	export constexpr std::int32_t DISPLAY_FLAG_FRAMELESS{ ALLEGRO_FRAMELESS };
	export constexpr std::int32_t DISPLAY_FLAG_NOFRAME{ ALLEGRO_NOFRAME };
	export constexpr std::int32_t DISPLAY_FLAG_GENERATE_EXPOSE_EVENTS{ ALLEGRO_GENERATE_EXPOSE_EVENTS };
	export constexpr std::int32_t DISPLAY_FLAG_OPENGL_3_0{ ALLEGRO_OPENGL_3_0 };
	export constexpr std::int32_t DISPLAY_FLAG_OPENGL_FORWARD_COMPATIBLE{ ALLEGRO_OPENGL_FORWARD_COMPATIBLE };
	export constexpr std::int32_t DISPLAY_FLAG_FULLSCREEN_WINDOW{ ALLEGRO_FULLSCREEN_WINDOW };
	export constexpr std::int32_t DISPLAY_FLAG_MINIMIZED{ ALLEGRO_MINIMIZED };
	export constexpr std::int32_t DISPLAY_FLAG_PROGRAMMABLE_PIPELINE{ ALLEGRO_PROGRAMMABLE_PIPELINE };
	export constexpr std::int32_t DISPLAY_FLAG_GTK_TOPLEVEL_INTERNAL{ ALLEGRO_GTK_TOPLEVEL_INTERNAL };
	export constexpr std::int32_t DISPLAY_FLAG_MAXIMIZED{ ALLEGRO_MAXIMIZED };
	export constexpr std::int32_t DISPLAY_FLAG_OPENGL_ES_PROFILE{ ALLEGRO_OPENGL_ES_PROFILE };
#if defined(ALLEGRO_DISPLAY_FLAG_UNSTABLE) || defined(ALLEGRO_DISPLAY_FLAG_INTERNAL_UNSTABLE) || defined(ALLEGRO_DISPLAY_FLAG_SRC)
	export constexpr std::int32_t DISPLAY_FLAG_OPENGL_CORE_PROFILE{ ALLEGRO_OPENGL_CORE_PROFILE };
#endif

	export constexpr std::int32_t DISPLAY_OPTION_RED_SIZE{ ALLEGRO_RED_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_GREEN_SIZE{ ALLEGRO_GREEN_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_BLUE_SIZE{ ALLEGRO_BLUE_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_ALPHA_SIZE{ ALLEGRO_ALPHA_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_RED_SHIFT{ ALLEGRO_RED_SHIFT };
	export constexpr std::int32_t DISPLAY_OPTION_GREEN_SHIFT{ ALLEGRO_GREEN_SHIFT };
	export constexpr std::int32_t DISPLAY_OPTION_BLUE_SHIFT{ ALLEGRO_BLUE_SHIFT };
	export constexpr std::int32_t DISPLAY_OPTION_ALPHA_SHIFT{ ALLEGRO_ALPHA_SHIFT };
	export constexpr std::int32_t DISPLAY_OPTION_ACC_RED_SIZE{ ALLEGRO_ACC_RED_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_ACC_GREEN_SIZE{ ALLEGRO_ACC_GREEN_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_ACC_BLUE_SIZE{ ALLEGRO_ACC_BLUE_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_ACC_ALPHA_SIZE{ ALLEGRO_ACC_ALPHA_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_STEREO{ ALLEGRO_STEREO };
	export constexpr std::int32_t DISPLAY_OPTION_AUX_BUFFERS{ ALLEGRO_AUX_BUFFERS };
	export constexpr std::int32_t DISPLAY_OPTION_COLOR_SIZE{ ALLEGRO_COLOR_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_DEPTH_SIZE{ ALLEGRO_DEPTH_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_STENCIL_SIZE{ ALLEGRO_STENCIL_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_SAMPLE_BUFFERS{ ALLEGRO_SAMPLE_BUFFERS };
	export constexpr std::int32_t DISPLAY_OPTION_SAMPLES{ ALLEGRO_SAMPLES };
	export constexpr std::int32_t DISPLAY_OPTION_RENDER_METHOD{ ALLEGRO_RENDER_METHOD };
	export constexpr std::int32_t DISPLAY_OPTION_FLOAT_COLOR{ ALLEGRO_FLOAT_COLOR };
	export constexpr std::int32_t DISPLAY_OPTION_FLOAT_DEPTH{ ALLEGRO_FLOAT_DEPTH };
	export constexpr std::int32_t DISPLAY_OPTION_SINGLE_BUFFER{ ALLEGRO_SINGLE_BUFFER };
	export constexpr std::int32_t DISPLAY_OPTION_SWAP_METHOD{ ALLEGRO_SWAP_METHOD };
	export constexpr std::int32_t DISPLAY_OPTION_COMPATIBLE_DISPLAY{ ALLEGRO_COMPATIBLE_DISPLAY };
	export constexpr std::int32_t DISPLAY_OPTION_UPDATE_DISPLAY_REGION{ ALLEGRO_UPDATE_DISPLAY_REGION };
	export constexpr std::int32_t DISPLAY_OPTION_VSYNC{ ALLEGRO_VSYNC };
	export constexpr std::int32_t DISPLAY_OPTION_MAX_BITMAP_SIZE{ ALLEGRO_MAX_BITMAP_SIZE };
	export constexpr std::int32_t DISPLAY_OPTION_SUPPORT_NPOT_BITMAP{ ALLEGRO_SUPPORT_NPOT_BITMAP };
	export constexpr std::int32_t DISPLAY_OPTION_CAN_DRAW_INTO_BITMAP{ ALLEGRO_CAN_DRAW_INTO_BITMAP };
	export constexpr std::int32_t DISPLAY_OPTION_SUPPORT_SEPARATE_ALPHA{ ALLEGRO_SUPPORT_SEPARATE_ALPHA };
	export constexpr std::int32_t DISPLAY_OPTION_AUTO_CONVERT_BITMAPS{ ALLEGRO_AUTO_CONVERT_BITMAPS };
	export constexpr std::int32_t DISPLAY_OPTION_SUPPORTED_ORIENTATIONS{ ALLEGRO_SUPPORTED_ORIENTATIONS };
	export constexpr std::int32_t DISPLAY_OPTION_OPENGL_MAJOR_VERSION{ ALLEGRO_OPENGL_MAJOR_VERSION };
	export constexpr std::int32_t DISPLAY_OPTION_OPENGL_MINOR_VERSION{ ALLEGRO_OPENGL_MINOR_VERSION };
	export constexpr std::int32_t DISPLAY_OPTION_DEFAULT_SHADER_PLATFORM{ ALLEGRO_DEFAULT_SHADER_PLATFORM };
	export constexpr std::int32_t DISPLAY_OPTION_COUNT{ ALLEGRO_DISPLAY_OPTIONS_COUNT };

	export constexpr std::int32_t DISPLAY_OPTION_IMPORTANCE_DONTCARE{ ALLEGRO_DONTCARE };
	export constexpr std::int32_t DISPLAY_OPTION_IMPORTANCE_REQUIRE{ ALLEGRO_REQUIRE };
	export constexpr std::int32_t DISPLAY_OPTION_IMPORTANCE_SUGGEST{ ALLEGRO_SUGGEST };

	export constexpr std::int32_t DISPLAY_ORIENTATION_UNKNOWN{ ALLEGRO_DISPLAY_ORIENTATION_UNKNOWN };
	export constexpr std::int32_t DISPLAY_ORIENTATION_0_DEGREES{ ALLEGRO_DISPLAY_ORIENTATION_0_DEGREES };
	export constexpr std::int32_t DISPLAY_ORIENTATION_90_DEGREES{ ALLEGRO_DISPLAY_ORIENTATION_90_DEGREES };
	export constexpr std::int32_t DISPLAY_ORIENTATION_180_DEGREES{ ALLEGRO_DISPLAY_ORIENTATION_180_DEGREES };
	export constexpr std::int32_t DISPLAY_ORIENTATION_270_DEGREES{ ALLEGRO_DISPLAY_ORIENTATION_270_DEGREES };
	export constexpr std::int32_t DISPLAY_ORIENTATION_PORTRAIT{ ALLEGRO_DISPLAY_ORIENTATION_PORTRAIT };
	export constexpr std::int32_t DISPLAY_ORIENTATION_LANDSCAPE{ ALLEGRO_DISPLAY_ORIENTATION_LANDSCAPE };
	export constexpr std::int32_t DISPLAY_ORIENTATION_ALL{ ALLEGRO_DISPLAY_ORIENTATION_LANDSCAPE };
	export constexpr std::int32_t DISPLAY_ORIENTATION_FACE_UP{ ALLEGRO_DISPLAY_ORIENTATION_FACE_UP };
	export constexpr std::int32_t DISPLAY_ORIENTATION_FACE_DOWN{ ALLEGRO_DISPLAY_ORIENTATION_FACE_DOWN };
}

namespace al
{
	export inline constexpr auto get_display_max_title_size() -> size_t
	{
		return static_cast<size_t>(ALLEGRO_NEW_WINDOW_TITLE_MAX_SIZE);
	}

	export inline auto set_new_display_refresh_rate(std::int32_t rate) -> void
	{
		al_set_new_display_refresh_rate(rate);
	}

	export inline auto set_new_display_flags(std::int32_t flags) -> void
	{
		al_set_new_display_flags(flags);
	}

	export inline auto get_new_display_refresh_rate() -> std::int32_t
	{
		return al_get_new_display_refresh_rate();
	}

	export inline auto get_new_display_flags() -> std::int32_t
	{
		return al_get_new_display_flags();
	}

	export inline auto set_window_title(const ALLEGRO::DISPLAY& display, const char* title) -> void
	{
		al_set_window_title(display.get(), title);
	}

	export inline auto set_new_window_title(const char* title) -> void
	{
		al_set_new_window_title(title);
	}

	export inline auto get_new_window_title() -> const char*
	{
		return al_get_new_window_title();
	}

	export inline auto get_display_width(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_width(display.get());
	}

	export inline auto get_display_height(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_height(display.get());
	}

	export inline auto get_display_format(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_format(display.get());
	}

	export inline auto get_display_refresh_rate(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_refresh_rate(display.get());
	}

	export inline auto get_display_flags(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_flags(display.get());
	}

	export inline auto get_display_orientation(const ALLEGRO::DISPLAY& display) -> std::int32_t
	{
		return al_get_display_orientation(display.get());
	}

	export inline auto set_display_flag(const ALLEGRO::DISPLAY& display, std::int32_t flag, bool onoff) -> bool
	{
		return al_set_display_flag(display.get(), flag, onoff);
	}

	export inline auto create_display(std::int32_t width, std::int32_t height) -> ALLEGRO::DISPLAY
	{
		return 
		{
			::al_create_display(width, height),

#ifdef USE_UNIQUE_PTR	
			{ true }
#else
			al_destroy_display
#endif
		};
	}

	export inline auto get_current_display() -> ALLEGRO::DISPLAY
	{
		return
		{
			al_get_current_display(),

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::DISPLAY_DATA>
#endif
		};
	}

	export inline auto set_target_bitmap(const ALLEGRO::BITMAP& bitmap) -> void
	{
		al_set_target_bitmap(bitmap.get());
	}

	export inline auto set_target_backbuffer(const ALLEGRO::DISPLAY& display) -> void
	{
		al_set_target_backbuffer(display.get());
	}

	export inline auto get_backbuffer(const ALLEGRO::DISPLAY& display) -> ALLEGRO::BITMAP
	{
		return 
		{
			::al_get_backbuffer(display.get()),

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::BITMAP_DATA>
#endif
		};
	}

	export inline auto get_target_bitmap() -> ALLEGRO::BITMAP
	{
		return { al_get_target_bitmap(),

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::BITMAP_DATA>
#endif
		};
	}

	export inline auto acknowledge_resize(const ALLEGRO::DISPLAY& display) -> bool
	{
		return al_acknowledge_resize(display.get());
	}

	export inline auto resize_display(const ALLEGRO::DISPLAY& display, std::int32_t width, std::int32_t height) -> bool
	{
		return al_resize_display(display.get(), width, height);
	}

	export inline auto flip_display()
	{
		al_flip_display();
	}

	export inline auto update_display_region(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height)
	{
		al_update_display_region(x, y, width, height);
	}

	export inline auto is_compatible_bitmap(const ALLEGRO::BITMAP& bitmap) -> bool
	{
		return al_is_compatible_bitmap(bitmap.get());
	}

	export inline auto wait_for_vsync() -> bool
	{
		return al_wait_for_vsync();
	}

	export inline auto get_display_event_source(const ALLEGRO::DISPLAY& display) -> ALLEGRO::EVENT_SOURCE
	{
		return
		{
			al_get_display_event_source(display.get()),

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>
#endif
		};
	}

	export inline auto set_display_icon(const ALLEGRO::DISPLAY& display, const ALLEGRO::BITMAP& icon)
	{
		al_set_display_icon(display.get(), icon.get());
	}

	export inline auto set_display_icons(ALLEGRO::DISPLAY& display, const std::vector<ALLEGRO::BITMAP>& icons)
	{
		std::vector<void*> temp{ icons.size() };

		for (size_t i = 0; i < icons.size(); ++i)
		{
			temp[i] = icons[i].get();
		}

		al_set_display_icons(display.get(), (std::int32_t)temp.size(), (ALLEGRO::INTERNAL::BITMAP_DATA**)temp.data());
	}

	export inline auto get_new_display_adapter() -> std::int32_t
	{
		return al_get_new_display_adapter();
	}

	export inline auto set_new_display_adapter(std::int32_t adapter)
	{
		al_set_new_display_adapter(adapter);
	}

	export inline auto set_new_window_position(std::int32_t x, std::int32_t y)
	{
		al_set_new_window_position(x, y);
	}

	export inline auto get_new_window_position(std::int32_t& x, std::int32_t& y) -> void
	{
		al_get_new_window_position(&x, &y);
	}

	export inline auto set_window_position(ALLEGRO::DISPLAY& display, std::int32_t x, std::int32_t y)
	{
		al_set_window_position(display.get(), x, y);
	}

	export inline auto get_window_position(ALLEGRO::DISPLAY& display, std::int32_t& x, std::int32_t& y) -> void
	{
		al_get_window_position(display.get(), &x, &y);
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto get_window_borders(ALLEGRO::DISPLAY& display, ALLEGRO::BOX<std::int32_t>& box) -> bool
	{
		return al_get_window_borders(display.get(), &box.top_left.get_x(), &box.top_left.get_y(), &box.bottom_right.get_x(), &box.bottom_right.get_y());
	}
#endif

	export inline auto set_window_constraints(const ALLEGRO::DISPLAY& display, std::int32_t min_x, std::int32_t min_y, std::int32_t max_x, std::int32_t max_y) -> bool
	{
		return al_set_window_constraints(display.get(), min_x, min_y, max_x, max_y);
	}

	export inline auto get_window_constraints(const ALLEGRO::DISPLAY& display, std::int32_t& min_x, std::int32_t& min_y, std::int32_t& max_x, std::int32_t& max_y) -> bool
	{
		return al_get_window_constraints(display.get(), &min_x, &min_y, &max_x, &max_y);
	}

	export inline auto apply_window_constraints(const ALLEGRO::DISPLAY& display, bool onoff) -> void
	{
		al_apply_window_constraints(display.get(), onoff);
	}

	export inline auto set_new_display_option(std::int32_t option, std::int32_t value, std::int32_t importance) -> void
	{
		al_set_new_display_option(option, value, importance);
	}

	export inline auto get_new_display_option(std::int32_t option, std::int32_t& value) -> std::int32_t
	{
		return al_get_new_display_option(option, &value);
	}

	export inline auto reset_new_display_options() -> void
	{
		al_reset_new_display_options();
	}

	export inline auto set_display_option(const ALLEGRO::DISPLAY& display, std::int32_t option, std::int32_t value) -> void
	{
		al_set_display_option(display.get(), option, value);
	}

	export inline auto get_display_option(const ALLEGRO::DISPLAY& display, std::int32_t option) -> std::int32_t
	{
		return al_get_display_option(display.get(), option);
	}

	export inline auto hold_bitmap_drawing(bool hold) -> void
	{
		al_hold_bitmap_drawing(hold);
	}

	export inline auto is_bitmap_drawing_held() -> bool
	{
		return al_is_bitmap_drawing_held();
	}

	export inline auto acknowledge_drawing_halt(const ALLEGRO::DISPLAY& display) -> void
	{
		al_acknowledge_drawing_halt(display.get());
	}

	export inline auto acknowledge_drawing_resume(const ALLEGRO::DISPLAY& display) -> void
	{
		al_acknowledge_drawing_resume(display.get());
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto backup_dirty_bitmaps(const ALLEGRO::DISPLAY& display) -> void
	{
		al_backup_dirty_bitmaps(display.get());
	}
#endif
}
