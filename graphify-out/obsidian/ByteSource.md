---
source_file: "include/fieldgeom/io/source.h"
type: "code"
community: "Diagnostic Severity"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# ByteSource

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ByteSource` · in [[source.h]] · [include/fieldgeom/io/source.h:15](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/source.h:15)

```cpp
class ByteSource {
 public:
  virtual ~ByteSource() = default;

  // For messages only: a file name or a label.
  virtual std::string name() const = 0;
  // Total size in bytes.
  virtual std::uint64_t size() const = 0;
  // Copies up to out.size() bytes starting at `offset` and returns how many were copied. Fewer
  // than asked means the end was reached or reading failed.
  virtual std::size_t read_at(std::uint64_t offset, std::span<char> out) = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-import()_3]] - `references` [EXTRACTED]
- [[dot-import()_2]] - `references` [EXTRACTED]
- [[dot-name()]] - `method` [EXTRACTED]
- [[dot-probe()_2]] - `references` [EXTRACTED]
- [[dot-probe()_1]] - `references` [EXTRACTED]
- [[dot-read()_1]] - `references` [EXTRACTED]
- [[dot-read_at()]] - `method` [EXTRACTED]
- [[dot-size()]] - `method` [EXTRACTED]
- [[dot-~ByteSource()]] - `method` [EXTRACTED]
- [[Engineimport()]] - `references` [EXTRACTED]
- [[Engineload()]] - `references` [EXTRACTED]
- [[FileSource]] - `inherits` [EXTRACTED]
- [[ImportJobImpl]] - `references` [EXTRACTED]
- [[ImporterRegistryfind()]] - `references` [EXTRACTED]
- [[LoadJobImpl]] - `references` [EXTRACTED]
- [[MemorySource]] - `inherits` [EXTRACTED]
- [[P1.1 core additions, B-rep data model, byte sources]] - `implements` [INFERRED]
- [[TEST()_15]] - `references` [EXTRACTED]
- [[read_all()]] - `references` [EXTRACTED]
- [[source.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity