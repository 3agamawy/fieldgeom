---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# Stock::cut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::cut` · in [[stock.cpp]] · [src/process/stock.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:77)

```cpp
bool Stock::cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, FrameId programmed_in,
                std::string* why) {
  if (!frames_.has(programmed_in)) {
    if (why != nullptr) *why = "the frame the moves are given in does not exist";
    return false;
  }
  std::shared_ptr<const sweep::Swept> swept = sweep::Swept::make(tool, std::move(moves), why);
  if (swept == nullptr) {
    return false;
  }
  const std::uint64_t n = swept->moves().size();
  cuts_.push_back({std::move(swept), programmed_in, moves_ + 1});
  moves_ += n;
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-cut()]] - `calls` [EXTRACTED]
- [[dot-has()]] - `calls` [INFERRED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Move_1]] - `references` [EXTRACTED]
- [[Profile_4]] - `references` [EXTRACTED]
- [[Stock]] - `method` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[string_11]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123