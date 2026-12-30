export module allegro:config;

import <allegro5/config.h>;
import std;
import :common;
import :memory;
import :file;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using CONFIG_DATA = typename ALLEGRO_CONFIG;
	}

	export using CONFIG = typename al::ptr<ALLEGRO::INTERNAL::CONFIG_DATA>;
	export using CONST_CONFIG = typename al::ptr<const ALLEGRO::INTERNAL::CONFIG_DATA>;
	export using CONFIG_SECTION = typename ALLEGRO_CONFIG_SECTION;
	export using CONFIG_ENTRY = typename ALLEGRO_CONFIG_ENTRY;
}

namespace al
{
	template <>
	struct ptr_deleter<ALLEGRO_CONFIG>
	{
		void operator()(ALLEGRO_CONFIG* ptr) const noexcept
		{
			al_destroy_config(ptr);
		}
	};

	export inline auto create_config() -> ALLEGRO::CONFIG
	{
		return wrap_ptr<ALLEGRO::INTERNAL::CONFIG_DATA>(al_create_config());
	}

	export inline auto add_config_section(ALLEGRO::CONFIG& config, const char* name) -> void
	{
		al_add_config_section(config.get(), name);
	}

	export inline auto set_config_value(ALLEGRO::CONFIG& config, const char* section, const char* key, const char* value) -> void
	{
		al_set_config_value(config.get(), section, key, value);
	}

	export inline auto add_config_comment(ALLEGRO::CONFIG& config, const char* section, const char* comment) -> void
	{
		al_add_config_comment(config.get(), section, comment);
	}

	export inline auto get_config_value(const ALLEGRO::CONST_CONFIG& config, const char* section, const char* key) -> const char*
	{
		return (const char*)al_get_config_value(config.get(), section, key);
	}

	export inline auto load_config_file(const char* filename) -> ALLEGRO::CONFIG
	{
		return wrap_ptr<ALLEGRO::INTERNAL::CONFIG_DATA>(al_load_config_file(filename));
	}

	export inline auto load_config_file_f(const ALLEGRO::FILE& file) -> ALLEGRO::CONFIG
	{
		return wrap_ptr<ALLEGRO::INTERNAL::CONFIG_DATA>(al_load_config_file_f(file.get()));
	}

	export inline auto save_config_file(const char* filename, const ALLEGRO::CONST_CONFIG& config) -> bool
	{
		return al_save_config_file(filename, config.get());
	}

	export inline auto save_config_file_f(const ALLEGRO::FILE& file, const ALLEGRO::CONST_CONFIG& config) -> bool
	{
		return al_save_config_file_f(file.get(), config.get());
	}

	export inline auto merge_config_into(ALLEGRO::CONFIG& master, const ALLEGRO::CONST_CONFIG& add) -> void
	{
		al_merge_config_into(master.get(), add.get());
	}

	export inline auto merge_config(const ALLEGRO::CONST_CONFIG& cfg1, const ALLEGRO::CONST_CONFIG& cfg2) -> ALLEGRO::CONFIG
	{
		return wrap_ptr<ALLEGRO::INTERNAL::CONFIG_DATA>(al_merge_config(cfg1.get(), cfg2.get()));
	}

	export inline auto remove_config_section(ALLEGRO::CONFIG& config, const char* section) -> bool
	{
		return al_remove_config_section(config.get(), section);
	}

	export inline auto remove_config_key(ALLEGRO::CONFIG& config, const char* section, const char* key) -> bool
	{
		return al_remove_config_key(config.get(), section, key);
	}

	export inline auto get_first_config_section(const ALLEGRO::CONFIG& config, ALLEGRO::CONFIG_SECTION& iterator) -> const char*
	{
		ALLEGRO::CONFIG_SECTION* section{ &iterator };
		return (const char*)al_get_first_config_section(config.get(), &section);
	}

	export inline auto get_next_config_section(ALLEGRO::CONFIG_SECTION& iterator) -> const char*
	{
		ALLEGRO::CONFIG_SECTION* section{ &iterator };
		return (const char*)al_get_next_config_section(&section);
	}

	export inline auto get_first_config_entry(const ALLEGRO::CONFIG& config, const char* section, ALLEGRO::CONFIG_ENTRY& iterator) -> const char*
	{
		ALLEGRO::CONFIG_ENTRY* entry{ &iterator };
		return (const char*)al_get_first_config_entry(config.get(), section, &entry);
	}

	export inline auto get_next_config_entry(ALLEGRO::CONFIG_ENTRY& iterator) -> const char*
	{
		ALLEGRO::CONFIG_ENTRY* entry{ &iterator };
		return (const char*)al_get_next_config_entry(&entry);
	}
}
