/**
 * @file light_quality.hpp
 * @brief Light source quality metrics.
 *
 * - @ref colorcpp::algorithms::light_quality::colour_rendering_index : CIE
 *   13.3-1995 colour rendering indices Ra and R1-R14.
 *
 * TM-30 Rf/Rg and metamerism indices are not implemented yet; TM-30 needs the
 * IES 99 colour evaluation samples, whose distribution is separate from the
 * CIE datasets shipped here.
 */

#pragma once

#include <colorcpp/algorithms/light_quality/cri.hpp>

/** @namespace colorcpp::algorithms::light_quality @brief Colour rendering indices. */
