---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# .Parser()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:97](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:97)

```cpp
  Parser(std::string_view bytes, ExchangeFile& file, Diagnostics& diags, JobContext& job,
         const ParseLimits& limits)
      : begin_(bytes.data()),
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[ParseLimits]] - `references` [EXTRACTED]
- [[Parser_1]] - `method` [EXTRACTED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names