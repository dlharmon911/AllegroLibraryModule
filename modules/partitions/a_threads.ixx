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

	export using THREAD = typename al::ptr<ALLEGRO::INTERNAL::THREAD_DATA>;
	export using CONST_THREAD = typename al::ptr<const ALLEGRO::INTERNAL::THREAD_DATA>;
	export using MUTEX = typename al::ptr<ALLEGRO::INTERNAL::MUTEX_DATA>;
	export using CONST_MUTEX = typename al::ptr<const ALLEGRO::INTERNAL::MUTEX_DATA>;
	export using COND = typename al::ptr<ALLEGRO::INTERNAL::COND_DATA>;
	export using CONST_COND = typename al::ptr<const ALLEGRO::INTERNAL::COND_DATA>;
}

namespace al
{
	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::THREAD_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::THREAD_DATA* ptr) const noexcept
		{
			al_destroy_thread(ptr);
		}
	};

	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::MUTEX_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::MUTEX_DATA* ptr) const noexcept
		{
			al_destroy_mutex(ptr);
		}
	};

	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::COND_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::COND_DATA* ptr) const noexcept
		{
			al_destroy_cond(ptr);
		}
	};

	export inline auto create_thread(void* (*proc)(ALLEGRO::INTERNAL::THREAD_DATA* thread, void* arg), void* arg) -> ALLEGRO::THREAD
	{
		if (!proc)
		{
			return {};
		}

		return wrap_ptr<ALLEGRO::INTERNAL::THREAD_DATA>(al_create_thread(proc, arg));
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto create_thread_with_stacksize(void* (*proc)(ALLEGRO::THREAD_DATA_PTR thread, void* arg), void* arg, size_t stacksize) -> ALLEGRO::THREAD
	{
		return wrap_ptr<ALLEGRO::INTERNAL::THREAD_DATA>(al_create_thread_with_stacksize(proc, arg, stacksize));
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
		return wrap_ptr<ALLEGRO::INTERNAL::MUTEX_DATA>(al_create_mutex());
	}

	export inline auto create_mutex_recursive() -> ALLEGRO::MUTEX
	{
		return wrap_ptr<ALLEGRO::INTERNAL::MUTEX_DATA>(al_create_mutex_recursive());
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
		return wrap_ptr<ALLEGRO::INTERNAL::COND_DATA>(al_create_cond());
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
