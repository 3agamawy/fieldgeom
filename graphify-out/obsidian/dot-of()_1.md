---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L214"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:214](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:214)

```cpp
  Status of(const Feature& f) {
    const Graph& g = shape_.graph;
    Status s;
    s.feature = f.id;
    s.state = State::Ok;
    for (const FaceName& name : f.faces) {
      FaceCheck c;
      c.name = name;
      c.expect = graph::expect_of(f.kind, name.role);
      s.faces.push_back(std::move(c));
    }

    // What the graph alone shows: a maker that is gone, or that is switched off.
    for (const NodeId maker : f.makers) {
      if (g.find(maker) == nullptr) {
        note(s, State::Missing, "its maker was deleted", "node #" + std::to_string(maker.v),
             "Declare the feature on the nodes that replace it, or remove the feature.");
      }
    }
    for (const FaceName& name : f.faces) {
      if (g.find(name.origin.node) == nullptr) {
        note(s, State::Missing, "the node of its face " + face_text(name) + " was deleted",
             "node #" + std::to_string(name.origin.node.v),
             "Name the face that replaces it, or remove the name.");
      }
    }
    if (f.suppressed) {
      note(s, State::Waiting, "the feature is suppressed", "the feature itself", "Unsuppress it.");
    }
    for (const NodeId maker : f.makers) {
      const graph::Node* n = g.find(maker);
      if (n != nullptr && n->suppressed) {
        note(s, State::Waiting, "its maker is suppressed", node_text(g, maker),
             "Unsuppress the node.");
      }
    }
    if (rank(s.state) >= rank(State::Waiting)) {
      return s;
    }

    if (program_ == nullptr) {
      note(s, State::NotChecked, "the shape has no field, so its faces cannot be looked at",
           "the shape", "Repair what stops the shape from being built.");
      return s;
    }
    for (const NodeId maker : f.makers) {
      bool part_of_it = false;
      for (const std::uint64_t under : nodes_under(g, maker)) {
        part_of_it = part_of_it || leaves_.contains(under);
      }
      if (!part_of_it) {
        note(s, State::Broken, "its maker is not part of the shape", node_text(g, maker),
             "Build the shape from this node again, or declare the feature on other nodes.");
      }
    }
    for (FaceCheck& c : s.faces) {
      face(c, s);
    }

    // What its kind asks for beyond the faces it names.
    if (const graph::KindRule* rule = graph::kind_rule(f.kind)) {
      for (const graph::RoleRule& r : rule->roles) {
        const bool named = std::any_of(f.faces.begin(), f.faces.end(),
                                       [&](const FaceName& n) { return n.role == r.role; });
        if (r.required && !named) {
          note(s, State::NotChecked,
               "it names no \"" + std::string(r.role) + "\" (" + std::string(r.meaning) +
                   "), so that part of it cannot be checked",
               "the feature itself", "Name the face.");
        }
      }
      if (rule->needs_source) {
        const bool has_source = std::any_of(
            f.relations.begin(), f.relations.end(),
            [](const graph::Relation& r) { return r.kind == graph::RelationKind::PatternOf; });
        if (!has_source) {
          note(s, State::NotChecked, "it does not say which feature it is a copy of",
               "the feature itself", "Add a pattern_of relation to the feature it repeats.");
        }
      }
```
*… 3 more lines: [src/feature/check.cpp:214-296](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:214)*
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[Checker]] - `method` [EXTRACTED]
- [[Feature]] - `references` [EXTRACTED]
- [[Status_5]] - `references` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[face_text()_1]] - `calls` [EXTRACTED]
- [[node_text()_1]] - `calls` [EXTRACTED]
- [[nodes_under()]] - `calls` [EXTRACTED]
- [[note()]] - `calls` [EXTRACTED]
- [[rank()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds