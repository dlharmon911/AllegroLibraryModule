export module allegro.font_addon;

import <allegro5/allegro_font.h>;
import allegro;
import std;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using FONT_DATA = typename ALLEGRO_FONT;
	}

#ifdef USE_UNIQUE_PTR
	export using FONT = al::unique_ptr<ALLEGRO::INTERNAL::FONT_DATA, al_destroy_font>;
	export using CONST_FONT = al::unique_ptr<const ALLEGRO::INTERNAL::FONT_DATA, al::noop_deleter>;
#else
	export using FONT = std::shared_ptr<ALLEGRO::INTERNAL::FONT_DATA>;
	export using CONST_FONT = std::shared_ptr<const ALLEGRO::INTERNAL::FONT_DATA>;
#endif



#ifdef ALLEGRO_GLYPH
	export using FONT_GLYPH = typename ALLEGRO_GLYPH;
#endif

	export constexpr std::int32_t FLAG_NO_KERNING{ ALLEGRO_NO_KERNING };
	export constexpr std::int32_t FLAG_ALIGN_LEFT{ ALLEGRO_ALIGN_LEFT };
	export constexpr std::int32_t FLAG_ALIGN_CENTRE{ ALLEGRO_ALIGN_CENTRE };
	export constexpr std::int32_t FLAG_ALIGN_CENTER{ ALLEGRO_ALIGN_CENTER };
	export constexpr std::int32_t FLAG_ALIGN_RIGHT{ ALLEGRO_ALIGN_RIGHT };
	export constexpr std::int32_t FLAG_ALIGN_INTEGER{ ALLEGRO_ALIGN_INTEGER };
	export constexpr std::int32_t FLAG_NO_PREMULTIPLIED_ALPHA{ ALLEGRO_NO_PREMULTIPLIED_ALPHA };
}

namespace al
{
	export inline auto register_font_loader(const char* ext, ALLEGRO::INTERNAL::FONT_DATA*(*loader)(const char* filename, std::int32_t size, std::int32_t flags)) -> bool
	{
		return al_register_font_loader(ext, loader);
	}

