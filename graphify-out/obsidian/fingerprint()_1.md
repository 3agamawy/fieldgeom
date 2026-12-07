---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L458"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:458](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:458)

```cpp
Fingerprint fingerprint(const Model& model, std::uint32_t solid) {
  Fingerprint out;
  const Model alone = in_frame(model, solid, Frame3{});
  std::size_t dark = 0;
  for (const Face& f : alone.faces) dark += is_exact(alone, f) ? 0 : 1;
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
  const Own own = pointers_of(alone, seam);
  Counter counter(alone, seam, own.reach);
  out.frame = own_frame(alone, own, counter);
  out.code = code_of(alone, counter, out.frame, out.complete);
  out.equation = equation_text(in_frame(alone, 0, out.frame), out);
  return out;
}
```
<!-- context:end -->

## Connections
- [[Model_18]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[code_of()_1]] - `calls` [EXTRACTED]
- [[equation_text()]] - `calls` [INFERRED]
- [[in_frame()]] - `calls` [EXTRACTED]
- [[own_frame()]] - `calls` [EXTRACTED]
- [[pointers_of()]] - `calls` [EXTRACTED]
- [[seams_of()]] - `calls` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41