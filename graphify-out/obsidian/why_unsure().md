---
source_file: "bench/speed_check.cpp"
type: "code"
community: "Community 162"
location: "L153"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_162
---

# why_unsure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[speed_check.cpp]] · [bench/speed_check.cpp:153](vscode://file/C:/Users/3agamawy/fieldgeom/bench/speed_check.cpp:153)

```cpp
int why_unsure(const brick::View& view, const Vec3& at) {
  const std::uint32_t index = brick::cell_at(view, at.x, at.y, at.z);
  if (index == brick::kNoCell || view.cells[index].side == brick::kAllRedo) {
    return -1;
  }
  const brick::Cell& cell = view.cells[index];
  const brick::V3 p{static_cast<float>(at.x - cell.x), static_cast<float>(at.y - cell.y),
                    static_cast<float>(at.z - cell.z)};
  const float* v = view.words + cell.first;
  float least = brick::kFar;
  int why = -1;
  for (std::uint32_t i = 0; i < cell.count; ++i) {
    const std::uint32_t head = brick::word(v);
    const std::uint32_t kind = head & 15U;
    if (kind > brick::kTorus) {
      v += kind == brick::kPatch ? 9 : 2 + brick::size_of(head);
      continue;
    }
    const std::uint32_t voting = brick::word(v + 2);
    const float* numbers = v + 3;
    const float* votes = numbers + brick::size_of_face(kind);
    v = votes + voting;
    const brick::FootF f = brick::foot_of(head, numbers, p);
    if (voting == 0U || !f.valid || brick::size(f.off) >= least ||
        brick::vote(head, votes, p, f, view.allow) != brick::kUnsure) {
      continue;
    }
    least = brick::size(f.off);
    const float tau = votes[0] + votes[1] * f.stretch;
    const brick::V3 q = (p - f.off * f.n) - brick::v3(votes + 2);
    const float* w = votes + 5;
    float best = brick::kFar;
    for (std::uint32_t k = head >> 16; k > 0; --k) {
      const std::uint32_t h = brick::word(w);
      const brick::Near n = brick::nearby(h, w + 1, q);
      if (n.dist < best) {
        best = n.dist;
        const std::uint32_t piece = h & 15U;
        why = piece == brick::kRedo              ? kVoteBox
              : tau > 0.25F * best               ? kVoteFoot
              : piece == brick::kPoint           ? kVoteCorner
              : ((h >> 4) & brick::kLoose) != 0U ? kVoteLink
              : piece == brick::kLine            ? kVoteLine
                                                 : kVoteArc;
      }
      w += 1 + brick::size_of(h);
    }
  }
  return why;
}
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[View_6]] - `references` [EXTRACTED]
- [[run()_3]] - `calls` [EXTRACTED]
- [[speed_check.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_162