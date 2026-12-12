---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 123"
location: "L68"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# .cut()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock::cut` · in [[stock.h]] · [include/fieldgeom/process/stock.h:68](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:68)

```cpp
  // One more cut: a tool and the moves of its tip, in the coordinates of `programmed_in`, where
  // the axis of the tool is +z. A tilted setup is a frame that is tilted. False, with `why`
  // filled in, when the tool, a move or the frame cannot be used: the stock is then unchanged.
  bool cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, FrameId programmed_in,
           std::string* why = nullptr);
```
<!-- context:end -->

## Connections
- [[Stock]] - `method` [EXTRACTED]
- [[Stockcut()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123