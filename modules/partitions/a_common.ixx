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
	export constexpr const char* VERSION_STR{ (const char*)ALLEGRO_VERSION_STR };
	export constexpr const char* DATE_STR{ (const char*)ALLEGRO_DATE_STR };
	export constexpr std::int32_t DATE{ ALLEGRO_DATE };
	export constexpr std::int32_t VERSION_INT{ ALLEGRO_VERSION_INT };
	export constexpr std::int32_t FILE_EOF{ -1 };
}

namespace al
{
	export struct owning_ptr_tag
	{
		bool owning = true;
	};

	export template <typename T>
		auto noop_deleter(T*) -> void
	{
		// No operation deleter for non-owning pointers
	}

	export template <typename T, void (*DestroyFn)(T*)>
	struct object_deleter : owning_ptr_tag
	{
		void operator()(T* ptr) const
		{
			if (owning && ptr)
			{
				DestroyFn(ptr);
			}
		}
	};

#ifdef USE_UNIQUE_PTR

	export template <typename T, void (*DestroyFn)(T*)>
	using unique_ptr = std::unique_ptr<T, object_deleter<T, DestroyFn>>;

#else

	export template <typename T>
	using unique_ptr = std::shared_ptr<T>;

#endif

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
