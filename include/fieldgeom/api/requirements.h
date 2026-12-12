// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Requirements as code (docs/specs/STEP_34.md): a design says what is asked of it, in a file of
// its own beside the shape file, and one call answers every requirement with a verdict
// (fieldgeom/core/verdict.h): yes, no or cannot say. Every limit is an input. The engine holds
// no limit of its own.
//
// The file, in one fixed form (docs/specs/requirements_v1.schema.json):
//
//   {
//     "schema_version": 1,
//     "units": "mm",
//     "spacing": 0.5,                       optional: of the points the part is looked at
//     "requirements": [
//       {"name": "walls", "kind": "wall_thickness", "at_least": 2},
//       {"name": "gap", "kind": "clearance", "other": "fixture", "at_least": 0.5},
//       {"name": "corners", "kind": "corner_radius", "tool_radius": 3, "tool_axis": [0, 0, 1]},
//       {"name": "from above", "kind": "reach", "feature": "P1", "from": [0, 0, 1]},
//       {"name": "H1 stays", "kind": "feature_state", "feature": "H1", "state": "ok"},
//       {"name": "P1 depth", "kind": "pocket_depth", "feature": "P1", "at_most": 3},
//       {"name": "holes", "kind": "hole_depth", "at_most": 4}
//     ]
//   }
//
// What each kind asks, and what its answer rests on:
//
//   wall_thickness  every wall of the part is at least so thick. Looked at the points of the
//                   surface, `spacing` apart: a yes holds at those points, a no needs one
//   clearance       the part and the body called `other` keep at least so much between them.
//                   0: they do not cut each other. An interval that holds for both whole bodies
//   corner_radius   every inside corner along `tool_axis` takes a tool of `tool_radius`. Found
//                   on the points and edges of the surface, `spacing` apart
//   reach           the faces of `feature` (or the `faces` named by their records) are reached
//                   by a straight line from the direction `from`, with the body called `other`
//                   in the way when one is named. "at_least" is the share of the points of each
//                   face that must be reached, 1 when it is left out
//   feature_state   the feature called `feature` is in the state `state` (fieldgeom/feature/
//                   check.h): a hole that breaks out is no longer "ok". Sampled, as that check is
//   pocket_depth    the depth of a pocket or slot is at most so many times its width. The depth
//                   is that of its walls above its floor. The width is the shortest way across
//                   through the middle of its floor. A design only: an imported part has no
//                   pockets that are known
//   hole_depth      the depth of a hole is at most so many times its diameter. Without
//                   `feature`: every hole of the part, as its round walls are read
//                   (fieldgeom/feature/recognise.h)
//
// A requirement whose target is not in the design (no such feature, no such other body, no hole
// at all) is answered "no target": never yes, and never left out.
#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "fieldgeom/api/scene.h"
#include "fieldgeom/core/diagnostic.h"
#include "fieldgeom/core/job.h"
#include "fieldgeom/core/json.h"
#include "fieldgeom/core/json_value.h"
#include "fieldgeom/core/patch_id.h"
#include "fieldgeom/core/vec.h"
#include "fieldgeom/core/verdict.h"

