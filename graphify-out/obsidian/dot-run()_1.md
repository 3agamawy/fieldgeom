---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::run` · in [[reader_impl.h]] · [src/step/reader_impl.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:63)

```cpp
  void run();
```

Defined at [src/step/reader.cpp:394](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:394):

```cpp
void Reader::run() {
  read_header();
  if (!file_.is_step) return;
  job_.report("reading solids", 0.5);
  read_structure();
  if (cancelled_) {
    out_.cancelled = true;
    return;
  }
  job_.report("checking solids", 0.85);
  for (io::Part& part : out_.parts) {
    part.check = brep::check(part.model, part.stated_tolerance, diags_);
  }
  job_.report("accounting for every instance", 0.95);
  account();
  job_.report("done", 1.0);
}
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [EXTRACTED]
- [[dot-read_header()]] - `calls` [EXTRACTED]
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[dot-report()]] - `calls` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records