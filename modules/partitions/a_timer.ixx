export module allegro:timer;

import <allegro5/timer.h>;
import std;
import :common;
import :events;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using TIMER_DATA = ALLEGRO_TIMER;
	}

	export using TIMER = al::ptr<ALLEGRO::INTERNAL::TIMER_DATA>;
	export using CONST_TIMER = al::ptr<const ALLEGRO::INTERNAL::TIMER_DATA>;
}

namespace al
{
	export constexpr auto usecs_to_secs(double x) -> double { return ((x) / 1000000.0); }
	export constexpr auto msecs_to_secs(double x) -> double { return ((x) / 1000.0); }
	export constexpr auto bps_to_secs(double x) -> double { return (1.0 / (x)); }
	export constexpr auto bpm_to_secs(double x) -> double { return (60.0 / (x)); }

	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::TIMER_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::TIMER_DATA* ptr) const noexcept
		{
			al_destroy_timer(ptr);
		}
	};

	export inline auto create_timer(double seconds) -> ALLEGRO::TIMER
	{
		return wrap_ptr<ALLEGRO::INTERNAL::TIMER_DATA>(::al_create_timer(seconds));
	}

	export inline auto start_timer(ALLEGRO::TIMER& timer) -> void
	{
		al_start_timer(timer.get());
	}

	export inline auto stop_timer(ALLEGRO::TIMER& timer) -> void
	{
		al_stop_timer(timer.get());
	}

	export inline auto resume_timer(ALLEGRO::TIMER& timer) -> void
	{
		al_resume_timer(timer.get());
	}

	export inline auto get_timer_started(const ALLEGRO::TIMER& timer) -> bool
	{
		return al_get_timer_started(timer.get());
	}

	export inline auto get_timer_speed(const ALLEGRO::TIMER& timer) -> double
	{
		return al_get_timer_speed(timer.get());
	}

	export inline auto set_timer_speed(ALLEGRO::TIMER& timer, double speed_secs) -> void
	{
		al_set_timer_speed(timer.get(), speed_secs);
	}

	export inline auto get_timer_count(const ALLEGRO::TIMER& timer) -> std::int64_t
	{
		return al_get_timer_count(timer.get());
	}

	export inline auto set_timer_count(ALLEGRO::TIMER& timer, std::int64_t count) -> void
	{
		al_set_timer_count(timer.get(), count);
	}

	export inline auto add_timer_count(ALLEGRO::TIMER& timer, std::int64_t diff) -> void
	{
		al_add_timer_count(timer.get(), diff);
	}

	export inline auto get_timer_event_source(ALLEGRO::TIMER& timer) -> ALLEGRO::EVENT_SOURCE
	{
		return wrap_ptr<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>(al_get_timer_event_source(timer.get()));
	}
}
