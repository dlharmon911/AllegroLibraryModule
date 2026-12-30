export module allegro:file;

import <cstdarg>;
import <cstdio>;
import <allegro5/file.h>;
import std;
import :common;
import :utf8;
import :path;
import :memory;

export inline auto al_destroy_file(ALLEGRO_FILE* file) -> void
{
	al_fclose(file);
}

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using FILE_DATA = typename ALLEGRO_FILE;
	}

#ifdef USE_UNIQUE_PTR
	export using FILE = al::unique_ptr<ALLEGRO::INTERNAL::FILE_DATA, al_destroy_file>;
	export using CONST_FILE = al::unique_ptr<const ALLEGRO::INTERNAL::FILE_DATA, al::noop_deleter>;
#else
	export using FILE = al::unique_ptr<ALLEGRO::INTERNAL::FILE_DATA>;
	export using CONST_FILE = al::unique_ptr<const ALLEGRO::INTERNAL::FILE_DATA>;
#endif

	export using FILE_INTERFACE = typename ALLEGRO_FILE_INTERFACE;
	export using FILE_SEEK = typename ALLEGRO_SEEK;

	export constexpr std::int32_t FILE_SEEK_SET{ ALLEGRO_SEEK_SET };
	export constexpr std::int32_t FILE_SEEK_CUR{ ALLEGRO_SEEK_CUR };
	export constexpr std::int32_t FILE_SEEK_END{ ALLEGRO_SEEK_END };
}

