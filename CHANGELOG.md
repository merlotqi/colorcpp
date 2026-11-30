# Changelog

All notable changes to `colorcpp` are documented here.

## [Unreleased]

### Added

- **HDR video colour spaces**: Rec.2100 PQ/HLG (ST 2084 / ARIB B-67 on
  BT.2020), Rec.709/BT.1886, DCI-P3 (D62 white, gamma 2.6), scRGB
  (extended range), ACES2065-1/ACEScg/ACEScct (Academy colour encoding
  system), ICtCp (BT.2100 perceptual encoding), YCbCr (BT.601/709/2020
  with limited/full range and 8/10-bit quantisation)
- **Core types**: `rec2100_pq`, `rec2100_pqa`, `rec2100_hlg`,
  `rec2100_hlga`, `rec709`, `rec709a`, `dci_p3`, `dci_p3a`, `scrgb`,
  `scrgba`, `aces2065`, `aces2065a`, `acescg`, `acescga`, `acescct`,
  `acesccta`, `ictcp_t`, `ycbcr601_t`, `ycbcr709_t`, `ycbcr2020_t`
- **Conversion edges**: `linear_rec2020 ⇄ rec2100_pq`,
  `linear_rec2020 ⇄ rec2100_hlg`, `aces2065 ⇄ XYZ`, `acescg ⇄ XYZ`,
  `acescg ⇄ acescct`, plus graph-routed paths to all existing spaces
- **YCbCr quantisation**: `ycbcr::quantize()` / `dequantize()` with
  explicit range (full/limited) and bit-depth (8/10-bit) parameters
- **Tests**: new core test suites for ACES, DCI-P3, ICtCp, Rec.2100,
  Rec.709, scRGB, YCbCr; updated Delta E ITP/Jzazbz tests
- **Tone mapping operators**: Reinhard luminance-preserving curve
  (`reinhard`) with optional exposure and extended white point, ACES
  filmic (Narkowicz rational fit, `aces_filmic`), and ITU-R BT.2390
  EETF for PQ-encoded HDR remapping to a target display peak
  (`bt2390_eetf`, `bt2390_eetf_nits`, per-channel `bt2390` on
  `rec2100_pq_rgbf_t`); aggregated by
  `include/colorcpp/algorithms/tonemap.hpp`
- **Colour naming dictionaries**: Munsell renotation (2734 measured
  chips in CIE xyY under illuminant C, with trilinear specification→xyY
  conversion and CIELAB nearest-sample inversion), ISCC-NBS centroids
  (267 entries, CIEDE2000 nearest naming), CSS named colours (148
  entries), and XKCD colour survey (949 names, case-insensitive
  lookup); nearest-name lookup by CIEDE2000 in sRGB; aggregated by
  `include/colorcpp/algorithms/naming.hpp` (Munsell included explicitly
  via `munsell.hpp`)
- **Light quality metrics**: CIE 13.3-1995 Colour Rendering Index (Ra
  and special indices R1–R14), IES TM-30 colour fidelity (Rf, 16 hue-bin
  Rcs) and gamut (Rg), CIE 15:2004 illuminant and observer metamerism
  indices, and CIE 1995 test colour samples (TCS01–TCS14) reflectance
  spectra; aggregated by
  `include/colorcpp/algorithms/light_quality.hpp`
- **Colour appearance model**: CIECAM02 (CIE 159:2004) forward
  transform, CAM02-UCS coordinates, and viewing conditions — required by
  TM-30 colour fidelity;
  `include/colorcpp/algorithms/appearance/cam02.hpp`
- **CVD-safe palette algorithms**: CVD simulation (`protanopia`,
  `deuteranopia`, `tritanopia`, `achromatopsia`), ΔE2000 distance under
  CVD, palette distinguishability checks (`is_cvd_distinguishable`,
  `is_cvd_safe_palette`), and WCAG-targeted foreground colour selection
  (`foreground_for`);
  `include/colorcpp/algorithms/accessibility/palette.hpp`
- **Quantisation refactor**: removed the extract, octree and Wu palette
  algorithms; median cut (deterministic, longest-axis median split) and
  k-means in Oklab (k-means++ seeding, reproducible) remain as the
  focused palette-generation methods; Floyd–Steinberg serpentine
  error-diffusion dithering retained;
  `include/colorcpp/algorithms/quantize.hpp`
- **Spectral illuminant data**: reworked illuminants, fluorescent and
  LED spectral power distributions in
  `include/colorcpp/algorithms/spectral/`

## [1.0.8] - 2026-11-20

Engineering, packaging, CI and documentation maintenance release.

### Fixed

- **Palette / Random**: explicit `size_t` → `float` casts in the scale,
  rainbow and harmony generators so the codebase builds warning-free
  under `-Wconversion`.
- **Examples**: `msgpack_example` `read_u16()` casts the widened shift
  result back to `uint16_t` instead of narrowing implicitly.
- **Documentation**: README Basic Usage `blend` example compiles (both
  operands are `rgba8_t`); ANSI `print_contrast` sample output corrected
  to `#ffffff on #000080  contrast: 16.0:1`; CSS hex requires a leading
  `#` as documented; CONTRIBUTING compiler matrix updated to GCC 11+ /
  Clang 14+ (floating-point `std::from_chars` needs libstdc++ 11).

### Build

- **CMake packaging**: `write_basic_package_version_file` now passes
  `ARCH_INDEPENDENT`, so 32-bit consumers are no longer rejected by a
  pointer-width check in the header-only package version file; install
  paths (headers, CMake package files, pkg-config) use `GNUInstallDirs`
  instead of hardcoded `include` / `lib`.
- **Warnings**: first-party code compiles with the full warning set
  (`-Wall -Wextra -Wpedantic -Wconversion`, sign-conversion noise
  suppressed via `-Wno-sign-conversion`); warnings are reported but no
  longer fail the build — `-Werror` / `/WX` removed, and with them
  `-Wno-unused-variable`.

### CI

- New minimum-compiler job on ubuntu-22.04 (GCC 11, Clang 14) using the
  runner's preinstalled toolchain — no package install step.
- C++20 matrix entries for macOS and Windows; `float-cast-overflow` made
  explicit in the sanitizer job.

### Tests

- `HellandReferenceVectors`: 11-point Kelvin → RGB reference table from an
  independent double-precision evaluation of Helland's published formulas.
- `AchromaticEndpointsStayFinite`: powerless-hue endpoints in OkLCH/HSL
  stay finite with exact endpoints and an achromatic gray segment.
- Release notes backfilled for v1.0.2–v1.0.7; `docs/conf.py` and
  `debian/changelog` aligned with the project version.

## [1.0.7] - 2026-11-16

