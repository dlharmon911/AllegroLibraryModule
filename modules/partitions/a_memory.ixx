export module allegro:memory;

import <allegro5/memory.h>;
import std;
import :common;

namespace ALLEGRO
{
	export using MEMORY_INTERFACE = ALLEGRO_MEMORY_INTERFACE;
}

namespace al
{
	export inline auto set_memory_interface(ALLEGRO::MEMORY_INTERFACE& iface) -> void
	{
		al_set_memory_interface(&iface);
	}

	export inline auto malloc_with_context(size_t n, std::int32_t line, const char* file, const char* func) -> void*
	{
		return al_malloc_with_context(n, line, file, func);
	}

	export inline auto free_with_context(void* ptr, std::int32_t line, const char* file, const char* func) -> void
	{
		al_free_with_context(ptr, line, file, func);
	}

	export inline auto realloc_with_context(void* ptr, size_t n, std::int32_t line, const char* file, const char* func) -> void*
	{
		return al_realloc_with_context(ptr, n, line, file, func);
	}

	export inline auto calloc_with_context(size_t count, size_t n, std::int32_t line, const char* file, const char* func) -> void*
	{
		return al_calloc_with_context(count, n, line, file, func);
	}
}
