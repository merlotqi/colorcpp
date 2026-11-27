/**
 * @file quantize.hpp
 * @brief Colour quantisation, palette extraction and dithering.
 *
 * Palette generation:
 * - @ref median_cut: recursive median splits on the longest sRGB axis.
 * - @ref kmeans_oklab: Lloyd iterations in Oklab with k-means++ seeding.
 * - @ref octree: adaptive octree with deepest-node collapsing.
 * - @ref wu: moment-based variance minimisation (Wu, 1991).
 *
 * Dithering (for banding-free reduction to a small palette):
 * - @ref floyd_steinberg: serpentine error diffusion.
 * - @ref ordered_dither: 4×4 Bayer threshold matrix.
 *
 * All routines operate on caller-owned 8-bit sRGB pixels through
 * @ref image_view (or a raw pointer plus count); the library does not own an
 * image type.
 */

#pragma once

#include <colorcpp/algorithms/quantize/dither.hpp>
#include <colorcpp/algorithms/quantize/extract.hpp>
#include <colorcpp/algorithms/quantize/kmeans.hpp>
#include <colorcpp/algorithms/quantize/median_cut.hpp>
#include <colorcpp/algorithms/quantize/octree.hpp>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <colorcpp/algorithms/quantize/wu.hpp>

/** @namespace colorcpp::algorithms::quantize @brief Palette quantisation, extraction and dithering. */