namespace al
{
	export inline auto fopen(const char* path, const char* mode) -> ALLEGRO::FILE
	{
		return 
		{
			al_fopen(path, mode),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto fopen_interface(const ALLEGRO::FILE_INTERFACE& vtable, const char* path, const char* mode) -> ALLEGRO::FILE
	{
		return 
		{
			::al_fopen_interface(&vtable, path, mode),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto create_file_handle(const ALLEGRO::FILE_INTERFACE& vtable, void* userdata) -> ALLEGRO::FILE
	{
		return 
		{
			::al_create_file_handle(&vtable, userdata),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto fread(const ALLEGRO::FILE& file, void* ptr, size_t size) -> size_t
	{
		return al_fread(file.get(), ptr, size);
	}

	export inline auto fwrite(const ALLEGRO::FILE& file, const void* ptr, size_t size) -> size_t
	{
		return al_fwrite(file.get(), ptr, size);
	}

	export inline auto fflush(const ALLEGRO::FILE& file) -> bool
	{
		return al_fflush(file.get());
	}

	export inline auto ftell(const ALLEGRO::FILE& file) -> std::int64_t
	{
		return al_ftell(file.get());
	}

	export inline auto fseek(const ALLEGRO::FILE& file, std::int64_t offset, std::int32_t whence) -> bool
	{
		return al_fseek(file.get(), offset, whence);
	}

	export inline auto feof(const ALLEGRO::FILE& file) -> bool
	{
		return al_feof(file.get());
	}

	export inline auto ferror(const ALLEGRO::FILE& file) -> std::int32_t
	{
		return al_ferror(file.get());
	}

	export inline auto ferrmsg(const ALLEGRO::FILE& file) -> const char*
	{
		return (const char*)al_ferrmsg(file.get());
	}

	export inline auto fclearerr(const ALLEGRO::FILE& file) -> void
	{
		al_fclearerr(file.get());
	}

	export inline auto fungetc(const ALLEGRO::FILE& file, std::int32_t c) -> std::int32_t
	{
		return al_fungetc(file.get(), c);
	}

	export inline auto fsize(const ALLEGRO::FILE& file) -> std::int64_t
	{
		return al_fsize(file.get());
	}

	export inline auto fgetc(const ALLEGRO::FILE& file) -> std::int32_t
	{
		return al_fgetc(file.get());
	}

	export inline auto fputc(const ALLEGRO::FILE& file, std::int32_t c) -> std::int32_t
	{
		return al_fputc(file.get(), c);
	}

	export inline auto fread16le(const ALLEGRO::FILE& file) -> std::int16_t
	{
		return al_fread16le(file.get());
	}

	export inline auto fread16be(const ALLEGRO::FILE& file) -> std::int16_t
	{
		return al_fread16be(file.get());
	}

	export inline auto fwrite16le(const ALLEGRO::FILE& file, std::int16_t w) -> size_t
	{
		return al_fwrite16le(file.get(), w);
	}

	export inline auto fwrite16be(const ALLEGRO::FILE& file, std::int16_t w) -> size_t
	{
		return al_fwrite16be(file.get(), w);
	}

	export inline auto fread32le(const ALLEGRO::FILE& file) -> std::int32_t
	{
		return al_fread32le(file.get());
	}

	export inline auto fread32be(const ALLEGRO::FILE& file) -> std::int32_t
	{
		return al_fread32be(file.get());
	}

	export inline auto fwrite32le(const ALLEGRO::FILE& file, std::int32_t l) -> size_t
	{
		return al_fwrite32le(file.get(), l);
	}

	export inline auto fwrite32be(const ALLEGRO::FILE& file, std::int32_t l) -> size_t
	{
		return al_fwrite32be(file.get(), l);
	}

	export inline auto fgets(const ALLEGRO::FILE& file, char* buffer, size_t max) -> char*
	{
		return al_fgets(file.get(), buffer, max);
	}

	export inline auto fget_ustr(const ALLEGRO::FILE& file) -> ALLEGRO::USTRING
	{
		return 
		{
			::al_fget_ustr(file.get()),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto fputs(const ALLEGRO::FILE& file, const char* p) -> std::int32_t
	{
		return al_fputs(file.get(), p);
	}

	export inline auto fput_ustr(const ALLEGRO::FILE& file, const ALLEGRO::USTRING& p) -> size_t
	{
		return al_fwrite(file.get(), (const void*)al::c_str(p), al::ustr_size(p));
	}

	export inline auto fprintf(const ALLEGRO::FILE& file, const char* format, ...) -> std::int32_t
	{
		std::int32_t result{ -1 };
		va_list arglist{};

		va_start(arglist, format);
		result = al_vfprintf(file.get(), format, arglist);
		va_end(arglist);
		return result;
	}

	export inline auto vfprintf(const ALLEGRO::FILE& file, const char* format, va_list args) -> std::int32_t
	{
		return al_vfprintf(file.get(), format, args);
	}

	export inline auto fopen_fd(std::int32_t fd, const char* mode) -> ALLEGRO::FILE
	{
		return 
		{
			::al_fopen_fd(fd, mode),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto make_temp_file(const char* filename_template, ALLEGRO::PATH& return_path) -> ALLEGRO::FILE
	{
		if (!filename_template)
		{
			return ALLEGRO::FILE{ nullptr };
		}

		if (!return_path)
		{
			return ALLEGRO::FILE{ nullptr };
		}

		ALLEGRO::INTERNAL::PATH_DATA* return_path_ptr{ return_path.get() };

		return 
		{
			::al_make_temp_file(filename_template, &return_path_ptr),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto fopen_slice(const ALLEGRO::FILE& file, size_t initial_size, const char* mode) -> ALLEGRO::FILE
	{
		return 
		{
			::al_fopen_slice(file.get(), initial_size, mode),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_file
#endif
		};
	}

	export inline auto get_new_file_interface() -> const ALLEGRO::FILE_INTERFACE&
	{
		return *al_get_new_file_interface();
	}

	export inline auto set_new_file_interface(const ALLEGRO::FILE_INTERFACE& interface) -> void
	{
		al_set_new_file_interface(&interface);
	}

	export inline auto set_standard_file_interface() -> void
	{
		al_set_standard_file_interface();
	}

	export inline auto get_file_userdata(const ALLEGRO::FILE& file) -> void*
	{
		return al_get_file_userdata(file.get());
	}
}
