---
source_file: "apps/fg/features.h"
type: "code"
community: "Assembly Reader"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# features.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [apps/fg/features.h](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.h) · 17 lines

Recent commits:

- 2026-12-05 · `6e7df464` · fg: the features command, --set, and the feature in probe's answer

Opening comment:

```cpp
// `fg features`: what a shape is as a design.
```

> [!abstract]- Full source (17 lines)
> ```cpp
> // `fg features`: what a shape is as a design.
> #pragma once
>
> #include <string>
> #include <vector>
>
> namespace fg::cli {
>
> // Usage:
> //   fg features <file> [--set <name>=<value>]... [--json]
> // Lists every feature with the state it is in now (and, when it is not ok, what failed, where
> // and what to do), the datums, every surface as either in a feature or unrecognised, and every
> // reference counted by how it was resolved.
> // Exit code 2: a feature is changed, broken or missing, or the shape has errors.
> int features(const std::vector<std::string>& args, std::string& out, std::string& err);
>
> }  // namespace fg::cli
> ```
<!-- context:end -->

## Connections
- [[cli.cpp]] - `imports` [EXTRACTED]
- [[features.cpp]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader