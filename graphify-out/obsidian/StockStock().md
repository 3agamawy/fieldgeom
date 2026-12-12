---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 172"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_172
---

# Stock::Stock()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::Stock` · in [[stock.cpp]] · [src/process/stock.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:66)

```cpp
Stock::Stock(Frames frames, FrameId frame, graph::Graph base, graph::NodeId root,
             compile::Resources resources)
    : frames_(std::move(frames)),
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_172