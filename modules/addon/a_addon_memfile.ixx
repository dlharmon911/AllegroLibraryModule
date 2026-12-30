export module allegro.memfile_addon;

import <allegro5/allegro_memfile.h>;
import allegro;
import std;

namespace al
{
	namespace memfile_addon
	{
		export inline auto get_version() -> std::uint32_t
		{
			return al_get_allegro_memfile_version();
		}
	}

	export inline auto fopen(void* data, std::int64_t size, const char* mode) -> ALLEGRO::FILE
	{
		return wrap_ptr<ALLEGRO::INTERNAL::FILE_DATA>(al_open_memfile(data, size, mode));
	}
}
