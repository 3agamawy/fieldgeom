// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The numbers of one face of an imported part, as the file gives them, for the page's panel
// (plans/VIEWER_FIXES.md, item 10). Read only: nothing here names a chamfer or a round.
#pragma once

#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/json.h"

namespace fg::service {

// Writes the face as an object: its surface in the model's frame (a plane's point and normal, a
// cylinder's axis and radius, a cone's axis, apex, half angle and the radii at its two ends, a
// sphere's centre and radius, a torus's two radii, a freeform surface's kind, degrees and counts),
// its edges with kind and length or radius, and the faces that share an edge with it. False,
// writing nothing, when the patch is not a face of a file the scene read.
bool face_json(const api::Scene& scene, const eval::PatchId& patch, JsonWriter& w);

}  // namespace fg::service
