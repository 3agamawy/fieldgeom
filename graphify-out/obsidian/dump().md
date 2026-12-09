---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# dump()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:110)

```cpp
// Everything the brick of a point lists, and what each entry says about the point.
void dump(const fg::brep::Bricks& bricks, const Vec3& at) {
  const brick::View view = bricks.view();
  const std::uint32_t index = brick::cell_at(view, at.x, at.y, at.z);
  if (index == brick::kNoCell) {
    return;
  }
  const brick::Cell& cell = view.cells[index];
  std::printf("        its brick: centre (%.4f, %.4f, %.4f), side %u, %u entries, error %.3g\n",
              cell.x, cell.y, cell.z, cell.side, cell.count, static_cast<double>(cell.error));
  if (cell.side == brick::kAllRedo) {
    return;
  }
  const brick::V3 p{static_cast<float>(at.x - cell.x), static_cast<float>(at.y - cell.y),
                    static_cast<float>(at.z - cell.z)};
  const float* v = view.words + cell.first;
  for (std::uint32_t i = 0; i < cell.count; ++i) {
    const std::uint32_t head = brick::word(v);
    const std::uint32_t kind = head & 15U;
    const std::uint32_t face = brick::word(v + 1);
    if (kind <= brick::kTorus) {
      const std::uint32_t voting = brick::word(v + 2);
      const float* numbers = v + 3;
      const float* votes = numbers + brick::size_of_face(kind);
      v = votes + voting;
      const brick::FootF f = brick::foot_of(head, numbers, p);
      const int told = voting != 0U ? brick::vote(head, votes, p, f, view.allow) : -1;
      std::printf("        face %u kind %u: off %.6f valid %d, %u votes say %d\n", face, kind,
                  static_cast<double>(f.off), f.valid ? 1 : 0, head >> 16, told);
    } else if (kind == brick::kPatch) {
      v += 9;
      std::printf("        face %u: a part of a freeform face\n", face);
    } else {
      const brick::Near n = brick::nearby(head, v + 2, p);
      v += 2 + brick::size_of(head);
      std::printf("        face %u kind %u flags %u: distance %.6f w %.4g\n", face, kind,
                  (head >> 4) & 63U, static_cast<double>(n.dist), static_cast<double>(n.w));
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162