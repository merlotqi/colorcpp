Tone mapping (Reinhard, ACES, BT.2390)
=======================================

**Tone mapping** converts scene-linear HDR or wide-dynamic-range colour into a
displayable range while preserving as much perceptual detail as possible.
colorcpp implements three widely used operators: Reinhard (luminance-preserving
curve), ACES filmic (Narkowicz rational fit) and ITU-R BT.2390 EETF (PQ-encoded
HDR remapping to a target display peak).

In colorcpp
------------

* Header: ``include/colorcpp/algorithms/tonemap.hpp`` (aggregates the three
  sub-headers below)
* Namespace: ``colorcpp::algorithms::tonemap``

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - Header
     - Operator / Details
   * - ``tonemap/reinhard.hpp``
     - ``reinhard(linear, exposure, white_point)`` — Reinhard et al. 2002
       luminance-preserving curve ``L/(1+L)``, optionally with an extended
       white point so a chosen luminance maps to 1.
   * - ``tonemap/aces.hpp``
     - ``aces_filmic(linear)`` — Narkowicz's ACES filmic curve (rational
       approximation of ACES RRT + sRGB ODT), applied per channel to scene-linear
       sRGB; returns gamma-encoded sRGB in [0, 1].
   * - ``tonemap/bt2390.hpp``
     - ``bt2390_eetf(pq_code, source_peak_nits, target_peak_nits,
       target_black_nits)`` and ``bt2390_eetf_nits(...)`` — ITU-R BT.2390
       electro-electrical transfer function on ST 2084 PQ code values; plus a
       per-channel overload ``bt2390(rec2100_pq_rgbf_t, ...)``.

Reinhard
~~~~~~~~

``core::rgbf_t reinhard(const core::linear_rgbf_t& linear, float exposure = 1.0f,
float white_point = 0.0f)``

Applies ``L/(1+L)`` to the scene-linear luminance and scales all RGB channels by
the same ratio, so hue and saturation are preserved. With a non-zero
``white_point`` the extended curve ``L*(1+L/W^2)/(1+L)`` is used so that
luminance ``white_point`` maps to 1.

* Input: scene-linear sRGB (values may exceed 1).
* Output: gamma-encoded sRGB in [0, 1].
* ``exposure`` multiplies the linear channels before mapping.
* ``white_point = 0`` selects the basic curve.

ACES filmic
~~~~~~~~~~~

``core::rgbf_t aces_filmic(const core::linear_rgbf_t& linear)``

Narkowicz's rational approximation of the ACES Reference Rendering Transform plus
sRGB Output Device Transform. Designed for ACES AP1 primaries; applying it
directly to linear sRGB is a common approximation that can be slightly
desaturating.

* Curve: ``(v * (2.51 v + 0.03)) / (v * (2.43 v + 0.59) + 0.14)``, clamped to
  [0, 1].
* Input: scene-linear sRGB (values may exceed 1).
* Output: gamma-encoded sRGB in [0, 1].

BT.2390 EETF
~~~~~~~~~~~~

``float bt2390_eetf(float pq_code, float source_peak_nits, float target_peak_nits,
float target_black_nits = 0.0f)``

The BT.2390 electro-electrical transfer function maps a PQ-encoded HDR signal
onto the peak luminance of a target display: a 1:1 segment up to a knee, followed
by a Hermite roll-off that reaches the target peak with zero slope. PQ codes are
absolute, so source and target peaks are passed in nits (0..10000).

* Knee ``KS = 1.5 * PQ(target_peak) - 0.5 * PQ(source_peak)``.
* Below the knee the signal passes through unchanged.
* Above the knee a Hermite spline maps ``[KS, source_peak]`` onto ``[KS,
  target_peak]``.
* A non-zero ``target_black_nits`` lifts the black level with a fourth-order term.

``core::rec2100_pq_rgbf_t bt2390(const core::rec2100_pq_rgbf_t& pq_color,
float source_peak_nits, float target_peak_nits, float target_black_nits = 0.0f)``

Per-channel BT.2390 applied to a Rec.2100 PQ colour; each channel is an absolute
PQ code and the EETF is applied independently.

Notes
-----

* Reinhard and ACES take **scene-linear sRGB** and return **gamma-encoded sRGB**;
  they do not perform any colour-space conversion themselves — linearise the
  input and encode the output with the library's conversion functions.
* BT.2390 works on **absolute PQ code values** (0 = 0 nits, 1 = 10000 nits),
  not on scene-linear values. Use ``bt2390_eetf_nits`` when you prefer to think
  in nits.
* The BT.2390 per-channel overload treats each PQ channel independently, which
  mirrors the per-channel EETF definition in the ITU-R BT.2390 report.
* ACES filmic is a fixed rational fit with no tunable parameters; for a full
  ACES pipeline use the ACES colour spaces and conversions in the core module.

References
----------

* Reinhard, E., Stark, P., Shirley, P., & Ferwerda, J. (2002). *Photographic
  Tone Reproduction for Digital Images*. ACM Transactions on Graphics.
* Narkowicz, J. (2015). *ACES filmic tone mapping curve* (blog post, rational
  fit of ACES RRT + sRGB ODT).
* `Recommendation ITU-R BT.2390 — High dynamic range television for production
  and international programme exchange <https://www.itu.int/rec/R-REC-BT.2390>`__
  (EETF for mapping HDR to target display peak).
* `SMPTE ST 2084 — High Dynamic Range Electro-Optical Transfer Function
  <https://www.smpte.org/>`__ (PQ transfer function used by BT.2390).
