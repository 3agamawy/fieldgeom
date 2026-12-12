---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 362"
location: "L428"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# .look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:428](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:428)

```cpp
  // Appends the elements that reach into a cell to near_. True when the cell is fine enough.
  bool look(std::uint32_t c) {
    const Cell cell = cells_[c];
    const Vec3 from = centre(c);
    const double half = 0.5 * unit_ * cell.size;
    const double reach = 1.7320508075688772 * half;
    const double thin = out_.tolerance;
    bool ok = cell.size <= units_ / 8;
    if (only_solids_) {
      // Nothing to see here that the field does not say: grow() asks it next, and it is as near as
      // the nearest solid.
      for (std::uint32_t i = 0; i < cell.near_count; ++i) near_.push_back(near_[cell.near + i]);
      return ok && cell.size <= std::max(1U, units_ / 128);
    }
    struct Kept {
      Seen seen;
      std::uint32_t element;
    };
    std::vector<Kept> kept;
    for (std::uint32_t i = 0; i < cell.near_count; ++i) {
      const std::uint32_t e = near_[cell.near + i];
      const Seen s = elements_.see(e, from);
      if (s.distance > reach * (1.0 + 1e-9)) continue;
      if (elements_.blob(e)) {
        near_.push_back(e);
        if (cell.size > std::max(1U, units_ / 128)) ok = false;
        continue;
      }
      // How far the cell itself reaches towards the element. The inside of a curved wall comes
      // nearer than the plane that touches it at its nearest point.
      const double support =
          half * (std::abs(s.toward.x) + std::abs(s.toward.y) + std::abs(s.toward.z));
      if (s.distance > (support + reach * reach / s.radius) * (1.0 + 1e-9)) continue;
      near_.push_back(e);
      if (2.0 * half > 0.5 * s.radius) ok = false;
      bool one_more = true;
      for (const Kept& k : kept) {
        const double along = dot(s.normal, k.seen.normal);
        if ((along > 0.995 && std::abs(dot(s.point - k.seen.point, s.normal)) <= thin) ||
            (along > 0.8 && elements_.same_skin(e, k.element))) {
          one_more = false;  // the same surface going on, as far as the eye can tell
          break;
        }
      }
      if (!one_more) continue;
      for (const Kept& k : kept) {
        if (std::abs(dot(s.normal, k.seen.normal)) > 0.9) ok = false;
      }
      kept.push_back({s, e});
    }
    return ok && kept.size() <= 3;
  }
```
<!-- context:end -->

## Connections
- [[dot-centre()]] - `calls` [EXTRACTED]
- [[dot-grow()_1]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[uint32_t_76]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362