// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A camera, and the ray through each of its pixels (docs/specs/PHASE_1_5.md, step #8). The same
// camera goes to every way of forming the surface, so that their pictures can be compared.
#pragma once

#include <cstdint>

#include "fieldgeom/core/vec.h"

namespace fg::view {

struct Camera {
  Vec3 eye;     // where the camera stands
  Vec3 target;  // a point it looks at
  Vec3 up{0.0, 0.0, 1.0};
  // Orthographic: `height` millimetres fill the picture from top to bottom, and every ray runs
  // along the viewing direction. Perspective: every ray leaves the eye, and `height` is the
  // height of the picture one millimetre in front of the eye.
  bool perspective = false;
  double height = 0.0;
  std::uint32_t width = 0;  // pixels across
  std::uint32_t rows = 0;   // pixels down
};

struct Ray {
  Vec3 origin;
  Vec3 way;  // of unit length
};

// False: the camera describes no picture. It has no size, it stands on its target, or `up` runs
// along the viewing direction.
bool valid(const Camera& camera);

// The ray through the point (column, row) of the picture, counted in pixels from the top left
// corner: (i + 0.5, j + 0.5) is the middle of pixel (i, j). The camera must be valid.
Ray ray(const Camera& camera, double column, double row);

}  // namespace fg::view
