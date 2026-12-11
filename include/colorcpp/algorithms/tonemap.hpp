/**
 * @file tonemap.hpp
 * @brief Tone mapping for HDR and scene-linear colour.
 *
 * Operators:
 * - @ref reinhard: luminance-preserving Reinhard curve with optional exposure
 *   and extended white point.
 * - @ref aces_filmic: Narkowicz's ACES filmic fit, applied per channel.
 * - @ref bt2390_eetf: the ITU-R BT.2390 EETF for PQ-encoded HDR content,
 *   with the matching Rec.2100 PQ colour overload.
 *
 * The first two take scene-linear sRGB and return gamma-encoded sRGB; the
 * BT.2390 operator works directly on absolute PQ code values (0 = 0 nits,
 * 1 = 10000 nits).
 */

#pragma once

#include <colorcpp/algorithms/tonemap/aces.hpp>
#include <colorcpp/algorithms/tonemap/bt2390.hpp>
#include <colorcpp/algorithms/tonemap/reinhard.hpp>

/** @namespace colorcpp::algorithms::tonemap @brief Reinhard, ACES and BT.2390 tone mapping. */
