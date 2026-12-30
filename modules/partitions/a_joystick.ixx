export module allegro:joystick;

import <allegro5/joystick.h>;
import std;
import :common;
import :events;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using JOYSTICK_DATA = typename ALLEGRO_JOYSTICK;
	}

#ifdef USE_UNIQUE_PTR
	export using JOYSTICK = al::unique_ptr<ALLEGRO::INTERNAL::JOYSTICK_DATA, al_release_joystick>;
	export using CONST_JOYSTICK = al::unique_ptr<const ALLEGRO::INTERNAL::JOYSTICK_DATA, al::noop_deleter>;
#else
	export using JOYSTICK = al::unique_ptr<ALLEGRO::INTERNAL::JOYSTICK_DATA>;
	export using CONST_JOYSTICK = al::unique_ptr<const ALLEGRO::INTERNAL::JOYSTICK_DATA>;
#endif


	export using JOYSTICK_STATE = typename ALLEGRO_JOYSTICK_STATE;

	export constexpr std::int32_t JOYSTICK_FLAG_DIGITAL{ ALLEGRO_JOYFLAG_DIGITAL };
	export constexpr std::int32_t JOYSTICK_FLAG_ANALOGUE{ ALLEGRO_JOYFLAG_ANALOGUE };
}

namespace al
{
	export inline auto install_joystick() -> bool
	{
		return al_install_joystick();
	}

	export inline void uninstall_joystick()
	{
		return al_uninstall_joystick();
	}

	export inline auto is_joystick_installed() -> bool
	{
		return al_is_joystick_installed();
	}

	export inline auto reconfigure_joysticks() -> bool
	{
		return al_reconfigure_joysticks();
	}

	export inline auto get_num_joysticks() -> std::int32_t
	{
		return al_get_num_joysticks();
	}

	export inline auto get_joystick(std::int32_t joynumber) -> ALLEGRO::JOYSTICK
	{
		return
		{
			::al_get_joystick(joynumber),

#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::JOYSTICK_DATA>
#endif
		};
	}

	export inline auto get_joystick_active(ALLEGRO::JOYSTICK& joystick) -> bool
	{
		return al_get_joystick_active(joystick.get());
	}

	export inline auto get_joystick_name(ALLEGRO::JOYSTICK& joystick) -> const char*
	{
		return al_get_joystick_name(joystick.get());
	}

	export inline auto get_joystick_num_sticks(ALLEGRO::JOYSTICK& joystick) -> std::int32_t
	{
		return al_get_joystick_num_sticks(joystick.get());
	}

	export inline auto get_joystick_stick_flags(ALLEGRO::JOYSTICK& joystick, std::int32_t stick) -> std::int32_t
	{
		return al_get_joystick_stick_flags(joystick.get(), stick);
	}

	export inline auto get_joystick_stick_name(ALLEGRO::JOYSTICK& joystick, std::int32_t stick) -> const char*
	{
		return al_get_joystick_stick_name(joystick.get(), stick);
	}

	export inline auto get_joystick_num_axes(ALLEGRO::JOYSTICK& joystick, std::int32_t stick) -> std::int32_t
	{
		return al_get_joystick_num_axes(joystick.get(), stick);
	}

	export inline auto get_joystick_axis_name(ALLEGRO::JOYSTICK& joystick, std::int32_t stick, std::int32_t axis) -> const char*
	{
		return al_get_joystick_axis_name(joystick.get(), stick, axis);
	}

	export inline auto get_joystick_num_buttons(ALLEGRO::JOYSTICK& joystick) -> std::int32_t
	{
		return al_get_joystick_num_buttons(joystick.get());
	}

	export inline auto get_joystick_button_name(ALLEGRO::JOYSTICK& joystick, std::int32_t button) -> const char*
	{
		return al_get_joystick_button_name(joystick.get(), button);
	}

	export inline auto get_joystick_state(ALLEGRO::JOYSTICK& joystick, ALLEGRO::JOYSTICK_STATE& state) -> void
	{
		al_get_joystick_state(joystick.get(), &state);
	}

	export inline auto get_joystick_event_source() -> ALLEGRO::EVENT_SOURCE
	{
		return
		{
			::al_get_joystick_event_source(),
#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>
#endif
		};
	}
}
