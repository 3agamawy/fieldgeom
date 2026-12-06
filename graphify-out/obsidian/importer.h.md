---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "B-rep Topology Types"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# importer.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/io/importer.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h) · 150 lines

Recent commits:

- 2026-12-03 · `936aa5bd` · P1: exact boxes along arcs, saved views are not placements, census kinds
- 2026-12-03 · `db82070d` · P1 (in progress): STEP reader, B-rep checks and importer interface

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The importer interface and what an import returns. STEP is the first importer. The engine and
// every client see only this file: nothing here is specific to one file format.
//
// An importer never fails silently. Whatever it cannot use ends up in the diagnostics, and the
// census accounts for every instance of the file: used, ignored by a stated rule, or reported.
```

> [!abstract]- Full source (150 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The importer interface and what an import returns. STEP is the first importer. The engine and
> // every client see only this file: nothing here is specific to one file format.
> //
> // An importer never fails silently. Whatever it cannot use ends up in the diagnostics, and the
> // census accounts for every instance of the file: used, ignored by a stated rule, or reported.
> #pragma once
>
> #include <cstddef>
> #include <cstdint>
> #include <functional>
> #include <string>
> #include <string_view>
> #include <vector>
>
> #include "fieldgeom/brep/check.h"
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/core/diagnostic.h"
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/io/source.h"
>
> namespace fg::io {
>
> // The units a part was written in. Everything in an ImportResult is already converted.
> struct Units {
>   double length_to_mm = 1.0;  // one length unit of the file, in millimetres
>   double angle_to_rad = 1.0;  // one angle unit of the file, in radians
>   std::string length_name = "millimetre";
>   std::string angle_name = "radian";
>   bool stated = false;  // false: the file states no units. Millimetres and radians were assumed
> };
>
> struct Part {
>   std::string name;   // the product's name. Empty when the file names none
>   brep::Model model;  // millimetres, in the part's own frame
>   Units units;
>   double stated_tolerance = -1.0;  // millimetres. Negative: the file states none
>   brep::ModelCheck check;          // topology and measured tolerance of each solid
>   SourceRef source;                // the representation that holds the solids
> };
>
> // One use of a component inside another.
> struct Occurrence {
>   std::uint32_t component = 0;  // index into Assembly::components
>   Transform to_parent;          // component coordinates to parent coordinates, millimetres
>   std::string name;
>   SourceRef source;
> };
>
> // A product, or a shape that is placed somewhere without being a product.
> struct Component {
>   std::string name;
>   std::int32_t part = -1;  // index into ImportResult::parts. -1: it has no solid of its own
>   std::vector<Occurrence> children;
>   SourceRef source;
> };
>
> // The assembly structure as the file gives it: a graph in which a component that is used many
> // times appears once. It has no cycles. A file can make the expanded tree far larger than
> // itself, so the tree is never stored: visit() walks it.
> struct Assembly {
>   std::vector<Component> components;
>   std::vector<std::uint32_t> roots;  // the components nothing else uses
> };
>
> // One node of the expanded tree. `path` holds the occurrences from the root down to the node and
> // is empty for a root itself.
> struct Placed {
>   std::uint32_t component = 0;
>   Transform to_root;
>   std::vector<const Occurrence*> path;
> };
> // Calls `fn` for every node of the expanded tree, parents before children, until `max_nodes`
> // nodes were visited. Returns false when it stopped at that limit.
> bool visit(const Assembly& assembly, std::uint64_t max_nodes,
>            const std::function<void(const Placed&)>& fn);
>
> enum class Treatment : std::uint8_t { Read, Ignored, Deferred, Unsupported, Unknown };
> const char* to_string(Treatment t) noexcept;
>
> // One line of the census: a type of the file and what became of its instances.
> struct CensusEntry {
>   std::string type;  // for an instance written with several type names: the names joined by '+'
>   Treatment treatment = Treatment::Unknown;  // what the importer does with this type as a rule
>   std::string kind;  // what the type is, in a few words: "tessellated geometry". May be empty
>   std::uint64_t count = 0;
>   std::uint64_t used = 0;      // read into the result
>   std::uint64_t ignored = 0;   // left out by a stated rule
>   std::uint64_t reported = 0;  // could not be used: covered by a diagnostic
> };
>
> struct FileInfo {
>   std::string name;  // without directories
>   std::string format;
>   std::uint64_t bytes = 0;
>   std::uint32_t lines = 0;
>   std::vector<std::string> schemas;  // as the file states them
>   std::string application_protocol;  // "AP203", "AP214", "AP242", or empty when not recognized
>   std::string originating_system;    // as stated by the file, like the two below
>   std::string preprocessor;
>   std::string time_stamp;
>   bool complete = false;  // the end of the file was reached in good order
> };
>
> // instances == used + ignored + reported, always.
> struct Accounting {
>   std::uint64_t instances = 0;
>   std::uint64_t used = 0;
>   std::uint64_t ignored = 0;
>   std::uint64_t reported = 0;
> };
>
> struct ImportResult {
>   FileInfo file;
>   std::vector<Part> parts;
>   Assembly assembly;
>   std::vector<CensusEntry> census;  // sorted by type
>   Accounting accounting;
>   Diagnostics diagnostics;
>   bool cancelled = false;  // the job was cancelled: the result is incomplete and must not be used
> };
>
> struct ImportOptions {
>   std::uint64_t max_bytes = std::uint64_t{2} << 30;  // a larger file is refused
> };
>
> struct ImporterInfo {
>   std::string name;                     // "STEP"
>   std::vector<std::string> extensions;  // lower case, without the dot
>   std::string version;
> };
>
> struct Probe {
>   bool recognized = false;
>   std::string detail;  // for a recognized file: what it says it is
> };
>
> class Importer {
>  public:
>   virtual ~Importer() = default;
>   virtual ImporterInfo info() const = 0;
>   // Cheap: looks at the beginning of the source only.
>   virtual Probe probe(ByteSource& source) const = 0;
>   virtual ImportResult import(ByteSource& source, const ImportOptions& options,
>                               JobContext& job) const = 0;
> };
>
> }  // namespace fg::io
> ```
<!-- context:end -->

