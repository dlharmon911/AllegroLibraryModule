export module allegro:fullscreen_mode;

import <allegro5/fullscreen_mode.h>;
import std;
import :common;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using DISPLAY_MODE_DATA = ALLEGRO_DISPLAY_MODE;
	}

	export using DISPLAY_MODE = al::ptr<ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>;
	export using CONST_DISPLAY_MODE = al::ptr<const ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>;
}

namespace al
{
	static auto create_display_mode() -> ALLEGRO::INTERNAL::DISPLAY_MODE_DATA*
	{
		return new ALLEGRO::INTERNAL::DISPLAY_MODE_DATA();
	}

	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::DISPLAY_MODE_DATA* ptr) const noexcept
		{
			delete ptr;
		}
	};

	export inline auto get_display_mode(std::int32_t index) -> ALLEGRO::DISPLAY_MODE
	{
		ALLEGRO::DISPLAY_MODE rv = al::ptr<ALLEGRO::INTERNAL::DISPLAY_MODE_DATA>(create_display_mode());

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
