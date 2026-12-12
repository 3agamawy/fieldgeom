---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 35"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# Graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:109](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:109)

```cpp
class Graph {
 public:
  // Adds a node and returns its new id. Nothing is checked here: see validate.
  NodeId add(Kind kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
             std::string_view name = {});
  NodeId add(Kind kind, std::initializer_list<NodeId> inputs, std::initializer_list<Scalar> args,
             std::string_view name = {});
  // An imported solid. `exact` records what the importer found: every face is of a kind the kernel
  // evaluates exactly and the shell is closed and consistent.
  NodeId add_face_set(const ResourceId& solid, bool exact, std::string_view name = {});
  // The solid that a tool sweeps along its moves (fieldgeom/sweep/sweep.h), named by its hash.
  NodeId add_sweep(const ResourceId& swept, std::string_view name = {});
  ParamId add_param(std::string_view name, double value);

  // Edits. Each returns the edited graph; this one is unchanged. An id that does not exist gives
  // back an equal graph.
  Graph with_param(ParamId id, double value) const;
  Graph with_node(const Node& node) const;  // replaces the node that has node.id
  // Without the node, and without every mention of it as an input. Its id is not given out again.
  Graph without_node(NodeId id) const;

  // A graph from stored nodes and parameters, with the ids they were stored with
  // (graph/shape.h). False, with `out` untouched, unless the ids are above 0 and increasing and
  // the two next ids are above every id in use.
  static bool restore(std::vector<Node> nodes, std::vector<Param> params, std::uint64_t next_node,
                      std::uint64_t next_param, Graph& out);
  // The ids the next node and the next parameter will get.
  std::uint64_t next_node_id() const { return next_node_; }
  std::uint64_t next_param_id() const { return next_param_; }

  const Node* find(NodeId id) const;  // null when there is no such node
  const Param* find_param(ParamId id) const;
  std::span<const Node> nodes() const { return nodes_; }     // in id order
  std::span<const Param> params() const { return params_; }  // in id order

  // The number a scalar stands for now. NaN for a parameter that does not exist.
  double value(const Scalar& s) const;
  // The node's inputs without the suppressed ones.
  std::vector<NodeId> active_inputs(const Node& node) const;

  // What the field under `id` promises, by the rules of docs/ARCHITECTURE.md, section 3.2.
  // Unknown on both sides for a node that validate rejects.
  DistanceClass classify(NodeId id) const;
  // Everything wrong with the graph under `root`. Empty when it can be compiled. Sizes of
  // primitives and imported data are checked later, by compile, which knows them.
  std::vector<Diagnostic> validate(NodeId root) const;
  // What is wrong with each node taken by itself, also one that no shape uses: its kind, how many
  // inputs and numbers it has, and the numbers. Empty when nothing is. The reader of a shape file
  // asks this, so that a file is never half understood.
  std::vector<Diagnostic> check_nodes() const;

  friend bool operator==(const Graph&, const Graph&) = default;

 private:
  std::vector<Node> nodes_;
  std::vector<Param> params_;
  std::uint64_t next_node_ = 1;
  std::uint64_t next_param_ = 1;
};
```
<!-- context:end -->

