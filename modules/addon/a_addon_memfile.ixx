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
		return 
		{
			al_open_memfile(data, size, mode),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_file
#endif
		};
	}
}
