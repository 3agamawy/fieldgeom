---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .peek()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:134)

```cpp
  // The content byte after the current one, without moving.
  char peek() const {
    const char* q = p_ + 1;
    while (q < end_ && is_ignored(static_cast<unsigned char>(*q))) ++q;
    return q < end_ ? *q : '\0';
  }
```
<!-- context:end -->

## Connections
- [[dot-parse_param()]] - `calls` [EXTRACTED]
- [[dot-resync()]] - `calls` [EXTRACTED]
- [[dot-skip_space()]] - `calls` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[is_ignored()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names