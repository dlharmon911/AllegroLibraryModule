export module allegro:events;

import <allegro5/events.h>;
import std;
import :common;
import :debug;
import :error;
import :altime;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using EVENT_QUEUE_DATA = typename ALLEGRO_EVENT_QUEUE;
		export using EVENT_SOURCE_DATA = typename ALLEGRO_EVENT_SOURCE;
	}

#ifdef USE_UNIQUE_PTR
	export using EVENT_QUEUE = al::unique_ptr<ALLEGRO::INTERNAL::EVENT_QUEUE_DATA, al_destroy_event_queue>;
	export using CONST_EVENT_QUEUE = al::unique_ptr<const ALLEGRO::INTERNAL::EVENT_QUEUE_DATA, al::noop_deleter>;
	export using EVENT_SOURCE = al::unique_ptr<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA, al::noop_deleter>;
	export using CONST_EVENT_SOURCE = al::unique_ptr<const ALLEGRO::INTERNAL::EVENT_SOURCE_DATA, al::noop_deleter>;
#else
	export using EVENT_QUEUE = al::unique_ptr<ALLEGRO::INTERNAL::EVENT_QUEUE_DATA>;
	export using CONST_EVENT_QUEUE = al::unique_ptr<const ALLEGRO::INTERNAL::EVENT_QUEUE_DATA>;
	export using EVENT_SOURCE = al::unique_ptr<ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>;
	export using CONST_EVENT_SOURCE = al::unique_ptr<const ALLEGRO::INTERNAL::EVENT_SOURCE_DATA>;
#endif


	export using EVENT_TYPE = typename ALLEGRO_EVENT_TYPE;

	export constexpr std::int32_t EVENT_TYPE_JOYSTICK_AXIS{ ALLEGRO_EVENT_JOYSTICK_AXIS };
	export constexpr std::int32_t EVENT_TYPE_JOYSTICK_BUTTON_DOWN{ ALLEGRO_EVENT_JOYSTICK_BUTTON_DOWN };
	export constexpr std::int32_t EVENT_TYPE_JOYSTICK_BUTTON_UP{ ALLEGRO_EVENT_JOYSTICK_BUTTON_UP };
	export constexpr std::int32_t EVENT_TYPE_JOYSTICK_CONFIGURATION{ ALLEGRO_EVENT_JOYSTICK_CONFIGURATION };
	export constexpr std::int32_t EVENT_TYPE_KEY_DOWN{ ALLEGRO_EVENT_KEY_DOWN };
	export constexpr std::int32_t EVENT_TYPE_KEY_CHAR{ ALLEGRO_EVENT_KEY_CHAR };
	export constexpr std::int32_t EVENT_TYPE_KEY_UP{ ALLEGRO_EVENT_KEY_UP };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_AXES{ ALLEGRO_EVENT_MOUSE_AXES };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_BUTTON_DOWN{ ALLEGRO_EVENT_MOUSE_BUTTON_DOWN };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_BUTTON_UP{ ALLEGRO_EVENT_MOUSE_BUTTON_UP };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_ENTER_DISPLAY{ ALLEGRO_EVENT_MOUSE_ENTER_DISPLAY };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_LEAVE_DISPLAY{ ALLEGRO_EVENT_MOUSE_LEAVE_DISPLAY };
	export constexpr std::int32_t EVENT_TYPE_MOUSE_WARPED{ ALLEGRO_EVENT_MOUSE_WARPED };
	export constexpr std::int32_t EVENT_TYPE_TIMER{ ALLEGRO_EVENT_TIMER };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_EXPOSE{ ALLEGRO_EVENT_DISPLAY_EXPOSE };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_RESIZE{ ALLEGRO_EVENT_DISPLAY_RESIZE };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_CLOSE{ ALLEGRO_EVENT_DISPLAY_CLOSE };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_LOST{ ALLEGRO_EVENT_DISPLAY_LOST };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_FOUND{ ALLEGRO_EVENT_DISPLAY_FOUND };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_SWITCH_IN{ ALLEGRO_EVENT_DISPLAY_SWITCH_IN };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_SWITCH_OUT{ ALLEGRO_EVENT_DISPLAY_SWITCH_OUT };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_ORIENTATION{ ALLEGRO_EVENT_DISPLAY_ORIENTATION };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_HALT_DRAWING{ ALLEGRO_EVENT_DISPLAY_HALT_DRAWING };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_RESUME_DRAWING{ ALLEGRO_EVENT_DISPLAY_RESUME_DRAWING };
	export constexpr std::int32_t EVENT_TYPE_TOUCH_BEGIN{ ALLEGRO_EVENT_TOUCH_BEGIN };
	export constexpr std::int32_t EVENT_TYPE_TOUCH_END{ ALLEGRO_EVENT_TOUCH_END };
	export constexpr std::int32_t EVENT_TYPE_TOUCH_MOVE{ ALLEGRO_EVENT_TOUCH_MOVE };
	export constexpr std::int32_t EVENT_TYPE_TOUCH_CANCEL{ ALLEGRO_EVENT_TOUCH_CANCEL };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_CONNECTED{ ALLEGRO_EVENT_DISPLAY_CONNECTED };
	export constexpr std::int32_t EVENT_TYPE_DISPLAY_DISCONNECTED{ ALLEGRO_EVENT_DISPLAY_DISCONNECTED };
	export constexpr std::int32_t EVENT_TYPE_DROP{ ALLEGRO_EVENT_DROP };

	export using ANY_EVENT = typename ALLEGRO_ANY_EVENT;
	export using DISPLAY_EVENT = typename ALLEGRO_DISPLAY_EVENT;
	export using JOYSTICK_EVENT = typename ALLEGRO_JOYSTICK_EVENT;
	export using KEYBOARD_EVENT = typename ALLEGRO_KEYBOARD_EVENT;
	export using MOUSE_EVENT = typename ALLEGRO_MOUSE_EVENT;
	export using TIMER_EVENT = typename ALLEGRO_TIMER_EVENT;
	export using TOUCH_EVENT = typename ALLEGRO_TOUCH_EVENT;
	export using USER_EVENT = typename ALLEGRO_USER_EVENT;
	export using DROP_EVENT = typename ALLEGRO_DROP_EVENT;
	export using EVENT = typename ALLEGRO_EVENT;
}

