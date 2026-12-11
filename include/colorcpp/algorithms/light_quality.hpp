/**
 * @file light_quality.hpp
 * @brief Light source quality metrics.
 *
 * - @ref colorcpp::algorithms::light_quality::colour_rendering_index : CIE
 *   13.3-1995 colour rendering indices Ra and R1-R14.
 * - @ref colorcpp::algorithms::light_quality::tm30_index : IES TM-30 colour
 *   fidelity Rf, hue-bin fidelity Rcs and gamut Rg. The IES colour evaluation
 *   samples are supplied by the caller because their distribution is separate
 *   from the CIE datasets shipped here.
 * - @ref colorcpp::algorithms::light_quality::metamerism_index and
 *   @ref colorcpp::algorithms::light_quality::observer_metamerism_index :
 *   illuminant and observer metamerism indices (CIE 15:2004).
 */

#pragma once

#include <colorcpp/algorithms/light_quality/cri.hpp>
#include <colorcpp/algorithms/light_quality/metamerism.hpp>
#include <colorcpp/algorithms/light_quality/tm30.hpp>

/** @namespace colorcpp::algorithms::light_quality @brief Colour rendering, colour fidelity and metamerism indices. */
