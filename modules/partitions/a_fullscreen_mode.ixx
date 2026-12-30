export module allegro:fullscreen_mode;

import <allegro5/fullscreen_mode.h>;
import std;
import :common;
import :memory;


export auto al_destroy_display_mode(ALLEGRO_DISPLAY_MODE* ptr) -> void
{
	delete ptr;
}

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using DISPLAY_MODE_DATA = ALLEGRO_DISPLAY_MODE;
	}

#ifdef USE_UNIQUE_PTR
	export using DISPLAY_MODE = al::unique_ptr<ALLEGRO::INTERNAL::DISPLAY_MODE_DATA, al_destroy_display_mode>;
	export using CONST_DISPLAY_MODE = al::unique_ptr<const ALLEGRO::INTERNAL::DISPLAY_MODE_DATA, al::noop_deleter>;
#else
	export using DISPLAY_MODE = al::unique_ptr<ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>;
	export using CONST_DISPLAY_MODE = al::unique_ptr<const ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>;
#endif
}

namespace al
{
	static auto create_display_mode() -> ALLEGRO::INTERNAL::DISPLAY_MODE_DATA*
	{
		return new ALLEGRO::INTERNAL::DISPLAY_MODE_DATA();
	}

	export inline auto get_display_mode(std::int32_t index) -> ALLEGRO::DISPLAY_MODE
	{
		ALLEGRO::DISPLAY_MODE rv{ create_display_mode(),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_display_mode
#endif
		};

		if (rv)
		{
			al_get_display_mode(index, rv.get());
		}

		return rv;
	}

	export inline auto get_num_display_modes() -> std::int32_t
	{
		return al_get_num_display_modes();
	}
}
