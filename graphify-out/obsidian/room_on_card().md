---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 200"
location: "L71"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_200
---

# room_on_card()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:71](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:71)

```cpp
// What the card may take: what was given, or what it has free less a margin for everything else.
std::size_t room_on_card(std::uint64_t given) {
  if (given != 0) {
    return static_cast<std::size_t>(given);
  }
  const std::size_t free = gpu::free_memory(0);
  constexpr std::size_t kMargin = std::size_t{256} << 20;
  return free > 2 * kMargin ? free - std::max(kMargin, free / 10) : free / 2;
}
```
<!-- context:end -->

## Connections
- [[dot-make()]] - `calls` [EXTRACTED]
- [[CardBudgetCardBudget()]] - `calls` [EXTRACTED]
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[size_t_20]] - `references` [EXTRACTED]
- [[size_t_21]] - `references` [EXTRACTED]
- [[uint64_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_200