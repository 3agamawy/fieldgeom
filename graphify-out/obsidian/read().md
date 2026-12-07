---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L591"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# read()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:591](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:591)

```cpp
io::ImportResult read(std::string_view bytes, std::string_view name, JobContext& job) {
  io::ImportResult out;
  out.file.name = std::string(io::base_name(name));
  out.file.format = "STEP";
  out.file.bytes = bytes.size();
  const ExchangeFile file = parse_exchange_file(bytes, out.diagnostics, job);
  if (file.cancelled) {
    out.cancelled = true;
    return out;
  }
  Reader reader(file, out, job);
  reader.run();
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-import()_3]] - `calls` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[parse_exchange_file()]] - `calls` [INFERRED]
- [[reader.cpp]] - `contains` [EXTRACTED]
- [[string_view_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records