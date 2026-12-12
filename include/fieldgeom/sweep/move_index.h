// The moves of a swept solid, found by place (docs/specs/C2.md; docs/ARCHITECTURE.md, section
// 7.4). The spatial structure of the cuts, behind an interface.
//
// Sign convention: NEGATIVE inside. Units: millimetres.
//
// An entry is one stage of the tool on one move, with a rounded box that contains everything
// that stage sweeps on that move: every point within `round` of a box. The box is that of the
// core of the stage, the stage less its round corner, and `round` is the corner radius. For a
// flat end that is the plain box of the stage. For a ball end the core is its axis, and the
// rounded box is as round as the ball: a point below the tool and beside it is told how far
// the ball is, and not only how far its box is. An index is a tree of such boxes over the
// entries. It is handed out flat, in
// the order a walk from the root that always takes the first branch first comes to its nodes, so
// that every backend walks the same tree: the reference in float64, and the float32 kernel on the
// processor and on the GPU.
//
// What an index promises: the box of a node contains the box of every entry below it, and its
// `round` is not below theirs. A walk may then leave out a node whose rounded box is certainly
// farther from a point than an answer it already has. That holds in a box as well: there the
// rounded box says how deep the point can be in anything below the node at most. Nothing else is
// promised, so another structure can take the place of this one.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

#include "fieldgeom/core/ivec.h"

namespace fg::sweep {

struct Entry {
  std::uint32_t move = 0;
  std::uint32_t stage = 0;
  friend constexpr bool operator==(const Entry&, const Entry&) = default;
};

struct IndexNode {
  Box3 box;                    // contains the box of every entry below
  double round = 0.0;          // the largest `round` of an entry below
  std::uint32_t second = 0;    // an inner node: its second child. Its first child is the next node
  std::uint32_t first = 0;     // a leaf: its first entry
  std::uint32_t count = 0;     // a leaf: how many entries it has. 0: an inner node
  std::uint32_t earliest = 0;  // the lowest number of a move below
};

struct IndexStats {
  std::size_t entries = 0;
  std::size_t nodes = 0;
  std::size_t leaves = 0;
  std::size_t depth = 0;  // the longest way from the root to a leaf, in nodes
  std::size_t bytes = 0;  // of nodes, entries and boxes together
};

class MoveIndex {
 public:
  virtual ~MoveIndex() = default;
  virtual std::span<const IndexNode> nodes() const = 0;  // node 0 is the root
  virtual std::span<const Entry> entries() const = 0;    // in the order of the leaves
  virtual std::span<const Box3> boxes() const = 0;       // the box of each entry, in that order
  virtual std::span<const double> rounds() const = 0;    // and how far around it the entry reaches
  virtual IndexStats stats() const = 0;
};

// The most entries of one leaf of the tree below.
inline constexpr std::uint32_t kLeafEntries = 8;

// A tree of boxes, halved at the middle entry along the longest side until a leaf holds at most
// kLeafEntries. `boxes[i]` and `rounds[i]` are the rounded box of `entries[i]`. The same entries
// give the same tree, on every compiler. Null when there is no entry or the spans differ in
// length.
std::shared_ptr<const MoveIndex> make_box_tree(std::span<const Entry> entries,
                                               std::span<const Box3> boxes,
                                               std::span<const double> rounds);

}  // namespace fg::sweep