Patch release of correctness fixes across conversion, interpolation,
comparison, blending, palettes, random generation, colour temperature,
colour-vision simulation, harmony, gradients, gamut mapping, CSS parsing,
ANSI output and JSON serialization (issues #72–#117).

### Fixed

- **Conversion**: wrap hue in `hsl_to_rgb` before `hue2rgb` so
  out-of-range hues render (#72); normalize wide-gamut matrices to the
  CIE tabulated whites (#73); preserve alpha through chromatic
  adaptation (#74); portable `constexpr` pow/cbrt shims so conversion
  paths evaluate identically outside GCC (#75); extended-range
  intermediates keep out-of-range floats instead of clamping at every
  hop (#76).
- **Interpolate**: wrap hue arcs symmetrically at ±180° and across 360°
  (#78); gamut-map out-of-gamut midpoints instead of per-channel clip
  (#79); premultiply alpha like CSS `color-mix()` (#80); raw eased t,
  t-independent `alpha_mode::multiply` endpoints and a continuous
  chroma ramp (#81); stop-order normalization, NaN `t` guard and the
  `lerp_path` empty/linear contract (#82); scale the near-black
  tolerance in `max_chroma_for` (#83).
- **Compare**: align `exact_equal` with `operator==` / `std::hash` on
  the hue ring and powerless hues (#88); scale relative hue tolerance
  by ring span, not hue position (#89).
- **Blend**: sanitize NaN opacity to 0 on both scalar and SIMD paths
  (#91); drop the false Photoshop parity claim from the soft-light
  comment (#90, docs).
- **Palette**: sample `multi_scale` / `spline_scale` on a uniform
  global parameter (#92); pick theme on-colors by contrast and adjust
  them to WCAG AA (#93).
- **Random**: restrict Poisson-disk candidates to sRGB-reachable
  colours (#94); enforce the OkLab lightness bound regardless of
  `gamut_map` (#95); map engine output to ranges portably so one seed
  reproduces the same colours on libstdc++, libc++ and MSVC (#96);
  operate on the model's own hue channel — golden-angle and harmony no
  longer hardcode the HSL layout for OkLCH/CIELCH targets (#97).
- **Colour temperature**: decode Helland's sRGB-encoded output to linear
  so `kelvin_to_rgb` no longer applies gamma twice (1000 K now gives
  `255,68,0`, matching the reference) and `rgb_to_kelvin_estimate` is
  unbiased (#100); clamp out-of-table Ohno / Robertson inputs to the table
  range and guard non-positive / non-finite CCTs instead of extrapolating
  to garbage or inf/NaN (#101); estimate the Ohno locus normal with a
  temperature-relative central difference and guard the parabolic fit
  against uneven row spacing near the table end, fixing high-CCT
  round-trips and Duv sign flips (#109); integrate `planck_uv` and store
  `planckian_table` rows in double so Ohno results agree across x86,
  ARM64, macOS and MSVC.
- **Vision**: recover the Brettel tritanopia plane separator and wing
  coefficients (coloraide `BRETTEL_TRITAN`); the second plane was
  unreachable and grays were not preserved (#102).
- **Harmony**: `detect_scheme`, `assess()` and `assess_weighted()` are
  invariant under hue rotation — patterns are matched against every
  cyclic rotation of the hue-difference vector (#103).
- **Gradient**: `reverse()` walks stops backwards so hard (equal-position)
  stops mirror and `reverse(g).sample(t) == g.sample(1 - t)` for all five
  gradient types (#105); `cubic_bezier` overshoot / undershoot is no longer
  clamped by the easing, the sampler or the interpolator (#106).
- **Gamut**: `gamut_mapping_result::is_valid()` reports whether the mapped
  colour is actually in sRGB gamut; it was unconditionally true (#107).
- **CSS**:
  - accept exponent numbers (`1e2`, `1.5E-3`), `none` as modern slash
    alpha, and `calc()` in absolute colours with typed CSS calc()
    arithmetic (#114; `min()` / `max()` / `clamp()` are not yet supported);
  - stop clamping `lab()` a/b and `lch()` chroma at parse time — only L
    keeps its spec-required `[0, 100]` clamp (#111);
  - keep `color-mix()` items unclamped until the interpolation space, so
    wide-gamut inputs such as `color(display-p3 …)` mix correctly (#110);
  - add the seven `grey` spellings (`grey`, `dimgrey`, `slategrey`,
    `darkgrey`, `darkslategrey`, `lightgrey`, `lightslategrey`) — 148
    named colours (#112);
  - limit `calc()` / parenthesized nesting to 64 levels in the
    channel-expression parser, so deep nesting fails cleanly instead of
    overflowing the 1 MB default stack in MSVC Debug builds.
- **Serialization**: `from_json` / `from_json_compact` / `from_json_named`
  return `nullopt` for NaN channels instead of throwing
  `std::invalid_argument` (#117).
- **Legacy CSS syntax (breaking fix)**: reject legacy comma `rgb()` /
  `rgba()` that mixes `<percentage>` and `<number>` components or uses
  `none`, and drop the comma form of `hwb()` (CSS Color 4 §7.1 / §4.1.2).
  `rgb(10%,20,30)`, `rgb(none,0,0)` and `hwb(120,0%,0%)` no longer parse;
  the modern space-separated forms are unaffected (#113).

### Added

- **ANSI**: `io::ansi::level` (`truecolor` / `ansi256` / `ansi16`, default
  `truecolor`) with `quantize_ansi256` (xterm 6×6×6 cube + gray ramp) and
  `quantize_ansi16`; the level is threaded through `fg` / `bg` and every
  print writer (swatch, color, verbose, palette, gradient, contrast) (#116).

### Changed

- **`core::io` renamed to `core::stream_io` (breaking)**: after
  `using namespace colorcpp;`, `colorcpp::core::io` and `colorcpp::io`
  made unqualified `io::` ambiguous. The stream-operator namespace is now
  `colorcpp::core::stream_io`; `colorcpp::io` (CSS / ANSI / …) and the
  `core/io.hpp` header name are unchanged (#115).
- **Interpolate**: deduplicate multi-stop sampling and alpha-policy
  blend dispatch across overloads (#84, no behavior change).
- **CSS**: move the channel-expression parser and evaluator into
  `io/css/expression.hpp` (no behavior change); the `parse_css_color<Color>`
  templates moved into `parse_public.hpp`, and `parse_templates.hpp` is
  kept as an include shim.
- **Docs**: document `tetradic` as a generation-only alias of
  `double_complementary` (#104); describe `gamut_distance()` /
  `is_near_gamut_boundary()` as a chroma deficit rather than ΔE_OK and fix
  the CSS Color 4 section reference (§13.1) (#108).

### CI / Build

- Use `if constexpr` for the constant engine-range check in
  `portable_unit` so the VS2022 job (`/WX`) passes with the portable
  random mapping.
- Tests: run gtest discovery in `PRE_TEST` mode on every platform
  (CMake ≥ 3.18), avoiding the parallel MSBuild race on the shared
  discovery JSON; require CMake ≥ 3.14 for tests; fix the coverage option
  name (`COLORCPP_ENABLE_COVERAGE`); `run_all_tests` passes `-C <config>`
  for multi-config generators.
- Compile-fail harness: forward platform, toolset, compiler, make program,
  toolchain file and macOS sysroot to the nested configure, and configure
  each case with `--fresh` (CMake ≥ 3.24) so a stale cache from a
  different toolset no longer fails the test.

## [1.0.6] - 2026-11-01

Patch release with stability and correctness fixes across CSS parsing,
gamut mapping, interpolation, random generation, colour-space conversions,
and CI.

### Fixed

- **CSS**: bound every recursive parse path so deep nesting fails cleanly;
  preserve slash alpha from `lab()`/`lch()`/`oklab()`/`oklch()`/
  `display-p3()`; cap channel-expression depth; serialize `rgbaf_t`
  channels as percentages for round-trip; resolve `from()` origins once.
- **Gamut**: return the target-gamut clip result without an sRGB clamp;
  make preserve-saturation bisection effective while keeping alpha and
  grays; build perceptual results with `linear_rgbaf_t`; convert through
  XYZ for P3 / Adobe / ProPhoto membership; make the Adobe matrix pair
  mutually inverse and use the spec gamma.
- **Interpolate**: take the shortest hue arc with powerless substitution
  in generic lerp; treat powerless hues as missing in polar lerps and
  `color-mix()`; lerp in the caller's colour space instead of a clamped
  `rgbaf_t`.
- **Random**: guarantee the Poisson-disk min distance in the received
  colour; advance the Poisson engine across calls and guard `min_distance
  <= 0`; gamut-map in OkLab before casting to the target type.
- **Conversion**: route device-independent spaces through XYZ, not clamped
  RGB; wrap hue before sector cast and define a NaN policy for integral
  construction; map NaN to channel min on integral targets.
- **Core / colour spaces**: widen Luv u/v, Lab a/b/C and XYZ ranges so
  conversions stop clipping; widen OkLab/Lab ranges and decouple random
  sampling domains.
- **Compare**: bound `circular_diff` wrap so infinite hues cannot loop.
- **LUT / `.cube`**: reject oversized LUT sizes before size³ can wrap;
  reject non-finite data/domains and make `clamp01` NaN-safe.
- **Ohno / ITP / Jzazbz**: correct the `v_vertex` calculation in
  `uv_to_cct_ohno`; change `inline constexpr` to `inline` for `pq_encode`
  / `pq_decode` in ITP and Jzazbz.

### CI / Build

- Add ARM64 and FreeBSD build and test jobs to the CI workflow.
- Enhance the FreeBSD build configuration with environment variables.

## [1.0.5] - 2026-10-29

Patch release focused on perceptual colour spaces for HDR / wide gamut,
colour-temperature metrology, modern colour-difference metrics, and a public
extension API for the conversion graph.

### Added

- **Core colour spaces**: `xyy_t` (CIE xyY), `luv_t` (CIELUV D65) and
  `jzazbz_t` (Jzazbz, Safdar et al. 2017 — HDR / wide gamut) with
  bidirectional conversions to XYZ and full conversion-graph participation.
- **Chromatic adaptation** (`chromatic_adaptation.hpp`): von Kries, Bradford,
  CAT02, CAT16, CMCCAT2000 and XYZ-scaling cone responses against the
  standard CIE white points (D50 / D55 / D65 / A / C).
- **Colour-temperature metrology** (`color_temperature/`): Ohno (2013)
  CCT + signed-Duv estimation and its inverse, Robertson (1968) isothermal
  lines, McCamy (1992) closed form, Planckian-locus tables built from the
  embedded 5 nm CIE 1931 2° CMFs, mired helpers, and CIE 1960 (u, v)
  chromaticity utilities. Tanner Helland's kelvin→sRGB approximation is
  unchanged but now lives in `color_temperature/kelvin_rgb.hpp`;
  `color_temperature.hpp` is an umbrella over the split headers.
- **Colour difference**: `delta_e_itp` (ITU-R BT.2124, with `ictcp_t` PQ
  encoding helpers), `delta_e_hyab` and `delta_e_hych` (Abasi et al. 2020;
  HyCH built on CIE 2000 intermediates, textile preset `kL = 2`), and
  `delta_e_jz` (Jzazbz Euclidean).
- **Conversion-graph extension**: `COLORCPP_REGISTER_CONVERSION` /
  `_WEIGHTED` / `_BIDIR` macros plus `graph::node_list` extension let
  user-defined colour types join the automatic conversion graph, with
  compile-time path verification (see `tests/operations/test_conversion_extension.cpp`).
- **Vision**: colour-vision-deficiency simulations take a 0–1 severity
  parameter interpolating between nominal and full deficiency.
- **Gradient**: additional gradient types, wider easing support, and stable
  colour-stop sorting.
- `color_type_name` debug specializations for `xyy`, `luv`, `jzazbz`, the
  rec2020 family and linear Display P3, so conversion-path debugging no
  longer prints `<unknown>` for these spaces.

### Changed

- Non-positive parametric weights in the colour-difference metrics
  (`kL`/`kC`/`kH` for ΔE94 / ΔE2000 / HyCH, `l`/`c` for CMC,
  `k_L`/`k_E` for DIN99) fall back to 1.0 instead of corrupting the metric.
- `delta_e_2000` and `delta_e_hych` share a single ISO 11664-6 intermediate
  implementation (`cie2000_intermediates.hpp`).
- Palette operations moved into the `operations` namespace; harmony hue-arc
  assessment is order-independent.

### Testing

- Full suite: 1294 tests green, including new coverage for temperature
  metrology, ΔE_ITP / HyAB / HyCH / Jz, chromatic adaptation, the three new
  core spaces, custom conversion nodes, and debug type names.

## [1.0.4] - 2026-10-28

Patch release focused on W3C/CSS parity for the interpolate and blend modules,
comparison-policy enhancements, and color-type hashing/ordering.

### Fixed

- **`epsilon_policy` is a true absolute tolerance**: `float_equal` mixed an
  absolute floor with a relative term sharing the same `eps`
  (`diff <= eps * max || diff <= eps`). On scales above the unit interval this
  silently inflated the tolerance — CIELAB `L*` 50 vs 50.5 passed with
  `eps = 0.01` (relative term: `0.5 <= 0.505`). The comparison is now pure
  absolute (`|a - b| <= eps`) in each channel's own units; NaN compares
  unequal and a negative tolerance never matches (consistent with the integer
  path).
- **Hue channels compare on the ring** in `exact_policy`, `epsilon_policy`,
  and `relative_policy`: `h = 0` and `h = 360` are the same hue, tolerance
  uses the shortest arc, and a shared `traits::hue_tag` (same pattern as
  `alpha_tag`) lets generic code recognize hue channels across HSL, HSV, HWB,
  CIELCh and OkLCh.
- **Perceptual threshold is inclusive**: `distance == threshold` now compares
  equal (`<=` instead of `<`); previously two identical colors failed at
  `threshold = 0`.
- **Achromatic colors ignore hue** in the channel policies: when both sides'
  chroma channel (shared `traits::chroma_tag` — HSL/HSV `S`, CIELCH/OkLCH `C`)
  is exactly zero, the hue comparison short-circuits to equal — a gray at
  `h = 0` and the same gray at `h = 180` are the same color. One-sided pairs
  still compare chroma. Models without a chroma channel (HWB, RGB) keep plain
  ring semantics; HWB's achromatic range (`W + B >= 1`) is not gated.
- **`relative_policy` can express real ratios**: the tolerance parameters are
  now `float` (were `Color::value_type`), so on integer channels `0.02f` is a
  real 2% instead of truncating to `uint8_t` 0 — integer relative degenerated
  to exact equality for every ratio below 100%. A new `abs_floor` parameter
  covers the near-zero case (`0` vs `1e-4` at `rel = 1e-3`: the relative bound
  is `1e-7`), giving the standard isclose-style `max(rel * scale, abs_floor)`
  bound. A negative `rel` or `abs_floor` never matches, including for identical
  values, consistent with `epsilon_policy` (the old `a == b` early return
  matched even at negative tolerance).

- **Constrained generators on integer color types**: `contrast_generator` and
  `luminance_generator` sampled their OkLCH intermediates through
  `random_value`, whose parameters are the color's channel type. On the
  `*_rgb8` aliases the float bounds were converted to `uint8_t` before
  sampling — `360.0f → uint8_t` is undefined behavior (a hard error under
  `-Werror=overflow`), and even the in-range bounds collapsed candidates to
  black/white. Candidates are now drawn with a float distribution and cast to
  the target type only via `color_cast`.
- **Poisson disk default distance**: `poisson_disk_generator` measured OkLab
  Euclidean distance (`delta_e_ok`, JND ≈ 0.02) but defaulted `min_distance`
  to 10 with CIE ΔE commentary — unreachable in OkLab (box diagonal = 3), so
  `generate(n)` returned at most one color. The default is now
  `kDefaultMinDistance = 0.1` (OkLab scale: 0.05 subtle … 0.15 very distinct),
  and the docs no longer reference the CIE ΔE scale.

- **Stream parsing defaults (breaking fix)**: a missing trailing channel
  defaulted to the channel's max for every model — `parse<cielab_t>("lab(50,
10)")` produced `b* = 128`, `rgb8` input `"10 20"` produced `b = 255`. The
  default fill now applies only to alpha models (`model_has_alpha_v`), where an
  omitted trailing alpha becomes opaque; a missing non-alpha channel sets
  `failbit`.
- **Stream parsing range (breaking fix)**: `operator>>` validates each channel
  against the model's `[min, max]` at read time and sets `failbit` on
  out-of-range text instead of throwing `std::out_of_range` from the color
  constructor (compatible with `-fno-exceptions`). Integral channels no longer
  wrap: `rgb8` input `"300 0 0"` used to parse as `r = 44`, now it fails.
- **Stream operators found by ADL (breaking fix)**: the 13 `operator<<` /
  `operator>>` pairs moved from the global namespace into `colorcpp::core`.
  Global overloads are invisible to ADL and were hidden as soon as a user
  namespace declared any `operator<<` of its own; streaming now works from any
  namespace.
- **Structured bindings (breaking fix)**: `auto [r, g, b, a] = rgbaf_t{…}` — and
  every other derived family — now decomposes its channels. Previously only
  `basic_color<Model>` had the `std::tuple_size` / `std::tuple_element`
  specializations and bindings fell back to member decomposition of `data`.
  The new `COLORCPP_ENABLE_STRUCTURED_BINDINGS(Family)` macro (invoked for the
  13 family classes) derives the count and element types from `model_traits`.
  The four `std::get` overloads on color types are removed — adding function
  overloads to `namespace std` is undefined behavior. Use structured bindings
  or `colorcpp::core::get`.
- **Hex output**: `std::hex` channel bytes now round to nearest (`0.5 → 128`,
  matching `from_unit`) instead of truncating, and hex output is enabled only
  for RGB-family models (Oklab / Lab / XYZ / … print their text form even with
  `std::hex` set).
- **Constants layering**: `core/constants.hpp` no longer includes
  `io/literals.hpp` (a reverse `core → io` dependency). The 143 named colors
  are built by a core-local `detail::rgb8(0xRRGGBB)` helper with identical
  values and `rgba8_t` type.

- **Alpha preservation across graph routes (breaking fix)**: `color_cast` now
  restores the source alpha on the result whenever both endpoints have alpha.
  Minimal-cost routes cross 3-channel transit nodes (XYZ / OkLab / CIELAB) that
  cannot carry alpha, so conversions such as `rgbaf → rec2020_rgbaf` previously
  arrived with `a = 1.0`. Conversion functions copy alpha verbatim; the restore
  at the public `color_cast` boundary is exact for every route. Alpha models
  are identified by the shared `traits::alpha_tag` in `channels_type`
  (CMYK's K channel is not alpha).

- **CSS `lab()` / `lch()` white point (breaking)**: CSS lab()/lch() are
  D50-based (CSS Color 4 §9.1), but the parser returned raw D50 channels in
  the D65-based `core::cielab_t` / `core::cielch_t`. Absolute parses now
  Bradford-adapt D50→D65 (neutrals unchanged, chromatic values shift by up to
  ~4.5° hue); typed test expectations updated accordingly.
- **Relative channel lists**: a channel beginning with a negative number (e.g.
  `lab(from white 50% 25% -50%)`) was greedily consumed as binary subtraction,
  failing the parse. In channel lists a binary `+`/`-` now requires whitespace
  after the sign (the CSS calc() convention), leaving ` -50%` to the next
  channel; `calc()` and parenthesized groups keep lenient tight arithmetic.
- **Oklab/Oklch** (`oklab.hpp`, gamut clipping): the M2 b-axis row and the
  inverse LMS matrix coefficients did not match the Ottosson/CSS standard
  (b was scaled by ~0.54x). Oklch chroma/hue, `lerp_oklab`, `delta_e_ok`, and
  gamut chroma/hue geometry were affected; corrected to the reference
  constants (0.0259040371 / 0.7827717662 / -0.8086757660 and the matching
  inverse rows).
- **Rec.2020 transfer function** (`rec2020.hpp`, CSS `color(rec2020 …)` and
  relative colors): replaced the BT.2020 broadcast OETF (alpha/beta piecewise)
  with the pure gamma 2.4 (BT.1886) function defined by CSS Color 4
  section 10.8 and used by the reference implementation (color.js);
  encoded values differed from CSS by ~0.05-0.08.
- **Gamut mapping** (`gamut_clip`, default `css_color4`): linear sRGB values
  from `oklab_to_linrgb` were stored into `rgbaf_t` without sRGB encoding,
  darkening mapped colours (lightness shifted by ~0.12 for strongly
  out-of-gamut inputs); the result is now constructed via `linear_rgbaf_t`.
- **Gamut mapping** (`chroma_reduce`): preserve the input alpha instead of
  resetting it to 1.0.
- **CMake**: `-Werror`/`/W4`/`/WX` are no longer exported on the `colorcpp`
  INTERFACE target — consumers no longer inherit the library's warning flags.
  First-party strict warnings moved to an internal `colorcpp_warnings` target;
  `/utf-8` remains on the INTERFACE for MSVC (non-ASCII header comments).
- **Hex literal digit counts (breaking fix)**: `_rgb` / `_rgba` / `_argb` are
  template-only — the `operator""_*(unsigned long long)` overloads that
  accepted any digit count are removed, so a wrong count is a compile error
  instead of a misdecoded color. `0xFF0000_rgba` (6 digits where 8 are
  required) used to store `{0, 255, 0, 0}` — fully transparent green;
  `0xFFF_rgb` stored `{0, 15, 255}`; `0x1000000_rgb` threw `std::out_of_range`
  only at runtime; a decimal spelling such as `16711680_rgb` was read as hex
  and accepted. The digit-count and 24/32-bit checks now live solely in the
  template `static_assert`s; the parsing helpers were reordered so
  `is_hex_digit` is visible at the template definition point (two-phase
  lookup — previously masked on MSVC without `/permissive-`).
  Negative-compilation tests in `tests/compile_fail/` pin the behavior
  (`ctest -R CompileFail`); `RuntimeOverflowThrows` is retired with the ULL
  overloads.
- **`chroma_mode::preserve_safe` actually preserves** (`interpolate/gamut.hpp`):
  `max_chroma_for` tested the gamut predicate through `color_cast<rgbaf_t>`,
  whose channel clamping made it true for every chroma — the binary search
  always returned its upper bound (~0.4, e.g. 5× the true value near white), so
  `preserve_safe` was a no-op alias of `preserve` and out-of-gamut midpoints
  were silently clamped at the end. The predicate now uses the unclamped
  `algorithms::gamut::details::oklab_to_linrgb` + `linrgb_in_gamut` tools
  (20-iteration search, ~4e-7 chroma precision).
- **Non-uniform Catmull-Rom modes pass through their control points**
  (`interpolate/catmull_rom.hpp`): `cr_mode::centripetal` / `chordal` remapped
  `t` into the uniform basis (`g(0) = -d01/d12 ≠ 0`), so the curve at `t = 0`
  was evaluated _before_ `p1` (grey-ramp evidence: 0.17 instead of 0.39; chordal
  saturated to 1.0 for half the segment) — the documented pass-through held only
  for `uniform`. Both modes now build joint knots from the OkLab-space distances
  between control points and evaluate a true non-uniform Catmull-Rom (Hermite
  form with knot-weighted tangents; reduces to the classic curve for equally
  spaced knots). `lerp_path()` (default `catmull_mode = centripetal`) and
  `algorithms::palette::spline_scale` inherit the fix; the internal
  `details::cr_parameterize` remap is replaced by `details::cr_knots` +
  `details::catmull_rom(knots, …)`.
- **Wide-space interpolation targets keep out-of-gamut midpoints**
  (`lerp_oklab` / `lerp_oklch` / `lerp_lab` / `lerp_lch`, `lerp_hue_locked`,
  `lerp_chroma_preserving`, and the Catmull-Rom / Hermite / monotonic splines):
  alpha was lerped via an `rgbaf_t` round-trip that clamped the working-space
  midpoint to sRGB before casting it to the result type — requesting
  `Color = oklab_t` lost ~0.9% of in-gamut input pairs (worst ΔE_ok 0.03 > JND)
  despite the wide type existing to hold such values. The mid now casts directly
  to the result type and alpha attaches through the result's own
  `alpha_tag` channel (`details::lerp_result`); RGB result types still clamp
  through the normal conversion path.
- **Non-separable blend modes use the W3C Lum coefficients**
  (`blend/non_separable.hpp`): `lum()` used the unrounded Rec.601 weights
  0.299/0.587/0.114 instead of the Compositing-1 values 0.3/0.59/0.11, so
  `hue`/`saturation`/`color_blend`/`luminosity` deviated from CSS by up to
  0.037 per channel (worst on `color_blend`). The SetLum/SetSat/ClipColor
  formulas themselves were already exact.
- **`color_dodge` / `color_burn` follow the W3C branch order**
  (`blend/algorithms.hpp`): the spec checks the backdrop edge (`Cb == 0` /
  `Cb == 1`) before the source edge; colorcpp checked `Cs == 1` / `Cs == 0`
  first, so `color_dodge(black, white)` returned 1 (spec: 0) and
  `color_burn(white, black)` returned 0 (spec: 1) — opposite results on pure
  black/white channels.

### Added

- **Selectable perceptual metrics and explicit alpha handling**:
  `basic_perceptual_policy<Metric>` with `de2000_metric` (default, exposed as
  the unchanged name `perceptual_policy`) and `oklab_metric`
  (`perceptual_oklab_policy` / `perceptual_equal_ok`) — the OkLab path shares
  the library-wide `oklab_jnd_typical` ≈ 0.02 scale used by gamut mapping.
  ΔE2000 weights `kL`/`kC`/`kH` pass through, and the new `alpha_mode`
  (`ignore` default, `exact`) makes alpha participation explicit instead of
  silently dropped.
- **`traits::hue_tag`**: shared tag for circular hue channels (family-local
  `h_tag` names alias it, same pattern as `alpha_tag`).
- **`traits::chroma_tag`**: shared tag for saturation/chroma channels
  (family-local `s_tag`/`c_tag` names alias it; CMYK's cyan keeps its own
  tag), letting generic code find "how colorful is this color?" — zero
  chroma means the stored hue is meaningless.
- **Perceptual distance API**: `perceptual_distance` /
  `perceptual_distance_de2000` (weights pass through) and
  `perceptual_distance_ok` return the raw ΔE value for ranking, bucketing,
  and closest-color searches that previously had to re-derive it.
- **`std::hash` and `operator<` for colors**: colors work as
  `std::unordered_map` keys (channel-wise combine; `a == b` implies equal
  hashes; ±0.0 agree) and `std::map` keys (lexicographic channel order,
  strict weak ordering). The new `COLORCPP_ENABLE_HASH(Family)` macro is
  invoked for the 13 family classes next to
  `COLORCPP_ENABLE_STRUCTURED_BINDINGS` — a partial specialization on the
  `basic_color` base alone does not match derived family types. NaN channel
  values have unspecified ordering and cannot be re-found by key lookup; do
  not use NaN-containing colors as keys.
- **Channel policies reject non-colors at the boundary**: `compare_channels`
  guards entry with a `static_assert` (`is_channel_color_v`) so
  `compare::equal(42, 42)` fails with one clear message instead of a cascade
  of deep template errors (locked by the `fail_equal_non_color` compile-fail
  test).
- **`contrast_generator::try_next()`**: overload set returning
  `std::optional<Color>` — `std::nullopt` when no candidate meets `min_ratio`
  within `max_attempts`. `next()` keeps its best-effort contract (may return a
  color below the ratio); callers that must distinguish success from budget
  exhaustion use `try_next()`.
- **Reference-vector tests**: data-driven harness (`tests/reference/`) that
  converts every ordered pair of color spaces in CSS Color 4 worked examples
  (`css_color4_vectors.json`) via `color_cast`, covering sRGB, sRGB-linear,
  Display P3 (linear), Adobe RGB, ProPhoto RGB, Rec.2020, XYZ D65, Oklab and
  Oklch, plus the §14.2 chroma-reduction gamut-mapping example.
- **`blend()` compositing semantics**: new `blend_space` parameter —
  `blend_space::srgb` (default, W3C/CSS parity: formulas on gamma-encoded
  sRGB) or `blend_space::linear` (linear-light compositing: linearize,
  composite, re-encode). Non-separable modes keep the W3C sRGB-HSL definition
  regardless of `blend_space`. The API contract is now documented: straight
  (un-premultiplied) alpha at the boundary, premultiplied Porter-Duff steps
  internally (W3C Compositing and Blending Level 1). The previous "not a
  linear-sRGB compositing contract" disclaimers in `blend.hpp`, the README and
  the docs are removed.
- **CSS relative color syntax for `hsl()` / `hwb()`**: `hsl(from …)` and
  `hwb(from …)` with channel keywords (`h`/`s`/`l`, `h`/`w`/`b`, `alpha`),
  percentage scales (s/l/w/b: 100), and hue angle units `deg`/`grad`/`rad`/
  `turn` inside relative channel expressions (CSS Color 4 §5).
- **CSS relative color syntax for `lab()` / `lch()`**: `lab(from …)` and
  `lch(from …)` evaluate in the D50 domain (source channels adapted D65→D50,
  result adapted D50→D65) with percentage scales l: 100, a/b: ±125, c: 150,
  h: 360; typed `cielab_t` / `cielch_t` results available.
- **CSS relative color syntax for `oklab()` / `oklch()`**: `oklab(from …)` and
  `oklch(from …)` with percentage scales l: 1.0, a/b: ±0.4, c: 0.4, h: 360;
  typed `oklab_t` / `oklch_t` results available.
- **CSS `contrast-color()`** (CSS Color 5 §8): resolves to white or black,
  whichever contrasts more as text on the argument used as a solid background
  (WCAG 2.x relative luminance; equal contrast resolves to white per the
  spec). The argument is a full `<color>` — `light-dark()`, `color-mix()`,
  relative colors, and variables resolve with the ambient context. Background
  alpha is ignored; the result is opaque. Accepted by `parse_css_color_rgbaf`,
  `parse_css_color_rgba8`, and typed `parse_css_color<Color>()`.

- **Core traits and structured bindings**: `traits::model_channel_count_v`
  (channel count derived from `channels_type`), `traits::rgb_model_tag` /
  `traits::is_rgb_model_v` (RGB-family marker enabling `#RRGGBB` hex output),
  and `COLORCPP_ENABLE_STRUCTURED_BINDINGS(Family)` for opting a color family
  class into tuple-like structured bindings.
- **Shared `traits::alpha_tag`**: the single tag every straight-alpha channel
  uses (family-local `a_tag` names alias it), so generic code locates alpha by
  tag — `traits::channel_index_v<Model, alpha_tag>` and
  `core::get<alpha_tag>(c)` work on any alpha model.
- **Value factories `clamped()` / `make_checked()`**: opt-in boundary policy for
  value-type colors. `clamped<rgb8_t>(300, -5, 200.7f)` clamps into each
  channel's nominal range (rounding to nearest for integral channels);
  `make_checked<rgb8_t>(300, 0, 0)` validates before any narrowing conversion
  and throws `std::out_of_range`. `make_checked` is the exception-based opt-in
  for callers that can use exceptions; `clamped` is always defined.
- **Family authoring macros**: `COLORCPP_CHANNEL_ACCESSOR(Tag, Name)` declares
  an enable_if-guarded accessor pair forwarding to `basic_color::get<Tag>`, and
  `COLORCPP_STREAM_OPERATORS(Family)` declares the stream operators forwarding
  to the `basic_color` base. All 13 model headers use them (~640 lines of
  duplicated boilerplate removed); no behavior change.

### Changed

- **`compare.hpp` include surface**: `compare/equal.hpp` now pulls only the
  default exact policy — the generic `equal<Policy>` dispatch is
  policy-agnostic, so a light TU includes the individual policy headers and
  never sees the conversion/ΔE graph. The aggregate
  `<colorcpp/operations/compare.hpp>` still includes every policy (unchanged
  behavior for aggregate users).

- **Colors are plain value types (breaking)**: construction and `set<Tag>` no
  longer validate against nominal channel ranges and never throw; values are
  stored verbatim (integral channels narrow with a `static_cast` — `rgb8_t(300,
0, 0)` stores `r = 44`). Boundary policy lives at the edges: the stream parser
  pre-validates and sets `failbit` (all-or-nothing, never throws), and
  `clamped()` / `make_checked()` are the opt-in factories. Nominal ranges
  (`Channel::min` / `Channel::max`) now drive normalization, stream I/O policy
  and the factories — not construction or `set`.
- **OkLab / OkLCH channel ranges relaxed (breaking)**: `oklab::a` and `okb`
  widen from ±0.5 to ±1, `oklch::c` from [0, 0.4] to [0, 1]. The nominal ranges
  fed conversion-side clamping, cutting wide-gamut intermediates and any chroma
  above the relative-syntax 100% references (CSS defines no upper chroma bound).
  **Linear RGB range relaxation is deliberately deferred**: linear channels are
  unit-normalized through `to_unit` / `from_unit`, so widening [0, 1] would
  shift every conversion through them (black would map to linear −1); it is
  gated on the conversion module's unclamped-intermediate-representation
  redesign.
- **`model_traits::channel_size` removed (breaking)**: the channel count is
  derived from `channels_type` via `traits::model_channel_count_v` —
  `channels_type` is now the single source of truth. The 35 handwritten copies
  had no cross-check against the tuple and could silently disagree (out-of-
  bounds `get_index`, wrong parse width). Custom models delete the member and
  keep `channels_type` / `prefix` as before.
- **`colorcpp::get` moved to `colorcpp::core::get` (breaking)**: the free
  `get<Tag>` / `get<I>` helpers now live in `colorcpp::core` so ADL finds them
  alongside the stream operators (required for structured bindings). Unqualified
  `get<…>(c)` call sites are unaffected; explicit `colorcpp::get<…>` resolves
  through `core.hpp`'s re-export but not when including `color_base.hpp` or a
  model header directly — use `colorcpp::core::get` there. The free `get`
  overloads are now forwarding-reference-based (lvalue / const / rvalue).
- **`traits::default_range` and `traits::channel_traits` removed**: neither was
  referenced anywhere.
- **`model_traits::has_alpha` opt-in members removed (breaking)**: alpha is
  derived from `traits::alpha_tag` presence in `channels_type`
  (`traits::model_has_alpha_v`), so every alpha model is detected uniformly
  and a model can no longer disagree with its own channel tuple. The 14 opt-in
  members are deleted; OkLab's green-red `a` axis and CMYK's K use their own
  tags and stay non-alpha. `get_src_alpha` and `color_cast`'s alpha restore
  now look alpha up by tag index instead of assuming "channel 3 of 4+".
- **`basic_channel` default denominator (breaking)**: the default `Den` changed
  from `Max` to `1`, so `basic_channel<Tag, T, Min, Max>` now declares the
  range `[Min, Max]` instead of `[Min/Max, 1]`. Existing call sites were
  unaffected (`[0, 1]` channels keep their range; non-unit ranges already
  spelled `Den` explicitly). Integral `T` requires `Den = 1` with `Min >= 0`
  (a `static_assert` — integral division by a denominator would truncate).
- **`palette_set` API tightened (breaking)**: `operator[]` on an empty set
  throws `std::out_of_range` instead of fabricating a `Color{}`; the implicit
  `operator std::vector` is now `explicit` (it silently copied);
  `size_t` spelled `std::size_t`. Wrap indexing on non-empty sets is unchanged
  and remains the documented behavior of `operator[]`.
- **Conversion graph: shortcut edges removed (breaking)**: all weighted
  shortcut registrations (`route_cost::shortcut_2_hop` / `shortcut_4_hop`) and
  their lower-precision matrix implementations are deleted; every pair routes
  through the canonical Linear → XYZ → Linear chain — the single numeric source
  of truth. Only `display_p3af ↔ rgbaf` actually changes route (its cost-3
  shortcut was inconsistent with its non-alpha twin and the only shortcut edge
  ever picked); results now follow the 16-digit canonical matrices.
- **Hub routing system removed (breaking)**: `color_traits`,
  `color_space_registry.hpp`, `conversion/traits.hpp`, and the hub route-cost
  helpers (`best_route_cost`, `route_cost_via_from_hub`/`route_cost_via_to_hub`,
  `get_hub_t`) are gone. Routing is exclusively the compile-time registered-edge
  graph (`graph.hpp` + `registry.hpp`).

- **`color-mix()` rejects non-absolute colors**: `light-dark()` and
  `contrast-color()` are no longer accepted as `color-mix()` items (CSS Color
  5 forbids non-absolute colors inside `color-mix()`); nested `color-mix()`
  and relative colors remain valid items. Previously `light-dark()` items
  resolved through the ambient context and parsed.
- **README**: documented HWB, Adobe RGB, ProPhoto RGB, Rec.2020, and chromatic
  adaptation; completed the examples and benchmarks lists.
- **Decimal-packed literal suffixes removed (breaking)**: `_hsl`, `_hsla`,
  `_hsv`, `_hsva`, `_hwb`, `_hwba`, `_cmyk`, `_oklab`, `_oklch` and their five
  headers (`io/literals/{hsl,hsv,hwb,cmyk,oklab}.hpp`, plus the internal
  `parse_dec_template` helper) are deleted. The packed decimal spelling
  collided with C++ octal lexing — a token starting with `0` (the common
  zero-padded spellings `050'…`, `000'…`) failed to compile whenever it
  contained an 8 or a 9, before the operator ever ran — and the `'` groups
  were display-only (`parse_dec_template` stripped them before counting
  digits). Use the constructors instead: `hsl_float_t{120.0f, 0.5f, 0.75f}`,
  `cmyk8_t{50, 30, 0, 20}`, `oklab_t{0.5f, 0.0f, 0.0f}` — with
  `clamped<T>(…)` / `make_checked<T>(…)` for boundary control (see
  `docs/reference/literals.rst`). `_rgb` / `_rgba` / `_argb` / `_hex` are
  unaffected; `io/literals.hpp` now pulls in the RGB header only.

## [1.0.3] - 2026-07-06

Patch release focused on parser robustness, platform fixes, and validation.

### Fixed

- **CSS parsing**: prevent undefined behaviour in hex expansion (`hex_expand`) and
  refactor hue parsing.
- **CSS parsing**: restore the cursor position on failed parenthesized content
  parsing.
- **Float parsing**: use `strtof`/`strtod` on Apple platforms, where
  `std::from_chars` for floating-point is unavailable; simplify the shared
  `parse_float` implementation around `std::from_chars`.
- **`.cube` parser**: return an error on invalid size, domain, or data lines
  instead of accepting malformed LUT files.

### Added

- **Literals**: hex validation and `static_assert` for hex digit counts;
  improved decimal literal parsing and validation.
- **Serialization**: validation for null channel names and NaN values.

### Changed

- **CSS named colors**: case-insensitive lookup without heap allocation (perf).

## [1.0.2] - 2026-06-27

Wide-gamut release adding three RGB working spaces and white-point adaptation.

### Added

- **Core colour spaces**: `core::adobe_rgb_t`, `core::prophoto_rgb_t`, and
  `core::rec2020_t` (with linear and alpha variants), including examples
  (`adobe_rgb_example`, `prophoto_rgb_example`, `rec2020_example`).
- **`algorithms::chromatic_adaptation`** — Bradford and Von Kries white-point
  adaptation; ProPhoto RGB conversions use explicit Bradford adaptation.
- **Conversion graph**: registered edges for Adobe RGB, ProPhoto RGB, and
  Rec.2020.
- **Gamut**: ProPhoto RGB support in multi-colourspace gamut mapping.
- **CSS parsing**: Adobe RGB and ProPhoto RGB direct support; Rec.2020 wired to
  the core type.
- **Tests**: coverage for Adobe RGB / ProPhoto RGB models and conversions;
  enabled Display P3 conversion tests.

## [1.0.1] - 2026-05-23

v1.0.1 is the first stable release of colorcpp. It consolidates 28+ feature PRs,
reorganising the library into a clean module hierarchy and delivering a
production-ready header-only C++17 colour library.

### Added

#### Core colour spaces

- `core::hwb_t` — Hue-Whiteness-Blackness cylindrical model.
- `core::display_p3_t` — Display P3 wide-gamut colour space with D65 white point.
- `core::cielab_t` / `core::cielch_t` — CIE L\*a\*b\* and cylindrical form (D65).
- `core::oklab_t` / `core::oklch_t` — Perceptually uniform OkLab / OkLCH (Björn Ottosson).
- `core::linear_rgbf_t` — Linear-light sRGB (no transfer function).

#### Operations

- **`operations::conversion`** — Compile-time shortest-path graph routing for
  `color_cast<T>()`. Every registered colour space can convert to every other
  registered space through ranked edge-cost routes. Extension points are
  documented and guarded.
- **`operations::blend`** — 16 blend modes: `normal`, `multiply`, `screen`,
  `overlay`, `darken`, `lighten`, `addition`, `subtraction`, `difference`,
  `exclusion`, `hard_light`, `soft_light`, `color_dodge`, `color_burn`, `divide`,
  plus non-separable `hue`, `saturation`, `color`, `luminosity`. Opt-in SIMD
  fast paths for selected separable modes when `COLORCPP_ENABLE_SIMD=ON`.
- **`operations::interpolate`** — Rich interpolation family: `lerp`, `lerp_hsl`,
  `lerp_oklab`, `lerp_oklch`, `lerp_monotonic_spline` (Fritsch–Carlson),
  `lerp_path`, `lerp_catmull_rom` (uniform / centripetal / chordal). Multi-stop
  piecewise interpolation with positioned colour stops.
- **`operations::random`** — Random colour generation: uniform per colour space,
  luminance-bounded, WCAG/APCA contrast-bounded, golden-angle distributed,
  HSL-harmony constrained, Poisson-disk sampling. Generator families are
  reusable and seedable.
- **`operations::palette`** — Structural palette builders: `linear_scale`,
  `visual_scale` (HSL), `perceptual_scale` (OkLab). Harmony-backed `schemes::`
  (complementary, analogous, triadic, split-complementary, tetradic, square,
  monochromatic). Warm/cool/neutral `families::`. Heuristic `material_*` and
  `theme` design helpers.
- **`operations::compare`** — `exact`, `perceptual`, `relative`, and
  `epsilon`-based colour comparison with explicit cross-type contracts.

#### Algorithms (new top-level module)

- **`algorithms::accessibility`** — WCAG 2.x contrast ratio and compliance
  checks (`wcag_level::aa` / `aaa`, `text_size::normal` / `large`). APCA
  (SAPC / Silver draft) perceptual contrast with direction-aware
  foreground-vs-background semantics.
- **`algorithms::delta_e`** — CIE76 (`ΔE*₇₆`), CIE94, CIEDE2000, CMC(l:c),
  DIN99, and OkLab-based ΔE. Asymmetry contracts enforced for CMC / DIN99.
  Published test vectors for CIEDE2000 and DIN99. Experimental SIMD fast path
  for `delta_e_ok()` via `COLORCPP_ENABLE_EXPERIMENTAL_DELTA_E_OK_SIMD`.
- **`algorithms::gamut`** — Gamut containment checks, single-space and
  multi-colourspace clipping, distance-to-gamut, and mapping-result metadata
  inspection.
- **`algorithms::gradient`** — `linear`, `radial`, `angular`, `box`, and
  `diamond` gradient types. `stepped` quantisation, easing functions, built-in
  presets, position-type-safe stop containers.
- **`algorithms::harmony`** — Rule engine for complementary / analogous /
  triadic / split-complementary / tetradic / square / monochromatic harmony.
  Correction with status, suggestion, assessment, and weighted scoring.
- **`algorithms::vision`** — Protanopia, deuteranopia, tritanopia CVD
  simulation (Machado model). Experimental SIMD fast path via
  `COLORCPP_ENABLE_EXPERIMENTAL_VISION_MACHADO_SIMD`. Accessibility helpers
  (`is_accessible_for_deuteranopia`, `is_accessible_for_all_cvd`).
- **`algorithms::color_temperature`** — Kelvin-to-sRGB conversion (1 000–40 000 K).
- **`algorithms::palette`** — `advanced_scales`, `rainbow`, `families` generators.

#### I/O

- **`io::css`** — Full CSS Color Module Level 4 parser plus selected Level 5
  features:
  - Hex notation (`#rgb`, `#rgba`, `#rrggbb`, `#rrggbbaa`).
  - `rgb()` / `rgba()` — legacy comma and modern space-separated, slash alpha,
    percentages.
  - `hsl()` / `hsla()` / `hwb()` — hue angles in `deg` / `grad` / `rad` / `turn`.
  - `oklab()` / `oklch()`, `lab()` / `lch()`.
  - `color()` function — `srgb`, `srgb-linear`, `display-p3`, `display-p3-linear`,
    `a98-rgb`, `prophoto-rgb`, `rec2020`, `xyz`, `xyz-d50`, `xyz-d65`.
  - `color-mix()` — multi-colour item-list mixes, progress-form mixes, hue
    interpolation for cylindrical spaces.
  - Relative colour syntax `rgb(from …)` / `color(from …)` with arithmetic
    expressions (`+ - * /`), `calc()` wrapper, and nested `var(--token)` resolution.
  - Context-aware parsing: `currentColor`, CSS system colours, `light-dark()`,
    `var()` injection via `variable_resolver` (colour) and
    `numeric_variable_resolver` (scalar).
  - AST delayed evaluation with `parse_css_color_ast()` / `evaluate()`.
  - All 140+ CSS named colours plus `transparent`.
- **`io::literals`** — Compile-time user-defined literals: `_rgb`, `_rgba`,
  `_argb`, `_hex`, `_hsl`, `_hsv`, `_hwb`, `_cmyk`, `_oklab`, `_oklch`,
  `_color` (CSS named colour lookup). Literal contracts are hardened with
  validated range checks.
- **`io::serialization`** — JSON and MessagePack adapter traits.
  `to_json` / `from_json` with `serialization_format::named` and custom
  channel name overrides. MessagePack `pack_color` / `unpack_color` helpers.
- **`io::binary_io`** — DaVinci Resolve `.cube` LUT file read/write (1D and
  3D). LUT application with hardened passthrough for invalid tables.
- **`io::ansi`** — Terminal colour preview helpers: `print_color()`,
  `print_color_verbose()`, `print_palette()` (pointer + contiguous-container
  overloads), `print_gradient()`, `print_contrast()` (WCAG). Stream formatting
  state is fully restored after output. Boundary behaviour is explicit for
  all step counts.

### Changed

- **Module reorganisation** — `operations/` split from flat collections into
  fine-grained sub-modules (`conversion`, `blend`, `compare`, `interpolate`,
  `palette`, `random`). `algorithms/` promoted to a top-level namespace
  (`colorcpp::algorithms`) independent of `operations`. The umbrella header
  `colorcpp.hpp` re-exports convenience aliases for backward compatibility.
- **CSS parser** refactored into dedicated sub-headers (`parse_public.hpp`,
  `parse_detail.hpp`, `parse_templates.hpp`, `color_function.hpp`,
  `relative_color.hpp`, `device_cmyk.hpp`, etc.).
- **`palette_set`** now uses `std::vector::at()` for bounds-checked access.
- **`color_cast`** routes through a compile-time weighted graph instead of a
  hard-coded hub, producing optimal conversion paths and allowing downstream
  registration of custom spaces.
- **Stream I/O** for colour types (`core::io`) uses consistent `parse<T>()` /
  `operator<<` round-trip semantics.

### Fixed

- **Binary I/O hardening** — `apply_color()` preserves input passthrough for
  invalid LUTs instead of silently producing garbage. Regression-tested.
- **Literals correctness** — `_rgb` / `_rgba` / `_argb` enforce value-range
  contracts at compile time. Regression-tested.
- **DIN99 delta E** — Parametric factors now match the published DIN99
  transform; added conformance test vectors.
- **MSVC C++17 compatibility** — `constexpr` math utilities for MSVC in
  harmony / gradient modules.
- **macOS libc++ compatibility** — Float parsing fallback for libc++ < 19.
- **ANSI helpers** — Stream formatting state (fill, precision, flags) is now
  fully restored after `print_color()`, `print_color_verbose()`, and
  `print_contrast()`.

### Build & CI

- **Cross-platform CI matrix**: GCC + Clang (Linux), MSVC + Ninja (Windows),
  MSVC + Visual Studio 17 2022 (Windows), Clang + Ninja (macOS).
- **SIMD CI job** — `COLORCPP_ENABLE_SIMD=ON` tested on every push.
- **Install + consumer smoke test** — Verifies `find_package(colorcpp)` and
  `target_link_libraries(… colorcpp::colorcpp)` end-to-end.
- **Docs CI** — Doxygen API reference + Sphinx narrative docs built and
  verified in CI.
- **Docker** — `Dockerfile` with `verify` target for reproducible builds.
  **CD** publishes verified images to GHCR on `v*` tags.
- **Google Benchmark** — Optional microbenchmarks via
  `-DCOLORCPP_BUILD_BENCHMARKS=ON`. Split by area: `benchmark_conversion`,
  `benchmark_blend`, `benchmark_interpolate`, `benchmark_delta_e`,
  `benchmark_io`, `benchmark_gamut_palette`.
- **Debian packaging** — `debian/` directory for `dpkg-buildpackage` /
  `debuild` producing `libcolorcpp-dev`.

### Removed

- **Flow module** (`operations/flow`) — unmaintained; removed from public API.
- **Legacy algorithm headers** — `operations/vision.hpp` and
  `operations/accessibility.hpp` replaced by `algorithms/vision/` and
  `algorithms/accessibility/`.
- **`ChangeLog`** (capital-C, capital-L) — consolidated into `CHANGELOG.md`.

### API Notes

- The canonical namespaces are `colorcpp::core`, `colorcpp::operations::*`,
  `colorcpp::algorithms::*`, and `colorcpp::io::*`. The umbrella
  `colorcpp.hpp` also re-exports `core`, `operations`, and `algorithms` into
  `colorcpp` for convenience. New code should prefer the canonical nested
  namespaces.
- `color_cast<T>()` is the single entry point for all colour-space
  conversions. Extension is through the documented registration API.
- `blend()` currently evaluates through `rgbaf_t` — the shipped implementation
  is correct for opaque sRGB content but should not be read as a proof of a
  linear-sRGB compositing contract.
- `random_contrast_color()` is best-effort within an internal attempt budget;
  it is not an unconditional guarantee.
- CSS `parse_css_color*()` overloads return `std::nullopt` on failure (no
  exceptions thrown).

---

## [0.3.0] - 2026-05-14

### Added

- Header-only Debian packaging support for `libcolorcpp-dev`.
- GitHub Release-ready release notes and a structured changelog entry for the current release.
- ANSI palette container overload for contiguous containers in C++17-friendly form.

### Changed

- ANSI helper output now restores caller stream formatting state after `print_color()`, `print_color_verbose()`, and `print_contrast()`.
- `print_gradient()` now has explicit boundary behavior for `steps <= 1`.
- ANSI docs and examples now describe the converted `rgba8_t` terminal preview model more explicitly.

### Packaging

- Added Debian packaging files under `debian/` for `dpkg-buildpackage` / `debuild` workflows.
- Added `.gitignore` entries for Debian build artifacts.

### API Notes

- `ansi::print_palette()` now accepts a contiguous container overload in addition to pointer + count.
- `ansi::print_gradient()` now defines behavior for zero and one step.
- Stream-formatting helpers no longer leak fixed/precision/fill state to caller streams.

### Release Process

- Tag the release as `v0.3.0`.
- Attach the source archive generated by GitHub Releases.
- Copy the contents of `docs/release-notes/v0.3.0.md` into the GitHub Release description.
- Follow the full checklist in `docs/release-process/v0.3.0.md`.
