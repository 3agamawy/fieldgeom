---
source_file: "tests/frames_test.cpp"
type: "code"
community: "Community 276"
location: "L34"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_276
---

# Rig

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames_test.cpp]] · [tests/frames_test.cpp:34](vscode://file/C:/Users/3agamawy/fieldgeom/tests/frames_test.cpp:34)

```cpp
// One setup: a fixture on the table, the stock on the fixture, and the frame the moves are
// programmed in, tilted against the stock (a 3+2 setup). `away` moves the fixture away from
// machine zero and turns it.
struct Rig {
  process::Stock stock;
  FrameId stock_frame;
  FrameId work;
};
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[frames_test.cpp]] - `contains` [EXTRACTED]
- [[rig()]] - `references` [EXTRACTED]
- [[stock_2]] - `defines` [EXTRACTED]
- [[stock_frame]] - `defines` [EXTRACTED]
- [[work_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_276