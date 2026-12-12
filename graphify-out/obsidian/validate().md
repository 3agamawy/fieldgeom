---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L253"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# validate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:253](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:253)

```cpp
std::vector<Diagnostic> validate(const Features& features, const Graph& graph) {
  std::vector<Diagnostic> out;
  std::uint64_t last = 0;
  for (const Feature& f : features.list) {
    const std::string who =
        "feature #" + std::to_string(f.id.v) + (f.name.empty() ? "" : " \"" + f.name + "\"");
    if (f.id.v <= last || f.id.v >= features.next_feature) {
      out.push_back(error("feature.ids", f.id.v, "feature",
                          who + ": features are kept by increasing id, each id once and below "
                                "the next id to give out"));
    }
    last = std::max(last, f.id.v);
    if (kind_rule(f.kind) == nullptr) {
      out.push_back(error("feature.kind", f.id.v, "feature",
                          who + " is of kind \"" + f.kind +
                              "\", which the catalogue does not have. Use \"other\" for what "
                              "is none of the standard kinds"));
    }
    std::set<std::pair<std::string, std::uint32_t>> names;
    for (const FaceName& n : f.faces) {
      if (n.role.empty() || n.number == 0) {
        out.push_back(error("feature.face_name", f.id.v, "feature",
                            who + ": a face name needs a role and a number from 1"));
      } else if (!names.emplace(n.role, n.number).second) {
        out.push_back(error("feature.face_name", f.id.v, "feature",
                            who + " has two faces called \"" + n.role + "\" " +
                                std::to_string(n.number) + ": a name stands for one face"));
      }
    }
    for (const FaceRef& r : f.inputs) {
      if (r.role.empty()) {
        out.push_back(error("feature.reference", f.id.v, "feature",
                            who + ": a reference to a face needs the role of the face"));
      }
    }
    for (const Relation& r : f.relations) {
      if (r.to == f.id || features.find(r.to) == nullptr) {
        out.push_back(error("feature.reference", f.id.v, "feature",
                            who + " is related (" + std::string(relation_name(r.kind)) +
                                ") to feature #" + std::to_string(r.to.v) +
                                ", which is itself or does not exist"));
      }
    }
  }
  last = 0;
  for (const Datum& d : features.datums) {
    const std::string who =
        "datum #" + std::to_string(d.id.v) + (d.name.empty() ? "" : " \"" + d.name + "\"");
    if (d.id.v <= last || d.id.v >= features.next_datum) {
      out.push_back(error("datum.ids", d.id.v, "datum",
                          who + ": datums are kept by increasing id, each id once and below "
                                "the next id to give out"));
    }
    last = std::max(last, d.id.v);
    if (static_cast<int>(d.args.size()) != datum_arg_count(d.kind)) {
      out.push_back(error("datum.args", d.id.v, "datum",
                          who + ": " + std::string(datum_name(d.kind)) + " takes " +
                              std::to_string(datum_arg_count(d.kind)) + " numbers, but has " +
                              std::to_string(d.args.size())));
      continue;
    }
    bool finite = true;
    for (const Scalar& s : d.args) {
      finite = finite && std::isfinite(graph.value(s));  // a parameter that is not there is NaN
    }
    if (!finite) {
      out.push_back(error("datum.args", d.id.v, "datum",
                          who + ": one of its numbers is not finite, or is a parameter that "
                                "does not exist"));
      continue;
    }
    // A direction must have a length: an axis, a normal, the three axes of a frame.
    // The numbers are finite here, so it has one when a number of the three is not zero.
    const auto has_length = [&](std::size_t at) {
      return graph.value(d.args[at]) != 0.0 || graph.value(d.args[at + 1]) != 0.0 ||
             graph.value(d.args[at + 2]) != 0.0;
    };
    bool directed = true;
    for (std::size_t at = 3; at + 2 < d.args.size(); at += 3) {
      directed = directed && has_length(at);
```
*… 8 more lines: [src/graph/feature.cpp:253-340](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:253)*
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Features_8]] - `references` [EXTRACTED]
- [[Features]] - `references` [INFERRED]
- [[Graph]] - `references` [EXTRACTED]
- [[apply()]] - `calls` [INFERRED]
- [[datum_arg_count()]] - `calls` [EXTRACTED]
- [[datum_name()]] - `calls` [EXTRACTED]
- [[error()_1]] - `calls` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[kind_rule()]] - `calls` [EXTRACTED]
- [[relation_name()]] - `calls` [EXTRACTED]
- [[vector_128]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers