---
source_file: "include/fieldgeom/io/source.h"
type: "code"
community: "Diagnostic Severity"
location: "L25"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Diagnostic_Severity
---

# .read_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::ByteSource::read_at` · in [[source.h]] · [include/fieldgeom/io/source.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/source.h:25)

```cpp
  // Copies up to out.size() bytes starting at `offset` and returns how many were copied. Fewer
  // than asked means the end was reached or reading failed.
  virtual std::size_t read_at(std::uint64_t offset, std::span<char> out) = 0;
```
<!-- context:end -->

## Connections
- [[dot-probe()_2]] - `calls` [INFERRED]
- [[dot-probe()_1]] - `calls` [INFERRED]
- [[ByteSource]] - `method` [EXTRACTED]
- [[Engineload()]] - `calls` [INFERRED]
- [[read_all()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Diagnostic_Severity