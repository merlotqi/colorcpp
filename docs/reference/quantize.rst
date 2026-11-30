Colour quantisation (median cut, k-means, Floyd–Steinberg)
==========================================================

**Colour quantisation** reduces an image's colours to a small palette, and
**error-diffusion dithering** breaks up the visible bands that appear when smooth
gradients are reduced to few colours. colorcpp provides median-cut and k-means
palette generation plus Floyd–Steinberg dithering, all operating on caller-owned
8-bit sRGB pixels.

In colorcpp
------------

* Header: ``include/colorcpp/algorithms/quantize.hpp`` (aggregates the
  sub-headers below)
* Namespace: ``colorcpp::algorithms::quantize``

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - Technique
     - Header / Entry points / Details
   * - Median cut
     - ``median_cut.hpp`` — ``median_cut(pixels, count, colors)``: recursive
       median splits on the longest sRGB axis (Heckbert 1982); deterministic.
   * - k-means
     - ``kmeans.hpp`` — ``kmeans_oklab(pixels, count, colors, max_iterations,
       seed)``: Lloyd iterations in Oklab with k-means++ seeding; reproducible.
   * - Dithering
     - ``dither.hpp`` — ``floyd_steinberg(pixels, width, height, palette,
       serpentine)``: serpentine error diffusion.

Shared types
~~~~~~~~~~~~

``using palette_t = std::vector<core::rgb8_t>`` — ordered palette of 8-bit sRGB
colours.

``struct image_view`` — non-owning view of a row-major 8-bit RGB image:

* ``data`` — first pixel pointer
* ``width`` / ``height`` — dimensions
* ``size()`` — total pixels; ``empty()`` — no data
* ``begin()`` / ``end()`` / ``operator[]`` — random access

The library does **not** own an image type; quantisation operates on caller
memory through ``image_view`` (or on a plain pixel pointer plus count).

Helper functions (in ``palette.hpp``):

* ``to_rgb8(r, g, b)`` — clamp float channels to [0, 255] and round to 8-bit.
* ``to_oklab(c)`` / ``oklab_to_rgb8(lab)`` — convert between 8-bit sRGB and Oklab.
* ``rgb_distance_squared(a, b)`` — squared sRGB distance (comparisons only).
* ``nearest_index(palette, c)`` / ``nearest_color(palette, c)`` — closest palette
  entry in sRGB (ties resolve to the lower index).
* ``valid_palette(palette)`` — true when the palette is non-empty.

Median cut
~~~~~~~~~~

``palette_t median_cut(const core::rgb8_t* pixels, std::size_t count,
std::size_t colors)``

Heckbert's median-cut algorithm (1982). Pixels are partitioned into boxes that
are repeatedly split across their longest sRGB axis at the median; each final
box contributes its mean colour.

* Deterministic: ties choose the lowest box index; ``std::nth_element`` uses a
  total order on the split channel.
* ``colors`` is capped by the number of distinct colours present.
* Returns an empty palette when there is nothing to do.

k-means
~~~~~~~

``palette_t kmeans_oklab(const core::rgb8_t* pixels, std::size_t count,
std::size_t colors, std::size_t max_iterations = 32,
std::uint32_t seed = 0x9E3779B9u)``

Clustering happens in **Oklab** so distances follow perceptual lightness and
chroma rather than raw sRGB channel values.

* Initialisation uses **k-means++** with a fixed seed, making results
  reproducible.
* Empty clusters are re-seeded to the point currently worst represented.
* Lloyd iterations run up to ``max_iterations`` and stop early when no
  assignment changes.
* ``colors`` is capped at ``count``.
* Returns an empty palette on no input.

Floyd–Steinberg dithering
~~~~~~~~~~~~~~~~~~~~~~~~~

``std::vector<core::rgb8_t> floyd_steinberg(const core::rgb8_t* pixels,
std::size_t width, std::size_t height, const palette_t& palette,
bool serpentine = true)``

Error diffusion that spreads each pixel's quantisation error to neighbouring
pixels according to the Floyd–Steinberg kernel (7/16 right, 1/16 below-right,
3/16 below-left, 5/16 below).

* ``serpentine`` alternates scan direction per row to reduce banding artifacts.
* Output uses only palette colours.
* Returns an empty vector on null input, zero dimensions, or an empty palette.

Notes
-----

* All routines operate on **8-bit sRGB** pixels; no colour-space conversion is
  performed internally (k-means converts to Oklab only for distance
  computation, then back to sRGB for output).
* Median cut is deterministic; k-means uses a fixed seed but is still a
  stochastic algorithm — different seeds can produce different palettes.
* Dithering trades per-pixel accuracy for a closer spatial average, which is
  especially visible in smooth gradients reduced to small palettes.
* The library intentionally does **not** own an image type — pass pixels
  through ``image_view`` or a raw pointer plus count.

The extract, octree and Wu quantisation algorithms that previously lived in
this module have been removed; median cut and k-means remain as the focused
palette-generation methods.

References
----------

* Heckbert, P. S. (1982). *Color image quantization for frame buffer display*.
  ACM SIGGRAPH Computer Graphics 16(3) — median cut.
* Lloyd, S. P. (1982). *Least squares quantization in PCM*. IEEE Transactions
  on Information Theory 28(2) — k-means; k-means++ seeding: Arthur & Vassilvitskii
  (2007), SODA.
* Floyd, R. W., & Steinberg, L. (1976). *An adaptive algorithm for spatial
  grey scale* — Floyd–Steinberg error diffusion.
* Oklab: Ottosson, B. (2020). *Oklab: A perceptual color space for image
  processing* — `bottosson.github.io/posts/oklab/ <https://bottosson.github.io/posts/oklab/>`__.
