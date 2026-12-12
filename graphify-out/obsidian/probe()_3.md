---
source_file: "src/process/frames.cpp"
type: "code"
community: "Community 362"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# probe()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[frames.cpp]] · [src/process/frames.cpp:159](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/frames.cpp:159)

```cpp
std::optional<Diagnostic> probe(const Frames& frames, const FramedField& field,
                                std::span<const Placed> points, std::span<eval::Sample> out,
                                Mixing mixing, std::span<double> moved,
                                const eval::EvalOptions& options) {
  const auto refuse = [&](std::string code, std::string message) {
    Diagnostic d;
    d.severity = Severity::Error;
    d.code = std::move(code);
    d.message = std::move(message);
    d.effect = "Nothing was answered.";
    return d;
  };
  if (field.program == nullptr || !frames.has(field.frame)) {
    return refuse("frames.field", "the field has no program, or its frame does not exist");
  }
  if (out.size() < points.size()) {
    return refuse("frames.room", "there is room for fewer answers than there are points");
  }
  for (const Placed& p : points) {
    if (!frames.has(p.frame)) {
      return refuse("frames.unknown",
                    "a point is given in " + frames.name(p.frame) + ", which does not exist");
    }
    if (mixing == Mixing::Refuse && !(p.frame == field.frame)) {
      return refuse("frames.mixed", "a point given in frame \"" + frames.name(p.frame) +
                                        "\" was asked of a field in frame \"" +
                                        frames.name(field.frame) +
                                        "\". Ask with Mixing::Move to have it moved there first");
    }
  }
  for (std::size_t i = 0; i < points.size(); ++i) {
    IVec3 box;
    frames.move(points[i], field.frame, box);
    // A point that is in the field's frame already is not moved, and nothing is added.
    const bool there = points[i].frame == field.frame;
    const double spread = there ? 0.0 : rad(box);
    out[i] = eval::evaluate(*field.program, there ? points[i].p : box.mid(), options).sample;
    if (out[i].status != eval::Status::Unknown) {
      out[i].error_bound = (Interval(out[i].error_bound) + Interval(spread)).hi();
    }
    if (i < moved.size()) {
      moved[i] = spread;
    }
  }
  return std::nullopt;
}
```
<!-- context:end -->

## Connections
- [[dot-has()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[FramedField]] - `references` [EXTRACTED]
- [[Frames]] - `references` [EXTRACTED]
- [[Mixing]] - `references` [EXTRACTED]
- [[Placed_13]] - `references` [EXTRACTED]
- [[Sample_33]] - `references` [EXTRACTED]
- [[frames.cpp]] - `contains` [EXTRACTED]
- [[optional_4]] - `references` [EXTRACTED]
- [[span_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362