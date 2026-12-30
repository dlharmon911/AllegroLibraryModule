export module allegro:bitmap;

import <allegro5/bitmap.h>;
import std;
import :common;
import :color;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using BITMAP_DATA = typename ALLEGRO_BITMAP;
	}

#ifdef USE_UNIQUE_PTR
	export using BITMAP = al::unique_ptr<ALLEGRO_BITMAP, al_destroy_bitmap>;
	export using CONST_BITMAP = al::unique_ptr<const ALLEGRO_BITMAP, al::noop_deleter>;
#else
	export using BITMAP = std::shared_ptr<ALLEGRO_BITMAP>;
	export using CONST_BITMAP = std::shared_ptr<const ALLEGRO_BITMAP>;
#endif

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export using BITMAP_WRAP = typename ALLEGRO_BITMAP_WRAP;
	export using BITMAP_BLENDER = typename struct BITMAP_BLENDER_TAG
	{
		std::int32_t operation{ 0 };
		std::int32_t source{ 0 };
		std::int32_t destination{ 0 };
	};
#endif

	export constexpr std::int32_t BITMAP_FLAG_MEMORY_BITMAP{ ALLEGRO_MEMORY_BITMAP };
	export constexpr std::int32_t BITMAP_FLAG_FORCE_LOCKING{ ALLEGRO_FORCE_LOCKING };
	export constexpr std::int32_t BITMAP_FLAG_NO_PRESERVE_TEXTURE{ ALLEGRO_NO_PRESERVE_TEXTURE };
	export constexpr std::int32_t BITMAP_FLAG_MIN_LINEAR{ ALLEGRO_MIN_LINEAR };
	export constexpr std::int32_t BITMAP_FLAG_MAG_LINEAR{ ALLEGRO_MAG_LINEAR };
	export constexpr std::int32_t BITMAP_FLAG_MIPMAP{ ALLEGRO_MIPMAP };
	export constexpr std::int32_t BITMAP_FLAG_VIDEO_BITMAP{ ALLEGRO_VIDEO_BITMAP };
	export constexpr std::int32_t BITMAP_FLAG_CONVERT_BITMAP{ ALLEGRO_CONVERT_BITMAP };

	namespace INTERNAL
	{
		export constexpr std::int32_t BITMAP_FLAG_KEEP_FORMAT{ _ALLEGRO_KEEP_BITMAP_FORMAT };
		export constexpr std::int32_t BITMAP_FLAG_ALPHA_TEST{ _ALLEGRO_ALPHA_TEST };
		export constexpr std::int32_t BITMAP_FLAG_INTERNAL_OPENGL{ _ALLEGRO_INTERNAL_OPENGL };
		export constexpr std::int32_t BITMAP_FLAG_PREMULTIPLIED_ALPHA{ _ALLEGRO_NO_PREMULTIPLIED_ALPHA };
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export constexpr std::int32_t BITMAP_WRAP_DEFAULT{ ALLEGRO_BITMAP_WRAP_DEFAULT };
	export constexpr std::int32_t BITMAP_WRAP_REPEAT{ ALLEGRO_BITMAP_WRAP_REPEAT };
	export constexpr std::int32_t BITMAP_WRAP_CLAMP{ ALLEGRO_BITMAP_WRAP_CLAMP };
	export constexpr std::int32_t BITMAP_WRAP_MIRROR{ ALLEGRO_BITMAP_WRAP_MIRROR };
#endif
}

namespace al
{
#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto get_new_bitmap_wrap(ALLEGRO::BITMAP_WRAP& u, ALLEGRO::BITMAP_WRAP& v) -> void
	{
		return ::al_get_new_bitmap_wrap(&u, &v);
	}

	export inline auto set_new_bitmap_wrap(const ALLEGRO::BITMAP_WRAP& u, const ALLEGRO::BITMAP_WRAP& v) -> void
	{
		return ::al_set_new_bitmap_wrap(u, v);
	}
#endif

	export inline auto set_new_bitmap_flags(std::int32_t flags) -> void
	{
		return ::al_set_new_bitmap_flags(flags);
	}

	export inline auto get_new_bitmap_flags() -> std::int32_t
	{
		return ::al_get_new_bitmap_flags();
	}

	export inline auto add_new_bitmap_flags(std::int32_t flags) -> void
	{
		return ::al_add_new_bitmap_flag(flags);
	}

	export inline auto get_bitmap_flags(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_flags(bitmap.get());
	}

	export inline auto set_new_bitmap_pixel_format(std::int32_t format) -> void
	{
		return ::al_set_new_bitmap_format(format);
	}

	export inline auto get_new_bitmap_pixel_format() -> std::int32_t
	{
		return ::al_get_new_bitmap_format();
	}

	export inline auto get_bitmap_pixel_format(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_format(bitmap.get());
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto get_new_bitmap_depth() -> std::int32_t
	{
		return ::al_get_new_bitmap_depth();
	}

	export inline auto set_new_bitmap_depth(std::int32_t depth) -> void
	{
		::al_set_new_bitmap_depth(depth);
	}

	export inline auto get_bitmap_depth(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_depthbitmap.get();
	}

	export inline auto get_new_bitmap_samples() -> std::int32_t
	{
		return ::al_get_new_bitmap_samples();
	}

	export inline auto set_bitmap_new_samples(std::int32_t samples) -> void
	{
		::al_set_new_bitmap_samples(samples);
	}

	export inline auto get_bitmap_samples(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_samplesbitmap.get();
	}
#endif

	export inline auto get_bitmap_width(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_width(bitmap.get());
	}

	export inline auto get_bitmap_height(const ALLEGRO::BITMAP& bitmap) -> std::int32_t
	{
		return ::al_get_bitmap_height(bitmap.get());
	}

	export inline auto get_pixel(const ALLEGRO::BITMAP& bitmap, float x, float y) -> ALLEGRO::COLOR
	{
		return (ALLEGRO::COLOR)al_get_pixel(bitmap.get(), x, y);
	}

	export inline auto create_bitmap(std::int32_t width, std::int32_t height) -> ALLEGRO::BITMAP
	{
		return 
		{
			::al_create_bitmap(width, height),

#ifdef USE_UNIQUE_PTR	
			{ true }
#else
			al_destroy_bitmap
#endif
		};
	}

	export inline auto create_sub_bitmap(const ALLEGRO::BITMAP& parent, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) -> ALLEGRO::BITMAP
	{
		return 
		{
			::al_create_sub_bitmap((parent.get()), x, y, width, height),

#ifdef USE_UNIQUE_PTR	
			{ true }
#else
			al_destroy_bitmap
#endif
	};
	}

	export inline auto reparent_sub_bitmap(const ALLEGRO::BITMAP& bitmap, ALLEGRO::BITMAP& parent, std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) -> void
	{
		::al_reparent_bitmap(bitmap.get(), (parent.get()), x, y, width, height);
	}

	export inline auto convert_mask_to_alpha(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& mask_color) -> void
	{
		::al_convert_mask_to_alpha(bitmap.get(), mask_color);
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)

	export inline auto get_blender() -> ALLEGRO::BITMAP_BLENDER
	{
		ALLEGRO::BITMAP_BLENDER rv;

		::al_get_bitmap_blender(&rv.operation, &rv.source, &rv.destination);

		return rv;
	}

	export inline auto set_blender(const ALLEGRO::BITMAP_BLENDER& blender) -> void
	{
		::al_set_bitmap_blender(blender.operation, blender.source, blender.destination);
	}

	export inline auto reset_blender() -> void
	{
		::al_reset_bitmap_blender();
	}

	export inline auto get_separate_blender(ALLEGRO::BITMAP_BLENDER& blender, ALLEGRO::BITMAP_BLENDER& alpha) -> void
	{
		::al_get_separate_bitmap_blender(&blender.operation, &blender.source, &blender.destination, &alpha.operation, &alpha.source, &alpha.destination);
	}

	export inline auto set_separate_blender(const ALLEGRO::BITMAP_BLENDER& blender, const ALLEGRO::BITMAP_BLENDER& alpha) -> void
	{
		::al_set_separate_bitmap_blender(blender.operation, blender.source, blender.destination, alpha.operation, alpha.source, alpha.destination);
	}

	export inline auto get_blend_color() -> ALLEGRO::COLOR
	{
		return ::al_get_bitmap_blend_color();
	}

	export inline auto set_blend_color(const ALLEGRO::COLOR color) -> void
	{
		::al_set_bitmap_blend_color(color);
	}
#endif

	export inline auto get_clipping_rectangle(std::int32_t& x, std::int32_t& y, std::int32_t& width, std::int32_t& height) -> void
	{
		::al_get_clipping_rectangle(&x, &y, &width, &height);
	}

	export inline auto set_clipping_rectangle(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) -> void
	{
		::al_set_clipping_rectangle(x, y, width, height);
	}

	export inline auto reset_clipping() -> void
	{
		::al_reset_clipping_rectangle();
	}

	export inline auto get_parent(const ALLEGRO::BITMAP& bitmap) -> ALLEGRO::BITMAP
	{
		return
		{
			::al_get_parent_bitmap(bitmap.get()), 

#ifdef USE_UNIQUE_PTR	
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::BITMAP_DATA>
#endif
		};

	}

	export inline auto get_parent_bitmap_x(const ALLEGRO::BITMAP& parent) -> std::int32_t
	{
		return ::al_get_bitmap_x((parent.get()));
	}

	export inline auto get_parent_bitmap_y(const ALLEGRO::BITMAP& parent) -> std::int32_t
	{
		return ::al_get_bitmap_y((parent.get()));
	}

	export inline auto is_sub_bitmap(const ALLEGRO::BITMAP& bitmap) -> bool
	{
		return ::al_is_sub_bitmap(bitmap.get());
	}

	export inline auto clone_bitmap(const ALLEGRO::BITMAP& bitmap) -> ALLEGRO::BITMAP
	{
		return 
		{
			::al_clone_bitmap(bitmap.get()),

#ifdef USE_UNIQUE_PTR	
			{ true }
#else
			al_destroy_bitmap
#endif
		};
	}

	export inline auto convert_to_video_bitmap(const ALLEGRO::BITMAP& bitmap) -> void
	{
		::al_convert_bitmap(bitmap.get());
	}

	export inline auto convert_memory_bitmaps_to_video_bitmaps(ALLEGRO::BITMAP& bitmap) -> void
	{
		::al_convert_memory_bitmaps();
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_SRC)
	export inline auto backup_dirty_bitmap(ALLEGRO::BITMAP& bitmap) -> void
	{
		::al_backup_dirty_bitmapbitmap.get();
	}
#endif
}
