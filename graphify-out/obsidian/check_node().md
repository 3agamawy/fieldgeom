---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# check_node()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:60)

```cpp
// What is wrong with this node taken by itself: its kind, how many inputs and numbers it has,
// and the numbers. Empty when nothing is.
std::vector<Diagnostic> check_node(const Graph& g, const Node& n) {
  std::vector<Diagnostic> out;
  const KindInfo& k = info(n.kind);
  const std::string who = describe(n);
  if (!k.supported) {
    out.push_back(error(n, "graph.unsupported", who + ": this kind of node is not accepted yet",
                        "The shape cannot be built."));
    return out;
  }
  const int inputs = static_cast<int>(n.inputs.size());
  if (inputs < k.min_inputs || (k.max_inputs >= 0 && inputs > k.max_inputs)) {
    const std::string wanted =
        k.max_inputs < 0 ? std::to_string(k.min_inputs) + " or more" : std::to_string(k.min_inputs);
    out.push_back(error(n, "graph.inputs",
                        who + ": takes " + wanted + " input(s), but has " + std::to_string(inputs),
                        "The shape cannot be built."));
  }
  const int args = static_cast<int>(n.args.size());
  const bool args_ok = k.args < 0 ? (args == 3 || args == 12) : args == k.args;
  if (!args_ok) {
    const std::string wanted = k.args < 0 ? "3 or 12" : std::to_string(k.args);
    out.push_back(error(n, "graph.args",
                        who + ": takes " + wanted + " number(s), but has " + std::to_string(args),
                        "The shape cannot be built."));
  }
  for (const Scalar& s : n.args) {
    if (const ParamId* p = std::get_if<ParamId>(&s); p != nullptr && g.find_param(*p) == nullptr) {
      out.push_back(
          error(n, "graph.missing_param",
                who + ": uses parameter #" + std::to_string(p->v) + ", which does not exist",
                "The shape cannot be built."));
    } else if (!std::isfinite(g.value(s))) {
      out.push_back(error(n, "graph.not_finite", who + ": one of its numbers is not finite",
                          "The shape cannot be built."));
    }
  }
  const std::size_t resources = (n.kind == Kind::FaceSet || n.kind == Kind::Sweep) ? 1 : 0;
  if (n.resources.size() != resources) {
    out.push_back(error(n, "graph.resources",
                        who + ": takes " + std::to_string(resources) + " resource(s), but has " +
                            std::to_string(n.resources.size()),
                        "The shape cannot be built."));
  }
  if (n.kind == Kind::Scale && out.empty() && !(g.value(n.args[0]) > 0.0)) {
    out.push_back(error(n, "graph.scale", who + ": the factor must be greater than 0",
                        "The shape cannot be built."));
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-of()]] - `calls` [EXTRACTED]
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Graphcheck_nodes()]] - `calls` [EXTRACTED]
- [[Graphvalidate()]] - `calls` [EXTRACTED]
- [[Node_4]] - `references` [EXTRACTED]
- [[describe()]] - `calls` [EXTRACTED]
- [[error()]] - `calls` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[info()]] - `calls` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149