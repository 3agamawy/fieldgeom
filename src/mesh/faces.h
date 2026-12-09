// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
#pragma once

#include "fieldgeom/core/job.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/mesh/surface.h"

namespace fg::mesh {

// Cuts the triangles where the nearest face changes without a crease. Cancelled, it changes
// nothing.
void cut_at_faces(Surface& surface, const eval::Evaluator& evaluator, JobContext& job);

}  // namespace fg::mesh
