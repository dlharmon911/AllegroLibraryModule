module;

export module allegro:utf8;

import <cstdarg>;
import <cstdio>;
import <allegro5/utf8.h>;
import std;
import :common;
import :color;
import :memory;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using USTRING_DATA = typename ALLEGRO_USTR;
	}

#ifdef USE_UNIQUE_PTR
	export using USTRING = al::unique_ptr<ALLEGRO::INTERNAL::USTRING_DATA, al_ustr_free>;
	export using CONST_USTRING = al::unique_ptr<const ALLEGRO::INTERNAL::USTRING_DATA, al::noop_deleter>;
#else
	export using USTRING = al::unique_ptr < ALLEGRO::INTERNAL::USTRING_DATA>;
	export using CONST_USTRING = al::unique_ptr<const ALLEGRO::INTERNAL::USTRING_DATA>;
#endif
}

namespace al
{
	static auto make_const_ustring(const ALLEGRO::INTERNAL::USTRING_DATA* data) -> ALLEGRO::CONST_USTRING
	{
		return 
		{
			data,
#ifdef USE_UNIQUE_PTR
			{ false }
#else
			al::noop_deleter<const ALLEGRO::INTERNAL::USTRING_DATA>
#endif
		};
	}

	export inline auto ustr_new(const char* string) -> ALLEGRO::USTRING
	{
		if (!string)
		{
			return nullptr;
		}

		return 
		{
			al_ustr_new(string),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto ustr_new_from_buffer(const char* string, size_t size) -> ALLEGRO::USTRING
	{
		if (!string)
		{
			return nullptr;
		}

		return 
		{
			al_ustr_new_from_buffer(string, size),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto ustr_newf(const char* format, ...) -> ALLEGRO::USTRING
	{
		ALLEGRO::USTRING ustring{ ustr_new((const char*)"") };
		bool result;
		va_list arglist;

		va_start(arglist, format);
		result = al_ustr_vappendf(ustring.get(), format, arglist);
		va_end(arglist);

		if (!result)
		{
			ustring.reset();
		}

		return ustring;
	}

	export inline auto c_str(const ALLEGRO::USTRING& ustring) -> const char*
	{
		return (const char*)al_cstr(ustring.get());
	}

	export inline auto ustr_to_buffer(const ALLEGRO::USTRING& ustring, char* buffer, std::int32_t size) -> void
	{
		al_ustr_to_buffer(ustring.get(), buffer, size);
	}

	export inline auto cstr_dup(const ALLEGRO::USTRING& ustring) -> char*
	{
		return al_cstr_dup(ustring.get());
	}

	export inline auto ustr_dup(const ALLEGRO::USTRING& ustring) -> ALLEGRO::USTRING
	{
		return 
		{
			al_ustr_dup(ustring.get()),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto ustr_dup_substr(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, std::int32_t end_pos) -> ALLEGRO::USTRING
	{
		return 
		{
			al_ustr_dup_substr(ustring.get(), start_pos, end_pos),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto ustr_empty_string() -> const ALLEGRO::CONST_USTRING
	{
		return make_const_ustring(al_ustr_empty_string());
	}

	export inline auto ref_cstr(ALLEGRO_USTR_INFO& info, const char* s) -> const ALLEGRO::CONST_USTRING
	{
		return make_const_ustring(al_ref_cstr(&info, s));
	}

	export inline auto ref_buffer(ALLEGRO_USTR_INFO& info, const char* s, size_t size) -> const ALLEGRO::CONST_USTRING
	{
		return make_const_ustring(al_ref_buffer(&info, s, size));
	}

	export inline auto ref_ustr(ALLEGRO_USTR_INFO& info, const ALLEGRO::USTRING& ustring, std::int32_t start_pos, std::int32_t end_pos) -> const ALLEGRO::CONST_USTRING
	{
		return make_const_ustring(al_ref_ustr(&info, ustring.get(), start_pos, end_pos));
	}

	export inline auto ref_info(const ALLEGRO_USTR_INFO& info) -> const ALLEGRO::CONST_USTRING
	{
		return make_const_ustring(&info);
	}

	export inline auto ustr_size(const ALLEGRO::USTRING& ustring) -> size_t
	{
		return al_ustr_size(ustring.get());
	}

	export inline auto ustr_length(const ALLEGRO::USTRING& ustring) -> size_t
	{
		return al_ustr_length(ustring.get());
	}

	export inline auto ustr_offset(const ALLEGRO::USTRING& ustring, std::int32_t index) -> std::int32_t
	{
		return al_ustr_offset(ustring.get(), index);
	}

	export inline auto ustr_next(const ALLEGRO::USTRING& ustring, std::int32_t& pos) -> bool
	{
		return al_ustr_next(ustring.get(), &pos);
	}

	export inline auto ustr_prev(const ALLEGRO::USTRING& ustring, std::int32_t& pos) -> bool
	{
		return al_ustr_prev(ustring.get(), &pos);
	}

	export inline auto ustr_get(const ALLEGRO::USTRING& ustring, std::int32_t pos) -> std::int32_t
	{
		return al_ustr_get(ustring.get(), pos);
	}

	export inline auto ustr_get_next(const ALLEGRO::USTRING& ustring, std::int32_t& pos) -> std::int32_t
	{
		return al_ustr_get_next(ustring.get(), &pos);
	}

	export inline auto ustr_prev_get(const ALLEGRO::USTRING& ustring, std::int32_t& pos) -> std::int32_t
	{
		return al_ustr_prev_get(ustring.get(), &pos);
	}

	export inline auto ustr_insert(ALLEGRO::USTRING& ustring1, std::int32_t pos, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_insert(ustring1.get(), pos, ustring2.get());
	}

	export inline auto ustr_insert_cstr(ALLEGRO::USTRING& ustring, std::int32_t pos, const char* string) -> bool
	{
		return al_ustr_insert_cstr(ustring.get(), pos, string);
	}

	export inline auto ustr_insert_chr(ALLEGRO::USTRING& ustring, std::int32_t pos, std::int32_t c) -> size_t
	{
		return al_ustr_insert_chr(ustring.get(), pos, c);
	}

	export inline auto ustr_append(ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_append(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_append_cstr(ALLEGRO::USTRING& ustring, const char* string) -> bool
	{
		return al_ustr_append_cstr(ustring.get(), string);
	}

	export inline auto ustr_append_chr(ALLEGRO::USTRING& ustring, std::int32_t c) -> size_t
	{
		return al_ustr_append_chr(ustring.get(), c);
	}

	export inline auto ustr_appendf(ALLEGRO::USTRING& ustring, const char* format, ...) -> bool
	{
		bool result;
		va_list arglist;
		va_start(arglist, format);
		result = al_ustr_vappendf(ustring.get(), format, arglist);
		va_end(arglist);
		return result;
	}

	export inline auto ustr_vappendf(ALLEGRO::USTRING& ustring, const char* format, va_list ap) -> bool
	{
		return al_ustr_vappendf(ustring.get(), format, ap);
	}

	export inline auto ustr_remove_chr(ALLEGRO::USTRING& ustring, std::int32_t pos) -> bool
	{
		return al_ustr_remove_chr(ustring.get(), pos);
	}

	export inline auto ustr_remove_range(ALLEGRO::USTRING& ustring, std::int32_t start_pos, std::int32_t end_pos) -> bool
	{
		return al_ustr_remove_range(ustring.get(), start_pos, end_pos);
	}

	export inline auto ustr_truncate(ALLEGRO::USTRING& ustring, std::int32_t start_pos) -> bool
	{
		return al_ustr_truncate(ustring.get(), start_pos);
	}

	export inline auto ustr_ltrim_ws(ALLEGRO::USTRING& ustring) -> bool
	{
		return al_ustr_ltrim_ws(ustring.get());
	}

	export inline auto ustr_rtrim_ws(ALLEGRO::USTRING& ustring) -> bool
	{
		return al_ustr_rtrim_ws(ustring.get());
	}

	export inline auto ustr_trim_ws(ALLEGRO::USTRING& ustring) -> bool
	{
		return al_ustr_trim_ws(ustring.get());
	}

	export inline auto ustr_assign(ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_assign(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_assign_substr(ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2, std::int32_t start_pos, std::int32_t end_pos) -> bool
	{
		return al_ustr_assign_substr(ustring1.get(), ustring2.get(), start_pos, end_pos);
	}

	export inline auto ustr_assign_cstr(ALLEGRO::USTRING& ustring, const char* string) -> bool
	{
		return al_ustr_assign_cstr(ustring.get(), string);
	}

	export inline auto ustr_set_chr(ALLEGRO::USTRING& ustring, std::int32_t pos, std::int32_t c) -> size_t
	{
		return al_ustr_set_chr(ustring.get(), pos, c);
	}

	export inline auto ustr_replace_range(ALLEGRO::USTRING& ustring1, std::int32_t start_pos1, std::int32_t end_pos1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_replace_range(ustring1.get(), start_pos1, end_pos1, ustring2.get());
	}

	export inline auto ustr_find_chr(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, std::int32_t c) -> std::int32_t
	{
		return al_ustr_find_chr(ustring.get(), start_pos, c);
	}

	export inline auto ustr_rfind_chr(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, std::int32_t c) -> std::int32_t
	{
		return al_ustr_rfind_chr(ustring.get(), start_pos, c);
	}

	export inline auto ustr_find_set(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, const ALLEGRO::USTRING& accept) -> std::int32_t
	{
		return al_ustr_find_set(ustring.get(), start_pos, accept.get());
	}

	export inline auto ustr_find_set_cstr(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, const char* accept) -> std::int32_t
	{
		return al_ustr_find_cstr(ustring.get(), start_pos, accept);
	}

	export inline auto ustr_find_cset(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, const ALLEGRO::USTRING& reject) -> std::int32_t
	{
		return al_ustr_find_cset(ustring.get(), start_pos, reject.get());
	}

	export inline auto ustr_find_cset_cstr(const ALLEGRO::USTRING& ustring, std::int32_t start_pos, const char* reject) -> std::int32_t
	{
		return al_ustr_find_cset_cstr(ustring.get(), start_pos, reject);
	}

	export inline auto ustr_find_str(const ALLEGRO::USTRING& haystack, std::int32_t start_pos, const ALLEGRO::USTRING& needle) -> std::int32_t
	{
		return al_ustr_find_str(haystack.get(), start_pos, needle.get());
	}

	export inline auto ustr_find_cstr(const ALLEGRO::USTRING& haystack, std::int32_t start_pos, const char* needle) -> std::int32_t
	{
		return al_ustr_find_cstr(haystack.get(), start_pos, needle);
	}

	export inline auto ustr_rfind_str(const ALLEGRO::USTRING& haystack, std::int32_t start_pos, const ALLEGRO::USTRING& needle) -> std::int32_t
	{
		return al_ustr_rfind_str(haystack.get(), start_pos, needle.get());
	}

	export inline auto ustr_rfind_cstr(const ALLEGRO::USTRING& haystack, std::int32_t start_pos, const char* needle) -> std::int32_t
	{
		return al_ustr_rfind_cstr(haystack.get(), start_pos, needle);
	}

	export inline auto ustr_find_replace(ALLEGRO::USTRING& ustring, std::int32_t start_pos, const ALLEGRO::USTRING& find, const ALLEGRO::USTRING& replace) -> bool
	{
		return al_ustr_find_replace(ustring.get(), start_pos, find.get(), replace.get());
	}

	export inline auto ustr_find_replace_cstr(ALLEGRO::USTRING& ustring, std::int32_t start_pos, const char* find, const char* replace) -> bool
	{
		return al_ustr_find_replace_cstr(ustring.get(), start_pos, find, replace);
	}

	export inline auto ustr_equal(const ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_equal(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_compare(const ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> std::int32_t
	{
		return al_ustr_compare(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_ncompare(const ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2, std::int32_t n) -> std::int32_t
	{
		return al_ustr_ncompare(ustring1.get(), ustring2.get(), n);
	}

	export inline auto ustr_has_prefix(const ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_has_prefix(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_has_prefix_cstr(const ALLEGRO::USTRING& ustring, const char* string) -> bool
	{
		return al_ustr_has_prefix_cstr(ustring.get(), string);
	}

	export inline auto ustr_has_suffix(const ALLEGRO::USTRING& ustring1, const ALLEGRO::USTRING& ustring2) -> bool
	{
		return al_ustr_has_suffix(ustring1.get(), ustring2.get());
	}

	export inline auto ustr_has_suffix_cstr(const ALLEGRO::USTRING& ustring, const char* string) -> bool
	{
		return al_ustr_has_suffix_cstr(ustring.get(), string);
	}

	export inline auto utf8_width(std::int32_t c) -> size_t
	{
		return al_utf8_width(c);
	}

	export inline auto utf8_encode(char s[], std::int32_t c) -> size_t
	{
		return al_utf8_encode(s, c);
	}

	export inline auto ustr_new_from_utf16(std::uint16_t const* s) -> ALLEGRO::USTRING
	{
		return 
		{
			al_ustr_new_from_utf16(s),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	export inline auto ustr_size_utf16(const ALLEGRO::USTRING& ustring) -> size_t
	{
		return al_ustr_size_utf16(ustring.get());
	}

	export inline auto ustr_encode_utf16(const ALLEGRO::USTRING& ustring, std::uint16_t* s, size_t n) -> size_t
	{
		return al_ustr_encode_utf16(ustring.get(), s, n);
	}

	export inline auto utf16_width(std::int32_t c) -> size_t
	{
		return al_utf16_width(c);
	}

	export inline auto utf16_encode(std::uint16_t s[], std::int32_t c) -> size_t
	{
		return al_utf16_encode(s, c);
	}

	export inline auto create_ustring_from_char(std::int32_t c) -> ALLEGRO::USTRING
	{
		ALLEGRO::USTRING u({ al_ustr_dup(al_ustr_empty_string()),

#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
			});

		if (u)
		{
			if (al_ustr_append_chr(u.get(), c) == 0)
			{
				u.reset();
			}
		}

		return u;
	}

	export inline auto create_ustring_from_string(const char* string) -> ALLEGRO::USTRING
	{
		return 
		{
			al_ustr_new(string),
#ifdef USE_UNIQUE_PTR
			{ true }
#else
			al_ustr_free
#endif
		};
	}

	static auto ustr_get_char_size(std::int32_t c) -> size_t
	{
		static const std::int32_t MinimumValue = 0;
		static const std::int32_t MaximumValue = 0x10ffff;

		if (c >= MinimumValue && c <= MaximumValue)
		{
			if (c <= 0x007f) return 1;
			if (c <= 0x07ff) return 2;
			if (c <= 0xffff) return 3;

			return 4;
		}

		return 0;
	}
}

namespace std
{
	export template <> struct hash<ALLEGRO::USTRING>
	{
	public:
		auto operator ()(const ALLEGRO::USTRING& str) const -> std::size_t
		{
			if (!str)
			{
				return 0;
			}

			return std::hash<const char*>{}((const char*)al::c_str(str));
		}
	};
}

export template <class E, class TR = std::char_traits<E>>
std::basic_ostream<E, TR>& operator << (std::basic_ostream<E, TR>& stream, const ALLEGRO::USTRING& str)
{
	if (str)
	{
		stream.write(al_cstr(str.get()), al_ustr_size(str.get()));
	}

	return stream;
}

export template <class E, class TR = std::char_traits<E>>
std::basic_istream<E, TR>& operator >> (std::basic_istream<E, TR>& stream, ALLEGRO::USTRING& str)
{
	str.reset(al_ustr_new(""), al_ustr_free);

	std::int32_t c = stream.get();

	while (c != 0)
	{
		if (c == ALLEGRO::FILE_EOF)
		{
			return stream;
		}

		size_t s = al::ustr_get_char_size(c);

		for (size_t i = 0; i < s; ++i)
		{
			al::ustr_append_chr(str, c);
			c = stream.get();
		}
	}

	return stream;
}
