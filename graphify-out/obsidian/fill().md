---
source_file: "src/api/simulator.cpp"
type: "code"
community: "Community 28"
location: "L354"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# fill()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[simulator.cpp]] · [src/api/simulator.cpp:354](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/simulator.cpp:354)

```cpp
// Balls inside a cylinder about z, up to its end and beyond. `foot`: its lower end is seen, so its
// rim is filled too. Returns how far its side sticks out, above the rim.
double fill(double radius, double from, double to, double miss, bool foot,
            std::vector<brick::Ball>& out) {
  constexpr double kSmaller = 1.0 - 1e-6;  // never larger than the tool by rounding
  const auto put = [&out](double x, double y, double z, double r) {
    out.push_back({static_cast<float>(x), static_cast<float>(y), static_cast<float>(z),
                   static_cast<float>(r * kSmaller)});
  };
  const double apart = 2.0 * std::sqrt(miss * (2.0 * radius - miss));
  const double low = foot ? from + radius : from;
  const double high = std::max(low, to);
  const int steps = std::max(1, static_cast<int>(std::ceil((high - low) / apart)));
  for (int i = 0; i <= steps; ++i) put(0.0, 0.0, low + (high - low) * i / steps, radius);
  // Rings of smaller and smaller balls that touch the end and the side. Between two rings the end
  // is r / 2 * (1 - root of the ratio of their radii)^2 away from their balls.
  const double corner = std::numbers::sqrt2 - 1.0;
  const auto next = [miss](double r) {
    const double root = 1.0 - std::sqrt(std::min(1.0, miss / r));
    return r * std::max(0.5, root * root);
  };
  for (double r = next(radius); foot; r = next(r)) {
    // The side, at an angle from where a ball touches it, is angle^2 * radius * (radius - r) / 2r
    // away from that ball.
    const double angle = std::sqrt(miss * (2.0 * r - std::min(miss, r)) / (radius * (radius - r)));
    const int count = std::max(3, static_cast<int>(std::ceil(std::numbers::pi / angle)));
    for (int i = 0; i < count; ++i) {
      const double turn = 2.0 * std::numbers::pi * i / count;
      put((radius - r) * std::cos(turn), (radius - r) * std::sin(turn), from + r, r);
    }
    if (corner * r <= miss) break;
  }
  return hypot2(radius, 0.5 * (high - low) / steps) - radius * (kSmaller - 1e-6);
}
```
<!-- context:end -->

## Connections
- [[Ball]] - `references` [EXTRACTED]
- [[balls()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[simulator.cpp]] - `contains` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28