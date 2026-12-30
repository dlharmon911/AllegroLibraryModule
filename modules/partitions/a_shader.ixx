export module allegro:shader;

import <allegro5/shader.h>;
import std;
import :common;
import :bitmap;
import :memory;
import :transformations;

namespace ALLEGRO
{
	namespace INTERNAL
	{
		export using SHADER_DATA = typename ALLEGRO_SHADER;
	}

	export using SHADER = typename al::ptr<ALLEGRO::INTERNAL::SHADER_DATA>;
	export using CONST_SHADER = typename al::ptr<const ALLEGRO::INTERNAL::SHADER_DATA>;

	export constexpr const char* const SHADER_VAR_COLOR{ (const char*)ALLEGRO_SHADER_VAR_COLOR };
	export constexpr const char* const SHADER_VAR_POS{ (const char*)ALLEGRO_SHADER_VAR_POS };
	export constexpr const char* const SHADER_VAR_PROJVIEW_MATRIX{ (const char*)ALLEGRO_SHADER_VAR_PROJVIEW_MATRIX };
	export constexpr const char* const SHADER_VAR_TEX{ (const char*)ALLEGRO_SHADER_VAR_TEX };
	export constexpr const char* const SHADER_VAR_TEXCOORD{ (const char*)ALLEGRO_SHADER_VAR_TEXCOORD };
	export constexpr const char* const SHADER_VAR_TEX_MATRIX{ (const char*)ALLEGRO_SHADER_VAR_TEX_MATRIX };
	export constexpr const char* const SHADER_VAR_USER_ATTR{ (const char*)ALLEGRO_SHADER_VAR_USER_ATTR };
	export constexpr const char* const SHADER_VAR_USE_TEX{ (const char*)ALLEGRO_SHADER_VAR_USE_TEX };
	export constexpr const char* const SHADER_VAR_USE_TEX_MATRIX{ (const char*)ALLEGRO_SHADER_VAR_USE_TEX_MATRIX };
	export constexpr const char* const SHADER_VAR_ALPHA_TEST{ (const char*)ALLEGRO_SHADER_VAR_ALPHA_TEST };
	export constexpr const char* const SHADER_VAR_ALPHA_FUNCTION{ (const char*)ALLEGRO_SHADER_VAR_ALPHA_FUNCTION };
	export constexpr const char* const SHADER_VAR_ALPHA_TEST_VALUE{ (const char*)ALLEGRO_SHADER_VAR_ALPHA_TEST_VALUE };

	export using SHADER_TYPE = typename ALLEGRO_SHADER_TYPE;
	export using SHADER_PLATFORM = typename ALLEGRO_SHADER_PLATFORM;

	export constexpr std::int32_t VERTEX_SHADER{ ALLEGRO_VERTEX_SHADER };
	export constexpr std::int32_t PIXEL_SHADER{ ALLEGRO_PIXEL_SHADER };

	export constexpr std::int32_t SHADER_AUTO{ ALLEGRO_SHADER_AUTO };
	export constexpr std::int32_t SHADER_GLSL{ ALLEGRO_SHADER_GLSL };
	export constexpr std::int32_t SHADER_HLSL{ ALLEGRO_SHADER_HLSL };
	export constexpr std::int32_t SHADER_AUTO_MINIMAL{ ALLEGRO_SHADER_AUTO_MINIMAL };
	export constexpr std::int32_t SHADER_GLSL_MINIMAL{ ALLEGRO_SHADER_GLSL_MINIMAL };
	export constexpr std::int32_t SHADER_HLSL_MINIMAL{ ALLEGRO_SHADER_HLSL_MINIMAL };
	export constexpr std::int32_t SHADER_HLSL_SM_3_0{ ALLEGRO_SHADER_HLSL_SM_3_0 };
}

namespace al
{
	template <>
	struct ptr_deleter<ALLEGRO::INTERNAL::SHADER_DATA>
	{
		void operator()(ALLEGRO::INTERNAL::SHADER_DATA* ptr) const noexcept
		{
			al_destroy_shader(ptr);
		}
	};

	export inline auto create_shader(std::int32_t platform) -> ALLEGRO::SHADER
	{
		return wrap_ptr<ALLEGRO::INTERNAL::SHADER_DATA>(al_create_shader(static_cast<ALLEGRO_SHADER_PLATFORM>(platform)));
	}

	export inline auto attach_shader_source(ALLEGRO::SHADER& shader, std::int32_t type, const char* source) -> bool
	{
		return al_attach_shader_source(shader.get(), static_cast<ALLEGRO_SHADER_TYPE>(type), source);
	}

	export inline auto attach_shader_source_file(ALLEGRO::SHADER& shader, std::int32_t type, const char* filename) -> bool
	{
		return al_attach_shader_source_file(shader.get(), static_cast<ALLEGRO_SHADER_TYPE>(type), filename);
	}

	export inline auto build_shader(ALLEGRO::SHADER& shader) -> bool
	{
		return al_build_shader(shader.get());
	}

	static ALLEGRO::SHADER null_shader;

	export inline auto get_shader_log(ALLEGRO::SHADER& shader) -> const char*
	{
		return (const char*)al_get_shader_log(shader.get());
	}

	export inline auto get_shader_platform(ALLEGRO::SHADER& shader) -> std::int32_t
	{
		return (std::int32_t)al_get_shader_platform(shader.get());
	}

	export inline auto use_shader(const ALLEGRO::SHADER& shader = null_shader) -> bool
	{
		return al_use_shader(shader.get());
	}

	export inline auto get_current_shader() -> ALLEGRO::SHADER
	{
		return wrap_non_owning<ALLEGRO::INTERNAL::SHADER_DATA>(al_get_current_shader());
	}

	export inline auto set_shader_sampler(const char* name, ALLEGRO::BITMAP& bitmap, std::int32_t unit) -> bool
	{
		return al_set_shader_sampler(name, bitmap.get(), unit);
	}

	export inline auto set_shader_matrix(const char* name, const ALLEGRO::TRANSFORM& matrix) -> bool
	{
		return al_set_shader_matrix(name, &matrix);
	}

	export inline auto set_shader_int(const char* name, std::int32_t i) -> bool
	{
		return al_set_shader_int(name, i);
	}

	export inline auto set_shader_float(const char* name, float f) -> bool
	{
		return al_set_shader_float(name, f);
	}

	export inline auto set_shader_int_vector(const char* name, std::int32_t num_components, const std::int32_t* i, std::int32_t num_elems) -> bool
	{
		return al_set_shader_int_vector(name, num_components, i, num_elems);
	}

	export inline auto set_shader_float_vector(const char* name, std::int32_t num_components, const float* f, std::int32_t num_elems) -> bool
	{
		return al_set_shader_float_vector(name, num_components, f, num_elems);
	}

	export inline auto set_shader_bool(const char* name, bool b) -> bool
	{
		return al_set_shader_bool(name, b);
	}

	export inline auto get_default_shader_source(ALLEGRO_SHADER_PLATFORM platform, std::int32_t type) -> const char*
	{
		return (const char*)al_get_default_shader_source(platform, static_cast<ALLEGRO_SHADER_TYPE>(type));
	}
}
