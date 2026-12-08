---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 48"
location: "L151"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
---

# bricks_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:151](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:151)

```cpp
std::shared_ptr<const Bricks> bricks_of(const char* file, fg::brep::BrickOptions options = {}) {
  const fg::io::ImportResult r = import_step(file);
  if (r.parts.size() != 1U) {
    return nullptr;
  }
  fg::Diagnostics diagnostics;
  const auto set = FaceSet::build(r.parts[0].model, 0,
                                  r.parts[0].check.solids.at(0).measured_tolerance, diagnostics);
  options.threads = std::max(1U, std::thread::hardware_concurrency());
  return build_bricks(set, options);
}
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[groups()]] - `calls` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[shared_ptr_28]] - `references` [EXTRACTED]
- [[stand()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48