---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L938"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# sides()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:938](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:938)

```cpp
// The side of every cell that the surface does not enter. First the cell is asked itself, at up to
// 27 points. A cell that cannot tell takes the side of a neighbour: no surface lies between two
// such cells that touch. Beside freeform faces asking is slow, so there a cell is asked at its
// centre only, and at all the points if its neighbours cannot tell either.
template <bool kPatches, class Exec>
void sides(Exec& run, const Plan& plan, const View& view, Tree<Exec>& tree) {
  const u32 n = tree.cell_count;
  typename Exec::template Array<u32> one(run), two(run), changed_(run);
  u32* now = one.resize(n);
  u32* then = two.resize(n);
  u32* changed = changed_.resize(n + 1);
  const u32* open = tree.open.data();
  Cell* cells = tree.cells.data();
  const Place* places = tree.places.data();
  if (!run.ok()) {
    return;
  }
  for (const bool first : {true, false}) {
    if (!first && !kPatches) {
      break;
    }
    const int most = first && kPatches ? 1 : 27;
    run(n, [=] FG_STEP(u32 i) {
      if (first) {
        now[i] = 0;
      }
      if (open[i] != 0U || cells[i].side == kAllRedo || now[i] != 0U) {
        return;
      }
      const float half = 0.99F * static_cast<float>(half_of(plan, places[i].level));
      u32 told = 0;
      for (int k = 0; k < most && told == 0U; ++k) {
        const V3 p{half * static_cast<float>((k + 1) % 3 - 1),
                   half * static_cast<float>((k / 3 + 1) % 3 - 1),
                   half * static_cast<float>((k / 9 + 1) % 3 - 1)};
        const Answer a = evaluate<kPatches>(view, cells[i], p);
        if (a.state == kCertified && size(a.value) > a.bound + view.slack) {
          told = a.value > 0.0F ? 1U * kOutside : 1U * kInside;
        }
      }
      now[i] = told;
    });
    for (int round = 0; round < 64; ++round) {
      run(n, [=] FG_STEP(u32 i) {
        then[i] = now[i];
        changed[i] = 0;
        if (open[i] != 0U || now[i] != 0U) {
          return;
        }
        const Place& p = places[i];
        const u32 wide = 1U << (static_cast<u32>(kLevels) - p.level);
        u32 told = 0;
        for (u32 k = 0; k < 24; ++k) {
          u32 at[3] = {p.x * wide, p.y * wide, p.z * wide};
          const u32 along = k / 8;
          at[along] += (k & 4U) != 0U ? wide : 0xFFFFFFFFU;
          at[(along + 1) % 3] += wide / 4 + ((k & 1U) != 0U ? wide / 2 : 0U);
          at[(along + 2) % 3] += wide / 4 + ((k & 2U) != 0U ? wide / 2 : 0U);
          if (at[along] < (1U << kLevels)) {
            const u32 other = cell_of(view, at[0], at[1], at[2]);
            told |= open[other] == 0U ? now[other] : 0U;
          }
        }
        if (told == kOutside || told == kInside) {
          then[i] = told;
          changed[i] = 1;
        }
      });
      std::swap(now, then);
      if (scan(run, changed, n) == 0U) {
        break;
      }
    }
  }
  run(n, [=] FG_STEP(u32 i) {
    if (cells[i].side == kOpen && open[i] == 0U && (now[i] == kOutside || now[i] == kInside)) {
      cells[i].side = now[i];
    }
  });
}
```
<!-- context:end -->

## Connections
- [[Plan]] - `references` [EXTRACTED]
- [[Tree]] - `references` [EXTRACTED]
- [[View_16]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `calls` [EXTRACTED]
- [[evaluate()_5]] - `calls` [INFERRED]
- [[half_of()]] - `calls` [EXTRACTED]
- [[scan()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66