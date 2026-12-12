---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# stock.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/process/stock.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h) · 125 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// The stock: a starting shape less what the tools swept so far (docs/specs/PHASE_2_M1.md, step
// #31; docs/ARCHITECTURE.md, sections 3.2 and 7.4).
//
// Units: millimetres. Sign convention: NEGATIVE inside, so in the stock is below 0.
//
// How it is held. The stock is a node of a graph: the starting shape minus one swept solid for
// every cut, max(A, -B). Every body is placed by its chain of frames, and the field is in the
// coordinates of machine zero. The stock after move i is a state with the number i: state 0 is
// the starting shape, and an answer names the state it was made on.
//
// What an answer may claim. In the stock, "how much material is left here" is the true distance,
// with its error bound. In the air, the distance to the material is a lower bound where two cuts
// meet or a cusp is nearest, and the true distance only where a point of the surface was found
// that near. claim_of() says which, and is_above() and is_below() answer a limit only by a value
// whose bound proves the answer.
```

> [!abstract]- Full source (125 lines)
> ```cpp
> // The stock: a starting shape less what the tools swept so far (docs/specs/PHASE_2_M1.md, step
> // #31; docs/ARCHITECTURE.md, sections 3.2 and 7.4).
> //
> // Units: millimetres. Sign convention: NEGATIVE inside, so in the stock is below 0.
> //
> // How it is held. The stock is a node of a graph: the starting shape minus one swept solid for
> // every cut, max(A, -B). Every body is placed by its chain of frames, and the field is in the
> // coordinates of machine zero. The stock after move i is a state with the number i: state 0 is
> // the starting shape, and an answer names the state it was made on.
> //
> // What an answer may claim. In the stock, "how much material is left here" is the true distance,
> // with its error bound. In the air, the distance to the material is a lower bound where two cuts
> // meet or a cusp is nearest, and the true distance only where a point of the surface was found
> // that near. claim_of() says which, and is_above() and is_below() answer a limit only by a value
> // whose bound proves the answer.
> #pragma once
>
> #include <cstdint>
> #include <memory>
> #include <span>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/compile/program.h"
> #include "fieldgeom/core/patch_id.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/process/frames.h"
> #include "fieldgeom/sweep/sweep.h"
>
> namespace fg::process {
>
> // What an answer says about the true signed distance d at its point.
> enum class Claim : std::uint8_t {
>   Exact,      // d is within error_bound of value
>   AtLeast,    // the point is on the side the sign of value says, at least |value| - error_bound
>               // from the surface. It may be farther
>   CannotSay,  // nothing
> };
> Claim claim_of(const eval::Sample& s);
> constexpr const char* to_string(Claim c) {
>   return c == Claim::Exact ? "exact" : c == Claim::AtLeast ? "at least" : "cannot say";
> }
>
> // The answer to "is the distance above (below) this limit": Yes and No only where the bound of
> // the value proves it.
> enum class Answer : std::uint8_t { Yes, No, CannotSay };
> Answer is_above(const eval::Sample& s, double limit);
> Answer is_below(const eval::Sample& s, double limit);
>
> struct StockSample {
>   eval::Sample sample;
>   std::uint64_t state = 0;  // the state of the stock the answer was made on
>   Claim claim = Claim::CannotSay;
> };
>
> class Stock {
>  public:
>   // The starting shape: the node `root` of `base`, in the coordinates of `frame`.
>   Stock(Frames frames, FrameId frame, graph::Graph base, graph::NodeId root,
>         compile::Resources resources = {});
>   // Everything in one frame, machine zero.
>   Stock(graph::Graph base, graph::NodeId root, compile::Resources resources = {});
>
>   // One more cut: a tool and the moves of its tip, in the coordinates of `programmed_in`, where
>   // the axis of the tool is +z. A tilted setup is a frame that is tilted. False, with `why`
>   // filled in, when the tool, a move or the frame cannot be used: the stock is then unchanged.
>   bool cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, FrameId programmed_in,
>            std::string* why = nullptr);
>   // The same, programmed in the frame of the starting shape.
>   bool cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, std::string* why = nullptr);
>
>   // The number of the newest state: how many moves were made in all.
>   std::uint64_t state() const { return moves_; }
>   // The stock as it was after `state` moves, in the coordinates of machine zero. Without a
>   // program, and with diagnostics, when it cannot be compiled or the state does not exist.
>   compile::Compiled program(std::uint64_t state) const;
>   compile::Compiled program() const { return program(moves_); }
>   // The field of that state with its frame, for process::probe.
>   FramedField field(std::uint64_t state) const;
>
>   // The stock at points that say their frame, on the given state. A point of another frame is
>   // moved to machine zero, and what the move adds is in its error bound. Empty when the state
>   // cannot be compiled or a frame does not exist.
>   std::vector<StockSample> probe(std::span<const Placed> points, std::uint64_t state) const;
>   std::vector<StockSample> probe(std::span<const Placed> points) const {
>     return probe(points, moves_);
>   }
>
>   // Which move, counted from 1 over all cuts in the order they were made, the surface of this
>   // record was cut by, on the given state. 0 for a record that is no cut surface.
>   std::uint64_t move_of(PatchId record, std::uint64_t state) const;
>   // The zone of the tool that cut the surface of this record (SurfaceRole::CuttingFlute, Shank
>   // and so on). None for a record that is no cut surface.
>   SurfaceRole zone_of(PatchId record, std::uint64_t state) const;
>
>   // true: every move is asked at every point, none is left out by its box. The answers are the
>   // same bits either way. For the tests that show it.
>   void ask_every_move(bool yes) { every_move_ = yes; }
>
>   const Frames& frames() const { return frames_; }
>   FrameId frame() const { return frame_; }
>
>  private:
>   struct Cut {
>     std::shared_ptr<const sweep::Swept> swept;
>     FrameId frame;
>     std::uint64_t first = 0;  // the number of its first move, from 1
>   };
>   // The cuts of a state: whole ones, and the last one as far as it had come. `sweeps` leaves
>   // out a cut that is the same tool along the same moves as an earlier one: those are the
>   // sweeps of the state's program, in its order.
>   std::vector<Cut> parts(std::uint64_t state, bool sweeps) const;
>
>   Frames frames_;
>   FrameId frame_;
>   graph::Graph base_;
>   graph::NodeId root_;
>   compile::Resources resources_;
>   std::vector<Cut> cuts_;
>   std::uint64_t moves_ = 0;
>   bool every_move_ = false;
> };
>
> }  // namespace fg::process
> ```
<!-- context:end -->

## Connections
- [[Answer_4]] - `contains` [EXTRACTED]
- [[Claim]] - `contains` [EXTRACTED]
- [[Memory_4]] - `imports` [EXTRACTED]
- [[Stock]] - `contains` [EXTRACTED]
- [[StockSample]] - `contains` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cut_support.h]] - `imports` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[frames_test.cpp]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[patch_id.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[span_51]] - `imports` [EXTRACTED]
- [[stock.cpp]] - `imports` [EXTRACTED]
- [[stock_test.cpp]] - `imports` [EXTRACTED]
- [[string_148]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[to_string()_1]] - `contains` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185