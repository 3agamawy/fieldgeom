---
source_file: "src/io/source.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# base_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[source.cpp]] · [src/io/source.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/source.cpp:84)

```cpp
std::string_view base_name(std::string_view path) noexcept {
  const std::size_t cut = path.find_last_of("/\\");
  return cut == std::string_view::npos ? path : path.substr(cut + 1);
}
```
<!-- context:end -->

## Connections
- [[report_text()]] - `calls` [INFERRED]
- [[source.cpp]] - `contains` [EXTRACTED]
- [[string_view_7]] - `references` [EXTRACTED]
- [[write_file()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer