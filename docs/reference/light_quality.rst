Light quality metrics (CRI, TM-30, metamerism, TCS)
===================================================

**Light quality metrics** quantify how faithfully a light source renders colours
compared with a reference illuminant of the same correlated colour temperature.
colorcpp implements CIE 13.3-1995 Colour Rendering Index (CRI), IES TM-30 colour
fidelity (Rf) and gamut (Rg), CIE 15:2004 metamerism indices, and ships the CIE
1995 test colour samples (TCS01–TCS14).

In colorcpp
------------

* Header: ``include/colorcpp/algorithms/light_quality.hpp`` (aggregates the
  sub-headers below)
* Namespace: ``colorcpp::algorithms::light_quality``

.. list-table::
   :widths: 30 70
   :header-rows: 1

   * - Metric
     - Header / Entry points / Details
   * - CRI (CIE 13.3-1995)
     - ``cri.hpp`` — ``colour_rendering_index(spd)`` returns ``cri_rating`` with
       Ra (average of R1–R8) and special indices R1–R14; ``colour_rendering_index_ra(spd)``
       returns Ra alone.
   * - TM-30 (IES TM-30)
     - ``tm30.hpp`` — ``tm30_index(spd, samples, La, Yb)`` returns ``tm30_rating``
       with Rf, 16 hue-bin Rcs values and Rg. The 99 IES CES samples are **not**
     bundled (copyrighted); the caller supplies them.
   * - Metamerism (CIE 15:2004)
     - ``metamerism.hpp`` — ``metamerism_index(ref, test, a, b, obs)`` for
       illuminant metamerism; ``observer_metamerism_index(illum, a, b, obs_a,
       obs_b)`` for observer metamerism.
   * - TCS samples
     - ``tcs.hpp`` — CIE 1995 test colour samples TCS01–TCS14 as reflectance
       spectra, 5 nm from 360–830 nm (95 samples each).

CRI — Colour Rendering Index
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``cri_rating colour_rendering_index(const spectral::spd& test)``

Computes the general colour rendering index Ra and special indices R1–R14 for a
test illuminant SPD, following CIE 13.3-1995:

* The reference illuminant is a Planckian radiator below 5000 K and a CIE
  D-series daylight above it (as recommended by CIE 15).
* Test samples are the CIE 1995 test colour samples (TCS01–TCS14).
* Colour differences are measured in CIE 1964 U*V*W* after von Kries chromatic
  adaptation to the reference illuminant.
* ``cri_rating.ra`` — average of R1–R8; ``cri_rating.r[8]`` is R9 (saturated
  red), ``cri_rating.r[12]`` is R13 (Caucasian skin tone).

``float colour_rendering_index_ra(const spectral::spd& test)`` — convenience
returning Ra only.

TM-30 — Colour fidelity and gamut
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``tm30_rating tm30_index(const spectral::spd& illuminant, const std::vector<spectral::spd>& samples,
float La = 100.0f, float Yb = 0.2f)``

Evaluates a test illuminant with the IES TM-30 indices:

* The SPD and each reflectance sample are normalised so CIE Y = 100.
* CCT is found with the Robertson 1968 method; the reference illuminant is a
  Planckian radiator at or below 4000 K, a CIE D-series daylight at or above
  5000 K, and a linear mixture in between (TM-30-15 §3.3).
* Colour differences are measured in CAM02-UCS using the CIE 1964 10° observer.
* ``tm30_rating.rf`` — fidelity index (100 for the reference); ``tm30_rating.rcs[16]`` —
  hue-bin fidelity scores; ``tm30_rating.rg`` — gamut index from the ratio of
  CAM02-UCS gamut areas (100 for the reference).

The IES publishes 99 Colour Evaluation Samples (CES) as part of TM-30; that data
set is copyrighted and is **not bundled** with this library. The caller supplies
the samples, which also makes it possible to evaluate custom sample sets.

``struct tm30_rating { float rf; std::array<float,16> rcs; float rg; float mean_delta_e; }``

Metamerism indices
~~~~~~~~~~~~~~~~~~

``metamerism_result metamerism_index(const spectral::spd& reference, const spectral::spd& test,
const spectral::spd& sample_a, const spectral::spd& sample_b,
spectral::observer obs = spectral::observer::cie_1964_10deg)``

Special metamerism index for a change of illuminant (CIE 15:2004). A metameric
pair matches under the reference illuminant and mismatches under the test
illuminant; the index is the difference between the two CIELAB dE*ab values.

``metamerism_result observer_metamerism_index(const spectral::spd& illuminant,
const spectral::spd& sample_a, const spectral::spd& sample_b,
spectral::observer observer_a = spectral::observer::cie_1931_2deg,
spectral::observer observer_b = spectral::observer::cie_1964_10deg)``

Observer metamerism: the same pair seen by two different standard observers.

``struct metamerism_result { float index; float delta_e_reference; float delta_e_test; }``

TCS — CIE 1995 test colour samples
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

``tcs.hpp`` provides the CIE 1995 test colour samples TCS01–TCS14 as reflectance
spectra, sampled at 5 nm from 360 to 830 nm (95 values each). Values match
colour-science's ``SDS_TCS_CIE1995`` (BSD-3-Clause).

* ``TCS_COUNT = 14``, ``TCS_START_NM = 360.0f``, ``TCS_STEP_NM = 5.0f``.
* ``TCS_CIE1995[TCS_COUNT][95]`` — compile-time reflectance table.

Notes
-----

* All SPD-based metrics operate on ``spectral::spd`` objects; grids need not
  match the CIE 1931 CMF nodes — interpolation is handled internally.
* CRI and TM-30 both derive the reference illuminant from the test illuminant's
  correlated colour temperature, so the two are comparable for the same source.
* TM-30 hue bins are defined by the hue of each sample **under the reference
  illuminant**, so binning does not shift when the test illuminant changes.
* Metamerism indices assume the pair matches under the reference condition; if
  it already mismatches there, that difference is reported alongside the index.
* CIE 13.3-1995 and IES TM-30 are different scales — do not compare Ra directly
  with Rf, or R9 with individual Rcs values.

References
----------

* `CIE 13.3-1995 — Method of Measuring and Specifying Colour Rendering
  Properties of Light Sources <https://www.cie.co.at/publications/method-measuring-and-specifying-colour-rendering-properties-light-sources>`__
* `IES TM-30-18 — IES Method for Evaluating Light Source Color Rendition <https://www.ies.org/tm-30>`__
* `CIE 15:2004 — Colorimetry, 3rd edition <https://www.cie.co.at/publications/colorimetry-3rd-edition>`__ (metamerism indices)
* `CIE 1995 test colour samples (TCS01–TCS14) <https://www.cie.co.at/publications/cie-1995-test-colour-samples>`__
* `colour-science SDS_TCS_CIE1995 <https://github.com/colour-science/colour>`__ (BSD-3-Clause) — reference values the unit tests pin against.