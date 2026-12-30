export module allegro:path;

import <allegro5/path.h>;
import std;
import :common;
import :memory;
import :utf8;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using PATH_DATA = ALLEGRO_PATH;
	}

#ifdef USE_UNIQUE_PTR
	export using PATH = al::unique_ptr<ALLEGRO::INTERNAL::PATH_DATA, al_destroy_path>;
	export using CONST_PATH = al::unique_ptr<const ALLEGRO::INTERNAL::PATH_DATA, al::noop_deleter>;
#else
	export using PATH = al::unique_ptr<ALLEGRO::INTERNAL::PATH_DATA>;
	export using CONST_PATH = al::unique_ptr < const ALLEGRO::INTERNAL::PATH_DATA>;
#endif

	export inline constexpr char NATIVE_PATH_SEP = ALLEGRO_NATIVE_PATH_SEP;
	export inline constexpr char NATIVE_DRIVE_SEP = ALLEGRO_NATIVE_DRIVE_SEP;
}

namespace al
{
	export inline auto create_path(const char* str) -> ALLEGRO::PATH
	{
		return { ::al_create_path(str),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_path
#endif
		};
	}

	export inline auto create_path_for_directory(const char* str) -> ALLEGRO::PATH
	{
		return
		{
			::al_create_path_for_directory(str),

#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_path
#endif
		};
	}

	export inline auto clone_path(const ALLEGRO::PATH& path) -> ALLEGRO::PATH
	{
		return 
		{
			al_clone_path(path.get()),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_path
#endif
		};
	}

	export inline auto get_path_num_components(const ALLEGRO::PATH& path) -> std::int32_t
	{
		return al_get_path_num_components(path.get());
	}

	export inline auto get_path_component(const ALLEGRO::PATH& path, std::int32_t i) -> const char*
	{
		return (const char*)al_get_path_component(path.get(), i);
	}

	export inline auto replace_path_component(ALLEGRO::PATH& path, std::int32_t i, const char* s) -> void
	{
		al_replace_path_component(path.get(), i, s);
	}

	export inline auto remove_path_component(ALLEGRO::PATH& path, std::int32_t i) -> void
	{
		al_remove_path_component(path.get(), i);
	}

	export inline auto insert_path_component(ALLEGRO::PATH& path, std::int32_t i, const char* s) -> void
	{
		al_insert_path_component(path.get(), i, s);
	}

	export inline auto get_path_tail(const ALLEGRO::PATH& path) -> const char*
	{
		return (const char*)al_get_path_tail(path.get());
	}

	export inline auto drop_path_tail(ALLEGRO::PATH& path) -> void
	{
		al_drop_path_tail(path.get());
	}

	export inline auto append_path_component(ALLEGRO::PATH& path, const char* s) -> void
	{
		al_append_path_component(path.get(), s);
	}

	export inline auto join_paths(ALLEGRO::PATH& path, const ALLEGRO::PATH& tail) -> bool
	{
		return al_join_paths(path.get(), tail.get());
	}

	export inline auto rebase_path(const ALLEGRO::PATH& head, ALLEGRO::PATH& tail) -> bool
	{
		return al_rebase_path(head.get(), tail.get());
	}

	export inline auto path_cstr(const ALLEGRO::PATH& path, char delim) -> const char*
	{
		return (const char*)al_path_cstr(path.get(), delim);
	}

	export inline auto path_ustr(const ALLEGRO::PATH& path, char delim) -> ALLEGRO::USTRING
	{
		return 
		{
			::al_ustr_dup(al_path_ustr(path.get(), delim)),

#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto set_path_drive(ALLEGRO::PATH& path, const char* drive) -> void
	{
		al_set_path_drive(path.get(), drive);
	}

	export inline auto get_path_drive(const ALLEGRO::PATH& path) -> const char*
	{
		return (const char*)al_get_path_drive(path.get());
	}

	export inline auto set_path_filename(ALLEGRO::PATH& path, const char* filename) -> void
	{
		al_set_path_filename(path.get(), filename);
	}

	export inline auto get_path_filename(const ALLEGRO::PATH& path) -> const char*
	{
		return (const char*)al_get_path_filename(path.get());
	}

	export inline auto get_path_extension(const ALLEGRO::PATH& path) -> const char*
	{
		return (const char*)al_get_path_extension(path.get());
	}

	export inline auto set_path_extension(ALLEGRO::PATH& path, const char* extension) -> bool
	{
		return al_set_path_extension(path.get(), extension);
	}

	export inline auto get_path_basename(const ALLEGRO::PATH& path) -> const char*
	{
		return (const char*)al_get_path_basename(path.get());
	}

	export inline auto make_path_canonical(ALLEGRO::PATH& path) -> bool
	{
		return al_make_path_canonical(path.get());
	}
}
