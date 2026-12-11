Colour naming (Munsell, ISCC-NBS, CSS, XKCD)
============================================

**Colour naming** maps an RGB colour to the nearest entry in a human-readable
colour dictionary, and (for Munsell) converts bidirectionally between a Munsell
specification and CIE xyY. Four dictionaries are provided: Munsell renotation,
ISCC-NBS centroids, CSS named colours and the XKCD colour survey.

In colorcpp
------------

* Header: ``include/colorcpp/algorithms/naming.hpp`` (aggregates ISCC-NBS and
  XKCD; Munsell must be included explicitly through
  ``include/colorcpp/algorithms/naming/munsell.hpp``)
* Namespace: ``colorcpp::algorithms::naming``

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - Dictionary
     - Header / Entry points / Details
   * - Munsell (1943 renotation)
     - ``include/colorcpp/algorithms/naming/munsell.hpp`` — 2734 measured chips
       plus neutral axis in CIE xyY under illuminant C; ``munsell_spec`` (hue
       [0,100), value 0..10, chroma 0..24); ``munsell_xyy`` (CIE xyY, Y on
       0..100 scale). Nearest-sample inversion via CIELAB.
   * - ISCC-NBS (NBS SP 440, 1976)
     - Header included via ``naming.hpp`` — 267 centroid colours; ``iscc_nbs_name(rgb8_t)``
       nearest name by CIEDE2000; ``iscc_nbs_centroid(name)`` lookup by name.
   * - CSS (148 named colours)
     - Provided by ``colorcpp/io/css/named_colors.hpp`` (CSS keyword table).
   * - XKCD colour survey (949 names)
     - Header included via ``naming.hpp`` — ``nearest_xkcd_color(rgb8_t)``
       nearest name by CIEDE2000 (case-insensitive); ``xkcd_color(name)`` lookup
       by name.

Munsell renotation
~~~~~~~~~~~~~~~~~~

``struct munsell_spec { float hue; float value; float chroma; }``

* Hue in [0, 100); each 10-unit segment is one hue family.
* Value (lightness) in 0..10.
* Chroma (saturation) in 0..24.

``struct munsell_xyy { float x; float y; float Y; }``

* CIE xyY chromaticity and luminance factor on a 0..100 scale, illuminant C.

The table holds the **real (non-extrapolated)** Munsell renotation samples of
the 1943 renotation. Conversion from a Munsell specification to CIE xyY uses
trilinear interpolation over the measured chips; inversion (xyY → nearest
Munsell spec) is performed in CIELAB space.

ISCC-NBS
~~~~~~~~

The ISCC-NBS Dictionary of Color Names (Kelly & Judd, NBS Circular 540 / NBS
SP 440, 1976) provides 267 centroid colours spanning the named-colour space
(Black, White, Vivid Red, Grayish Yellow, etc.).

* ``const char* iscc_nbs_name(const core::rgb8_t& color)`` — returns the name of
  the perceptually closest centroid, measured by CIEDE2000 in sRGB.
* ``std::optional<core::rgb8_t> iscc_nbs_centroid(std::string_view name)`` —
  looks up a centroid by its exact tabulated name (case-sensitive).

XKCD colour survey
~~~~~~~~~~~~~~~~~~

The XKCD color survey (2010, CC0) collected 949 crowd-sourced colour names
(ranging from standard names to descriptive ones like "baby poop green" and
"dust").

* ``const char* nearest_xkcd_color(const core::rgb8_t& color)`` — returns the
  perceptually closest survey name, measured by CIEDE2000. Name matching is
  case-insensitive for lookups.
* ``std::optional<core::rgb8_t> xkcd_color(std::string_view name)`` — looks up
  a colour by survey name; returns ``std::nullopt`` when the name is absent.

CSS named colours
~~~~~~~~~~~~~~~~~

CSS keyword colours (148 entries, including the seven ``grey`` spellings) are
provided by the CSS parser module rather than this header:

* Header: ``include/colorcpp/io/css/named_colors.hpp``.

Notes
-----

* Nearest-name lookup for ISCC-NBS and XKCD uses **CIEDE2000** on sRGB, so the
  result depends on the relative perceptual distances in that space.
* Munsell data is memory-intensive (2734 chromaticity samples); include
  ``munsell.hpp`` explicitly rather than through the umbrella ``naming.hpp``.
* The Munsell renotation table is **illuminant C**-based; do not mix its xyY
  values with D65-referenced data without an explicit chromatic adaptation.
* XKCD names are provided under CC0; CSS named colours are defined by the W3C
  CSS Color Module specifications.

References
----------

* Newhall, Nickerson, & Judd (1943). *Final report of the OSA subcommittee on
  the spacing of the Munsell colors*. Journal of the Optical Society of America
  33(7).
* Kelly, K. L., & Judd, D. B. (1976). *The ISCC-NBS Method of Designating
  Colors and a Dictionary of Color Names*. NBS Special Publication 440.
* `W3C CSS Color Module Level 4 — Named colours <https://www.w3.org/TR/css-color-4/#named-colors>`__
* Munroe, R. (2010). *XKCD color survey* (CC0), `xkcd.com/color/rgb/ <https://xkcd.com/color/rgb/>`__.