	export inline auto load_bitmap_font(const char* filename) -> ALLEGRO::FONT
	{
		return
		{
			::al_load_bitmap_font(filename),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto load_bitmap_font_flags(const char* filename, std::int32_t flags) -> ALLEGRO::FONT
	{
		return
		{
			::al_load_bitmap_font_flags(filename, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto load_font(const char* filename, std::int32_t size, std::int32_t flags) -> ALLEGRO::FONT
	{
		return
		{
			::al_load_font(filename, size, flags),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto grab_font_from_bitmap(ALLEGRO::BITMAP& bmp, std::int32_t n, const std::int32_t ranges[]) -> ALLEGRO::FONT
	{
		return
		{
			::al_grab_font_from_bitmap((ALLEGRO::INTERNAL::BITMAP_DATA*)bmp.get(), n, ranges),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto create_builtin_font() -> ALLEGRO::FONT
	{
		return
		{
			::al_create_builtin_font(),
#ifdef USE_UNIQUE_PTR
			 { true }
#else
			al_destroy_font
#endif
		};
	}

	export inline auto draw_ustr(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, std::int32_t flags, const ALLEGRO::USTRING& ustring) -> void
	{
		return al_draw_ustr(font.get(), color, x, y, flags, ustring.get());
	}

	export inline auto draw_text(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, std::int32_t flags, const char* text) -> void
	{
		return al_draw_text(font.get(), color, x, y, flags, text);
	}

	export inline auto draw_justified_text(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x1, float x2, float y, float diff, std::int32_t flags, const char* text) -> void
	{
		return al_draw_justified_text(font.get(), color, x1, x2, y, diff, flags, text);
	}

	export inline auto draw_justified_ustr(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x1, float x2, float y, float diff, std::int32_t flags, const ALLEGRO::USTRING& ustring) -> void
	{
		return al_draw_justified_ustr(font.get(), color, x1, x2, y, diff, flags, ustring.get());
	}

	export template <typename... Args> inline auto draw_textf(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, std::int32_t flags, const char* format, Args&&... args) -> void
	{
		auto buffer = internal::to_string(format, std::forward<Args>(args)...);
		al_draw_text(font.get(), color, x, y, flags, buffer.c_str());
	}

	export template <typename... Args> inline auto draw_justified_textf(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x1, float x2, float y, float diff, std::int32_t flags, const char* format, Args&&... args) -> void
	{
		auto buffer = internal::to_string(format, std::forward<Args>(args)...);
		al_draw_justified_text(font.get(), color, x1, x2, y, diff, flags, buffer.c_str());
	}

	export inline auto get_text_width(const ALLEGRO::FONT& font, const char* str) -> std::int32_t
	{
		return al_get_text_width(font.get(), str);
	}

	export inline auto get_ustr_width(const ALLEGRO::FONT& font, const ALLEGRO::USTRING& ustring) -> std::int32_t
	{
		return al_get_ustr_width(font.get(), ustring.get());
	}

	export inline auto get_font_line_height(const ALLEGRO::FONT& font) -> std::int32_t
	{
		return al_get_font_line_height(font.get());
	}

	export inline auto get_font_ascent(const ALLEGRO::FONT& font) -> std::int32_t
	{
		return al_get_font_ascent(font.get());
	}

	export inline auto get_font_descent(const ALLEGRO::FONT& font) -> std::int32_t
	{
		return al_get_font_descent(font.get());
	}

	export inline auto get_ustr_dimensions(const ALLEGRO::FONT& font, const ALLEGRO::USTRING& ustring, std::int32_t& x1, std::int32_t& y1, std::int32_t& x2, std::int32_t& y2) -> void
	{
		al_get_ustr_dimensions(font.get(), ustring.get(), &x1, &y1, &x2, &y2);
	}

	export inline auto get_text_dimensions(const ALLEGRO::FONT& font, const char* text, std::int32_t& x1, std::int32_t& y1, std::int32_t& x2, std::int32_t& y2) -> void
	{
		al_get_text_dimensions(font.get(), text, &x1, &y1, &x2, &y2);
	}

	export inline auto get_font_ranges(const ALLEGRO::FONT& font, std::int32_t ranges_count, std::int32_t* ranges) -> std::int32_t
	{
		return al_get_font_ranges(font.get(), ranges_count, ranges);
	}

	export inline auto draw_glyph(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, std::int32_t codepoint) -> void
	{
		al_draw_glyph(font.get(), color, x, y, codepoint);
	}

	export inline auto get_glyph_width(const ALLEGRO::FONT& font, std::int32_t codepoint) -> std::int32_t
	{
		return al_get_glyph_width(font.get(), codepoint);
	}

	export inline auto get_glyph_dimensions(const ALLEGRO::FONT& font, std::int32_t codepoint, std::int32_t& x1, std::int32_t& y1, std::int32_t& x2, std::int32_t& y2) -> bool
	{
		return al_get_glyph_dimensions(font.get(), codepoint, &x1, &y1, &x2, &y2);
	}

	export inline auto get_glyph_advance(const ALLEGRO::FONT& font, std::int32_t codepoint1, std::int32_t codepoint2) -> std::int32_t
	{
		return al_get_glyph_advance(font.get(), codepoint1, codepoint2);
	}

#if defined(ALLEGRO_UNSTABLE) || defined(ALLEGRO_INTERNAL_UNSTABLE) || defined(ALLEGRO_FONT_SRC)
	export inline auto get_glyph(const ALLEGRO::FONT& font, std::int32_t prev_codepoint, std::int32_t codepoint, ALLEGRO_GLYPH& glyph) -> bool
	{
		return al_get_glyph(font.get(), prev_codepoint, codepoint, &glyph);
	}
#endif

	export inline auto draw_multiline_text(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, float max_width, float line_height, std::int32_t flags, const char* text) -> void
	{
		al_draw_multiline_text(font.get(), color, x, y, max_width, line_height, flags, text);
	}

	export template <typename... Args> inline auto draw_multiline_textf(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, float max_width, float line_height, std::int32_t flags, const char* format, Args&&... args) -> void
	{
		auto buffer = internal::to_string(format, std::forward<Args>(args)...);
		al_draw_multiline_text(font.get(), color, x, y, max_width, line_height, flags, buffer.c_str());
	}

	export inline auto draw_multiline_ustr(const ALLEGRO::FONT& font, const ALLEGRO::COLOR& color, float x, float y, float max_width, float line_height, std::int32_t flags, const ALLEGRO::USTRING& ustring) -> void
	{
		al_draw_multiline_ustr(font.get(), color, x, y, max_width, line_height, flags, ustring.get());
	}

	export inline auto do_multiline_text(const ALLEGRO::FONT& font, float max_width, const char* text, bool (*callback)(std::int32_t line_num, const char* line, std::int32_t size, void* extra), void* extra) -> void
	{
		al_do_multiline_text(font.get(), max_width, text, (bool(*)(std::int32_t line_num, const char* line, std::int32_t size, void* extra))callback, extra);
	}

	export inline auto do_multiline_ustr(const ALLEGRO::FONT& font, float max_width, const ALLEGRO::USTRING& ustring, bool (*callback)(std::int32_t line_num, const ALLEGRO::INTERNAL::USTRING_DATA* line, void* extra), void* extra) -> void
	{
		al_do_multiline_ustr(font.get(), max_width, ustring.get(), (bool (*)(std::int32_t line_num, const ALLEGRO::INTERNAL::USTRING_DATA * line, void* extra))callback, extra);
	}

	export inline auto set_fallback_font(ALLEGRO::FONT& font, ALLEGRO::FONT& fallback) -> void
	{
		al_set_fallback_font(font.get(), fallback.get());
	}

	export inline auto get_fallback_font(ALLEGRO::FONT& font) -> ALLEGRO::FONT
	{
		return 
		{
			::al_get_fallback_font(font.get()),
#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<ALLEGRO::INTERNAL::FONT_DATA>
#endif
		};
	}

#ifdef ALLEGRO_GLYPH
	export inline auto get_glyph() -> std::uint32_t
	{
		return al_get_glyph();
	}
#endif
}
