Accessibility: WCAG 2 contrast and APCA
========================================

colorcpp provides **two parallel APIs**: WCAG 2.x **relative luminance** and **contrast ratio**, and **APCA** lightness contrast (Lc). They are **not interchangeable**: do not apply WCAG 2 ratio thresholds to APCA Lc or vice versa.

In colorcpp
------------

* Header: ``include/colorcpp/algorithms/accessibility.hpp``
* Namespace: ``colorcpp::algorithms::accessibility``
* WCAG 2: ``relative_luminance``, ``contrast_ratio``, ``is_wcag_compliant``, ``contrast_text_color``
* APCA: ``apca_luminance``, ``apca_contrast``, ``apca_meets_min_abs_lc``

✅ **WCAG 2 API**:

  * ``relative_luminance(c)``
  * ``contrast_ratio(a, b)``
  * ``is_wcag_compliant(fg, bg, level, size)``
  * ``contrast_text_color(background)``

✅ **APCA API**:

  * ``apca_luminance(c)``
  * ``apca_contrast(text, background)``


CVD-safe palette algorithms
---------------------------

Header: ``include/colorcpp/algorithms/accessibility/palette.hpp``

* ``enum class cvd_type { protanopia, deuteranopia, tritanopia, achromatopsia }`` — supported colour-vision-deficiency simulations.
* ``template <typename Color> Color simulate_cvd(const Color& color, cvd_type type)`` — applies a CVD simulation to any registered colour model.
* ``template <typename ColorA, typename ColorB> float cvd_distance(const ColorA& a, const ColorB& b, cvd_type type)`` — ΔE2000 between two colours as seen with a given CVD.
* ``template <typename ColorA, typename ColorB> bool is_cvd_distinguishable(const ColorA& a, const ColorB& b, float threshold = 10.0f)`` — true when two colours stay distinguishable under every common CVD (10 is a practical palette-separation threshold; 2.3 is about one JND).
* ``template <typename Color> bool is_cvd_safe_palette(const std::vector<Color>& palette, float threshold = 10.0f)`` — true when every pair in a palette stays distinguishable under all CVDs.
* ``template <typename Color> core::rgb8_t foreground_for(const Color& background, float target_ratio = 4.5f)`` — text colour that reaches a WCAG contrast ratio against a background, blending towards black or white in linear light.

Notes
-----

* **WCAG relative luminance** uses **Rec. 709** coefficients on **linear sRGB** obtained via ``color_cast`` (IEC 61966-2-1 linearization).
* **APCA display Y** in this library uses a **single 2.4 gamma** on normalized 8-bit channels and **W3 G-4g-style** weights for RGB→Y, matching the common **SAPC / apca-w3** presentation—not the same numeric pipeline as ``relative_luminance``.
* **Lc** is **signed** and **order-dependent** (text vs background). Published APCA thresholds and lookup tables evolve with W3C Silver / community drafts; this is **not legal advice** for compliance.
* **Alpha is ignored**: both APIs measure the **specified color**, not the composited rendering. A semi-transparent text color is evaluated as if opaque — composite it against its actual background first (for example with ``blend::blend``) and pass the result here.
* CVD-safe palette checks evaluate colours **after** simulating each CVD type; a palette that is safe for normal vision may fail under protanopia, deuteranopia, tritanopia or achromatopsia.

References
----------

* `Web Content Accessibility Guidelines (WCAG) 2.2 — Contrast (Minimum) <https://www.w3.org/TR/WCAG22/#contrast-minimum>`__
* `Understanding Success Criterion 1.4.3: Contrast (Minimum) <https://www.w3.org/WAI/WCAG22/Understanding/contrast-minimum.html>`__
* `W3C Silver / Visual Contrast of Text Subgroup (resources on APCA) <https://www.w3.org/WAI/GL/task-forces/silver/wiki/Visual_Contrast_of_Text_Subgroup>`__
* `Myndex APCA (reference implementation and discussion) <https://github.com/Myndex/apca-w3>`__
