---
source_file: "src/step/reader.cpp"
type: "code"
community: "Exchange-File Records"
location: "L601"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# StepImporter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader.cpp]] · [src/step/reader.cpp:601](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:601)

```cpp
class StepImporter final : public io::Importer {
 public:
  io::ImporterInfo info() const override { return {"STEP", {"stp", "step", "p21"}, "1"}; }

  io::Probe probe(io::ByteSource& source) const override {
    char head[64];
    const std::size_t n = source.read_at(0, head);
    std::string_view text(head, n);
    if (text.starts_with("\xEF\xBB\xBF")) text.remove_prefix(3);
    while (!text.empty() && static_cast<unsigned char>(text.front()) <= ' ') text.remove_prefix(1);
    io::Probe p;
    p.recognized = text.starts_with("ISO-10303-21");
    if (p.recognized) p.detail = "an ISO 10303-21 exchange file";
    return p;
  }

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
};
```
<!-- context:end -->

## Connections
- [[dot-import()_3]] - `method` [EXTRACTED]
- [[dot-info()_3]] - `method` [EXTRACTED]
- [[dot-probe()_2]] - `method` [EXTRACTED]
- [[Importer]] - `inherits` [EXTRACTED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `implements` [INFERRED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records