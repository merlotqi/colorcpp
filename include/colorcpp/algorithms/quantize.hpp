/**
 * @file quantize.hpp
 * @brief Focused colour quantisation and error-diffusion dithering.
 *
 * Palette generation:
 * - @ref median_cut: recursive median splits on the longest sRGB axis.
 * - @ref kmeans_oklab: Lloyd iterations in Oklab with k-means++ seeding.
 *
 * Dithering:
 * - @ref floyd_steinberg: serpentine error diffusion.
 *
 * All routines operate on caller-owned 8-bit sRGB pixels through
 * @ref image_view (or a raw pointer plus count); the library does not own an
 * image type.
 */

#pragma once

#include <colorcpp/algorithms/quantize/dither.hpp>
#include <colorcpp/algorithms/quantize/kmeans.hpp>
#include <colorcpp/algorithms/quantize/median_cut.hpp>
#include <colorcpp/algorithms/quantize/palette.hpp>

/** @namespace colorcpp::algorithms::quantize @brief Palette quantisation and error-diffusion dithering. */
