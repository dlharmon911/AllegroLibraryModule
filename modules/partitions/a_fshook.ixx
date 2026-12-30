export module allegro:fshook;

import <allegro5/fshook.h>;
import std;
import :common;
import :file;
import :path;
import :memory;

export using ::off_t;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using FS_ENTRY_DATA = typename ALLEGRO_FS_ENTRY;
		export using FS_INTERFACE_DATA = typename ALLEGRO_FS_INTERFACE;
	}

#ifdef USE_UNIQUE_PTR
	export using FS_ENTRY = al::unique_ptr<ALLEGRO::INTERNAL::FS_ENTRY_DATA, al_destroy_fs_entry>;
	export using CONST_FS_ENTRY = al::unique_ptr<const ALLEGRO::INTERNAL::FS_ENTRY_DATA, al::noop_deleter>;
	export using FS_INTERFACE = al::unique_ptr<ALLEGRO::INTERNAL::FS_INTERFACE_DATA, al::noop_deleter>;
	export using CONST_FS_INTERFACE = al::unique_ptr<const ALLEGRO::INTERNAL::FS_INTERFACE_DATA, al::noop_deleter>;
#else
	export using FS_ENTRY = al::unique_ptr<ALLEGRO::INTERNAL::FS_ENTRY_DATA>;
	export using CONST_FS_ENTRY = al::unique_ptr<const ALLEGRO::INTERNAL::FS_ENTRY_DATA>;
	export using FS_INTERFACE = al::unique_ptr<ALLEGRO::INTERNAL::FS_INTERFACE_DATA>;
	export using CONST_FS_INTERFACE = al::unique_ptr<const ALLEGRO::INTERNAL::FS_INTERFACE_DATA>;
#endif

	export using FILE_MODE = typename ALLEGRO_FILE_MODE;
	export using FOR_EACH_FS_ENTRY_RESULT = typename ALLEGRO_FOR_EACH_FS_ENTRY_RESULT;

	export constexpr std::int32_t FILE_MODE_READ{ ALLEGRO_FILEMODE_READ };
	export constexpr std::int32_t FILE_MODE_WRITE{ ALLEGRO_FILEMODE_WRITE };
	export constexpr std::int32_t FILE_MODE_EXECUTE{ ALLEGRO_FILEMODE_EXECUTE };
	export constexpr std::int32_t FILE_MODE_HIDDEN{ ALLEGRO_FILEMODE_HIDDEN };
	export constexpr std::int32_t FILE_MODE_ISFILE{ ALLEGRO_FILEMODE_ISFILE };
	export constexpr std::int32_t FILE_MODE_ISDIR{ ALLEGRO_FILEMODE_ISDIR };

	export constexpr std::int32_t FOR_EACH_FS_ENTRY_ERROR{ ALLEGRO_FOR_EACH_FS_ENTRY_ERROR };
	export constexpr std::int32_t FOR_EACH_FS_ENTRY_OK{ ALLEGRO_FOR_EACH_FS_ENTRY_OK };
	export constexpr std::int32_t FOR_EACH_FS_ENTRY_SKIP{ ALLEGRO_FOR_EACH_FS_ENTRY_SKIP };
	export constexpr std::int32_t FOR_EACH_FS_ENTRY_STOP{ ALLEGRO_FOR_EACH_FS_ENTRY_STOP };
}

namespace al
{
	export inline auto create_fs_entry(const char* path) -> ALLEGRO::FS_ENTRY
	{
		return 
		{
			::al_create_fs_entry(path),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_fs_entry
#endif
		};
	}

	export inline auto get_fs_entry_name(const ALLEGRO::FS_ENTRY& entry) -> const char*
	{
		return (const char*)al_get_fs_entry_name(entry.get());
	}

	export inline auto update_fs_entry(const ALLEGRO::FS_ENTRY& entry) -> bool
	{
		return al_update_fs_entry(entry.get());
	}

	export inline auto get_fs_entry_mode(const ALLEGRO::FS_ENTRY& entry) -> std::uint32_t
	{
		return al_get_fs_entry_mode(entry.get());
	}

	export inline auto get_fs_entry_atime(const ALLEGRO::FS_ENTRY& entry) -> time_t
	{
		return al_get_fs_entry_atime(entry.get());
	}

	export inline auto get_fs_entry_mtime(const ALLEGRO::FS_ENTRY& entry) -> time_t
	{
		return al_get_fs_entry_mtime(entry.get());
	}

	export inline auto get_fs_entry_ctime(const ALLEGRO::FS_ENTRY& entry) -> time_t
	{
		return al_get_fs_entry_ctime(entry.get());
	}

	export inline auto get_fs_entry_size(const ALLEGRO::FS_ENTRY& entry) -> off_t
	{
		return al_get_fs_entry_size(entry.get());
	}

	export inline auto fs_entry_exists(const ALLEGRO::FS_ENTRY& entry) -> bool
	{
		return al_fs_entry_exists(entry.get());
	}

	export inline auto remove_fs_entry(const ALLEGRO::FS_ENTRY& entry) -> bool
	{
		return al_remove_fs_entry(entry.get());
	}

	export inline auto open_directory(const ALLEGRO::FS_ENTRY& entry) -> bool
	{
		return al_open_directory(entry.get());
	}

	export inline auto read_directory(const ALLEGRO::FS_ENTRY& entry) -> ALLEGRO::FS_ENTRY
	{
		return
		{
			::al_read_directory(entry.get()),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_destroy_fs_entry
#endif
		};
	}

	export inline auto close_directory(const ALLEGRO::FS_ENTRY& entry) -> bool
	{
		return al_close_directory(entry.get());
	}

	export inline auto filename_exists(const char* path) -> bool
	{
		return al_filename_exists(path);
	}

	export inline auto remove_filename(const char* path) -> bool
	{
		return al_remove_filename(path);
	}

	export inline auto get_current_directory() -> const char*
	{
		return al_get_current_directory();
	}

	export inline auto change_directory(const char* path) -> bool
	{
		return al_change_directory(path);
	}

	export inline auto make_directory(const char* path) -> bool
	{
		return al_make_directory(path);
	}

	export inline auto open_fs_entry(const ALLEGRO::FS_ENTRY& entry, const char* mode) -> ALLEGRO::FILE
	{
		return 
		{
			::al_open_fs_entry(entry.get(), mode),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto for_each_fs_entry(ALLEGRO::FS_ENTRY& dir, std::int32_t(*callback)(ALLEGRO_FS_ENTRY* entry, void* extra), void* extra) -> std::int32_t
	{
		return al_for_each_fs_entry(dir.get(), callback, extra);
	}

	export inline auto get_fs_interface() -> ALLEGRO::CONST_FS_INTERFACE
	{
		return 
		{
			::al_get_fs_interface(),

#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<const ALLEGRO::INTERNAL::FS_INTERFACE_DATA>
#endif
		};
	}

	export inline auto set_fs_interface(const ALLEGRO::FS_INTERFACE& vtable) -> void
	{
		al_set_fs_interface(vtable.get());
	}

	export inline auto set_standard_fs_interface() -> void
	{
		al_set_standard_fs_interface();
	}
}
