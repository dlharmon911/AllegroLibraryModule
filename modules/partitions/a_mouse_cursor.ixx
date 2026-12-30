export module allegro:mouse_cursor;

import <allegro5/mouse_cursor.h>;
import std;
import :common;
import :bitmap;
import :display;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using MOUSE_CURSOR_DATA = typename ALLEGRO_MOUSE_CURSOR;
	}

#ifdef USE_UNIQUE_PTR
	export using MOUSE_CURSOR = al::unique_ptr<ALLEGRO::INTERNAL::MOUSE_CURSOR_DATA, al_destroy_mouse_cursor>;
	export using CONST_MOUSE_CURSOR = al::unique_ptr<const ALLEGRO::INTERNAL::MOUSE_CURSOR_DATA, al::noop_deleter>;
#else
	export using MOUSE_CURSOR = al::unique_ptr<ALLEGRO::INTERNAL::MOUSE_CURSOR_DATA>;
	export using CONST_MOUSE_CURSOR = al::unique_ptr<const ALLEGRO::INTERNAL::MOUSE_CURSOR_DATA>;
#endif

	export using SYSTEM_MOUSE_CURSOR = ALLEGRO_SYSTEM_MOUSE_CURSOR;

	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_NONE{ ALLEGRO_SYSTEM_MOUSE_CURSOR_NONE };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_DEFAULT{ ALLEGRO_SYSTEM_MOUSE_CURSOR_DEFAULT };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_ARROW{ ALLEGRO_SYSTEM_MOUSE_CURSOR_ARROW };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_BUSY{ ALLEGRO_SYSTEM_MOUSE_CURSOR_BUSY };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_QUESTION{ ALLEGRO_SYSTEM_MOUSE_CURSOR_QUESTION };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_EDIT{ ALLEGRO_SYSTEM_MOUSE_CURSOR_EDIT };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_MOVE{ ALLEGRO_SYSTEM_MOUSE_CURSOR_MOVE };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_N{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_N };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_W{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_W };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_S{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_S };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_E{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_E };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_NW{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_NW };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_SW{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_SW };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_SE{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_SE };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_RESIZE_NE{ ALLEGRO_SYSTEM_MOUSE_CURSOR_RESIZE_NE };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_PROGRESS{ ALLEGRO_SYSTEM_MOUSE_CURSOR_PROGRESS };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_PRECISION{ ALLEGRO_SYSTEM_MOUSE_CURSOR_PRECISION };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_LINK{ ALLEGRO_SYSTEM_MOUSE_CURSOR_LINK };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_ALT_SELECT{ ALLEGRO_SYSTEM_MOUSE_CURSOR_ALT_SELECT };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_UNAVAILABLE{ ALLEGRO_SYSTEM_MOUSE_CURSOR_UNAVAILABLE };
	export constexpr std::int32_t SYSTEM_MOUSE_CURSOR_COUNT{ ALLEGRO_NUM_SYSTEM_MOUSE_CURSORS };
}

namespace al
{
	export inline auto create_mouse_cursor(const ALLEGRO::BITMAP& sprite, std::int32_t focus_x, std::int32_t focus_y) -> ALLEGRO::MOUSE_CURSOR
	{
		return 
		{
			al_create_mouse_cursor(sprite.get(), focus_x, focus_y),
#ifdef USE_UNIQUE_PTR	
			{ true }
#else
			al_destroy_mouse_cursor
#endif
		};
	}

	export inline auto set_mouse_cursor(const ALLEGRO::DISPLAY& display, const ALLEGRO::MOUSE_CURSOR& cursor) -> bool
	{
		return al_set_mouse_cursor(display.get(), cursor.get());
	}

	export inline auto set_system_mouse_cursor(const ALLEGRO::DISPLAY& display, const ALLEGRO::SYSTEM_MOUSE_CURSOR& cursor_id) -> bool
	{
		return al_set_system_mouse_cursor(display.get(), cursor_id);
	}

	export inline auto show_mouse_cursor(const ALLEGRO::DISPLAY& display) -> bool
	{
		return al_show_mouse_cursor(display.get());
	}

	export inline auto hide_mouse_cursor(const ALLEGRO::DISPLAY& display) -> bool
	{
		return al_hide_mouse_cursor(display.get());
	}
}
