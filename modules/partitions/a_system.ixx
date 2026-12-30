export module allegro:system;

import <allegro5/system.h>;
import <memory>;
import <string>;
import <functional>;
import std;
import :common;
import :config;
import :path;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using SYSTEM_DATA = typename ALLEGRO_SYSTEM;
	}

#ifdef USE_UNIQUE_PTR
	export using SYSTEM = al::unique_ptr<ALLEGRO::INTERNAL::SYSTEM_DATA, al::noop_deleter>;
#else
	export using SYSTEM = al::unique_ptr<ALLEGRO::INTERNAL::SYSTEM_DATA>;
#endif

	export constexpr std::int32_t SYSTEM_ID_UNKNOWN{ ALLEGRO_SYSTEM_ID_UNKNOWN };
	export constexpr std::int32_t SYSTEM_ID_XGLX{ ALLEGRO_SYSTEM_ID_XGLX };
	export constexpr std::int32_t SYSTEM_ID_WINDOWS{ ALLEGRO_SYSTEM_ID_WINDOWS };
	export constexpr std::int32_t SYSTEM_ID_MACOSX{ ALLEGRO_SYSTEM_ID_MACOSX };
	export constexpr std::int32_t SYSTEM_ID_ANDROID{ ALLEGRO_SYSTEM_ID_ANDROID };
	export constexpr std::int32_t SYSTEM_ID_IPHONE{ ALLEGRO_SYSTEM_ID_IPHONE };
	export constexpr std::int32_t SYSTEM_ID_GP2XWIZ{ ALLEGRO_SYSTEM_ID_GP2XWIZ };
	export constexpr std::int32_t SYSTEM_ID_RASPBERRYPI{ ALLEGRO_SYSTEM_ID_RASPBERRYPI };
	export constexpr std::int32_t SYSTEM_ID_SDL{ ALLEGRO_SYSTEM_ID_SDL };

	export constexpr std::int32_t RESOURCES_PATH{ ALLEGRO_RESOURCES_PATH };
	export constexpr std::int32_t TEMP_PATH{ ALLEGRO_TEMP_PATH };
	export constexpr std::int32_t USER_DATA_PATH{ ALLEGRO_USER_DATA_PATH };
	export constexpr std::int32_t USER_HOME_PATH{ ALLEGRO_USER_HOME_PATH };
	export constexpr std::int32_t USER_SETTINGS_PATH{ ALLEGRO_USER_SETTINGS_PATH };
	export constexpr std::int32_t USER_DOCUMENTS_PATH{ ALLEGRO_USER_DOCUMENTS_PATH };
	export constexpr std::int32_t EXENAME_PATH{ ALLEGRO_EXENAME_PATH };
	export constexpr std::int32_t LAST_PATH{ ALLEGRO_LAST_PATH };
}

namespace al
{
	export inline bool init()
	{
		return al_install_system(ALLEGRO_VERSION_INT, atexit);
	}

	export inline bool install_system(std::int32_t version, std::function<std::int32_t(void (*)(void))>& atexit_function)
	{
		return al_install_system(version, atexit_function.target<std::int32_t(void (*)(void))>());
	}

	export inline void uninstall_system()
	{
		al_uninstall_system();
	}

	export inline bool is_system_installed()
	{
		return al_is_system_installed();
	}

	export inline ALLEGRO::SYSTEM get_system_driver()
	{
		return 
		{
			::al_get_system_driver(),

#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::SYSTEM_DATA>
#endif
		};
	}

	export inline ALLEGRO::CONFIG get_system_config()
	{
		return 
		{
			::al_get_system_config(),

#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::CONFIG_DATA>
#endif
		};
	}

	export inline std::int32_t get_system_id()
	{
		return al_get_system_id();
	}

	export inline auto get_standard_path(std::int32_t id) -> ALLEGRO::PATH
	{
		return 
		{
			::al_get_standard_path(id),

#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::PATH_DATA>
#endif
		};
	}

	export inline void set_exe_name(const char* path)
	{
		al_set_exe_name(path);
	}

	export inline void set_org_name(const char* org_name)
	{
		al_set_org_name(org_name);
	}

	export inline void set_app_name(const char* app_name)
	{
		al_set_app_name(app_name);
	}

	export inline const char* get_org_name()
	{
		return (const char*)al_get_org_name();
	}

	export inline const char* al_get_app_name()
	{
		return al_get_app_name();
	}

	export inline bool inhibit_screensaver(bool inhibit)
	{
		return al_inhibit_screensaver(inhibit);
	}
}
