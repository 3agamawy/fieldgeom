---
source_file: "src/view/spans.h"
type: "code"
community: "Community 436"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_436
---

# Kind

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::spans::Kind` · in [[spans.h]] · [src/view/spans.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/spans.h:36)

```cpp
enum class Kind : std::uint8_t {
  Entry,   // the ray enters the material at `t`
  Miss,    // it meets no material behind `from`
  Unsure,  // a close call, or the ray starts in the material: ask the field
};
```
<!-- context:end -->

## Connections
- [[Answer_3]] - `references` [EXTRACTED]
- [[Entry_1]] - `case_of` [EXTRACTED]
- [[Miss_1]] - `case_of` [EXTRACTED]
- [[Unsure_3]] - `case_of` [EXTRACTED]
- [[spans.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_436