## Connections
- [[dot-Classifier()]] - `references` [EXTRACTED]
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[dot-active_inputs()]] - `method` [EXTRACTED]
- [[dot-add()_3]] - `method` [EXTRACTED]
- [[dot-add_face_set()]] - `method` [EXTRACTED]
- [[dot-add_param()]] - `method` [EXTRACTED]
- [[dot-add_sweep()]] - `method` [EXTRACTED]
- [[dot-check_nodes()]] - `method` [EXTRACTED]
- [[dot-classify()]] - `method` [EXTRACTED]
- [[dot-find()_2]] - `method` [EXTRACTED]
- [[dot-find_param()]] - `method` [EXTRACTED]
- [[dot-next_node_id()]] - `method` [EXTRACTED]
- [[dot-next_param_id()]] - `method` [EXTRACTED]
- [[dot-nodes()]] - `method` [EXTRACTED]
- [[dot-params()]] - `method` [EXTRACTED]
- [[dot-read()_2]] - `references` [INFERRED]
- [[dot-restore()]] - `method` [EXTRACTED]
- [[dot-validate()]] - `method` [EXTRACTED]
- [[dot-value()]] - `method` [EXTRACTED]
- [[dot-with_node()]] - `method` [EXTRACTED]
- [[dot-with_param()]] - `method` [EXTRACTED]
- [[dot-without_node()]] - `method` [EXTRACTED]
- [[Block]] - `references` [EXTRACTED]
- [[Builder_3]] - `references` [EXTRACTED]
- [[Classifier]] - `references` [EXTRACTED]
- [[Design]] - `references` [EXTRACTED]
- [[Design_1]] - `references` [EXTRACTED]
- [[Graphactive_inputs()]] - `method` [EXTRACTED]
- [[Graphadd()]] - `method` [EXTRACTED]
- [[Graphadd_face_set()]] - `method` [EXTRACTED]
- [[Graphadd_param()]] - `method` [EXTRACTED]
- [[Graphadd_sweep()]] - `method` [EXTRACTED]
- [[Graphcheck_nodes()]] - `method` [EXTRACTED]
- [[Graphclassify()]] - `method` [EXTRACTED]
- [[Graphfind()]] - `method` [EXTRACTED]
- [[Graphfind_param()]] - `method` [EXTRACTED]
- [[Graphrestore()]] - `method` [EXTRACTED]
- [[Graphvalidate()]] - `method` [EXTRACTED]
- [[Graphvalue()]] - `method` [EXTRACTED]
- [[Graphwith_node()]] - `method` [EXTRACTED]
- [[Graphwith_param()]] - `method` [EXTRACTED]
- [[Graphwithout_node()]] - `method` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Node]] - `references` [EXTRACTED]
- [[Param]] - `references` [EXTRACTED]
- [[Part_8]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Scene_1]] - `references` [EXTRACTED]
- [[Shape]] - `references` [EXTRACTED]
- [[Stock]] - `references` [EXTRACTED]
- [[StockStock()]] - `references` [EXTRACTED]
- [[Stockprogram()]] - `references` [INFERRED]
- [[TEST()_35]] - `references` [EXTRACTED]
- [[TEST()_21]] - `references` [INFERRED]
- [[Twin]] - `references` [EXTRACTED]
- [[apply()]] - `references` [INFERRED]
- [[as_design()]] - `references` [INFERRED]
- [[block_with_hole()]] - `references` [INFERRED]
- [[block_with_hole()_2]] - `references` [INFERRED]
- [[box()_1]] - `references` [EXTRACTED]
- [[box()_2]] - `references` [EXTRACTED]
- [[box_between()]] - `references` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[changes_sign_near()]] - `references` [EXTRACTED]
- [[check_identity()]] - `references` [EXTRACTED]
- [[check_node()]] - `references` [EXTRACTED]
- [[codes()_1]] - `references` [EXTRACTED]
- [[collect()]] - `references` [EXTRACTED]
- [[combine()]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[cone()]] - `references` [EXTRACTED]
- [[count_references()]] - `references` [EXTRACTED]
- [[cube()]] - `references` [EXTRACTED]
- [[cusp()]] - `references` [INFERRED]
- [[cylinder()]] - `references` [EXTRACTED]
- [[cylinder_at()]] - `references` [EXTRACTED]
- [[design_face_json()]] - `references` [INFERRED]
- [[face_text()_1]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `references` [EXTRACTED]
- [[frame_of()_1]] - `references` [EXTRACTED]
- [[frame_of()]] - `references` [EXTRACTED]
- [[graph.h]] - `contains` [EXTRACTED]
- [[half_space()]] - `references` [EXTRACTED]
- [[has_kind()]] - `references` [EXTRACTED]
- [[kernel_sizes()]] - `references` [EXTRACTED]
- [[leaf()]] - `references` [EXTRACTED]
- [[loaded()_2]] - `references` [EXTRACTED]
- [[made()_1]] - `references` [EXTRACTED]
- [[made()]] - `references` [EXTRACTED]
- [[made()_2]] - `references` [EXTRACTED]
- [[made()_3]] - `references` [EXTRACTED]
- [[made()_4]] - `references` [EXTRACTED]
- [[moved()_2]] - `references` [EXTRACTED]
- [[name()]] - `references` [INFERRED]
- [[next_node_]] - `defines` [EXTRACTED]
- [[next_param_]] - `defines` [EXTRACTED]
- [[node_text()_1]] - `references` [EXTRACTED]
- [[node_text()]] - `references` [EXTRACTED]
- [[nodes_under()]] - `references` [EXTRACTED]
- [[one_of_everything()]] - `references` [INFERRED]
- [[owner_of()]] - `references` [EXTRACTED]
- [[part_twin()]] - `references` [EXTRACTED]
- [[patch_json()]] - `references` [INFERRED]
- [[place()_1]] - `references` [EXTRACTED]
- [[placed()]] - `references` [EXTRACTED]
- [[placed()_4]] - `references` [EXTRACTED]
- [[placed()_3]] - `references` [EXTRACTED]
- [[placed_primitives()]] - `references` [EXTRACTED]
- [[placed_shape()]] - `references` [INFERRED]
- [[plain_field()]] - `references` [EXTRACTED]
- [[plan_edit()]] - `references` [INFERRED]
- [[random_design()]] - `references` [EXTRACTED]
- [[random_part()]] - `references` [EXTRACTED]
- [[random_tree()]] - `references` [EXTRACTED]
- [[reaches()]] - `references` [EXTRACTED]
- [[resolve()]] - `references` [EXTRACTED]
- [[shape()]] - `references` [INFERRED]
- [[sides()]] - `references` [EXTRACTED]
- [[sizes_json()]] - `references` [INFERRED]
- [[sphere()]] - `references` [EXTRACTED]
- [[surface_cloud()]] - `references` [EXTRACTED]
- [[uint64_t_46]] - `references` [EXTRACTED]
- [[validate()]] - `references` [EXTRACTED]
- [[vector_3]] - `references` [EXTRACTED]
- [[write_json()_3]] - `references` [INFERRED]
- [[write_text()_2]] - `references` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_35