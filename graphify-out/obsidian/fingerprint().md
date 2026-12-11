---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 131"
location: "L428"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_131
---

# fingerprint()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:428](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:428)

```cpp
Fingerprint fingerprint(const Graph& graph, NodeId root) {
  Fingerprint out;
  Frame3 place;
  for (int i = 0; i < kMaxDepth; ++i) {
    const Node* n = graph.find(root);
    if (n == nullptr || n->kind != Kind::Transform) break;
    place = inside(place, 1.0, frame_of(graph, *n));
    root = graph.active_inputs(*n)[0];
  }
  out.place = place_text(place);

  Builder builder{graph};
  const Term tree = builder.build(root, Frame3{}, 1.0, 0);
  if (builder.too_many) {
    out.missing = "it has too many pieces for a fingerprint";
    return out;
  }
  OwnVectors own;
  std::vector<Vec3> points;
  double radius = 0.0;
  collect(tree, own, points, radius);
  set_origin(own, points, radius);
  Counter counter{own.reach};
  const auto numbers = [&](const Frame3& f) {
    counter.frame = &f;
    return counter.count(tree, 1, 0.0);
  };
  const Frame3 frame = own_frame(own, [&](const Frame3& f) {
    std::uint64_t h = 1;
    for (const std::int64_t v : numbers(f)) h = mixed(h, static_cast<std::uint64_t>(v));
    return h;
  });

  Writer writer;
  writer.write(tree, "", "", 2, "", false);
  if (builder.solids > 0) {
    out.missing = "an imported solid has no formula here";
  } else if (writer.no_cone) {
    out.missing = "a cone that is grown or shrunk has no formula yet";
  } else {
    out.formula = "f(x, y, z) =\n" + writer.out;
    if (points.empty()) out.missing = "it has only planes, so nothing says where it is";
  }
  out.complete = out.missing.empty();
  out.code = fingerprint_code(out.complete ? "FG1-FIELD" : "FG1-FIELD-PART", numbers(frame));
  return out;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [INFERRED]
- [[collect()_1]] - `calls` [EXTRACTED]
- [[fingerprint_code()]] - `calls` [INFERRED]
- [[frame_of()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[inside()_3]] - `calls` [EXTRACTED]
- [[mixed()]] - `calls` [INFERRED]
- [[own_frame()]] - `calls` [INFERRED]
- [[place_text()]] - `calls` [EXTRACTED]
- [[set_origin()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_131