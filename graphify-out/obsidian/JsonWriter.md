---
source_file: "include/fieldgeom/core/json.h"
type: "code"
community: "Community 19"
location: "L16"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_19
---

# JsonWriter

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::JsonWriter` · in [[json.h]] · [include/fieldgeom/core/json.h:16](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/json.h:16)

```cpp
class JsonWriter {
 public:
  // A container that is opened `on_one_line` stays on one line with everything inside it.
  JsonWriter& begin_object(bool on_one_line = false);
  JsonWriter& end_object();
  JsonWriter& begin_array(bool on_one_line = false);
  JsonWriter& end_array();
  // Inside an object: the name of the value that follows.
  JsonWriter& key(std::string_view name);

  JsonWriter& text(std::string_view value);
  JsonWriter& number(double value);  // null when it is not finite
  // Like number, and minus zero keeps its sign ("-0"): for data that must read back bit for bit.
  JsonWriter& exact(double value);
  // A number of which only the precision of a 32-bit float is kept: for data that is drawn.
  JsonWriter& single(double value);
  JsonWriter& integer(std::int64_t value);
  JsonWriter& count(std::uint64_t value);
  JsonWriter& flag(bool value);
  JsonWriter& null();

  // What was written, with a newline at its end. The writer is empty afterwards.
  std::string take();

 private:
  struct Level {
    bool one_line = false;
    bool empty = true;
  };
  void before_value();
  void separate();
  void close(char bracket);

