---
source_file: "src/api/gpu_evaluator.cpp"
type: "code"
community: "Community 207"
location: "L477"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_207
---

# CardBudget::CardBudget()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::CardBudget::CardBudget` · in [[gpu_evaluator.cpp]] · [src/api/gpu_evaluator.cpp:477](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/gpu_evaluator.cpp:477)

```cpp
CardBudget::CardBudget(std::uint64_t given) {
  if (given != 0) {
    allowed_ = given;
    from_ = "given";
    return;
  }
  if (gpu::devices() == 0) {
    from_ = "there is no graphics card to use";
    return;
  }
  allowed_ = room_in_process(from_);
  const std::uint64_t card = room_on_card(0);
  if (card < allowed_) {
    allowed_ = card;
    from_ = "the memory the graphics card had free at the start";
  }
}
```
<!-- context:end -->

## Connections
- [[gpu_evaluator.cpp]] - `contains` [EXTRACTED]
- [[room_in_process()]] - `calls` [EXTRACTED]
- [[room_on_card()]] - `calls` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_207