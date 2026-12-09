---
source_file: "src/brep/fingerprint_text.h"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# fingerprint_text.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/fingerprint_text.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.h) · 16 lines

Recent commits:

- 2026-12-07 · `eefd9f548` · The fingerprint of a part: its field equation and a code

Opening comment:

```cpp
// Shared by the two halves of the fingerprint. Not part of the interface.
```

> [!abstract]- Full source (16 lines)
> ```cpp
> // Shared by the two halves of the fingerprint. Not part of the interface.
> #pragma once
>
> #include <string>
>
> #include "fieldgeom/brep/fingerprint.h"
>
> namespace fg::brep {
>
> // A curve whose numbers are there.
> bool has_data(const Model& m, const Curve& c);
>
> // The equation of the only solid of `m`, which is in its own frame already.
> std::string equation_text(const Model& m, const Fingerprint& print);
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[brepfingerprint.cpp]] - `imports` [EXTRACTED]
- [[brepfingerprint.h]] - `imports` [EXTRACTED]
- [[fingerprint_text.cpp]] - `imports` [EXTRACTED]
- [[string_114]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225