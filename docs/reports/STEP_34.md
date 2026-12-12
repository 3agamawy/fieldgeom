# Step #34: requirements as code: results

The marks are in [specs/STEP_34.md](../specs/STEP_34.md), numbers 176 to 185. The owner accepted
them as written on 2026-12-11, with seven kinds of requirement (`DECISIONS.md`, U61). Every
number below was measured on the development computer (i7-8700K), through `tools/gentle.ps1`, on
2026-12-11. Everything runs on the float64 reference on the processor. Nothing of this step runs
on the GPU.

Everything in this report is **Implemented & Measured**. What is not built is at the end of this
page.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

## The marks at a glance

| # | Mark | Result |
|---|---|---|
| 176 | The file | **pass, with one difference.** A file of seven requirements is read and written back with the same bytes. 22 files that hold something wrong are refused, 14 of them for one requirement, each with its name and the reason. A target that does not exist is not refused when the file is read: it is answered "no target", by name and with the reason, 5 of 5. Requirements skipped silently: 0 |
| 177 | Planted violations | **pass.** Seven designs with one planted violation each. Each is answered no, by its name, with the value, its bound, the place and the record of the face there. Every place lies where the violation was planted, within the distances the test states |
| 178 | A design that meets everything | **pass.** 7 of 7 yes. Two are proven everywhere and five at the points looked at, 48,798 points 0.625 mm apart |
| 179 | No verdict without proof | **pass.** 100 answers on 4 seeded plates, with limits at the true value and to either side of it. Against the truth: 0. Yes or no without proof: 0. With the limit at the value: 60 of 60 cannot say |
| 180 | A batch of versions | **pass.** 100 seeded versions in one call. Versions whose bytes differ from the bytes they give alone, opened from a file of their own: 0. A version that cannot be built is answered by itself, with the reason |
| 181 | The same bytes | **pass.** 4 runs with 1, 2 and 3 threads give the same 3,218 bytes. Their hash, `ac26176c44281b12`, is pinned in the test and comes from MSVC and from clang-cl |
| 182 | Targets | **pass.** With the feature taken away, its requirement is "no target", never yes. With the hole itself taken away, both requirements on holes are "no target". After an edit, and after its undo, the earlier verdicts are stale |
| 183 | One form of verdict | **pass.** The nine members of a verdict are written by one function in `core/verdict.h`, which knows nothing of a design. The test writes the verdict of a design and one made by hand for a cut through it, and reads the same nine members from both |
| 184 | From everywhere | **pass.** `fg require --json`, the service and Python give the bytes of the API, compared byte for byte |
| 185 | Time | **reported.** One call with the seven requirements on the test plate takes 13.20 s at the engine's own spacing (0.625 mm, 48,798 points, 2 threads). 100 versions in one call take 77.49 s at a spacing of 5 mm |

## What was built

- **A verdict** (`core/verdict.h`): yes, no or cannot say; what it rests on; the value and its
  bound; the place and the record of the face there; the number of points and their spacing
  where it rests on points; and the reason in words. A yes or a no with no proof does not
  exist. Nothing in it belongs to a design alone, so the flags of C3 can use it.
- **Requirements** (`api/requirements.h`): seven kinds, a strict reader and a writer of the
  file, one call that answers every requirement of a file, the same call for a document (with
  the state it was made on, for the stale mark), and the call for a batch of versions.
- **A job of the engine** (`Engine::require`), and its three clients: the command
  `fg require`, the request `POST /models/ID/require` of the service, and `Engine.require` in
  Python. No page: the list of verdicts on the page comes with #30.
- **Two schemas** for programs that write or read the files:
  [specs/requirements_v1.schema.json](../specs/requirements_v1.schema.json) and
  [specs/verdicts_v1.schema.json](../specs/verdicts_v1.schema.json).

## The file (mark 176)

A requirements file stands beside the shape file, which is not touched (U59):

