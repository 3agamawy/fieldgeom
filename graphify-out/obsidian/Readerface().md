---
source_file: "src/step/reader_topology.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L297"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Reader::face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::face` · in [[reader_topology.cpp]] · [src/step/reader_topology.cpp:297](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_topology.cpp:297)

```cpp
void Reader::face(Inst f, bool flip, brep::Shell& shell) {
  if (!is(f, Ent::FACE_SURFACE)) {
    std::string_view what;
    const bool recognized = role(f, &what) == Role::Unsupported;
    diag(recognized ? Severity::Warning : Severity::Error,
         recognized ? "step.unsupported_content" : "step.unexpected_type", f,
         label(f) + (recognized ? " (" + std::string(what) + ") is a face of a shell"
                                : " stands where a face with a surface is needed"),
         std::string(kNoFace));
    reported(f);
    missing_face(shell);
    part_->model.faces.back().source = src(f);
    return;
  }
  brep::Face out;
  out.source = src(f);
  out.name = std::string(text(get(f, a_.item_name)));
  bool same = true;
  bool sense_known = flag(get(f, a_.face_same_sense), same);
  out.same_sense = same != flip;
  out.surface = surface(f);
  std::uint32_t lost = 0;
  const auto bounds = list(get(f, a_.face_bounds));
  out.loops.reserve(bounds.size());
  for (const Value& v : bounds) {
    if (stopped()) {
      ++lost;
      break;
    }
    const Inst b = follow_item(f, a_.face_bounds, v, kNoBound);
    if (b == kNoInst) {
      ++lost;
      continue;
    }
    bound(b, f, flip, out, lost);
  }
  const char* fault = nullptr;
  if (!sense_known) {
    fault = " does not say whether its normal is that of its surface or the opposite";
  } else if (bounds.empty()) {
    // A whole sphere or a whole torus needs no boundary. Anything else does.
    const brep::SurfaceKind kind = part_->model.surfaces[out.surface].kind;
    if (kind != brep::SurfaceKind::Sphere && kind != brep::SurfaceKind::Torus) {
      fault = " has no boundary, and its surface is not a whole sphere or torus";
    }
  }
  if (fault != nullptr) {
    diag(Severity::Error, "step.invalid_instance", f, label(f) + fault,
         "the face is kept as an incomplete one, so its shell is not closed");
    out.complete = false;
    reported(f);
  }
  if (lost != 0) {
    diag(Severity::Error, "step.incomplete_face", f,
         label(f) + " lost " + std::to_string(lost) +
             " part(s) of its boundary that could not be read",
         "the face is kept without them, so its shell is not closed");
    out.complete = false;
    reported(f);
  }
  use(f);
  part_->model.faces.push_back(std::move(out));
  shell.faces.push_back(static_cast<std::uint32_t>(part_->model.faces.size() - 1));
}
```
<!-- context:end -->

## Connections
- [[dot-bound()]] - `calls` [EXTRACTED]
- [[dot-diag()]] - `calls` [EXTRACTED]
- [[dot-flag()_1]] - `calls` [EXTRACTED]
- [[dot-follow_item()]] - `calls` [EXTRACTED]
- [[dot-get()_1]] - `calls` [EXTRACTED]
- [[dot-is()]] - `calls` [EXTRACTED]
- [[dot-label()]] - `calls` [EXTRACTED]
- [[dot-missing_face()]] - `calls` [EXTRACTED]
- [[dot-reported()]] - `calls` [EXTRACTED]
- [[dot-role()]] - `calls` [EXTRACTED]
- [[dot-src()]] - `calls` [EXTRACTED]
- [[dot-stopped()]] - `calls` [EXTRACTED]
- [[dot-surface()]] - `calls` [EXTRACTED]
- [[dot-text()_1]] - `calls` [EXTRACTED]
- [[dot-use()]] - `calls` [EXTRACTED]
- [[Inst]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[reader_topology.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan