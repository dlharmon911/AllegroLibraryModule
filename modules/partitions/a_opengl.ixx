module;

#include <allegro5/allegro5.h>

#ifdef ALLEGRO_CFG_OPENGL
#include <allegro5/allegro_opengl.h>
#endif

export module allegro:opengl;

import std;
import :common;
import :bitmap;
import :display;
import :shader;

namespace ALLEGRO
{
#ifdef ALLEGRO_CFG_OPENGL
	export using OGL_EXT_LIST = ALLEGRO_OGL_EXT_LIST;
#endif
}

namespace al
{
#ifdef ALLEGRO_CFG_OPENGL
	export auto get_opengl_version() -> std::uint32_t
	{
		return al_get_opengl_version();
	}

	export auto have_opengl_extension(const char* extension) -> bool
	{
		return al_have_opengl_extension(extension);
	}

	export auto get_opengl_proc_address(const char* name) -> void*
	{
		return al_get_opengl_proc_address(name);
	}

	export auto get_opengl_extension_list() -> ALLEGRO::OGL_EXT_LIST*
	{
		return static_cast<ALLEGRO::OGL_EXT_LIST*>(al_get_opengl_extension_list());
	}

	export auto get_opengl_texture(const ALLEGRO::BITMAP& bitmap) -> std::uint32_t
	{
		return al_get_opengl_texture(bitmap.get());
	}

	export auto remove_opengl_fbo(const ALLEGRO::BITMAP& bitmap) -> void
	{
		return al_remove_opengl_fbo(bitmap.get());
	}

	export auto get_opengl_fbo(const ALLEGRO::BITMAP& bitmap) -> std::uint32_t
	{
		return al_get_opengl_fbo(bitmap.get());
	}

	export auto get_opengl_texture_size(const ALLEGRO::BITMAP& bitmap, std::int32_t& width, std::int32_t& height) -> bool
	{
		return al_get_opengl_texture_size(bitmap.get(), &width, &height);
	}

	export auto get_opengl_texture_position(const ALLEGRO::BITMAP& bitmap, std::int32_t& x, std::int32_t& y) -> void
	{
		al_get_opengl_texture_position(bitmap.get(), &x, &y);
	}

	export auto get_opengl_program_object(const ALLEGRO::SHADER& shader) -> std::uint32_t
	{
		return al_get_opengl_program_object(shader.get());
	}

	export auto set_current_opengl_context(const ALLEGRO::DISPLAY& display) -> void
	{
		return al_set_current_opengl_context(display.get());
	}

	export auto get_opengl_variant() -> std::int32_t
	{
		return al_get_opengl_variant();
	}
#endif
}