```json
{
  "schema_version": 1,
  "units": "mm",
  "spacing": 1.25,
  "requirements": [
    {"name": "walls", "kind": "wall_thickness", "at_least": 2},
    {"name": "jaw gap", "kind": "clearance", "other": "jaw", "at_least": 1},
    {"name": "corners", "kind": "corner_radius", "tool_radius": 1.5, "tool_axis": [0, 0, 1]},
    {"name": "pocket from above", "kind": "reach", "feature": "P1", "from": [0, 0, 1], "at_least": 0.95},
    {"name": "H1 stays a through hole", "kind": "feature_state", "feature": "H1", "state": "ok"},
    {"name": "P1 depth", "kind": "pocket_depth", "feature": "P1", "at_most": 1},
    {"name": "holes", "kind": "hole_depth", "at_most": 4}
  ]
}
```

This is the file of the tests, [plate.requirements.json](../../tests/data/requirements/plate.requirements.json),
with its plate and its jaw beside it. `spacing` may be left out: the engine then takes a 96th of
the longest side of the part.

- Read and written back: the same bytes.
- Refused when read, 22 of 22. For one requirement, each with its name and the reason, 14: an
  unknown kind, a limit that is not a number, no limit, a member the kind does not take, a
  member nobody knows, the wrong limit, a limit below zero, no feature, a state that is none,
  no other body, a direction of no length, no faces to reach, a record that is none, no tool.
  For the file as a whole, 8: another version, another unit, no list, a member the file does
  not take, a spacing below zero, a requirement without a name, a name used twice, and text
  that is not JSON. A refused file changes nothing of what it was read into.
- A target that is missing from the design is not a fault of the file. It is answered "no
  target" with the reason, and counted apart from yes, no and cannot say (`DECISIONS.md`,
  G108). Measured on five such requirements: a feature that does not exist, a body that was not
  given, a pocket that does not exist, a hole asked about as a pocket, faces of a feature that
  does not exist. Five of five are named. This is where the build differs from the words of
  mark 176.

## The seven kinds

| Kind | The limit | What answers it | Proof |
|---|---|---|---|
| `wall_thickness` | at least, mm | The wall check of #11, on every point of the part | at points |
| `clearance` | at least, mm, to another body | The clearance search of #11: an interval that holds the least distance | everywhere |
| `corner_radius` | a tool radius, mm, and the tool's axis | The corner check of #11, and the curvature of the face in closed form | at points |
| `reach` | at least, a share from 0 to 1 of each face | The reach check of #11 from one direction, on the points of the faces asked about | at points |
| `feature_state` | a state, "ok" if none is given | The feature check of P2, for the one feature | at points |
| `pocket_depth` | at most, depth over width | Depth from the faces of the design, width from rays across the middle of the floor | at points |
| `hole_depth` | at most, depth over diameter | The round faces read by #23, on the design's own solid or on an imported one | everywhere |

"At points" means: a bound at every place that was looked at, with the number of places and
their spacing in the verdict. What is smaller than the spacing can be missed, so a yes at
points is a weaker yes than one proven everywhere. A no needs one place, so a no at points is a
proof.

## Planted violations (mark 177)

One plate of 60 x 40 x 20 mm with a through hole and a pocket with round corners, and a jaw
beside it. Each row plants one fault and runs the seven requirements of the file above.

| Planted | Answer | Value and bound | Limit | Where |
|---|---|---|---|---|
| A wall of 1 mm between the pocket and the side | no | 1.000000 ± 0.000160 mm | at least 2 | on the pocket's wall at y = 19, through to the side face |
| The jaw 0.4 mm away | no | 0.400000 mm, least distance in [0, 0.39999999999999974] | at least 1 | on the face of the plate that looks at the jaw |
| Pocket corners of 1 mm for a tool of 1.5 mm | no | 1.000000 mm ± 1e-9 of it | 1.5 | on the round of a pocket corner, 1 mm from its axis |
| A strap across the pocket | no | 0.500000 of the face reached | at least 0.95 | on the pocket's floor under the strap |
| The hole moved until it breaks out of the side | no | state "changed": the wall is open on 24 of 72 sides | "ok" | on the drill's wall, outside the plate |
| A pocket 17 mm deep and 16 mm wide | no | 1.062500, width 16.00000000624999 mm | at most 1 | on the floor, in its middle |
| A hole 20 mm deep and 4 mm across | no | 5.000000 ± 1e-9 of it | at most 4 | on the axis of the hole |

