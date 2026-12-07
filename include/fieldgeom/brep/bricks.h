// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// One imported solid cut into bricks (docs/ARCHITECTURE.md, sections 4.7 and 7.5): an octree whose
// cells each list the few faces, edges and corners that can be nearest to a point of the cell, in
// float32 and relative to the cell's own centre. It is a cache: the FaceSet stays the truth, and a
// point that float32 cannot answer within its bound is asked there.
#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "fieldgeom/brep/brick_kernel.h"
#include "fieldgeom/brep/face_set.h"
#include "fieldgeom/core/vec.h"

namespace fg::brep {

namespace brick {
struct Tables;
}

struct BrickOptions {
  double margin = 0.25;  // how far the cube reaches past the solid, as a part of its size
  // No answer's bound is more than most_error + 3 allow: below 0.001 mm, the pass mark of step 4.
  double most_error = 6.5e-4;  // the largest arithmetic error a cell may have, in mm
  double allow = 1e-4;         // what a decision right beside a face's boundary may add, in mm
  std::uint32_t entries = 8;   // a cell with more work than this is split,
  double worth = 3e-5;         // if its share of the cube times its work is more than this
  int deepest = 12;            // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: past it nothing is split
  unsigned threads = 1;
};

struct Bricks {
  std::vector<std::uint32_t> grid;
  std::vector<std::uint32_t> nodes;
  std::vector<brick::Cell> cells;
  std::vector<float> words;
  brick::View shape{};  // all but the four arrays
  double slack = 0.0;   // the part of every bound that comes from the gaps of the file
  std::shared_ptr<const FaceSet> set;

  brick::View view() const;
  std::size_t bytes() const;
};

// The solid as the builders read it (brick_tree.h). Null as for build_bricks().
std::shared_ptr<const brick::Tables> brick_tables(const FaceSet& set, const BrickOptions& options);

// Null when the solid has no field to cut up: it is not closed, or a face of it has no box.
std::shared_ptr<const Bricks> build_bricks(std::shared_ptr<const FaceSet> set,
                                           const BrickOptions& options = {});

// Every point through the bricks, in float32 on the processor. Points the bricks cannot answer
// are left with the state kAskReference.
void evaluate(const Bricks& bricks, std::span<const Vec3> points, std::span<brick::Answer> out,
              unsigned threads);

}  // namespace fg::brep
