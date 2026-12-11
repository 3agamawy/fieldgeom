// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// A scene: an import turned into one field (docs/ARCHITECTURE.md, sections 4.9 and 9). Every
// solid becomes one FaceSet node, a part is the union of its solids, and an assembly is a union of
// Transform nodes over the nodes of the components it uses. A part that is used many times is
// stored once: its uses are Transform nodes that share it.
//
// The scene also keeps what turns a result back into the words of the file: which part, which
// face and which occurrence a PatchId stands for.
//
// Nothing is repaired and nothing fails silently. A solid that cannot be evaluated exactly stays
// in the field with the status its face set gives it, and the diagnostics say why.
#pragma once

#include <cstdint>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "fieldgeom/brep/face_set.h"
#include "fieldgeom/compile/program.h"
#include "fieldgeom/core/diagnostic.h"
#include "fieldgeom/core/job.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/core/json_value.h"
#include "fieldgeom/eval/evaluator.h"
#include "fieldgeom/graph/feature.h"
#include "fieldgeom/graph/graph.h"
#include "fieldgeom/io/importer.h"

namespace fg::boundary {
class Memory;
}

namespace fg::api {

// One solid of the import and the node that stands for it.
struct SceneSolid {
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
  graph::NodeId node;       // its FaceSet node
  std::shared_ptr<const brep::FaceSet> set;
};

// One use of a component inside another and the Transform node that stands for it.
struct SceneOccurrence {
  graph::NodeId node;
  std::uint32_t parent = 0;  // index into Assembly::components: the component that uses
  std::uint32_t child = 0;   // index into that component's children
};

// The faces of a design, worked out the first time somebody needs them
// (fieldgeom/boundary/table.h).
class DesignFaces {
 public:
  // `memory`: of another version of the same design. The faces do not depend on it, or on the
  // threads.
  explicit DesignFaces(std::shared_ptr<const compile::Program> design, unsigned threads = 1,
                       std::shared_ptr<boundary::Memory> memory = nullptr);
  const std::shared_ptr<const compile::Program>& get() const;
  // The same faces with their edges and corners, for whoever describes one of them. Face number f
  // of it is face number f of the solid in get(), which says where each came from (Leaf::from).
  // Null: there are none.
  std::shared_ptr<const brep::Model> model() const;
  // False: there are none, or one of them cannot be evaluated. Near that one nothing is certain.
  bool whole() const;
  // Not empty: they were needed, and could not be worked out.
  std::string failed() const;
  bool asked() const;  // somebody needed them
  unsigned threads() const { return threads_; }
  const std::shared_ptr<boundary::Memory>& memory() const { return memory_; }

 private:
  std::shared_ptr<const compile::Program> design_;
  unsigned threads_;
  std::shared_ptr<boundary::Memory> memory_;
  mutable std::mutex mutex_;
  mutable bool tried_ = false;
  mutable std::shared_ptr<const compile::Program> made_;
  mutable std::shared_ptr<const brep::Model> model_;
  mutable std::string why_;
};

struct Scene {
  io::ImportResult import;
  graph::Graph graph;
  graph::NodeId root;  // v == 0: the import holds no solid
  // What the graph's nodes are called as a design: features, their face names and datums. Only
  // a shape file holds any. An import starts with none, and every face of it is unrecognised.
  graph::Features features;
  std::vector<graph::NodeId> components;  // per component of the assembly. v == 0: holds no solid
  std::vector<SceneSolid> solids;         // in the order of the parts, then of their solids
  std::vector<SceneOccurrence> occurrences;
  // The compiled field. Null when there is nothing to evaluate: the diagnostics say why.
  std::shared_ptr<const compile::Program> program;
  // A shape file only. Null for an import.
  std::shared_ptr<const DesignFaces> faces;
  // The same part as one solid with exact distances, for a shape file. The first call works out its
  // faces, which can take a second. Null: there are none, and no_faces() says why. A few places of
  // it can be left open (DesignFaces::whole), and there program knows more.
  std::shared_ptr<const compile::Program> exact() const {
    return faces != nullptr ? faces->get() : nullptr;
  }
  // What to ask about distances. The engine's jobs ask program first where that is quicker.
  std::shared_ptr<const compile::Program> field() const {
    const std::shared_ptr<const compile::Program> e = exact();
    return e != nullptr && faces->whole() ? e : program;
  }
  // scene.no_faces, once the faces were needed and could not be worked out.
  void no_faces(Diagnostics& out) const;
  // What building the field found, after the import's own diagnostics: face_set.* for what a
  // solid cannot answer, scene.empty for an import without a solid, scene.too_many_placements,
  // scene.part_not_placed, scene.bad_occurrence.
  Diagnostics diagnostics;
};

// Every placed solid is a leaf of the program, and a file can place far more solids than it has
// lines. Beyond this many no field is built: scene.too_many_placements.
inline constexpr std::uint64_t kMaxPlacedSolids = 200'000;
inline constexpr std::uint32_t kNoComponent = std::numeric_limits<std::uint32_t>::max();

// Builds the field of an import. Null only when the job was cancelled. `options` go to every
// solid's FaceSet.
std::shared_ptr<const Scene> build_scene(io::ImportResult import, JobContext& job,
                                         const brep::FaceSetOptions& options = {});

// The field of a shape file (fieldgeom/graph/shape.h): the graph as the file holds it, with
// nothing imported. A file that cannot be read gives a scene without a program, and the scene's
// diagnostics say why. Null only when the job was cancelled.
std::shared_ptr<const Scene> shape_scene(std::string_view text, std::string name, JobContext& job,
                                         unsigned threads = 1);

// The same design with other values for some of its parameters. Null, with `why`: it cannot be
// built. When its faces are needed, only those that changed are worked out again.
struct NewSize {
  std::string name;
  double value = 0.0;
};
std::shared_ptr<const Scene> changed(const Scene& scene, std::span<const NewSize> sizes,
                                     std::string& why);

// Where the scene's imported solids are found by the compiler.
compile::Resources resources(const Scene& scene);

// What a patch is, in the words of the file.
struct PatchInfo {
  bool known = false;       // false: the patch does not belong to a solid of this scene
  std::uint32_t part = 0;   // index into ImportResult::parts
  std::uint32_t solid = 0;  // index into the part's Model::solids
  std::uint32_t face = 0;   // index into the part's Model::faces
  bool has_face = false;    // false: the result names no face (far from every face, or unknown)
  std::uint32_t root = kNoComponent;  // the root component the patch is under, when there is one
  std::vector<std::uint32_t> path;    // indices into Scene::occurrences, from the root down
};
PatchInfo describe(const Scene& scene, const eval::PatchId& patch);

// The provenance record as JSON, the same from every client:
//   {"id": "0100007000140003", "role": "imported_face", "op_id": 7, "parent_a": 5, "parent_b": 3}
// "id" is the whole record (fg::to_text) and the only member that is read back. The others say the
// same in numbers, for people and scripts, and reading refuses a document in which they disagree.
void patch_json(const eval::PatchId& patch, JsonWriter& w);
std::optional<eval::PatchId> patch_from_json(const JsonValue& value);
// The occurrence a path entry stands for.
const io::Occurrence& occurrence(const Scene& scene, std::uint32_t index);
// The names along a path, root first, joined by '/': "pinset_1/pin_2". Empty for a part that is
// placed by nothing. An occurrence without a name shows as '#' and its entity id.
std::string path_text(const Scene& scene, const PatchInfo& info);

}  // namespace fg::api
