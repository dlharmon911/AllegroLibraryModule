export module allegro:bitmap.lock;

import <allegro5/bitmap_lock.h>;
import std;
import :common;
import :bitmap;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using BITMAP_LOCKED_REGION_DATA = typename ALLEGRO_LOCKED_REGION;
	}

	export using BITMAP_LOCKED_REGION = std::shared_ptr<ALLEGRO::INTERNAL::BITMAP_LOCKED_REGION_DATA>;
	export constexpr std::int32_t LOCK_READ_WRITE{ ALLEGRO_LOCK_READWRITE };
	export constexpr std::int32_t LOCK_READ_ONLY{ ALLEGRO_LOCK_READONLY };
	export constexpr std::int32_t LOCK_WRITE_ONLY{ ALLEGRO_LOCK_WRITEONLY };
}

namespace al
{
	export inline auto lock_bitmap(const ALLEGRO::BITMAP& bitmap, std::int32_t format, std::int32_t flags) -> ALLEGRO::BITMAP_LOCKED_REGION
	{
		return wrap_non_owning<ALLEGRO::INTERNAL::BITMAP_LOCKED_REGION_DATA>(al_lock_bitmap(bitmap.get(), format, flags));
	}

	export inline auto lock_bitmap_region(const ALLEGRO::BITMAP& bitmap, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, std::int32_t format, std::int32_t flags) -> ALLEGRO::BITMAP_LOCKED_REGION
	{
		return wrap_non_owning<ALLEGRO::INTERNAL::BITMAP_LOCKED_REGION_DATA>(al_lock_bitmap_region(bitmap.get(), x, y, width, height, format, flags));
	}

	export inline auto lock_bitmap_blocked(const ALLEGRO::BITMAP& bitmap, std::int32_t flags) -> ALLEGRO::BITMAP_LOCKED_REGION
	{
		return wrap_non_owning<ALLEGRO::INTERNAL::BITMAP_LOCKED_REGION_DATA>(al_lock_bitmap_blocked(bitmap.get(), flags));
	}

	export inline auto lock_bitmap_region_blocked(const ALLEGRO::BITMAP& bitmap, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, std::int32_t flags) -> ALLEGRO::BITMAP_LOCKED_REGION
	{
		return wrap_non_owning<ALLEGRO::INTERNAL::BITMAP_LOCKED_REGION_DATA>(al_lock_bitmap_region_blocked(bitmap.get(), x, y, width, height, flags));
	}

	export inline auto unlock_bitmap(const ALLEGRO::BITMAP& bitmap) -> void
	{
		al_unlock_bitmap(bitmap.get());
	}

	export inline auto is_bitmap_locked(const ALLEGRO::BITMAP& bitmap) -> bool
	{
		return al_is_bitmap_locked(bitmap.get());
	}
}
