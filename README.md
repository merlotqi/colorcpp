# colorcpp

[![GitHub CI](https://github.com/merlotqi/colorcpp/actions/workflows/ci.yml/badge.svg)](https://github.com/merlotqi/colorcpp/actions/workflows/ci.yml)

A modern, header-only C++ library for color manipulation and conversion between different color spaces. Supports compile-time operations, perceptually uniform color spaces, and comprehensive color operations.

## ✨ Features

- **Header-only**: No build required, just include and use
- **Multiple color spaces**: RGB, HSV, HSL, HWB, CMYK, Linear RGB, CIELAB, CIELCH, OkLab, OkLCH, CIE XYZ, Display P3, Adobe RGB, ProPhoto RGB, Rec.2020, Rec.709/BT.1886, Rec.2100 (PQ/HLG), DCI-P3, scRGB, ACES2065-1 / ACEScg / ACEScct, ICtCp, YCbCr (BT.601/709/2020)
- **Perceptually uniform**: Built-in support for CIELAB and OkLab for perceptual operations
- **Color operations**: Blending, interpolation, palette generation, accessibility checking, color temperature
- **Appearance models**: CAM16 (forward/inverse transform, viewing conditions), CAM16-UCS (J'a'b' uniform space, delta E), CIECAM02 (forward transform, viewing conditions, used by TM-30), and HCT (Material You hue/chroma/tone)
- **Tone mapping operators**: Reinhard luminance-preserving curve (with optional exposure and extended white point), ACES filmic (Narkowicz rational fit), and ITU-R BT.2390 EETF for PQ-encoded HDR remapping to a target display peak
- **Colour naming dictionaries**: Munsell renotation (2734 chips), ISCC-NBS centroids (267 entries), CSS named colours (148 entries), and XKCD colour survey (949 names); nearest-name lookup by CIEDE2000 in sRGB
- **Light quality metrics**: CIE 13.3-1995 Colour Rendering Index (Ra, R1–R14), IES TM-30 colour fidelity (Rf, 16 hue-bin Rcs) and gamut (Rg), CIE 15:2004 illuminant/observer metamerism indices, and CIE 1995 test colour samples (TCS01–TCS14)
- **CVD-safe palette algorithms**: colour-vision-deficiency simulation (protanopia, deuteranopia, tritanopia, achromatopsia), ΔE2000 distance under CVD, palette distinguishability checks, and WCAG-targeted foreground colour selection
- **Colour quantisation**: median cut (deterministic, longest-axis median split), k-means in Oklab (k-means++ seeding, reproducible), and Floyd–Steinberg serpentine error-diffusion dithering
- **I/O support**: CSS Color 4 parsing (hex, rgb, hsl, oklab, oklch, display-p3, lab, lch, hwb, named colors)
- **Serialization**: JSON and MessagePack adapters for network/config integration
- **Binary IO**: Read/write DaVinci Resolve .cube LUT files (1D and 3D)
- **ANSI terminal**: Colored swatches, palettes, gradients, WCAG contrast previews for debugging
- **Type-safe literals**: Hex RGB/RGBA/ARGB user-defined literals with compile-time digit validation
- **Template-based**: Zero-cost abstractions with compile-time validation
- **C++17+**: Works with any C++17 compatible compiler

## 📦 Supported Color Spaces

| Color Space | Description |
|-------------|-------------|
| **RGB** | Standard red-green-blue (8-bit and float) |
| **HSV** | Hue-Saturation-Value (cylindrical) |
| **HSL** | Hue-Saturation-Lightness (cylindrical) |
| **HWB** | Hue-Whiteness-Blackness (cylindrical) |
| **CMYK** | Cyan-Magenta-Yellow-Key (printing) |
| **Linear RGB** | Gamma-corrected RGB (no sRGB transfer) |
| **CIELAB** | CIE L\*a\*b\* (perceptual uniformity, D65) |
| **CIELCH** | Cylindrical form of CIELAB |
| **OkLab** | Modern perceptually uniform space (Björn Ottosson) |
| **OkLCH** | Cylindrical form of OkLab |
| **CIE XYZ** | Device-independent reference space (D65) |
| **Display P3** | DCI-P3 primaries with D65 white point (wide gamut) |
| **Adobe RGB** | Adobe RGB (1998), gamma 2.2 (wide gamut, print) |
| **ProPhoto RGB** | ProPhoto RGB, D50 white point (ultra-wide gamut) |
| **Rec.2020** | ITU-R BT.2020 UHDTV primaries (wide gamut) |
| **Rec.709 / BT.1886** | ITU-R BT.709 signal, pure gamma 2.4 (D65) — broadcast HD |
| **Rec.2100 PQ / HLG** | ITU-R BT.2100 HDR: ST 2084 PQ and ARIB B-67 HLG on BT.2020 primaries |
| **DCI-P3** | Digital Cinema Initiatives P3, D62 white, gamma 2.6 (theatrical) |
| **scRGB** | IEC 61966-2-1 linear sRGB with extended range (compositing headroom) |
| **ACES2065-1 / ACEScg / ACEScct** | Academy Color Encoding System: AP0 linear, AP1 linear, S-2016-003 log grading |
| **ICtCp** | ITU-R BT.2100 perceptual encoding (PQ intensity + opponent chroma) |
| **YCbCr** | ITU-R BT.601 / BT.709 / BT.2020 luma matrices, studio/full range, 8/10-bit |

Chromatic adaptation between white points (Bradford, Von Kries) is available via
`colorcpp::algorithms::chromatic_adaptation`.

## Documentation

- **Algorithm reference (reStructuredText):** [docs/reference/index.rst](docs/reference/index.rst) — background, conventions, and links to specs/papers for conversions, ΔE, blending, gamut, accessibility (WCAG 2 + APCA), vision simulation, CSS parsing, and related topics. Start from [docs/index.rst](docs/index.rst) for how this relates to other doc outputs.
- **Changelog:** [CHANGELOG.md](CHANGELOG.md) — user-facing release history and version notes.
- **API reference (Doxygen):** Configure CMake with `-DCOLORCPP_BUILD_DOCS=ON`, build target `doc`, and open the generated HTML (output directory is set in [doxygen/Doxygen.in](doxygen/Doxygen.in)).
- **Sphinx HTML (optional):** Install Sphinx (`pip install -r requirements-docs.txt`), then run `sphinx-build -b html docs docs/_build/html`, or configure with `-DCOLORCPP_BUILD_SPHINX=ON` and build the `sphinx` CMake target.

## 🚀 Quick Start

### Installation

**CMake (recommended)**
```cmake
find_package(colorcpp REQUIRED)
target_link_libraries(your_target PRIVATE colorcpp::colorcpp)
```

**Header-only**: Copy `include/colorcpp/` to your project

### API Layout

Canonical public namespaces:

- `colorcpp::core` for color types, constants, and stream I/O
- `colorcpp::operations::{conversion, blend, interpolate, palette, random, compare}`
- `colorcpp::algorithms::{accessibility, appearance, chromatic_adaptation, color_temperature, delta_e, gamut, gradient, harmony, vision}`
- `colorcpp::io::{css, literals, serialization, binary_io, ansi}`

When you include [`colorcpp/colorcpp.hpp`](include/colorcpp/colorcpp.hpp), `core`, `operations`, and `algorithms`
are also re-exported into `colorcpp` for convenience, so `colorcpp::conversion`-style code remains valid. The docs and
examples below use the canonical nested namespaces; `colorcpp::io` stays under `colorcpp::io`.

### Basic Usage

```cpp
#include <colorcpp/colorcpp.hpp>

using namespace colorcpp::core;
using namespace colorcpp::operations::blend;
using namespace colorcpp::operations::conversion;
// Create colors using type aliases
constexpr auto red = rgba8_t{255, 0, 0, 255};
constexpr auto blue = rgba8_t{0, 0, 255, 255};

// Convert between color spaces
auto hsv_red = color_cast<hsv_float_t>(red);
auto lab_red = color_cast<cielab_t>(red);

// Color operations (both operands must be the same color type)
auto blended = blend(red, blue, blend_mode::multiply);
```

## 📚 Color Literals

```cpp
using namespace colorcpp::io::literals;

// RGB/Hex literals
auto coral = 0xFF6347_rgb;              // -> rgba8_t{255, 99, 71, 255}
auto with_alpha = 0xFF634780_rgba;      // -> rgba8_t{255, 99, 71, 128}
auto argb = 0x80FF6347_argb;            // -> rgba8_t{255, 99, 71, 128} (AARRGGBB)
auto from_hex = "#FF6347"_hex;          // -> rgba8_t

// HSL / HSV and the other spaces use constructors
auto mint = hsl_float_t{160.0f, 0.70f, 0.80f};      // -> H, S, L
auto sky = hsv_float_t{210.0f, 0.80f, 0.90f};       // -> H, S, V
auto teal = cmyk8_t{50, 30, 0, 20};                 // -> C, M, Y, K (0-100)
auto neutral = oklab_t{0.50f, 0.0f, 0.0f};
auto vivid = oklch_t{0.50f, 0.40f, 120.0f};
```

## CSS color parsing

Include [`colorcpp/io/css.hpp`](include/colorcpp/io/css.hpp) or the umbrella [`colorcpp/colorcpp.hpp`](include/colorcpp/colorcpp.hpp). Parsing returns `std::nullopt` on failure (no exceptions).

```cpp
#include <colorcpp/colorcpp.hpp>

auto c = colorcpp::io::css::parse_css_color_rgba8("rgb(255 99 71 / 50%)");
// or any registered color type:
auto hsl = colorcpp::io::css::parse_css_color<colorcpp::core::hsla_float_t>("hsl(120, 100%, 50%)");

colorcpp::io::css::parse_css_color_context css_context;
css_context.dark_theme = true;
css_context.current_color = colorcpp::core::rgbaf_t{1.0f, 0.0f, 0.0f, 0.5f};
css_context.canvas_text = colorcpp::core::rgbaf_t{1.0f, 1.0f, 1.0f, 1.0f};
auto resolved = colorcpp::io::css::parse_css_color_rgba8("light-dark(currentColor, CanvasText)", css_context);

css_context.variable_resolver = [](std::string_view name) -> std::optional<colorcpp::core::rgbaf_t> {
  if (name == "--theme-primary") return colorcpp::core::rgbaf_t{0.9f, 0.2f, 0.4f, 1.0f};
  return std::nullopt;
};
css_context.numeric_variable_resolver = [](std::string_view name) -> std::optional<float> {
  if (name == "--opacity") return 0.75f;
  return std::nullopt;
};
auto relative = colorcpp::io::css::parse_css_color_rgbaf(
    "rgb(from var(--theme-primary) r g b / calc(var(--opacity) * 0.75))", css_context);
```

**Supported (CSS Color Module Level 4 plus selected Level 5 helpers):**

- **Hex:** `#rgb`, `#rgba`, `#rrggbb`, `#rrggbbaa`
- **`rgb()` / `rgba()`:** legacy commas, modern spaces, slash alpha, percentages
- **`hsl()` / `hsla()`:** hue with `deg`/`grad`/`rad`/`turn`, percentage saturation/lightness
- **`hwb()`**
- **`oklab(L a b)`:** L as number/percentage, a/b as numbers/percentages
- **`oklch(L C H)`:** L as number/percentage, C as number/percentage, H as hue angle
- **`lab(L a b)`:** CIE L\*a\*b\* (D50 per CSS; Bradford-adapted to the D65 core types)
- **`lch(L C H)`:** CIE L\*C\*h\* cylindrical form (D50 per CSS; adapted like `lab()`)
- **`hwb(H W B)`:** Hue-Whiteness-Blackness
- **`color(...)`:** `srgb`, `srgb-linear`, `display-p3`, `display-p3-linear`, `a98-rgb`, `prophoto-rgb`, `rec2020`, `xyz`, `xyz-d50`, `xyz-d65`
- **Relative colors:** `rgb(from …)`, `hsl(from …)`, `hwb(from …)`, `lab(from …)`, `lch(from …)`, `oklab(from …)`, `oklch(from …)`, and `color(from …)` with full expression support:
    * Arithmetic operations `+ - * /`
    * Parenthesized expressions and `calc()` wrapper syntax
    * Hue angle units (`deg`/`grad`/`rad`/`turn`) in channel expressions
    * Nested `var(--token)` references anywhere inside expressions
    * Delayed AST evaluation with `parse_css_color_ast()` / `evaluate()`
    * Separate `variable_resolver` (color values) and `numeric_variable_resolver` (scalar values)
- **`contrast-color(<color>)`:** CSS Color 5 — white or black by WCAG contrast against the argument (equal contrast → white)
- **`color-mix()`:** omitted method defaults to `oklab`; item-list mixes support one or more colors; progress-form mixes support `color-mix(25% in srgb, red, blue)`; interpolation spaces include `srgb`, `srgb-linear`, `display-p3`, `display-p3-linear`, `lab`, `lch`, `oklab`, `oklch`, and `xyz`
- **`device-cmyk(...)`:** CMYK device colors, including slash alpha
- **Named colors and keywords:** all 140+ CSS named colors plus `transparent` — case-insensitive

**Context-aware support:** `currentColor`, CSS system colors, `light-dark()`, and `var(--token)`-backed relative colors are available through the overloads that accept `parse_css_color_context`.

**Still pending:** the remaining context-sensitive CSS color features that depend on authoring-time style state.

## 🔄 Color Conversion

```cpp
using namespace colorcpp::core;
using namespace colorcpp::operations::conversion;

// Convert to any color space
auto lab = color_cast<cielab_t>(rgb_color);
auto oklch = color_cast<oklch_t>(rgb_color);
auto xyz = color_cast<xyz_t>(rgb_color);

// sRGB ↔ Linear RGB (gamma handling)
auto linear = color_cast<linear_rgbf_t>(srgb_color);
auto gamma = color_cast<rgba8_t>(linear_color);

// CIELAB ↔ CIELCH (cartesian ↔ polar)
auto lch = color_cast<cielch_t>(lab_color);
auto cartesian = color_cast<cielab_t>(lch_color);

// OkLab ↔ OkLCH
auto ok = color_cast<oklab_t>(lch_color);
auto polar = color_cast<oklch_t>(oklab_color);

// Cross-space conversions (graph-routed)
auto lab_to_ok = color_cast<oklab_t>(lab_color);  // uses the lowest-cost registered route via XYZ
```

### HDR video conversions

```cpp
using namespace colorcpp::core;
using namespace colorcpp::operations::conversion;

// BT.2100 PQ / HLG on BT.2020 primaries
auto rec2100_pq = color_cast<rec2100_pq_rgbf_t>(linear_rec2020_color);
auto rec2100_hlg = color_cast<rec2100_hlg_rgbf_t>(linear_rec2020_color);
auto back_to_linear = color_cast<linear_rec2020_rgbf_t>(rec2100_pq);

// ACES: AP0 (archive), AP1 (rendering), ACEScct (grading)
auto aces2065 = color_cast<aces2065_rgbf_t>(xyz_color);
auto acescg = color_cast<acescg_rgbf_t>(xyz_color);
auto acescct = color_cast<acescct_rgbf_t>(acescg_color);

// ICtCp (perceptual, PQ-encoded)
auto ictcp_color = color_cast<ictcp_t>(rec2100_pq_color);

// YCbCr with explicit range/bit-depth quantization
auto ycbcr709 = color_cast<ycbcr709_t>(rgb_color);
auto codes = ycbcr::quantize(ycbcr709, ycbcr::range::limited, ycbcr::bit_depth::depth10);
auto decoded = ycbcr::dequantize<ycbcr709_t>(codes, ycbcr::range::limited, ycbcr::bit_depth::depth10);
```

### Extended range (scRGB/HDR intermediates)

Linear RGB float models and XYZ are **extended-range**: conversion hops preserve negative
and greater-than-1 float values, so over/under-range intermediates survive
`rgb → linear → xyz → linear` round trips and Rec.2020's sign-preserving transfer curve
sees its real input. Display-encoded models (sRGB gamma, Adobe, P3, Rec.2020, ProPhoto)
still clamp at the encode boundary — a device cannot show those values — and integral
channels always clamp. Storage itself never validates; use `clamped()` / `make_checked()`
for nominal-range guarantees at construction. The opt-in is per-model
(`traits::model_extended_range_v`, issue #76).

```cpp
auto lin = color_cast<linear_rgbf_t>(rgbf_t{-0.1f, 0.5f, 1.2f});  // preserved (-0.0077, 0.214, 1.517)
auto xyz = color_cast<xyz_t>(lin);                                 // preserved
auto srgb = color_cast<rgbf_t>(lin);                               // clamped to [0,1] at the display boundary
```

## 🎨 Color Operations

### Blending

`blend()` composites with straight (un-premultiplied) alpha at the API boundary and
premultiplied Porter-Duff steps internally (W3C Compositing and Blending Level 1).
The working space is selectable: `blend_space::srgb` (default, W3C/CSS parity) or
`blend_space::linear` (linear-light compositing).

```cpp
using namespace colorcpp::operations::blend;

// Basic blend modes
auto normal = blend(red /* dst */, blue /* src */);
auto multiply = blend(red /* dst */, blue /* src */, blend_mode::multiply);
auto screen = blend(red /* dst */, blue /* src */, blend_mode::screen);
auto overlay = blend(red /* dst */, blue /* src */, blend_mode::overlay);

// All modes: normal, multiply, screen, overlay, darken, lighten,
// addition, subtraction, difference, exclusion, hard_light,
// soft_light, color_dodge, color_burn, divide

// With opacity control
auto semi_transparent = blend(red /* dst */, blue /* src */, blend_mode::multiply, 0.5f);

// Linear-light compositing (linearize, composite, re-encode)
auto linear_light = blend(red /* dst */, blue /* src */, blend_mode::normal, 1.0f, blend_space::linear);

// Non-separable blends (hue, saturation, color, luminosity; always sRGB HSL per W3C)
auto hue_blend = blend(red /* dst */, blue /* src */, blend_mode::hue);
```

### Palette Generation

```cpp
using namespace colorcpp::operations::palette;

// Generate color scales
auto linear_palette = linear_scale(red, blue, 5);
auto visual_palette = visual_scale(red, blue, 5);           // HSL interpolation
auto perceptual_palette = perceptual_scale(red, blue, 5); // OkLab interpolation

// Color harmony palettes backed by algorithms::harmony rules
auto complementary = schemes::complementary(base_color);
auto analogous = schemes::analogous(base_color);
auto triadic = schemes::triadic(base_color);
auto split_complementary = schemes::split_complementary(base_color);
auto tetradic = schemes::tetradic(base_color);
auto square = schemes::square(base_color);
auto monochromatic = schemes::monochromatic(base_color);

// Warm / cool / neutral families
auto warm = families::warm(base_color);
auto cool = families::cool(base_color);
auto neutral = families::neutral(base_color);

// Access palette colors
for (const auto& color : perceptual_palette) {
    // ...
}
auto first = perceptual_palette[0];
```

`schemes`, `families`, and scale builders are structural palette APIs; `material_*` and `theme` are heuristic design helpers.

### Interpolation

Choose interpolation helpers by semantic family first: RGB-style, hue-aware cylindrical, perceptual, or path/spline.

```cpp
using namespace colorcpp::operations::interpolate;

// Linear interpolation
auto mid = lerp(red, blue, 0.5f);

// HSL interpolation (visually smoother)
auto smooth = lerp_hsl(red, blue, 0.5f);

// Perceptual interpolation via OkLab
auto perceptual = lerp_oklab(red, blue, 0.5f);

// Shape-preserving cubic interpolation with neighbor anchors
auto smooth_curve = lerp_monotonic_spline(prev, red, blue, next, 0.5f);

// Multi-stop path interpolation
auto path = lerp_path(std::vector{red, 0x00FF00_rgb, blue}, 0.35f);
```

### Accessibility

```cpp
using namespace colorcpp::algorithms::accessibility;

// WCAG 2.x contrast ratio (do not compare numerically to APCA Lc)
auto ratio = contrast_ratio(foreground, background);
bool passes_aa = is_wcag_compliant(foreground, background, wcag_level::aa, text_size::normal);
bool passes_aaa = is_wcag_compliant(foreground, background, wcag_level::aaa, text_size::normal);

// APCA Lc (SAPC / Silver draft style; text vs background order matters; thresholds are not WCAG 2)
float lc = apca_contrast(foreground, background);
bool strong_enough = apca_meets_min_abs_lc(foreground, background, 60.0f);

// Pick black or white text for a background
auto recommended_text = contrast_text_color(background);

// CVD-safe palette algorithms: simulate colour-vision deficiency,
// check pairwise distinguishability under all common CVDs, and test
// whether an entire palette is CVD-safe. Header:
// include/colorcpp/algorithms/accessibility/palette.hpp
enum class cvd_type { protanopia, deuteranopia, tritanopia, achromatopsia };
auto protan = simulate_cvd(color, cvd_type::protanopia);
auto deutan = simulate_cvd(color, cvd_type::deuteranopia);
auto tritan = simulate_cvd(color, cvd_type::tritanopia);
auto achro  = simulate_cvd(color, cvd_type::achromatopsia);

// ΔE2000 between two colours as seen with a given CVD
float d = cvd_distance(c1, c2, cvd_type::protanopia);

// True when two colours stay distinguishable under every common CVD
bool ok = is_cvd_distinguishable(c1, c2, 10.0f);

// True when every pair in a palette stays distinguishable under all CVDs
bool safe = is_cvd_safe_palette({c1, c2, c3}, 10.0f);

// WCAG-targeted foreground colour: blend background toward black or white
auto fg = foreground_for(background, 4.5f);
```

### Vision Simulation

```cpp
using namespace colorcpp::algorithms::vision;

// Simulate color blindness
auto protanopia = simulate_protanopia(color);
auto deuteranopia = simulate_deuteranopia(color);
auto tritanopia = simulate_tritanopia(color);

// Check if colors remain distinguishable under common CVD models
bool distinguishable = is_accessible_for_deuteranopia(c1, c2);
bool robust = is_accessible_for_all_cvd(c1, c2);
```

### Gamut Clipping

```cpp
using namespace colorcpp::algorithms::gamut;

// Check if color is within sRGB gamut
bool in_gamut = is_in_srgb_gamut(color);

// Clip to sRGB gamut
auto clipped = gamut_clip(color);

// Inspect mapping metadata
float distance = gamut_distance(color);
auto info = gamut_clip_with_info(color);
```

### Delta E (Color Difference)

```cpp
using namespace colorcpp::algorithms::delta_e;

// Different Delta E metrics
auto de00 = delta_e_2000(color1, color2);  // CIEDE2000 (best for human perception)
auto de94 = delta_e_94(color1, color2);    // CIE94
auto de76 = delta_e_76(color1, color2);    // CIE76 (simple Euclidean)

// Threshold comparisons
bool imperceptible = delta_e_2000(c1, c2) < 1.0f;
bool acceptable = delta_e_2000(c1, c2) < 3.0f;
```

### Appearance Models (CAM16, CAM16-UCS, HCT)

```cpp
#include <colorcpp/algorithms/appearance.hpp>

using namespace colorcpp::algorithms::appearance;
using namespace colorcpp::core;

// CAM16: build viewing conditions once per scene, then transform colors
auto vc = viewing_conditions::create(d65_white, 318.31f, 0.20f, surround::average);
auto spec = xyz_to_cam16(xyz_color, vc);  // J, C, h, s, Q, M, H

// Round-trip back to XYZ
auto back = cam16_to_xyz(spec.J, spec.C, spec.h, vc);

// Hue quadrature on the 0-400 scale
auto H = cam16_hue_quadrature(spec.h);

// CAM16-UCS: uniform J'a'b' coordinates and delta E
auto ucs = cam16_to_ucs(spec);
auto de = delta_e_cam16_ucs(ucs_a, ucs_b);

// HCT: Material You hue/chroma/tone
auto hct = xyz_to_hct(xyz_color);        // hue, CAM16 chroma, CIE L* tone
auto xyz_back = hct_to_xyz(hct{220.0f, 40.0f, 50.0f});  // sRGB-limited inverse

// Material tonal palette at fixed hue/chroma
auto palette = hct_tonal_palette<rgbf_t>(220.0f, 40.0f, 11);
```

### CIECAM02 Appearance Model

CIECAM02 (CIE 159:2004) is available via `include/colorcpp/algorithms/appearance/cam02.hpp`. It shares induction factors and hue quadrature with CAM16 but uses CAT02 + Hunt–Pointer–Estevez matrices; the two models must not be mixed. CIECAM02 is required by the IES TM-30 colour fidelity index.

```cpp
#include <colorcpp/algorithms/appearance/cam02.hpp>

using namespace colorcpp::algorithms::appearance;
using namespace colorcpp::core;

// Build CIECAM02 viewing conditions once per scene, then transform colors
auto vc = cam02_viewing_conditions::create(d65_white, 100.0f, 0.20f);
auto spec = xyz_to_cam02(xyz_color, vc);  // J, C, h, s, Q, M, H

// CAM02-UCS coordinates (J', a', b')
auto ucs = cam02_to_ucs(spec);
```

### Tone Mapping (Reinhard, ACES, BT.2390)

Tone mapping converts scene-linear HDR / wide-dynamic-range colour into a displayable range. Header: `include/colorcpp/algorithms/tonemap.hpp`, namespace: `colorcpp::algorithms::tonemap`.

```cpp
#include <colorcpp/algorithms/tonemap.hpp>

using namespace colorcpp::algorithms::tonemap;
using namespace colorcpp::core;
using namespace colorcpp::operations::conversion;

// Reinhard: luminance-preserving L/(1+L) curve, hue/saturation preserved
auto srgb = reinhard(linear_color);                          // basic curve
auto srgb_exp = reinhard(linear_color, 2.0f);                // with exposure
auto srgb_wp = reinhard(linear_color, 1.0f, 100.0f);         // extended white point

// ACES filmic (Narkowicz rational fit), per-channel on scene-linear sRGB
auto srgb_aces = aces_filmic(linear_color);

// BT.2390 EETF on absolute PQ code values (0 = 0 nits, 1 = 10000 nits)
auto mapped_code = bt2390_eetf(pq_code, 1000.0f, 100.0f);    // HDR10 → SDR
auto mapped_nits = bt2390_eetf_nits(luminance_nits, 1000.0f, 100.0f);

// Per-channel BT.2390 on a Rec.2100 PQ colour
auto mapped_pq = bt2390(rec2100_pq_color, 1000.0f, 100.0f);
```

### Colour Naming (Munsell, ISCC-NBS, XKCD, CSS)

Colour naming maps an RGB colour to the nearest entry in a human-readable dictionary. Header: `include/colorcpp/algorithms/naming.hpp` (aggregates ISCC-NBS and XKCD; Munsell included explicitly via `munsell.hpp`), namespace: `colorcpp::algorithms::naming`.

```cpp
#include <colorcpp/algorithms/naming.hpp>
#include <colorcpp/algorithms/naming/munsell.hpp>

using namespace colorcpp::algorithms::naming;
using namespace colorcpp::core;

// Nearest name by CIEDE2000 in sRGB
const char* name1 = iscc_nbs_name(rgb8_t{200, 100, 50});     // e.g. "Moderate Orange"
const char* name2 = nearest_xkcd_color(rgb8_t{200, 100, 50}); // e.g. "orange brown"

// Lookup by name (case-insensitive for XKCD)
auto c1 = xkcd_color("cloudy blue");                         // std::optional<rgb8_t>
auto c2 = iscc_nbs_centroid("Black");                        // std::optional<rgb8_t>

// Munsell: bidirectional conversion between Munsell spec and CIE xyY (illuminant C)
struct munsell_spec spec{5.0f, 5.0f, 6.0f};                   // hue, value, chroma
// (Conversion functions are in munsell.hpp; see header for details.)
```

### Light Quality Metrics (CRI, TM-30, Metamerism, TCS)

Light quality metrics quantify how faithfully a light source renders colours versus a reference illuminant of the same CCT. Header: `include/colorcpp/algorithms/light_quality.hpp`, namespace: `colorcpp::algorithms::light_quality`.

```cpp
#include <colorcpp/algorithms/light_quality.hpp>

using namespace colorcpp::algorithms::light_quality;

// CRI: CIE 13.3-1995 colour rendering indices
auto cri = colour_rendering_index(test_spd);                 // cri_rating with Ra and R1–R14
float ra = colour_rendering_index_ra(test_spd);              // Ra only (average of R1–R8)
float r9 = cri.r9();                                         // saturated red
float r13 = cri.r13();                                       // caucasian skin tone

// TM-30: colour fidelity Rf, 16 hue-bin Rcs, gamut Rg
// The 99 IES CES samples are copyrighted and not bundled; the caller supplies them.
auto tm30 = tm30_index(test_spd, ces_samples, 100.0f, 0.2f);
float rf = tm30.rf;                                          // fidelity index
float rg = tm30.rg;                                          // gamut index

// Metamerism indices (CIE 15:2004)
auto mi = metamerism_index(reference_illuminant, test_illuminant, sample_a, sample_b);
auto omi = observer_metamerism_index(illuminant, sample_a, sample_b);
```

### Colour Quantisation (median cut, k-means, Floyd–Steinberg)

Colour quantisation reduces an image's colours to a small palette; dithering breaks up banding in smooth gradients. Header: `include/colorcpp/algorithms/quantize.hpp`, namespace: `colorcpp::algorithms::quantize`. All routines operate on caller-owned 8-bit sRGB pixels.

```cpp
#include <colorcpp/algorithms/quantize.hpp>

using namespace colorcpp::algorithms::quantize;
using namespace colorcpp::core;

// Median cut: deterministic, recursive median splits on the longest sRGB axis
auto palette_mc = median_cut(pixels, count, 16);

// k-means in Oklab: k-means++ seeding with fixed seed, reproducible
auto palette_km = kmeans_oklab(pixels, count, 16);

// Floyd–Steinberg serpentine error-diffusion dithering
auto dithered = floyd_steinberg(pixels, width, height, palette);

// Shared types: palette_t = std::vector<rgb8_t>; image_view = non-owning row-major view
```

### Random Colors

```cpp
using namespace colorcpp::core;
using namespace colorcpp::operations;
using namespace colorcpp::operations::random;

// Random colors in different spaces
auto random_rgb = random_color<rgbf_t>();
auto random_hsl = random_color<hsl_float_t>();
auto random_lab = random_color<cielab_t>();

// Constrained random colors
auto accessible_fg = random_contrast_color<rgbf_t>(rgbf_t{0.08f, 0.10f, 0.14f}, 4.5f);
auto mid_luminance = random_luminance_color<rgbf_t>(0.35f, 0.65f);
// random_contrast_color is best-effort within its internal attempt budget; it is not an unconditional guarantee.

// With seed for reproducibility
auto seeded = random_color<rgbf_t>(seed);
rgb8_generator generator(seed);
auto sample = generator.next();

// Reuse generator families directly
contrast_rgbf_generator contrast_gen(seed);
auto contrast_sample = contrast_gen.next(rgbf_t{1.0f, 1.0f, 1.0f});

luminance_rgbf_generator luminance_gen(seed);
auto luminance_sample = luminance_gen.next();
```

## 📖 I/O Operations

```cpp
using namespace colorcpp::core;
using namespace colorcpp::core::stream_io;

// Output formatting
std::cout << rgba_color << "\n";          // "255 99 71 255"
std::cout << std::hex << rgba_color;     // "#ff6347ff"

// Parse from strings
auto rgb = parse<rgb8_t>("255 99 71");
auto hsl = parse<hsl_float_t>("hsl(16, 100, 63.9)");
auto cmyk = parse<cmyk8_t>("cmyk(0, 61, 72, 0)");

// Round-trip: output → re-parse
std::ostringstream oss;
oss << color;
auto recovered = parse<decltype(color)>(oss.str());
```

### Named Color Literals

```cpp
using namespace colorcpp::io::css::named_literal;

// CSS named color → rgba8_t
auto coral = "coral"_color;       // → rgba8_t{255, 127, 80, 255}
auto red = "red"_color;           // → rgba8_t{255, 0, 0, 255}
auto steelblue = "steelblue"_color; // → rgba8_t{70, 130, 180, 255}

// Case-insensitive
auto gold = "GOLD"_color;         // → rgba8_t{255, 215, 0, 255}

// Lookup by name
auto c = get_named_color("coral");  // → std::optional<rgba8_t>
bool valid = is_named_color("red"); // → true
```

### Serialization (JSON / MessagePack)

```cpp
#include <colorcpp/io/serialization.hpp>

using namespace colorcpp::core;
using namespace colorcpp::io::serialization;

// Specialize json_adapter for your JSON library (e.g. nlohmann::json)
// Then use to_json / from_json for any color type:

auto j = to_json<nlohmann::json>(coral_color);
auto recovered = from_json<nlohmann::json, rgba8_t>(j);

// Named format defaults to generic keys such as ch0/ch1/ch2/ch3
serialization_options opts;
opts.format = serialization_format::named;
auto j_generic = to_json<nlohmann::json>(coral, opts);

// Or provide your own channel names explicitly
std::string names[] = {"red", "green", "blue", "alpha"};
auto j_named = to_json<nlohmann::json>(coral, names, opts);

// MessagePack support currently uses msgpack_packer/msgpack_unpacker
// helper traits plus pack_color / unpack_color style functions.
```

### Binary IO (LUT Files)

```cpp
#include <colorcpp/io/binary_io.hpp>

using namespace colorcpp::io::binary_io;

// Read a DaVinci Resolve .cube LUT file
auto lut = cube::read_3d("grade.cube");

// Apply LUT to a color
auto graded = apply(*lut, 0.5f, 0.3f, 0.8f);

// Write a LUT file
cube::write("output.cube", *lut, "My Grade");
```

### ANSI Terminal Output

```cpp
#include <colorcpp/io/ansi.hpp>

using namespace colorcpp::io::ansi;
using namespace colorcpp::io::css::named_literal;

// Print colored swatch with info
auto c = "coral"_color;
print_color(std::cout, c, "coral");
// Output: ██████ coral #ff7f50ff  RGB(255,127,80)

// Print palette
print_palette(std::cout, colors);

// Print gradient
print_gradient(std::cout, "red"_color, "blue"_color);

// Print WCAG contrast check
print_contrast(std::cout, "white"_color, "navy"_color);
// Output:  Aa  #ffffff on #000080  contrast: 16.0:1  AAA

// Notes:
// - ANSI output is a terminal preview from rgba8 conversion.
// - Alpha is shown numerically but is not rendered as terminal transparency.
// - Verbose HSL values are derived from converted RGB.
```

### Color Temperature

```cpp
#include <colorcpp/algorithms/color_temperature.hpp>

using namespace colorcpp::algorithms::color_temperature;

// Kelvin → sRGB (1000–40000K)
auto warm = kelvin_to_rgba8(2700.0f);     // Warm white
auto daylight = kelvin_to_rgba8(6500.0f); // D65 white
auto cool = kelvin_to_rgba8(10000.0f);    // Overcast sky

// Float version
auto linear = kelvin_to_linear_rgb(5500.0f);
auto srgb = kelvin_to_rgb(5500.0f);
```

## 📁 Project Structure

```
.
├── include/colorcpp/         # Public header-only library
│   ├── colorcpp.hpp          # Umbrella header
│   ├── core/                 # Color types, constants, stream I/O
│   ├── operations/           # Conversion, blend, compare, interpolate, palette, random
│   ├── algorithms/           # Accessibility, delta_e, gamut, gradient, harmony, vision, color_temperature, appearance, tonemap, naming, light_quality, quantize
│   ├── io/                   # CSS parsing, literals, serialization, binary IO, ANSI helpers
│   └── detail/               # Internal shared helpers (for example SIMD support)
├── examples/                 # Small runnable examples for major features
├── tests/                    # GoogleTest suites
│   ├── core/                 # Core color space types and primitives
│   ├── operations/           # Conversion, blend, compare, interpolate, palette, random
│   ├── algorithms/           # Delta E, gamut, gradient, harmony, accessibility, vision, etc.
│   ├── io/                   # CSS, literals, serialization, ANSI, binary IO
│   └── test_api_contract.cpp # Umbrella header / namespace contract checks
├── benchmarks/               # Optional Google Benchmark microbenchmarks
├── docs/                     # Narrative Sphinx docs and reference notes
│   └── reference/            # Topic-oriented reference pages
├── cmake/                    # Package config and pkg-config templates
├── doxygen/                  # Doxygen template/config input
├── .github/workflows/        # CI and release workflows
├── CMakeLists.txt            # Main build configuration
├── Dockerfile                # Containerized build / verification image
└── requirements-docs.txt     # Python dependencies for Sphinx docs
```

The public API is centered around `include/colorcpp/`, while `examples/`, `tests/`, and `docs/`
show how the library is expected to be consumed, validated, and documented.

## 🔧 Requirements

- **C++17** or later
- Any C++17-compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **Optional**: C++20 for enhanced template features
- **constexpr conversions**: `color_cast` through the Adobe gamma and CIELAB/CIELUV/OKLab cbrt paths constant-evaluates on compilers providing `__builtin_is_constant_evaluated` (GCC 9+, Clang 8+, MSVC 2019 16.4+) — runtime always uses `std::pow`/`std::cbrt` (see `operations/conversion/math.hpp`, issue #75). Older compilers fall back to their previous behavior.

## 📝 Examples

See the `examples/` directory for complete working examples:

- `io_example.cpp` - Parsing and formatting colors
- `css_example.cpp` - CSS Color 4/5 parsing (including `color-mix()` and relative colors)
- `cast_example.cpp` - Color space conversions
- `blend_example.cpp` - Porter-Duff compositing and W3C blend modes
- `interpolate_example.cpp` - Color interpolation
- `gradient_example.cpp` - Gradient generation
- `palette_example.cpp` - Palette generation
- `harmony_example.cpp` - Color harmony schemes
- `random_example.cpp` - Random color generation
- `accessibility_example.cpp` - WCAG 2 and APCA helpers
- `apca_example.cpp` - APCA perceptual contrast
- `compare_example.cpp` - Color comparison
- `gamut_example.cpp` - Gamut mapping and clipping
- `delta_e_example.cpp` - Color difference metrics
- `vision_example.cpp` - Vision deficiency simulation
- `color_temperature_example.cpp` - Color temperature shifts
- `display_p3_example.cpp` / `adobe_rgb_example.cpp` / `prophoto_rgb_example.cpp` / `rec2020_example.cpp` - Wide-gamut color spaces
- `chromatic_adaptation_example.cpp` - White-point adaptation (Bradford, Von Kries)
- `serialization_example.cpp` - JSON and MessagePack adapters
- `msgpack_example.cpp` - MessagePack encoding/decoding
- `ansi_example.cpp` - ANSI terminal swatches and previews

## ⏱️ Benchmarks

Optional microbenchmarks use [Google Benchmark](https://github.com/google/benchmark), fetched with CMake `FetchContent` when enabled:

```bash
cmake -B build -DCOLORCPP_BUILD_BENCHMARKS=ON -DCOLORCPP_ENABLE_SIMD=ON
cmake --build build
./build/benchmarks/benchmark_conversion
# or: cmake --build build --target run_all_benchmarks
```

Sources under `benchmarks/` are split by area and each builds into its own executable, such as
`benchmark_conversion`, `benchmark_blend`, `benchmark_interpolate`, `benchmark_delta_e`, `benchmark_io`,
`benchmark_gamut_palette`, `benchmark_harmony`, `benchmark_accessibility`, `benchmark_vision`,
`benchmark_palette`, `benchmark_compare`, and `benchmark_simd_candidates`.

`COLORCPP_ENABLE_SIMD=ON` is currently an opt-in fast path for selected operations. Confirmed accelerated paths cover
selected separable `blend()` modes. `delta_e_ok()` also has an experimental SIMD-backed implementation; unsupported
targets and all other modes keep the scalar implementation.

## API reference (Doxygen)

HTML API documentation is generated from headers with [Doxygen](https://www.doxygen.nl/). Configure with `COLORCPP_BUILD_DOCS=ON`, build the `doc` target, then open `build/doc_doxygen/html/index.html` in a browser:

```bash
cmake -B build -DCOLORCPP_BUILD_DOCS=ON
cmake --build build --target doc
```

Requires `doxygen` on your `PATH`. The Doxygen config template lives in `doxygen/Doxygen.in` (`EXTRACT_ALL` is off so only documented symbols are listed; see `WARN_IF_UNDOCUMENTED` in that file).

## 🐳 Docker & CI

**Docker** — configure, build examples, and run unit tests inside Ubuntu 24.04:

```bash
docker build -t colorcpp:verify .
# or
docker compose build verify
```

**Interactive shell** with the repo bind-mounted at `/src`:

```bash
docker compose run --rm dev
```

[CI](.github/workflows/ci.yml) runs on pushes and pull requests to `main`. It builds the tests and examples on Linux, Windows and macOS, checks package installation and builds the Docker `verify` stage.

### Publishing

- Pushing a new `vX.Y.Z` tag triggers the [GitHub Release workflow](.github/workflows/release.yml). The tag must match the CMake project version. The workflow uses `docs/release-notes/vX.Y.Z.md` from the tagged commit as the release description and leaves existing releases untouched.
- The [Docker workflow](.github/workflows/docker-publish.yml) independently publishes the `verify` image to GHCR at `ghcr.io/<owner>/<repo>` for `v*` tags.

## 📄 License

GPL-3.0 License - see LICENSE file for details.

## 👥 Author

**Merlot.Qi** - [merlotqi](https://github.com/merlotqi)

## 🙏 Acknowledgments

- CIE color space definitions per ISO 11664-4
- OkLab by [Björn Ottosson](https://bottosson.github.io/posts/oklab/)
- sRGB gamma per IEC 61966-2-1
- W3C blend mode specifications
- Li, Li, Wang, Zu, Luo, Melgosa, Brill, Pointer (2017). *Comprehensive colour solutions: CAM16, CAT16 and CAM16-UCS*. Color Research & Application 42(6).
- Luo, M. R. (2006). CAM02-UCS coefficients, adopted by CAM16-UCS (Li et al. 2017).
- CIE 159:2004 — induction factors shared by CIECAM02 and CAM16.
- Google `material-color-utilities` — HCT viewing-condition constants (numeric values only).