In the design with the hole that breaks out, two more requirements are not yes, and rightly:
the wall beside the broken hole is 0.547026 mm thick (no), and the part has no closed round hole
left, so the requirement on holes has no target.

## A design that meets everything (mark 178)

| Requirement | Answer | Value and bound | Limit | Proof |
|---|---|---|---|---|
| walls | yes | no wall under 4 mm found | at least 2 | at 48,022 points |
| jaw gap | yes | 2.0000000000000018 mm, least distance in [1.5915102829950256, 2.0000000000000018] | at least 1 | everywhere |
| corners | yes | 3.000000 mm ± 1e-9 of it, the tightest of 5 | 1.5 | at 48,798 points |
| pocket from above | yes | 1.000000 of the face reached least, of 14 faces | at least 0.95 | at 4,628 points |
| H1 stays a through hole | yes | state "ok" | "ok" | at 20,000 points |
| P1 depth | yes | 0.500000: 8 mm deep, 16.000000006249984 mm across | at most 1 | at 456 points |
| holes | yes | 3.333333 ± 1e-9 of it: 20 mm deep, 6 mm across | at most 4 | everywhere |

The bound of the jaw gap is wide, 0.41 mm, and that is meant: the search is narrowed only as far
as the limit needs (`DECISIONS.md`, G116). It proves that the gap is at least 1.59 mm, which
answers "at least 1". The value shown is the distance of two real points.

## No verdict without proof (mark 179)

Four seeded plates. On each, the true values are known from how it was made: the gap to a
round-nosed jaw, 20 over the hole's diameter, the pocket's depth over 16, the tightest radius,
and a wall of 1 mm. Each is asked with its limit at the value itself, at one part in ten
million million to either side, and at 2% to either side: 25 requirements a plate.

- Answers against the truth: 0 of 100.
- Yes or no without proof: 0 of 100.
- With the limit at the value, or one part in ten million million from it: cannot say, 60 of 60.

## A batch of versions (mark 180)

100 versions of the plate with seeded sizes: the hole's diameter and place, the pocket's place
and depth. One call answers them all. Then each version is written as a shape file of its own,
opened from nothing, and answered alone.

- Versions whose bytes differ: 0 of 100.
- Of the 700 verdicts: 587 yes, 111 no, 2 cannot say or no target. 26 versions meet all seven.
- A 101st version names a size the design does not have. It is answered by itself: every
  requirement cannot say, with the reason, and the other 100 are not touched.
- Run at a spacing of 5 mm with the round-nosed jaw, to keep 200 calls affordable in a test.

From Python, a batch of 8 versions gives each the bytes it gives alone as well.

## The same bytes (mark 181)

The seven requirements on the plate, at the file's spacing of 1.25 mm (11,944 points), with 1,
2, 3 and again 2 threads: the same 3,218 bytes. The bytes hold no time and no state number
(`DECISIONS.md`, G113). Their hash is pinned in the test: `ac26176c44281b12` from MSVC and from
clang-cl.

## From everywhere (mark 184)

The three clients are each compared byte for byte with what the API's `judge` gives for the
stored plate, its jaw and its file.

- **The command.** `fg require plate.shape.json plate.requirements.json --body
  jaw=jaw.shape.json --json` prints 3,218 bytes: the API's own. Without `--json` it prints a
  line a verdict and a line of counts with the time. It ends with 0 when every answer is yes.
  With `--set hole_d=4` one answer is no, and it ends with 2. Without the jaw one requirement
  has no target, and it ends with 2. A file with a kind that does not exist ends with 1 and
  names the requirement and the kind.
- **The service.** `POST /api/v1/models/ID/require` takes the file as the body's object and
  the jaw as the id of a loaded model. The answer holds the engine's bytes, the state of the
  document they were made on, and the record of each verdict's face as numbers. The job is
  listed as `require`. After an edit of a size it is marked stale, and asked again it gives 1
  no.
