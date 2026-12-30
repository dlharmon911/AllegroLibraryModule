export module allegro:monitor;

import <allegro5/monitor.h>;
import std;

namespace ALLEGRO
{
	export using MONITOR_INFO = ALLEGRO_MONITOR_INFO;

	export inline constexpr std::int32_t DEFAULT_DISPLAY_ADAPTER{ ALLEGRO_DEFAULT_DISPLAY_ADAPTER };
}

namespace al
{
	export inline auto get_num_video_adapters() -> std::int32_t
	{
		return al_get_num_video_adapters();
	}

	export inline auto get_monitor_info(std::int32_t adapter, ALLEGRO::MONITOR_INFO& info) -> bool
	{
		return al_get_monitor_info(adapter, &info);
	}

	export inline auto get_monitor_dpi(std::int32_t adapter) -> std::int32_t
	{
		return al_get_monitor_dpi(adapter);
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto get_monitor_refresh_rate(std::int32_t adapter) -> std::int32_t
	{
		return al_get_monitor_refresh_rate(adapter);
	}
#endif
}
