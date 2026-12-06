---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L364"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::shell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::shell` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:364](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:364)

```cpp
// Reads a shell into `solid`. `s` is a closed shell, or an oriented one that refers to it. Returns
// false, having reported why, when there is no shell to read.
bool Reader::shell(Inst s, bool is_void, brep::Solid& solid) {
  constexpr std::string_view effect = "the shell cannot be used";
  bool flip = false;
  Inst cs = s;
  if (is(s, Ent::ORIENTED_CLOSED_SHELL)) {
    cs = follow(s, a_.closed_shell_element, effect);
    if (cs == kNoInst) return false;
    bool orientation = true;
    if (!flag(get(s, a_.shell_orientation), orientation)) {
      diag(Severity::Error, "step.invalid_instance", s,
           label(s) + " does not say whether it turns its shell inside out", std::string(effect));
      reported(s);
      return false;
    }
    flip = !orientation;
  }
  if (!is(cs, Ent::CLOSED_SHELL) || is(cs, Ent::ORIENTED_CLOSED_SHELL)) {
    diag(Severity::Error, "step.unexpected_type", cs,
         label(cs) + " stands where a closed shell is needed", std::string(effect));
    reported(cs);
    if (cs != s) unusable(s, a_.closed_shell_element, cs, effect);
    return false;
  }
  brep::Shell out;
  out.is_void = is_void;
  out.source = src(cs);
  const auto faces = list(get(cs, a_.cfs_faces));
  out.faces.reserve(faces.size());
  for (const Value& v : faces) {
    if (stopped()) break;
    const Inst f = follow_item(cs, a_.cfs_faces, v, kNoFace);
    if (f == kNoInst) {
      missing_face(out);
    } else {
      face(f, flip, out);
    }
  }
  use(cs);
  use(s);
  solid.shells.push_back(std::move(out));
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-face()]] - `calls` [EXTRACTED]
- [[dot-flag()_1]] - `calls` [EXTRACTED]
- [[dot-follow()]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-missing_face()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-unusable()]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Solid_4]] - `references` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan