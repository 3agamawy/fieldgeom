---
source_file: "src/step/part21.cpp"
type: "code"
community: "STEP Attribute Names"
location: "L1281"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/STEP_Attribute_Names
---

# parse_exchange_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21.cpp]] · [src/step/part21.cpp:1281](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/part21.cpp:1281)

```cpp
ExchangeFile parse_exchange_file(std::string_view bytes, Diagnostics& diagnostics, JobContext& job,
                                 const ParseLimits& limits) {
  ExchangeFile file;
  Parser parser(bytes, file, diagnostics, job, limits);
  parser.run();
  return file;
}
```
<!-- context:end -->

## Connections
- [[dot-run()]] - `calls` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[ParseLimits]] - `references` [EXTRACTED]
- [[part21.cpp]] - `contains` [EXTRACTED]
- [[read()]] - `calls` [INFERRED]
- [[string_view_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/STEP_Attribute_Names