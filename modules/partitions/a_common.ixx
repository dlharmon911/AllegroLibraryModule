export module allegro:common;

import <allegro5/base.h>;
import std;

namespace ALLEGRO
{
	export constexpr std::uint8_t VERSION{ ALLEGRO_VERSION };
	export constexpr std::uint8_t SUB_VERSION{ ALLEGRO_SUB_VERSION };
	export constexpr std::uint8_t WIP_VERSION{ ALLEGRO_WIP_VERSION };
	export constexpr std::uint8_t UNSTABLE_BIT{ ALLEGRO_UNSTABLE_BIT };
	export constexpr std::uint8_t RELEASE_NUMBER{ ALLEGRO_RELEASE_NUMBER };
	export constexpr const char* const VERSION_STR{ (const char*)ALLEGRO_VERSION_STR };
	export constexpr const char* const DATE_STR{ (const char*)ALLEGRO_DATE_STR };
	export constexpr std::int32_t DATE{ ALLEGRO_DATE };
	export constexpr std::int32_t VERSION_INT{ ALLEGRO_VERSION_INT };
	export constexpr std::int32_t FILE_EOF{ -1 };
}

namespace al
{
	export template <typename T>
	struct ptr_deleter;

	export struct noop_deleter
	{
		template <typename T>
		void operator()(T*) const noexcept {}
	};

	export template <typename T>
	using ptr = std::shared_ptr<T>;

	export template <typename T>
	using non_owning_ptr = std::shared_ptr<T>;

	export template <typename T>
	ptr<T> wrap_ptr(T* raw_ptr)
	{
		return std::shared_ptr<T>(raw_ptr, ptr_deleter<T>{});
	}

	export template  <typename T, typename... Args>
	ptr<T> make_ptr(Args&&... args) noexcept
	{
		return std::make_shared<T>(std::forward<Args>(args)...);
	}

	export template <typename T>
	non_owning_ptr<T> wrap_non_owning(T* raw_ptr)
	{
		return raw_ptr ? std::shared_ptr<T>(raw_ptr, noop_deleter{}) : nullptr;
	}

	export constexpr auto generate_id(std::uint32_t a, std::uint32_t b, std::uint32_t c, std::uint32_t d) -> std::uint32_t
	{
		return (((a) << 24) | ((b) << 16) | ((c) << 8) | (d));
	}

	export inline auto run_main(std::int32_t argc, char** argv, std::function<auto(std::int32_t, char**)->std::int32_t>& func_main) -> std::int32_t
	{
		return al_run_main(argc, argv, func_main.target<auto(std::int32_t, char**)->std::int32_t>());
	}

	namespace internal
	{
		export template <typename... Args> auto to_string(const char* format, Args&&... args) -> std::string
		{
			if (!format)
			{
				return std::string();
			}
			std::int32_t len{ std::snprintf(nullptr, 0, format, std::forward<Args>(args)...) + 1 }; // _vscprintf doesn't count
			if (len <= 0)
			{
				return std::string();
			}
			std::string buffer(len, '\0');
			std::snprintf(buffer.data(), len, format, std::forward<Args>(args)...);
			// Remove the null terminator added by snprintf
			if (!buffer.empty() && buffer.back() == '\0')
			{
				buffer.pop_back();
			}
			return buffer;
		}
	}
}
