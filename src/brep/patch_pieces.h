// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Cuts a freeform face into the pieces of brick_patch.h. Internal to src/brep.
#pragma once

#include <cstdint>
#include <vector>

#include "fieldgeom/brep/brick_patch.h"
#include "fieldgeom/brep/patch.h"
#include "fieldgeom/core/ivec.h"

namespace fg::brep {

// A part of a face: what stands below one place of the tree.
struct PartOfFace {
  std::uint32_t tree = 0;  // as PieceNode::child
  double error = 0.0;      // the face is within this of its pieces, float32 included
  Box3 box;
};

struct Pieces {
  std::vector<brick::Piece> all;
  std::vector<brick::PieceNode> tree;
  std::vector<brick::TrimSide> sides;
  std::vector<brick::TrimNode> nodes;
  // Of the last face.
  std::vector<PartOfFace> parts;
  std::vector<Box3> rest;  // what no piece stands for
};

// Adds the pieces of a face. `sense`: +1 when the surface's normal points out of the solid, -1 when
// into it. `mid`: what the boxes of the tree are written about. `solid`: the size of the solid.
void cut_into_pieces(const PatchFace& face, double sense, const Vec3& mid, double solid,
                     Pieces& out);

}  // namespace fg::brep
