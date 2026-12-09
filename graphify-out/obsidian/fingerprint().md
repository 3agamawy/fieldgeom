---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 154"
location: "L467"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:467](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:467)

```cpp
Fingerprint fingerprint(const Model& model, std::uint32_t solid) {
  Fingerprint out;
  const Model alone = in_frame(model, solid, Frame3{});
  std::size_t dark = 0;
  for (const Face& f : alone.faces) {
    dark += is_exact(alone, f) ? 0 : 1;  // exact or freeform, with every edge
  }
  if (dark != 0) {
    out.missing = std::to_string(dark) + " of " + std::to_string(alone.faces.size()) +
                  " faces have no equation yet";
  }
  bool closed = !alone.faces.empty();
  for (const Shell& s : alone.solids[0].shells) closed = closed && s.closed;
  if (!closed) {
    out.missing += dark != 0 ? ", and the solid is not closed" : "the solid is not closed";
  }
  out.complete = out.missing.empty();
  const std::vector<char> seam = seams_of(alone);
  const OwnVectors own = pointers_of(alone, seam);
  Counter counter(alone, seam, own.reach);
  out.frame = own_frame(own, [&](const Frame3& f) { return seen_from(alone, counter, f); });
  out.code = code_of(alone, counter, out.frame, out.complete);
  out.equation = equation_text(in_frame(alone, 0, out.frame), out);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Model_6]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[code_of()]] - `calls` [EXTRACTED]
- [[code_of()_1]] - `calls` [INFERRED]
- [[equation_text()]] - `calls` [INFERRED]
- [[in_frame()]] - `calls` [EXTRACTED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[own_frame()]] - `calls` [INFERRED]
- [[pointers_of()]] - `calls` [EXTRACTED]
- [[seams_of()]] - `calls` [EXTRACTED]
- [[seen_from()]] - `calls` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154