  std::string out_;
  std::vector<Level> levels_;
  bool after_key_ = false;
};
```
<!-- context:end -->

## Connections
- [[dot-Pack()]] - `references` [INFERRED]
- [[dot-add()_19]] - `references` [INFERRED]
- [[dot-before_value()]] - `method` [EXTRACTED]
- [[dot-begin_array()]] - `method` [EXTRACTED]
- [[dot-begin_object()]] - `method` [EXTRACTED]
- [[dot-close()]] - `method` [EXTRACTED]
- [[dot-count()_1]] - `method` [EXTRACTED]
- [[dot-curvature()]] - `references` [INFERRED]
- [[dot-document()_1]] - `references` [INFERRED]
- [[dot-end_array()]] - `method` [EXTRACTED]
- [[dot-end_object()]] - `method` [EXTRACTED]
- [[dot-exact()]] - `method` [EXTRACTED]
- [[dot-face()_6]] - `references` [INFERRED]
- [[dot-fingerprint()]] - `references` [INFERRED]
- [[dot-flag()]] - `method` [EXTRACTED]
- [[dot-integer()]] - `method` [EXTRACTED]
- [[dot-key()]] - `method` [EXTRACTED]
- [[dot-null()]] - `method` [EXTRACTED]
- [[dot-number()]] - `method` [EXTRACTED]
- [[dot-patches()_2]] - `references` [INFERRED]
- [[dot-pick()]] - `references` [INFERRED]
- [[dot-probe()_4]] - `references` [INFERRED]
- [[dot-probe()_3]] - `references` [INFERRED]
- [[dot-record()]] - `references` [INFERRED]
- [[dot-separate()]] - `method` [EXTRACTED]
- [[dot-single()]] - `method` [EXTRACTED]
- [[dot-state()_2]] - `references` [INFERRED]
- [[dot-stepped()]] - `references` [INFERRED]
- [[dot-take()]] - `method` [EXTRACTED]
- [[dot-take()_7]] - `references` [INFERRED]
- [[dot-text()]] - `method` [EXTRACTED]
- [[Documentround_features_json()]] - `references` [INFERRED]
- [[Documentwrite_round_features()]] - `references` [EXTRACTED]
- [[JsonWriterbefore_value()]] - `method` [EXTRACTED]
- [[JsonWriterbegin_array()]] - `method` [EXTRACTED]
- [[JsonWriterbegin_object()]] - `method` [EXTRACTED]
- [[JsonWriterclose()]] - `method` [EXTRACTED]
- [[JsonWritercount()]] - `method` [EXTRACTED]
- [[JsonWriterend_array()]] - `method` [EXTRACTED]
- [[JsonWriterend_object()]] - `method` [EXTRACTED]
- [[JsonWriterexact()]] - `method` [EXTRACTED]
- [[JsonWriterflag()]] - `method` [EXTRACTED]
- [[JsonWriterinteger()]] - `method` [EXTRACTED]
- [[JsonWriterkey()]] - `method` [EXTRACTED]
- [[JsonWriternull()]] - `method` [EXTRACTED]
- [[JsonWriternumber()]] - `method` [EXTRACTED]
- [[JsonWriterseparate()]] - `method` [EXTRACTED]
- [[JsonWritersingle()]] - `method` [EXTRACTED]
- [[JsonWritertake()]] - `method` [EXTRACTED]
- [[JsonWritertext()]] - `method` [EXTRACTED]
- [[Level_1]] - `contains` [EXTRACTED]
- [[Pack]] - `references` [EXTRACTED]
- [[TEST()_30]] - `references` [INFERRED]
- [[after_key_]] - `defines` [EXTRACTED]
- [[axis_json()]] - `references` [EXTRACTED]
- [[box()_3]] - `references` [EXTRACTED]
- [[design_face_json()]] - `references` [EXTRACTED]
- [[dfm()_1]] - `references` [INFERRED]
- [[dfm_pack()]] - `references` [INFERRED]
- [[direct_pack()]] - `references` [INFERRED]
- [[edge_json()]] - `references` [EXTRACTED]
- [[edges_by_kind()]] - `references` [EXTRACTED]
- [[face_json()]] - `references` [EXTRACTED]
- [[faces_by_kind()]] - `references` [EXTRACTED]
- [[feature_json()]] - `references` [EXTRACTED]
- [[fg_scene_about()]] - `references` [INFERRED]
- [[gpu_json()]] - `references` [EXTRACTED]
- [[json.h]] - `contains` [EXTRACTED]
- [[json_number()]] - `references` [INFERRED]
- [[levels_]] - `defines` [EXTRACTED]
- [[map_pack()]] - `references` [INFERRED]
- [[matrix()]] - `references` [EXTRACTED]
- [[mesh()]] - `references` [INFERRED]
- [[out__1]] - `defines` [EXTRACTED]
- [[patch_json()]] - `references` [EXTRACTED]
- [[patch_json()_1]] - `references` [EXTRACTED]
- [[probe()_1]] - `references` [INFERRED]
- [[put()_5]] - `references` [EXTRACTED]
- [[put()_4]] - `references` [EXTRACTED]
- [[put()_1]] - `references` [EXTRACTED]
- [[put()_6]] - `references` [EXTRACTED]
- [[put_index()]] - `references` [EXTRACTED]
- [[report_json()]] - `references` [INFERRED]
- [[sample_json()]] - `references` [EXTRACTED]
- [[simulate()_1]] - `references` [INFERRED]
- [[sizes_json()]] - `references` [EXTRACTED]
- [[slice_pack()]] - `references` [INFERRED]
- [[source()]] - `references` [EXTRACTED]
- [[string_46]] - `references` [EXTRACTED]
- [[surface_json()]] - `references` [EXTRACTED]
- [[surface_pack()]] - `references` [INFERRED]
- [[to_json()_1]] - `references` [INFERRED]
- [[vec()_1]] - `references` [EXTRACTED]
- [[vector_47]] - `references` [EXTRACTED]
- [[vector()]] - `references` [EXTRACTED]
- [[vector()_1]] - `references` [EXTRACTED]
- [[view_json()]] - `references` [INFERRED]
- [[view_model_json()]] - `references` [INFERRED]
- [[view_slices_json()]] - `references` [INFERRED]
- [[witness_pack()]] - `references` [INFERRED]
- [[write_assembly()_1]] - `references` [EXTRACTED]
- [[write_census()]] - `references` [EXTRACTED]
- [[write_diagnostics()]] - `references` [EXTRACTED]
- [[write_file()]] - `references` [EXTRACTED]
- [[write_json()_2]] - `references` [EXTRACTED]
- [[write_json()_1]] - `references` [EXTRACTED]
- [[write_json()]] - `references` [EXTRACTED]
- [[write_json()_3]] - `references` [INFERRED]
- [[write_members()]] - `references` [EXTRACTED]
- [[write_parts()_1]] - `references` [EXTRACTED]
- [[write_shell()]] - `references` [EXTRACTED]
- [[write_summary()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_19