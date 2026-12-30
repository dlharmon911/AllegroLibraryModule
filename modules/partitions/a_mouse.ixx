export module allegro:mouse;

import <allegro5\mouse.h>;
import std;
import :common;
import :events;
import :display;
import :memory;

namespace ALLEGRO
{
	export using MOUSE = ALLEGRO_MOUSE;
	export using MOUSE_STATE = ALLEGRO_MOUSE_STATE;

	export constexpr std::int32_t MOUSE_BUTTON_LEFT{ ::ALLEGRO_MOUSE_BUTTON_LEFT };
	export constexpr std::int32_t MOUSE_BUTTON_RIGHT{ ::ALLEGRO_MOUSE_BUTTON_RIGHT };
	export constexpr std::int32_t MOUSE_BUTTON_MIDDLE{ ::ALLEGRO_MOUSE_BUTTON_MIDDLE };
}

namespace al
{
	export inline constexpr auto get_mouse_max_extra_axes() -> std::int32_t
	{
		return static_cast<std::int32_t>(ALLEGRO_MOUSE_MAX_EXTRA_AXES);
	}

	export inline auto is_mouse_installed() -> bool
	{
		return al_is_mouse_installed();
	}

	export inline auto install_mouse() -> bool
	{
		return al_install_mouse();
	}

	export inline auto uninstall_mouse() -> void
	{
		al_uninstall_mouse();
	}

	export inline auto get_mouse_num_buttons() -> std::uint32_t
	{
		return al_get_mouse_num_buttons();
	}

	export inline auto get_mouse_num_axes() -> std::uint32_t
	{
		return al_get_mouse_num_axes();
	}

	export inline auto set_mouse_xy(const ALLEGRO::DISPLAY& display, std::int32_t x, std::int32_t y) -> bool
	{
		return al_set_mouse_xy(display.get(), x, y);
	}

	export inline auto set_mouse_z(std::int32_t z) -> bool
	{
		return al_set_mouse_z(z);
	}

	export inline auto set_mouse_w(std::int32_t w) -> bool
	{
		return al_set_mouse_w(w);
	}

	export inline auto set_mouse_axis(std::int32_t axis, std::int32_t value) -> bool
	{
		return al_set_mouse_axis(axis, value);
	}

	export inline auto get_mouse_state(ALLEGRO::MOUSE_STATE& ret_state) -> void
	{
		al_get_mouse_state(&ret_state);
	}

	export inline auto is_mouse_button_down(const ALLEGRO::MOUSE_STATE& state, std::int32_t button) -> bool
	{
		return al_mouse_button_down(&state, button);
	}

	export inline auto get_mouse_state_axis(const ALLEGRO::MOUSE_STATE& state, std::int32_t axis) -> std::int32_t
	{
		return al_get_mouse_state_axis(&state, axis);
	}

	export inline auto can_get_mouse_cursor_position() -> bool
	{
		return al_can_get_mouse_cursor_position();
	}

	export inline auto get_mouse_cursor_position(std::int32_t& x, std::int32_t& y) -> bool
	{
		return al_get_mouse_cursor_position(&x, &y);
	}

	export inline auto grab_mouse(const ALLEGRO::DISPLAY& display) -> bool
	{
		return al_grab_mouse(display.get());
	}

	export inline auto ungrab_mouse() -> bool
	{
		return al_ungrab_mouse();
	}

	export inline auto set_mouse_wheel_precision(std::int32_t precision) -> void
	{
		al_set_mouse_wheel_precision(precision);
	}

	export inline auto get_mouse_wheel_precision() -> std::int32_t
	{
		return al_get_mouse_wheel_precision();
	}

	export inline auto get_mouse_event_source() -> ALLEGRO::EVENT_SOURCE
	{
		return 
		{
			::al_get_mouse_event_source(),

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>
#endif
		};
	}
}
