export module allegro.ttf_addon;

import <allegro5/allegro_font.h>;
import <allegro5/allegro_ttf.h>;
import allegro;
import allegro.font_addon;
import std;

namespace ALLEGRO
{
	export inline constexpr std::uint32_t FLAG_TTF_NO_KERNING{ ALLEGRO_TTF_NO_KERNING };
	export inline constexpr std::uint32_t FLAG_TTF_MONOCHROME{ ALLEGRO_TTF_MONOCHROME };
	export inline constexpr std::uint32_t FLAG_TTF_NO_AUTOHINT{ ALLEGRO_TTF_NO_AUTOHINT };
}

namespace al
{
	namespace ttf_addon
	{
		export inline auto init() -> bool
		{
			return al_init_ttf_addon();
		}

		export inline auto is_initialized() -> bool
		{
			return al_is_ttf_addon_initialized();
		}

		export inline auto shutdown() -> void
		{
			al_shutdown_ttf_addon();
		}

		export inline auto get_version() -> std::uint32_t
		{
			return al_get_allegro_ttf_version();
		}
	}

	export inline auto load_ttf_font(const char* filename, std::int32_t size, std::int32_t flags) -> ALLEGRO::FONT
	{
		return 
		{
			::al_load_ttf_font(filename, size, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto load_ttf_font_f(ALLEGRO::FILE& file, const char* filename, std::int32_t size, std::int32_t flags) -> ALLEGRO::FONT
	{
		return {::al_load_ttf_font_f(file.get(), filename, size, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto load_ttf_font_stretch(const char* filename, std::int32_t size_x, std::int32_t size_y, std::int32_t flags) -> ALLEGRO::FONT
	{
		return {al_load_ttf_font_stretch(filename, size_x, size_y, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto load_ttf_font_stretch_f(ALLEGRO::FILE& file, const char* filename, std::int32_t size_x, std::int32_t size_y, std::int32_t flags) -> ALLEGRO::FONT
	{
		return {al_load_ttf_font_stretch_f(file.get(), filename, size_x, size_y, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}
}
