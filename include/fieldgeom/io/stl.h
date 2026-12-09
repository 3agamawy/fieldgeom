// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// STL files, text and binary. They are read for comparing a mesh with a field, not as models: an
// STL states no units, so its numbers are taken as millimetres.
#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "fieldgeom/core/vec.h"

namespace fg::io {

struct TriangleMesh {
  std::vector<Vec3> points;              // corners at the same place are one
  std::vector<std::uint32_t> triangles;  // three corners each
};

// False, with `why`, when it is not an STL or is cut short.
bool read_stl(std::string_view bytes, TriangleMesh& out, std::string& why);

// Cuts triangles until no side is longer than `longest`, or until there are `most` of them. The
// new corners lie on the old sides and no point of the mesh moves.
void refine(TriangleMesh& mesh, double longest, std::size_t most);

}  // namespace fg::io
