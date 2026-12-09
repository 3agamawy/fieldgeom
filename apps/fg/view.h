// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// `fg view`: one imported model as a self-contained web page. The page holds the model's edges
// as polylines, the inspection report, and the script that draws and picks them. It loads
// nothing from anywhere, so it works offline. A client of the engine like any other: it sees
// the import result and nothing of the reader.
#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "fieldgeom/api/engine.h"
#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/io/importer.h"
#include "fieldgeom/io/report.h"
#include "fieldgeom/mesh/surface.h"
#include "fieldgeom/query/query.h"

namespace fg::cli {

struct ViewStats {
  double chord_tolerance = 0.0;       // mm: curved edges are drawn within this of the curve
  std::uint64_t edges = 0;            // of all parts, each counted once
  std::uint64_t edges_not_drawn = 0;  // listed in the page and shown as a chord between ends
  std::uint64_t segments = 0;         // straight pieces, of all parts, each part counted once
  std::uint64_t instances = 0;        // how often a part is placed
  bool instances_complete = true;     // false: the assembly has more than the page holds
};

// The data the page draws, as JSON.
std::string view_model_json(const io::ImportResult& r, const io::ModelExtent& extent,
                            ViewStats& stats);

// One planar cut through the field of the model.
struct Slice {
  char axis = 'x';                    // the model axis the plane is at right angles to
  double at = 0.0;                    // where it cuts that axis, mm
  query::SliceRequest request;        // the plane and its points
  std::vector<eval::Sample> samples;  // one per point, row by row. Empty until evaluated
};
struct Slices {
  std::string note;  // when there are none: why
  std::vector<Slice> list;
};
// Where to cut: `per_axis` planes across each axis of the box of the field, each reaching a
// little beyond the box, with `points` points along its longer side.
Slices plan_slices(const api::Scene& scene, unsigned per_axis, unsigned points);
// Evaluates all the planes as one job of the engine. False, with `why`, when it did not succeed.
bool evaluate_slices(api::Engine& engine, const std::shared_ptr<const api::Scene>& scene,
                     Slices& slices, std::string& why);
// Every face that results name, once. Number 0 stands for "none".
class PatchTable {
 public:
  std::uint32_t index(const eval::PatchId& p);
  const std::vector<eval::PatchId>& list() const { return list_; }  // number 1 comes first

 private:
  std::map<std::tuple<std::uint64_t, std::uint32_t, std::uint32_t>, std::uint32_t> index_;
  std::vector<eval::PatchId> list_;
};
// A face in the words of the file, as an object. null: the scene does not know it.
void patch_json(const api::Scene& scene, const eval::PatchId& p, JsonWriter& j);

// The slices as the page holds them. Every value is stored with all its bits (little-endian
// float64 in base64), the error bounds as float32 rounded up, and each sample's surface as an
// index into a table that names the part, the face and the occurrence. With `surface`, also the
// drawn surface of the shape: its corners as float32, for display only.
std::string view_slices_json(const api::Scene& scene, const Slices& slices,
                             const mesh::Surface* surface = nullptr);

// The whole page. `slices_json` is what view_slices_json gave, or "null" for a page without.
std::string view_page(const io::ImportResult& r, const io::ModelExtent& extent, ViewStats& stats,
                      const std::string& slices_json = "null");

}  // namespace fg::cli
