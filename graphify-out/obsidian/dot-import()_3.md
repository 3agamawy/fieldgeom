---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L617"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .import()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:617](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:617)

```cpp
  io::ImportResult import(io::ByteSource& source, const io::ImportOptions& options,
                          JobContext& job) const override {
    std::string bytes;
    if (source.size() > options.max_bytes || !io::read_all(source, options.max_bytes, bytes)) {
      io::ImportResult out;
      out.file.name = std::string(io::base_name(source.name()));
      out.file.format = "STEP";
      out.file.bytes = source.size();
      const bool large = source.size() > options.max_bytes;
      out.diagnostics.add(Severity::Error, large ? "io.too_large" : "io.read_failed", {}, 0,
                          large ? "the file is larger than the limit of " +
                                      std::to_string(options.max_bytes) + " bytes"
                                : "the file could not be read to its end",
                          "nothing was read");
      return out;
    }
    return read(bytes, source.name(), job);
  }
```
<!-- context:end -->

## Connections
- [[dot-name()]] - `calls` [INFERRED]
- [[dot-size()]] - `calls` [INFERRED]
- [[ByteSource]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [INFERRED]
- [[ImportOptions]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[StepImporter]] - `method` [EXTRACTED]
- [[read()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records