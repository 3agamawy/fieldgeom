---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 8"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_8
---

# Reader

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader` · in [[reader_impl.h]] · [src/step/reader_impl.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:64)

```cpp
class Reader {
 public:
  Reader(const ExchangeFile& file, io::ImportResult& out, JobContext& job);
  void run();

 private:
  enum class State : std::uint8_t { Unseen, Used, Reported, Ignored };

  struct Context {
    io::Units units;
    double stated = -1.0;  // the stated uncertainty in millimetres. Negative: none
  };

  static constexpr std::uint32_t kNoGroup = 0xFFFFFFFFu;

  struct RepInfo {
    Inst inst = kNoInst;
    std::uint32_t group = 0;
    Inst usage = kNoInst;  // the usage of a product whose placement this representation carries
    std::vector<Inst> solids;
    std::vector<Inst> mapped;
  };
  // Representations that describe one shape: joined by relationships without a transformation,
  // or by being the shape of one product definition.
  struct Group {
    std::vector<std::uint32_t> reps;  // indices into reps_, in file order
    std::vector<Inst> products;       // the product definitions whose shape this is
    std::int32_t part = -1;
    std::int32_t component = -1;  // of its first product, or the one made for it
    bool usage_only = true;       // every representation in it only carries a usage's placement
  };
  // A mapped item: one representation placed inside another.
  struct Mapped {
    Inst item = kNoInst;
    Inst rep = kNoInst;         // the first representation that lists it
    Inst map = kNoInst;         // its REPRESENTATION_MAP
    Inst mapped_rep = kNoInst;  // the representation it places
    Inst origin = kNoInst;
    std::uint32_t parent_group = kNoGroup;
    std::uint32_t child_group = kNoGroup;
    bool done = false;
  };
  struct Usage {
    std::uint32_t parent = 0;  // components
    std::uint32_t child = 0;
    bool valid = false;
    bool placed = false;
  };

  // --- instances and values (reader.cpp) -------------------------------------------------------
  std::uint64_t id(Inst i) const { return file_.instances[i].id; }
  Ent ent(const Record& r) const { return name_ent_[r.type]; }
  Ent principal(Inst i) const { return principal_[i]; }
  bool is(Inst i, Ent e) const;
  const Value* get(Inst i, Attr a) const;
  Inst target(const Value* v) const;
  bool number(const Value* v, double& out) const;
  bool flag(const Value* v, bool& out) const;
  std::string_view text(const Value* v) const;
  std::string_view enum_text(const Value* v) const;
  std::span<const Value> list(const Value* v) const;
  Role role(Inst i, std::string_view* label = nullptr) const;
  // A drawing, a saved view or a set of annotations: it shows shapes and is none itself.
  bool is_view(Inst i) const;

  std::string type_text(Inst i) const;  // "ADVANCED_FACE", or "A+B+C" for several type names
  std::string label(Inst i) const;      // "ADVANCED_FACE #12"
  SourceRef src(Inst i) const;          // for the model: id and a type name in static storage
  void diag(Severity s, std::string_view code, Inst i, std::string message, std::string effect);
  void use(Inst i) {
    if (state_[i] == State::Unseen) state_[i] = State::Used;
  }
  void reported(Inst i) { state_[i] = State::Reported; }

