---
source_file: "include/fieldgeom/process/stock.h"
type: "code"
community: "Community 146"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# Stock

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::Stock` · in [[stock.h]] · [include/fieldgeom/process/stock.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/stock.h:57)

```cpp
class Stock {
 public:
  // The starting shape: the node `root` of `base`, in the coordinates of `frame`.
  Stock(Frames frames, FrameId frame, graph::Graph base, graph::NodeId root,
        compile::Resources resources = {});
  // Everything in one frame, machine zero.
  Stock(graph::Graph base, graph::NodeId root, compile::Resources resources = {});

  // One more cut: a tool and the moves of its tip, in the coordinates of `programmed_in`, where
  // the axis of the tool is +z. A tilted setup is a frame that is tilted. False, with `why`
  // filled in, when the tool, a move or the frame cannot be used: the stock is then unchanged.
  bool cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, FrameId programmed_in,
           std::string* why = nullptr);
  // The same, programmed in the frame of the starting shape.
  bool cut(const sweep::Profile& tool, std::vector<sweep::Move> moves, std::string* why = nullptr);

  // The number of the newest state: how many moves were made in all.
  std::uint64_t state() const { return moves_; }
  // The stock as it was after `state` moves, in the coordinates of machine zero. Without a
  // program, and with diagnostics, when it cannot be compiled or the state does not exist.
  compile::Compiled program(std::uint64_t state) const;
  compile::Compiled program() const { return program(moves_); }
  // The field of that state with its frame, for process::probe.
  FramedField field(std::uint64_t state) const;

  // The stock at points that say their frame, on the given state. A point of another frame is
  // moved to machine zero, and what the move adds is in its error bound. Empty when the state
  // cannot be compiled or a frame does not exist.
  std::vector<StockSample> probe(std::span<const Placed> points, std::uint64_t state) const;
  std::vector<StockSample> probe(std::span<const Placed> points) const {
    return probe(points, moves_);
  }

  // Which move, counted from 1 over all cuts in the order they were made, the surface of this
  // record was cut by, on the given state. 0 for a record that is no cut surface.
  std::uint64_t move_of(PatchId record, std::uint64_t state) const;
  // The zone of the tool that cut the surface of this record (SurfaceRole::CuttingFlute, Shank
  // and so on). None for a record that is no cut surface.
  SurfaceRole zone_of(PatchId record, std::uint64_t state) const;

  // true: every move is asked at every point, none is left out by its box. The answers are the
  // same bits either way. For the tests that show it.
  void ask_every_move(bool yes) { every_move_ = yes; }

  const Frames& frames() const { return frames_; }
  FrameId frame() const { return frame_; }

 private:
  struct Cut {
    std::shared_ptr<const sweep::Swept> swept;
    FrameId frame;
    std::uint64_t first = 0;  // the number of its first move, from 1
  };
  // The cuts of a state: whole ones, and the last one as far as it had come. `sweeps` leaves
  // out a cut that is the same tool along the same moves as an earlier one: those are the
  // sweeps of the state's program, in its order.
  std::vector<Cut> parts(std::uint64_t state, bool sweeps) const;

  Frames frames_;
  FrameId frame_;
  graph::Graph base_;
  graph::NodeId root_;
  compile::Resources resources_;
  std::vector<Cut> cuts_;
  std::uint64_t moves_ = 0;
  bool every_move_ = false;
};
```
<!-- context:end -->

## Connections
- [[dot-ask_every_move()]] - `method` [EXTRACTED]
- [[dot-cut()]] - `method` [EXTRACTED]
- [[dot-field()]] - `method` [EXTRACTED]
- [[dot-frame()_4]] - `method` [EXTRACTED]
- [[dot-frames()]] - `method` [EXTRACTED]
- [[dot-move_of()]] - `method` [EXTRACTED]
- [[dot-parts()]] - `method` [EXTRACTED]
- [[dot-probe()_1]] - `method` [EXTRACTED]
- [[dot-program()]] - `method` [EXTRACTED]
- [[dot-state()_2]] - `method` [EXTRACTED]
- [[dot-zone_of()]] - `method` [EXTRACTED]
- [[Cut]] - `contains` [EXTRACTED]
- [[FrameId]] - `references` [EXTRACTED]
- [[Frames]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[Rig]] - `references` [EXTRACTED]
- [[Scene_2]] - `references` [EXTRACTED]
- [[Stockcut()]] - `method` [EXTRACTED]
- [[Stockfield()]] - `method` [EXTRACTED]
- [[Stockmove_of()]] - `method` [EXTRACTED]
- [[Stockparts()]] - `method` [EXTRACTED]
- [[Stockprobe()]] - `method` [EXTRACTED]
- [[Stockprogram()]] - `method` [EXTRACTED]
- [[Stockzone_of()]] - `method` [EXTRACTED]
- [[TEST()_9]] - `references` [EXTRACTED]
- [[base_]] - `defines` [EXTRACTED]
- [[cusp_stock()]] - `references` [EXTRACTED]
- [[cuts_]] - `defines` [EXTRACTED]
- [[every_move_]] - `defines` [EXTRACTED]
- [[moves_]] - `defines` [EXTRACTED]
- [[resources_]] - `defines` [EXTRACTED]
- [[root_]] - `defines` [EXTRACTED]
- [[stock.h]] - `contains` [EXTRACTED]
- [[uint64_t_13]] - `references` [EXTRACTED]
- [[vector_119]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146