namespace al
{
	export inline auto init_user_event_source(const ALLEGRO::EVENT_SOURCE& source) -> void
	{
		al_init_user_event_source(source.get());
	}

	export inline auto emit_user_event(const ALLEGRO::EVENT_SOURCE& source, ALLEGRO::EVENT& user_event, void (*dtor)(ALLEGRO::USER_EVENT*)) -> bool
	{
		return al_emit_user_event(source.get(), &user_event, dtor);
	}

	export inline auto unref_user_event(ALLEGRO::USER_EVENT& event) -> void
	{
		al_unref_user_event(&event);
	}

	export inline auto set_event_source_data(const ALLEGRO::EVENT_SOURCE& source, intptr_t data) -> void
	{
		al_set_event_source_data(source.get(), data);
	}

	export inline auto get_event_source_data(const ALLEGRO::EVENT_SOURCE& source) -> intptr_t
	{
		return al_get_event_source_data(source.get());
	}

	export inline auto create_event_queue() -> ALLEGRO::EVENT_QUEUE
	{
		return
		{
			::al_create_event_queue(),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_event_queue
#endif
		};
	}

	export inline auto is_event_source_registered(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT_SOURCE source) -> bool
	{
		return al_is_event_source_registered(queue.get(), source.get());
	}

	export inline auto register_event_source(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT_SOURCE source) -> void
	{
		al_register_event_source(queue.get(), source.get());
	}

	export inline auto unregister_event_source(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT_SOURCE source) -> void
	{
		al_unregister_event_source(queue.get(), source.get());
	}

	export inline auto pause_event_queue(const ALLEGRO::EVENT_QUEUE& queue, bool pause) -> void
	{
		al_pause_event_queue(queue.get(), pause);
	}

	export inline auto is_event_queue_paused(const ALLEGRO::EVENT_QUEUE& queue) -> bool
	{
		return al_is_event_queue_paused(queue.get());
	}

	export inline auto is_event_queue_empty(const ALLEGRO::EVENT_QUEUE& queue) -> bool
	{
		return al_is_event_queue_empty(queue.get());
	}

	export inline auto get_next_event(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT& ret_event) -> bool
	{
		return al_get_next_event(queue.get(), &ret_event);
	}

	export inline auto peek_next_event(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT& ret_event) -> bool
	{
		return al_peek_next_event(queue.get(), &ret_event);
	}

	export inline auto drop_next_event(const ALLEGRO::EVENT_QUEUE& queue) -> bool
	{
		return al_drop_next_event(queue.get());
	}

	export inline auto flush_event_queue(const ALLEGRO::EVENT_QUEUE& queue) -> void
	{
		al_flush_event_queue(queue.get());
	}

	export inline auto wait_for_event(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT& ret_event) -> void
	{
		al_wait_for_event(queue.get(), &ret_event);
	}

	export inline auto wait_for_event_timed(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT& ret_event, float seconds) -> bool
	{
		return al_wait_for_event_timed(queue.get(), &ret_event, seconds);
	}

	export inline auto wait_for_event_until(const ALLEGRO::EVENT_QUEUE& queue, ALLEGRO::EVENT& ret_event, ALLEGRO::TIMEOUT& timeout) -> bool
	{
		return al_wait_for_event_until(queue.get(), &ret_event, &timeout);
	}
}
