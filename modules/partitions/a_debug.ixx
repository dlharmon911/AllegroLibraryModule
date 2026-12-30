export module allegro:debug;

import <allegro5/debug.h>;
import std;
import :common;

namespace al
{
	export inline auto _trace_prefix(const char* channel, std::int32_t level, const char* file, std::int32_t line, const char* function) -> bool
	{
		return _al_trace_prefix(channel, level, file, line, function);
	}

	export template <typename... Args> inline auto _trace_suffix_args(const char* format, Args&&... args) -> void
	{
		auto buffer{ internal::to_string(format, std::forward<Args>(args)...) };
		_al_trace_suffix(buffer.c_str());
	}

	export inline auto _user_assert_handler(const char* expr, const char* file, std::int32_t line, const char* func) -> void
	{
		_al_user_assert_handler(expr, file, line, func);
	}

	export inline auto register_assert_handler(void (*handler)(const char* expr, const char* file, std::int32_t line, const char* func)) -> void
	{
		if (!handler)
		{
			return;
		}

		al_register_assert_handler((void (*)(const char*, const char*, std::int32_t, const char*))handler);
	}

	export inline auto register_trace_handler(void (*handler)(const char*)) -> void
	{
		if (!handler)
		{
			return;
		}

		al_register_trace_handler((void (*)(const char*))handler);
	}
}