namespace fg::api {

inline constexpr std::uint32_t kRequirementsVersion = 1;

// A new kind is added at the end, with its name in to_string, its members in the reader and the
// writer, and its answer in judge(): nothing else knows the list.
enum class RequirementKind : std::uint8_t {
  WallThickness,
  Clearance,
  CornerRadius,
  Reach,
  FeatureState,
  PocketDepth,
  HoleDepth,
};
inline constexpr int kRequirementKinds = 7;
const char* to_string(RequirementKind k) noexcept;
bool requirement_kind(std::string_view text, RequirementKind& out);

struct Requirement {
  std::string name;  // its own in the file: a verdict is found by it
  RequirementKind kind = RequirementKind::WallThickness;
  bool has_limit = false;
  double limit = 0.0;          // "at_least" or "at_most", whichever the kind takes
  std::string feature;         // a feature of the design, by its name
  std::vector<PatchId> faces;  // reach: faces by their records
  std::string other;           // clearance, reach: another body, by the name the caller gives it
  double tool_radius = 0.0;    // corner_radius
  Vec3 way{0.0, 0.0, 1.0};     // corner_radius: "tool_axis". reach: "from"
  std::string state;           // feature_state
  std::uint32_t line = 0;      // in the file it was read from
  friend bool operator==(const Requirement&, const Requirement&) = default;
};

struct Requirements {
  std::vector<Requirement> list;
  // Of the points the part is looked at. 0: the longest side of its box divided by 96. What is
  // smaller than the spacing can be missed: every verdict that rests on points states it.
  double spacing = 0.0;
  friend bool operator==(const Requirements&, const Requirements&) = default;
};

// The file in its one form: the same requirements always give the same bytes.
std::string to_json(const Requirements& requirements);
// Reads a file. False: `out` is untouched, and `found` says what is wrong, with the name of the
// requirement and the line (codes "requirements.*"). Refused, never skipped: an unknown kind, a
// member the kind does not take, a limit that is not a number, a name used twice.
bool from_json(std::string_view text, Requirements& out, Diagnostics& found);
// The same for a file that is already read as JSON: the object the file holds.
bool from_value(const JsonValue& file, Requirements& out, Diagnostics& found);

// Another body a requirement can name: a fixture, a second part.
struct NamedBody {
  std::string name;
  std::shared_ptr<const Scene> scene;
};

// The answer to one requirement.
struct Outcome {
  std::string name;
  RequirementKind kind = RequirementKind::WallThickness;
  // False: what the requirement applies to is not in the design. The verdict is "cannot say"
  // and says what is missing.
  bool target = true;
  bool has_limit = false;
  double limit = 0.0;  // what the value was held against
  Verdict verdict;
};

struct RequirementReport {
  std::vector<Outcome> outcomes;  // one for every requirement, in the order of the file
  std::uint32_t yes = 0;
  std::uint32_t no = 0;
  std::uint32_t cannot_say = 0;  // without those that have no target
  std::uint32_t no_target = 0;
  double spacing = 0.0;      // of the points the part was looked at. 0: no kind needed them
  std::uint64_t points = 0;  // how many
  std::string note;          // no answer at all: why
  // How long the call took, and the state of the document the answer was made on, when it was
  // made on one. Neither is part of the answer's bytes: the same design and requirements give
  // the same bytes on every run.
  double seconds = 0.0;
  std::uint64_t made_on = 0;
};

// Answers every requirement. Asks the reference evaluator, whatever the engine: these are
// checks. Progress and cancelling through `job`.
RequirementReport judge(const Scene& scene, const Requirements& requirements,
                        std::span<const NamedBody> others, unsigned threads, JobContext& job);

// The same for the scene a document is at now. The report remembers the document's state
// number, and is stale once the document has another: after every edit, undo and redo, also
// one that leads back to the same scene (fieldgeom/api/document.h, docs/DECISIONS.md, U50).
class Document;
RequirementReport judge(const Document& document, const Requirements& requirements,
                        std::span<const NamedBody> others, unsigned threads, JobContext& job);
bool stale(const RequirementReport& report, const Document& document);

// The same requirements over many versions of one design: each version is the design with other
// values for some of its named sizes. One report a version, in their order, each the report that
// version gives alone. A version that cannot be built says why in its note.
std::vector<RequirementReport> judge_versions(const Scene& scene, const Requirements& requirements,
                                              std::span<const NamedBody> others,
                                              std::span<const std::vector<NewSize>> versions,
                                              unsigned threads, JobContext& job);

// The report in its one form, the same from the API, Python, the command line and the service.
void write_json(const RequirementReport& report, JsonWriter& w);
std::string to_json(const RequirementReport& report);

}  // namespace fg::api