## Connections
- [[Accounting]] - `contains` [EXTRACTED]
- [[Assembly]] - `contains` [EXTRACTED]
- [[CensusEntry]] - `contains` [EXTRACTED]
- [[Component]] - `contains` [EXTRACTED]
- [[FileInfo]] - `contains` [EXTRACTED]
- [[ImportOptions]] - `contains` [EXTRACTED]
- [[ImportResult]] - `contains` [EXTRACTED]
- [[Importer]] - `contains` [EXTRACTED]
- [[ImporterInfo]] - `contains` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `implements` [INFERRED]
- [[Occurrence]] - `contains` [EXTRACTED]
- [[Part]] - `contains` [EXTRACTED]
- [[Placed]] - `contains` [EXTRACTED]
- [[Probe]] - `contains` [EXTRACTED]
- [[Treatment]] - `contains` [EXTRACTED]
- [[Units]] - `contains` [EXTRACTED]
- [[brepcheck.h]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[brep_support.h]] - `imports` [EXTRACTED]
- [[cstddef]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[diagnostic.h]] - `imports` [EXTRACTED]
- [[engine.h]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[importer.cpp]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[reader.h]] - `imports` [EXTRACTED]
- [[reader_fuzz_test.cpp]] - `imports` [EXTRACTED]
- [[reader_impl.h]] - `imports` [EXTRACTED]
- [[reader_test.cpp]] - `imports` [EXTRACTED]
- [[report.h]] - `imports` [EXTRACTED]
- [[scene.h]] - `imports` [EXTRACTED]
- [[source.h]] - `imports` [EXTRACTED]
- [[spline_test.cpp]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[string_view_32]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]
- [[view.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types