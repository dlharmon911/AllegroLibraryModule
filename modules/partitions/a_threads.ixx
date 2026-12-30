export module allegro:threads;

import <allegro5/threads.h>;
import std;
import :common;
import :memory;
import :altime;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using THREAD_DATA = typename ALLEGRO_THREAD;
		export using MUTEX_DATA = typename ALLEGRO_MUTEX;
		export using COND_DATA = typename ALLEGRO_COND;
	}

#ifdef USE_UNIQUE_PTR
	export using THREAD = al::unique_ptr<ALLEGRO::INTERNAL::THREAD_DATA, al_destroy_thread>;
	export using CONST_THREAD = al::unique_ptr<const ALLEGRO::INTERNAL::THREAD_DATA, al::noop_deleter>;
	export using MUTEX = al::unique_ptr<ALLEGRO::INTERNAL::MUTEX_DATA, al_destroy_mutex>;
	export using CONST_MUTEX = al::unique_ptr<const ALLEGRO::INTERNAL::MUTEX_DATA, al::noop_deleter>;
	export using COND = al::unique_ptr<ALLEGRO::INTERNAL::COND_DATA, al_destroy_cond>;
	export using CONST_COND = al::unique_ptr<const ALLEGRO::INTERNAL::COND_DATA, al::noop_deleter>;
#else
	export using THREAD = al::unique_ptr<ALLEGRO::INTERNAL::THREAD_DATA>;
	export using CONST_THREAD = al::unique_ptr<const ALLEGRO::INTERNAL::THREAD_DATA>;
	export using MUTEX = al::unique_ptr<ALLEGRO::INTERNAL::MUTEX_DATA>;
	export using CONST_MUTEX = al::unique_ptr<const ALLEGRO::INTERNAL::MUTEX_DATA>;
	export using COND = al::unique_ptr<ALLEGRO::INTERNAL::COND_DATA>;
	export using CONST_COND = al::unique_ptr<const ALLEGRO::INTERNAL::COND_DATA>;
#endif
}

namespace al
{
	export inline auto create_thread(void* (*proc)(ALLEGRO::INTERNAL::THREAD_DATA* thread, void* arg), void* arg) -> ALLEGRO::THREAD
	{
		if (!proc)
		{
			return {};
		}

		return 
		{
			::al_create_thread(proc, arg),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_thread
#endif
		};
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto create_thread_with_stacksize(void* (*proc)(ALLEGRO::THREAD_DATA_PTR thread, void* arg), void* arg, size_t stacksize) -> ALLEGRO::THREAD
	{
		return 
		{ 
			::al_create_thread_with_stacksize(proc, arg, stacksize),
#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_thread
#endif
		};
	}
#endif

	export inline auto start_thread(ALLEGRO::THREAD& outer) -> void
	{
		al_start_thread(outer.get());
	}

	export inline auto join_thread(ALLEGRO::THREAD& outer, void** ret_value) -> void
	{
		return al_join_thread(outer.get(), ret_value);
	}

	export inline auto set_thread_should_stop(ALLEGRO::THREAD& outer) -> void
	{
		al_set_thread_should_stop(outer.get());
	}

	export inline auto get_thread_should_stop(ALLEGRO::THREAD& outer) -> bool
	{
		return al_get_thread_should_stop(outer.get());
	}

	export inline auto run_detached_thread(void* (*proc)(void* arg), void* arg) -> void
	{
		if (!proc)
		{
			return;
		}

		al_run_detached_thread(proc, arg);
	}

	export inline auto create_mutex() -> ALLEGRO::MUTEX
	{
		return 
		{
			::al_create_mutex(),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_mutex
#endif
		};
	}

	export inline auto create_mutex_recursive() -> ALLEGRO::MUTEX
	{
		return 
		{
			::al_create_mutex_recursive(),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_mutex
#endif
		};
	}

	export inline auto lock_mutex(ALLEGRO::MUTEX& mutex) -> void
	{
		al_lock_mutex(mutex.get());
	}

	export inline auto unlock_mutex(ALLEGRO::MUTEX& mutex) -> void
	{
		al_unlock_mutex(mutex.get());
	}

	export inline auto create_cond() -> ALLEGRO::COND
	{
		return 
		{
			::al_create_cond(),

#ifdef USE_UNIQUE_PTR
		{ true }
#else
		al_destroy_cond
#endif
		};
	}

	export inline auto wait_cond(ALLEGRO::COND& cond, ALLEGRO::MUTEX& mutex) -> void
	{
		return al_wait_cond(cond.get(), mutex.get());
	}

	export inline auto wait_cond_until(ALLEGRO::COND& cond, ALLEGRO::MUTEX& mutex, const ALLEGRO::TIMEOUT& timeout) -> std::int32_t
	{
		return al_wait_cond_until(cond.get(), mutex.get(), &timeout);
	}

	export inline auto broadcast_cond(ALLEGRO::COND& cond) -> void
	{
		return al_broadcast_cond(cond.get());
	}

	export inline auto signal_cond(ALLEGRO::COND& cond) -> void
	{
		return al_signal_cond(cond.get());
	}
}