- **Python.** `Engine.require(plate, file, bodies={"jaw": jaw})` gives the bytes that
  `fg require --json` prints. The file may be given as text, as a path or as a dictionary: the
  same bytes. Both schemas accept the file and the answer, and the file's schema refuses a
  kind that is not one. `versions=[...]` gives a batch.

## Time (mark 185)

One call with the seven requirements on the plate, 2 threads:

| Spacing | Points | One call |
|---|---|---|
| 0.625 mm (the engine's own choice) | 48,798 | 13.20 s |
| 1.25 mm (the file of the tests) | 11,944 | 6.83 s through `fg require` |
| 5 mm | 730 | 0.775 s a version (100 versions in 77.49 s, with the round-nosed jaw) |

By kind, each asked alone through `fg require` at 0.625 mm. Each time holds the finding of the
points, which the kinds of one call share:

| Kind | Alone, 0.625 mm | Before the fixes below |
|---|---|---|
| `wall_thickness` | 11.61 s | 12.66 s |
| `clearance` | 0.54 s | 36.42 s |
| `corner_radius` | 9.31 s | 10.59 s |
| `reach` | 3.91 s | 27.07 s |
| `feature_state` | 0.37 s | 3.00 s |
| `pocket_depth` | 2.69 s | 3.14 s |
| `hole_depth` | 0.03 s | 0.03 s |

At a spacing of 5 mm, where the points cost little, the same kinds take 0.19, 0.59, 0.16, 0.06,
0.38, 0.32 and 0.03 s: the feature check, the rays across the pocket and the clearance do not
depend on the spacing.

The time is far from what an AI that tries thousands of versions needs. It is the time of the
float64 reference on the processor, and most of it is the wall check and the corner check of
#11, which look at every point of the part. This is the first measurement of it, not a tuned
one.

The tests of this step take 356 s of the full run with MSVC, of which the batch of 100
versions, answered together and one by one, takes 158 s. They are in the slow tier.

## Faults found on the way

- **A false no from the reach check.** On the plate that meets everything, the first run
  answered "pocket from above" with no: 0.991071 of a wall reached. 2 of its 224 points lie at
  the very foot of the wall, where no line can be started, and the check counted them as not
  reached. Such points are now not decided, and the foot of a wall is no longer taken as inside
  the material (`DECISIONS.md`, G115).
- **A false no from the corner check.** At a spacing of 1 mm the corner check of #11 listed a
  sharp edge where a round corner of 2.37 mm runs smoothly into a flat wall. Every such place
  is now looked at again before it counts (`DECISIONS.md`, G114). This changes `fg dfm corners`
  too.
- **A clearance that took 36 s.** Two flat faces 2 mm apart are the slow case of the search. It
  ran to its end, 36.42 s, without reaching its width. It is now narrowed only as far as the
  limit needs: 0.55 s (`DECISIONS.md`, G116).
- **Lines followed for points nobody asked about.** The reach check followed a line from all
  48,022 points for a requirement on a pocket with 4,628. One call went from 27.07 s to 3.97 s.
- **Features checked that nobody asked about.** The feature check looked at all three features
  for a requirement on one: about 3 s of every call. It now looks at the one
  (`DECISIONS.md`, G117).
- Together, one call on the plate went from 52.0 s to 13.20 s.

## Both compilers, the format check and the full runs

| Run | Result |
|---|---|
| MSVC, all tests | 653 of 653 pass, 1,117 s |
| clang-cl, all tests | 653 of 653 pass, 812 s |
| Format check | passes, 284 files |
| The pinned bytes of mark 181 | the same hash from both compilers |

The suite had 639 tests before this step. It has 14 more: eleven for the requirements, one each
for the command and the service, and one from Python. Nine of them take 5 s or more and stand
in the slow tier, which now holds 51 tests (`tests/slow_tests.txt`). The layering check needed
no change. The Linux build on GitHub had not run this step when this report was written.

## What is not built

- **No page.** The list of verdicts on the page comes with #30 (U61).
- **No batch in the service or in `fg require`.** The service answers one version a call, and
  the command takes one version with `--set` (`DECISIONS.md`, G112, G118).
- **Nothing on the GPU.**
- **No tolerances of a drawing** (GD&T), and **no requirements on a cut**. C3 will use the same
  form of verdict for its flags.
- **A pocket with an island in its middle** gets cannot say, and a pocket with a narrow arm is
  judged by the way across its middle (`DECISIONS.md`, G111).
- **Imported parts:** clearance, wall thickness, corner radius, reach by face records and hole
  depth are answered for them. Feature state and pocket depth need named features, which only
  designs have. No test of this step runs the kinds on an imported part.

## What waits for the owner

1. **Is a yes at points a yes?** Five of the seven kinds look at points of the part. What is
   smaller than the spacing can be missed. The verdict says so (`proof: at_points`, with the
   spacing). If you want a yes only where it is proven everywhere, those five can answer at
   most "cannot say" until they have a proof of that kind.
2. **The time.** 13 s for one call is far from thousands of versions. The checks that take it
   are those of #11. Should speeding them up come before #21, or after the steps of this
   milestone?
3. **The word to commit and push** milestone 2 and this step. Nothing of either is committed.

**Answered on 2026-12-11 (`DECISIONS.md`, U62).** Questions 1 and 2: a yes at points counts as
a yes for a search and stays labelled, and a sign-off asks for a proof everywhere. A second
part of this step comes before #21: corner radius, feature state and pocket depth from the
design's own faces. Its draft marks, 186 to 193, are in the spec and wait to be confirmed.
Question 3 was answered the same day (U63): the marks are confirmed, and milestone 2 and this
step were committed and pushed.

## Every file changed or added in this step

**Added**

- `include/fieldgeom/core/verdict.h`: the verdict, `at_least`, `at_most`, and the writer of its
  nine members.
- `include/fieldgeom/api/requirements.h`, `src/api/requirements.cpp`: the kinds, the file's
  reader and writer, `judge`, `judge_versions`, `stale`, and the writer of the answer.
- `tests/requirements_test.cpp`: the eleven tests of marks 176 to 183 and 185.
- `tests/data/requirements/plate.shape.json`, `jaw.shape.json`, `plate.requirements.json`: the
  plate of the tests, its jaw and its file. A test holds them against what the code builds.
- `python/test_requirements.py`: mark 184 from Python, and a batch.
- `docs/specs/requirements_v1.schema.json`, `docs/specs/verdicts_v1.schema.json`.
- `docs/reports/STEP_34.md`: this report.

**Changed**

- `include/fieldgeom/dfm/dfm.h`, `src/dfm/dfm.cpp`: the reach of a face says how many of its
  points were not decided and names a point that was stopped; a start at the foot of a wall is
  not inside the material; a sharp corner is looked at again before it counts, and can be
  `unsure`.
- `include/fieldgeom/feature/check.h`, `src/feature/check.cpp`: `check_one`, and for every face
  a first sample that shows and a first sample in a sector that is open.
- `include/fieldgeom/api/engine.h`, `src/api/engine.cpp`: `Engine::require` and its job.
- `apps/fg/checks.cpp`, `apps/fg/checks_command.h`, `apps/fg/cli.cpp`: `fg require`.
- `apps/service/service.cpp`: the request `require`.
- `python/native.cpp`, `python/fieldgeom/__init__.py`, `python/CMakeLists.txt`:
  `Engine.require`, the class `Verdicts`, the binding's interface number 4, the new test.
- `CMakeLists.txt`, `tests/CMakeLists.txt`: the new files.
- `tests/cli_test.cpp`, `tests/service_test.cpp`: one test each for mark 184.
- `tests/slow_tests.txt`: the slow tests of this step.
- `docs/specs/STEP_34.md`, `docs/ROADMAP.md`, `docs/TASKS.md`, `docs/DECISIONS.md` (U61, G107
  to G118), `docs/ARCHITECTURE.md`, `docs/OPEN_QUESTIONS.md`, `README.md`, `CLAUDE.md`.

This step and milestone 2 were committed and pushed on 2026-12-11, on the owner's word (U63).
