---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:27)

```cpp
// Keeps the nearest foot offered so far. Offers come in face order and a later one wins only when
// it is certainly nearer, so a tie keeps the lower face number. Two faces that meet in an edge
// are equally far from every point whose nearest point is on that edge; rounding must not decide
// between them.
class Nearest {
 public:
  void offer(const Interval& sqr_distance, const Foot& foot) {
    if (!any_ || sqr_distance.hi() < key_) {
      any_ = true;
      key_ = sqr_distance.lo();
      foot_ = foot;
    }
  }
  const Foot& foot() const { return foot_; }

 private:
  bool any_ = false;
  double key_ = 0.0;
  Foot foot_;
};
```
<!-- context:end -->

## Connections
- [[dot-foot()]] - `method` [EXTRACTED]
- [[dot-offer()]] - `method` [EXTRACTED]
- [[Foot_1]] - `references` [EXTRACTED]
- [[any_]] - `defines` [EXTRACTED]
- [[key_]] - `defines` [EXTRACTED]
- [[offer_cap()]] - `references` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders