export module allegro:bitmap.draw;

import <allegro5/bitmap_draw.h>;
import std;
import :common;
import :bitmap;
import :color;

namespace ALLEGRO
{
	export constexpr std::int32_t BITMAP_FLIP_NONE{ 0 };
	export constexpr std::int32_t BITMAP_FLIP_HORIZONTAL{ ALLEGRO_FLIP_HORIZONTAL };
	export constexpr std::int32_t BITMAP_FLIP_VERTICAL{ ALLEGRO_FLIP_VERTICAL };
}

namespace al
{
	export inline auto put_pixel(std::int32_t x, std::int32_t y, const ALLEGRO::COLOR& color) -> void
	{
		al_put_pixel(x, y, color);
	}

	export inline auto put_blended_pixel(std::int32_t x, std::int32_t y, const ALLEGRO::COLOR& color) -> void
	{
		al_put_blended_pixel(x, y, color);
	}

	export inline auto draw_bitmap(const ALLEGRO::BITMAP& bitmap, std::int32_t x, std::int32_t y, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_bitmap(
			bitmap.get(),
			x, y,
			flip_flags);
	}

	export inline auto draw_bitmap_region(const ALLEGRO::BITMAP& bitmap, std::int32_t sx, std::int32_t sy, std::int32_t width, std::int32_t height, std::int32_t dx, std::int32_t dy, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_bitmap_region(
			bitmap.get(),
			sx, sy,
			width, height,
			dx, dy,
			flip_flags);
	}

	export inline auto draw_scaled_bitmap(const ALLEGRO::BITMAP& bitmap, std::int32_t sx, std::int32_t sy, std::int32_t swidth, std::int32_t sheight, std::int32_t dx, std::int32_t dy, std::int32_t dwidth, std::int32_t dheight, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_scaled_bitmap(
			bitmap.get(),
			sx, sy,
			swidth, sheight,
			dx, dy,
			dwidth, dheight,
			flip_flags);
	}

	export inline auto draw_rotated_bitmap(const ALLEGRO::BITMAP& bitmap, std::int32_t cx, std::int32_t cy, std::int32_t dx, std::int32_t dy, float angle, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_rotated_bitmap(
			bitmap.get(),
			cx, cy,
			dx, dy,
			angle,
			flip_flags);
	}

	export inline auto draw_scaled_rotated_bitmap(const ALLEGRO::BITMAP& bitmap, float center_x, float center_y, float destination_x, float destination_y, float scale_x, float scale_y, float angle, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_scaled_rotated_bitmap(
			bitmap.get(),
			center_x, center_y,
			destination_x, destination_y,
			scale_x, scale_y,
			angle,
			flip_flags);
	}

	export inline auto draw_tinted_bitmap(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& tint, float destination_x, float destination_y, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_tinted_bitmap(
			bitmap.get(),
			tint,
			destination_x, destination_y,
			flip_flags);
	}

	export inline auto draw_tinted_bitmap_region(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& tint, std::int32_t source_x, std::int32_t source_y, std::int32_t width, std::int32_t height, float destination_x, float destination_y, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_tinted_bitmap_region(
			bitmap.get(),
			tint,
			source_x, source_y,
			width, height,
			destination_x, destination_y,
			flip_flags);
	}

	export inline auto draw_tinted_scaled_bitmap(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& tint, std::int32_t source_x, std::int32_t source_y, std::int32_t source_width, std::int32_t source_height, std::int32_t destination_x, std::int32_t destination_y, std::int32_t destination_width, std::int32_t destination_height, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_tinted_scaled_bitmap(
			bitmap.get(),
			tint,
			source_x, source_y,
			source_width, source_height,
			destination_x, destination_y,
			destination_width, destination_height,
			flip_flags);
	}

	export inline auto draw_tinted_rotated_bitmap(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& tint, std::int32_t center_x, std::int32_t center_y, std::int32_t destination_x, std::int32_t destination_y, float angle, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_tinted_rotated_bitmap(
			bitmap.get(),
			tint,
			center_x, center_y,
			destination_x, destination_y,
			angle,
			flip_flags);
	}

	export inline auto draw_tinted_scaled_rotated_bitmap(const ALLEGRO::BITMAP& bitmap, const ALLEGRO::COLOR& tint, float center_x, float center_y, float destination_x, float destination_y, float scale_x, float scale_y, float angle, std::int32_t flip_flags = ALLEGRO::BITMAP_FLIP_NONE) -> void
	{
		al_draw_tinted_scaled_rotated_bitmap(
			bitmap.get(),
			tint,
			center_x, center_y,
			destination_x, destination_y,
			scale_x, scale_y,
			angle,
			flip_flags);
	}
}
