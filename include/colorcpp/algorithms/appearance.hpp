/**
 * @file appearance.hpp
 * @brief Colour appearance models: CAM16 (forward/inverse, viewing conditions),
 * CAM16-UCS (J'a'b', delta E), CIECAM02 with CAM02-UCS (used by IES TM-30) and
 * HCT (Material You hue/chroma/tone).
 *
 * Planned increments: Hellwig 2022 / ZCAM.
 */

#pragma once

#include <colorcpp/algorithms/appearance/cam02.hpp>
#include <colorcpp/algorithms/appearance/cam16.hpp>
#include <colorcpp/algorithms/appearance/cam16_ucs.hpp>
#include <colorcpp/algorithms/appearance/hct.hpp>