  // Follows the reference in attribute `a` of `from`. When there is none it reports why and
  // returns kNoInst.
  Inst follow(Inst from, Attr a, std::string_view effect);
  // The same for an attribute that may be left out: no report then.
  Inst follow_optional(Inst from, Attr a, std::string_view effect);
  // The same for one element of a list attribute.
```
*… 126 more lines: [src/step/reader_impl.h:64-269](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:64)*
<!-- context:end -->

## Connections
- [[dot-account()]] - `method` [EXTRACTED]
- [[dot-add_occurrence()]] - `method` [EXTRACTED]
- [[dot-adopt()]] - `method` [EXTRACTED]
- [[dot-bound()]] - `method` [EXTRACTED]
- [[dot-build_part()]] - `method` [EXTRACTED]
- [[dot-component_for_group()]] - `method` [EXTRACTED]
- [[dot-component_for_product()]] - `method` [EXTRACTED]
- [[dot-context_of()]] - `method` [EXTRACTED]
- [[dot-curve()]] - `method` [EXTRACTED]
- [[dot-curve_at()]] - `method` [EXTRACTED]
- [[dot-diag()]] - `method` [EXTRACTED]
- [[dot-direction3()]] - `method` [EXTRACTED]
- [[dot-edge()]] - `method` [EXTRACTED]
- [[dot-ent()]] - `method` [EXTRACTED]
- [[dot-enum_text()]] - `method` [EXTRACTED]
- [[dot-face()]] - `method` [EXTRACTED]
- [[dot-flag()_1]] - `method` [EXTRACTED]
- [[dot-follow()]] - `method` [EXTRACTED]
- [[dot-follow_item()]] - `method` [EXTRACTED]
- [[dot-follow_optional()]] - `method` [EXTRACTED]
- [[dot-for_each_ref()]] - `method` [EXTRACTED]
- [[dot-frame()]] - `method` [EXTRACTED]
- [[dot-get()_4]] - `method` [EXTRACTED]
- [[dot-id()_1]] - `method` [EXTRACTED]
- [[dot-is()]] - `method` [EXTRACTED]
- [[dot-is_view()]] - `method` [EXTRACTED]
- [[dot-knots_of()]] - `method` [EXTRACTED]
- [[dot-label()_1]] - `method` [EXTRACTED]
- [[dot-list()_1]] - `method` [EXTRACTED]
- [[dot-loose_solids()]] - `method` [EXTRACTED]
- [[dot-missing_face()]] - `method` [EXTRACTED]
- [[dot-not_a_representation()]] - `method` [EXTRACTED]
- [[dot-number()_1]] - `method` [EXTRACTED]
- [[dot-placeholder_curve()]] - `method` [EXTRACTED]
- [[dot-placeholder_surface()]] - `method` [EXTRACTED]
- [[dot-placement_frame()]] - `method` [EXTRACTED]
- [[dot-placement_from_mapped_item()]] - `method` [EXTRACTED]
- [[dot-placement_from_relationship()]] - `method` [EXTRACTED]
- [[dot-point3()]] - `method` [EXTRACTED]
- [[dot-principal()]] - `method` [EXTRACTED]
- [[dot-product_name()]] - `method` [EXTRACTED]
- [[dot-read_header()]] - `method` [EXTRACTED]
- [[dot-read_structure()]] - `method` [EXTRACTED]
- [[dot-remember()]] - `method` [EXTRACTED]
- [[dot-remove_cycles()]] - `method` [EXTRACTED]
- [[dot-rep_has_item()]] - `method` [EXTRACTED]
- [[dot-reported()]] - `method` [EXTRACTED]
- [[dot-resolve_mapped()]] - `method` [EXTRACTED]
- [[dot-resolve_usage()]] - `method` [EXTRACTED]
- [[dot-role()]] - `method` [EXTRACTED]
- [[dot-run()_2]] - `method` [EXTRACTED]
- [[dot-scan_items()]] - `method` [EXTRACTED]
- [[dot-set_range()]] - `method` [EXTRACTED]
- [[dot-shell()]] - `method` [EXTRACTED]
- [[dot-solid()]] - `method` [EXTRACTED]
- [[dot-spline()]] - `method` [EXTRACTED]
- [[dot-src()]] - `method` [EXTRACTED]
- [[dot-stopped()]] - `method` [EXTRACTED]
- [[dot-surface()_2]] - `method` [EXTRACTED]
- [[dot-surface_box()]] - `method` [EXTRACTED]
- [[dot-swept()]] - `method` [EXTRACTED]
- [[dot-target()]] - `method` [EXTRACTED]
- [[dot-text()_1]] - `method` [EXTRACTED]
- [[dot-type_text()]] - `method` [EXTRACTED]
- [[dot-unit_factor()]] - `method` [EXTRACTED]
- [[dot-unusable()]] - `method` [EXTRACTED]
- [[dot-use()_7]] - `method` [EXTRACTED]
- [[dot-vertex()]] - `method` [EXTRACTED]
- [[Attrs]] - `references` [EXTRACTED]
- [[Context_2]] - `contains` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Ent]] - `references` [EXTRACTED]
- [[ExchangeFile]] - `references` [EXTRACTED]
- [[Group]] - `contains` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `implements` [INFERRED]
- [[Mapped]] - `defines` [EXTRACTED]
- [[Part_23]] - `references` [EXTRACTED]
- [[Placement_1]] - `contains` [EXTRACTED]
- [[R3 a saved view (draughting model) places nothing]] - `rationale_for` [INFERRED]
- [[Readeradd_occurrence()]] - `method` [EXTRACTED]
- [[Readeradopt()]] - `method` [EXTRACTED]
- [[Readerbound()]] - `method` [EXTRACTED]
- [[Readerbuild_part()]] - `method` [EXTRACTED]
- [[Readercomponent_for_group()]] - `method` [EXTRACTED]
- [[Readercomponent_for_product()]] - `method` [EXTRACTED]
- [[Readercontext_of()]] - `method` [EXTRACTED]
- [[Readercurve()]] - `method` [EXTRACTED]
- [[Readercurve_at()]] - `method` [EXTRACTED]
- [[Readerdiag()]] - `method` [EXTRACTED]
- [[Readerdirection3()]] - `method` [EXTRACTED]
- [[Readeredge()]] - `method` [EXTRACTED]
- [[Readerenum_text()]] - `method` [EXTRACTED]
- [[Readerface()]] - `method` [EXTRACTED]
- [[Readerflag()]] - `method` [EXTRACTED]
- [[Readerfollow()]] - `method` [EXTRACTED]
- [[Readerfollow_item()]] - `method` [EXTRACTED]
- [[Readerfollow_optional()]] - `method` [EXTRACTED]
- [[Readerframe()]] - `method` [EXTRACTED]
- [[Readerget()]] - `method` [EXTRACTED]
- [[Readeris()]] - `method` [EXTRACTED]
- [[Readeris_view()]] - `method` [EXTRACTED]
- [[Readerknots_of()]] - `method` [EXTRACTED]
- [[Readerlabel()]] - `method` [EXTRACTED]
- [[Readerlist()]] - `method` [EXTRACTED]
- [[Readerloose_solids()]] - `method` [EXTRACTED]
- [[Readermissing_face()]] - `method` [EXTRACTED]
- [[Readernot_a_representation()]] - `method` [EXTRACTED]
- [[Readernumber()]] - `method` [EXTRACTED]
- [[Readerplaceholder_curve()]] - `method` [EXTRACTED]
- [[Readerplaceholder_surface()]] - `method` [EXTRACTED]
- [[Readerplacement_frame()]] - `method` [EXTRACTED]
- [[Readerplacement_from_mapped_item()]] - `method` [EXTRACTED]
- [[Readerplacement_from_relationship()]] - `method` [EXTRACTED]
- [[Readerpoint3()]] - `method` [EXTRACTED]
- [[Readerproduct_name()]] - `method` [EXTRACTED]
- [[Readerremove_cycles()]] - `method` [EXTRACTED]
- [[Readerrep_has_item()]] - `method` [EXTRACTED]
- [[Readerresolve_mapped()]] - `method` [EXTRACTED]
- [[Readerresolve_usage()]] - `method` [EXTRACTED]
- [[Readerrole()]] - `method` [EXTRACTED]
- [[Readerscan_items()]] - `method` [EXTRACTED]
- [[Readerset_range()]] - `method` [EXTRACTED]
- [[Readershell()]] - `method` [EXTRACTED]
- [[Readersolid()]] - `method` [EXTRACTED]
- [[Readerspline()]] - `method` [EXTRACTED]
- [[Readersrc()]] - `method` [EXTRACTED]
- [[Readersurface()]] - `method` [EXTRACTED]
- [[Readersurface_box()]] - `method` [EXTRACTED]
- [[Readerswept()]] - `method` [EXTRACTED]
- [[Readertarget()]] - `method` [EXTRACTED]
- [[Readertext()]] - `method` [EXTRACTED]
- [[Readertype_text()]] - `method` [EXTRACTED]
- [[Readerunit_factor()]] - `method` [EXTRACTED]
- [[Readerunusable()]] - `method` [EXTRACTED]
- [[Readervertex()]] - `method` [EXTRACTED]
- [[RepInfo]] - `contains` [EXTRACTED]
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - `rationale_for` [INFERRED]
- [[Schema]] - `references` [EXTRACTED]
- [[State_4]] - `defines` [EXTRACTED]
- [[Usage]] - `contains` [EXTRACTED]
- [[built_]] - `method` [EXTRACTED]
- [[built_as_]] - `defines` [EXTRACTED]
- [[built_stamp_]] - `defines` [EXTRACTED]
- [[cancelled_]] - `defines` [EXTRACTED]
- [[component_group_]] - `defines` [EXTRACTED]
- [[component_of_product_]] - `defines` [EXTRACTED]
- [[contexts_]] - `defines` [EXTRACTED]
- [[ctx_]] - `defines` [EXTRACTED]
- [[group_of_product_]] - `defines` [EXTRACTED]
- [[groups_]] - `defines` [EXTRACTED]
- [[kNoGroup]] - `defines` [EXTRACTED]
- [[limit_reported_]] - `defines` [EXTRACTED]
- [[mapped_index_]] - `defines` [EXTRACTED]
- [[name_ent_]] - `defines` [EXTRACTED]
- [[no_context_]] - `defines` [EXTRACTED]
- [[part_]] - `defines` [EXTRACTED]
- [[reader_impl.h]] - `contains` [EXTRACTED]
- [[rep_index_]] - `defines` [EXTRACTED]
- [[rep_items_]] - `defines` [EXTRACTED]
- [[reps_]] - `defines` [EXTRACTED]
- [[solids_read_]] - `defines` [EXTRACTED]
- [[stamp_]] - `defines` [EXTRACTED]
- [[uint32_t_94]] - `references` [EXTRACTED]
- [[uint64_t_69]] - `references` [EXTRACTED]
- [[unordered_map_6]] - `references` [EXTRACTED]
- [[unordered_map_7]] - `references` [EXTRACTED]
- [[unordered_set]] - `references` [EXTRACTED]
- [[usage_of_mapped_]] - `defines` [EXTRACTED]
- [[usages_]] - `defines` [EXTRACTED]
- [[vector_132]] - `references` [EXTRACTED]
- [[without_context_]] - `defines` [EXTRACTED]
- [[work_]] - `defines` [EXTRACTED]
- [[work_limit_]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_8