# Step #34: requirements as code

**Status: built on 2026-12-11, the first step of milestone 3 of Phase 2. Marks 176 to 185
pass ([reports/STEP_34.md](../reports/STEP_34.md)); where the build differs from the plan is
said below.** The owner added
the step on 2026-12-11 (`DECISIONS.md`, U58), and answered where requirements are written the
same day (`DECISIONS.md`, U59): in a file of their own beside the shape file, so the frozen shape
format is not touched, and the engine fixes no limit of its own. The owner started the step with
seven kinds of requirement (`DECISIONS.md`, U61), which is read as the draft marks accepted as
written: they are marks 176 to 185 below. What is measured is in `reports/STEP_34.md`.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

## Goal, in plain language

A design says what is asked of it, and the engine referees. One call answers every requirement
with yes, no or cannot say. A program or an AI can then propose many versions of a design and
keep the ones that pass, without a person reading each one.

## What exists (Implemented & Measured)

- The checks, one by one (#11, [reports/PHASE_1_5.md](../reports/PHASE_1_5.md)): clearance and
  interference of two bodies, wall thickness, corner radius against a tool, reach from a
  direction.
- The state of every feature after an edit, for example a hole that now breaks out (P2).
- Many versions of a design evaluated in one call from Python
  ([reports/SIMULATE.md](../reports/SIMULATE.md)).
- On a stock, a limit is answered yes or no only where the bound of the value proves it, and
  "cannot say" otherwise (#31).
- A mark on earlier results after an edit: stale until run again (#27).
- No place where a design says what is asked of it, and no call that answers all of it at once.

## What is to be built (Planned / Roadmap: modelled, not yet measured)

1. **A requirements file** beside the shape file, with a version number and a published schema,
   written the same way every time. A requirement has a name, a kind, what it applies to (a
   body, a feature or a datum by its name, or a face by its record), and a limit. The limit is
   always an input: the engine holds no limit of its own.
2. **The seven first kinds** (the owner's word, U61), each built on a check that exists:
   - a wall is at least so thick;
   - two bodies keep at least so much clearance, or do not cut each other;
   - every inside corner takes a tool of at least this radius;
   - these faces are reached from this direction;
   - a named feature keeps its state, for example a hole stays a through hole.
   - a pocket is at most so deep for its width (added by the owner, U61);
   - a hole is at most so deep for its diameter (added by the owner, U61).
3. **One call** answers every requirement: yes, no or cannot say, each with the value, its
   bound, the place where it is worst, and the record of the face there. A yes or a no is given
   only where the bound proves it. The call is a job: it reports progress and can be cancelled.
4. **Many versions in one call:** the same requirements over a batch of versions of the design.
5. **One form of verdict** for designs and for cuts. The flags of C3 use it.
6. **From everywhere:** the API, Python, the `fg` command and the service give the same answer.
7. **After an edit** the earlier verdicts are marked stale (#27) until the call is made again.

## What published rule sets check first (a quick pass, 2026-12-11)

The owner asked where the five kinds came from. They were the writer's choice: each stands on a
check that is built. A quick pass over published work followed, from search summaries only:
the survey of Gupta, Regli, Das and Nau (1997) and the public design checklists of four
machining services ([REFERENCES.md](../REFERENCES.md), section 5). Nothing was read in full.

| What the checklists check for milling | In the five? |
|---|---|
| Inside corners that a round tool cannot make, and the radius against the tool | yes: corner radius for a tool |
| Walls that are too thin | yes: wall thickness |
| Features a tool cannot reach, and undercuts | yes: reach from a direction |
| Pockets that are too deep for their width | **no** |
| Holes that are too deep for their diameter | **no** |
| Thin walls that are too tall for their thickness | no |
| Standard drill sizes, thread depth, tolerances and finish | no: they belong to drawings and tools (Q4, #13) |

Clearance between two bodies and the state of a named feature are not on those lists. They
come from this project: fixtures, and the feature layer.

The limits in the checklists are rules of thumb and differ from one list to the next. That
fits the owner's answer (U59): the engine fixes no limit, and a requirement names its own.

**After the pass the owner added two kinds to the five (U61),** both as a ratio with its limit
as an input: the depth of a pocket against its width, and the depth of a hole against its
diameter.
On a design both are known features with named faces (`hole`, `pocket` and `slot` in the
catalogue of features). On an imported part a hole is recognised (#23) and a pocket is not
yet, so there the pocket ratio says "no target".

## Pass marks

| Mark | What is measured | Pass |
|---|---|---|
| 176 | The file | A requirements file is read and written back with the same bytes. An unknown kind, a target that does not exist, or a limit without a number is refused with the name of the requirement and the reason. Requirements skipped silently: 0 |
| 177 | Planted violations | Generated designs with one planted violation each: a wall too thin, two bodies too near, a corner too tight for the tool, a face out of reach, a hole that breaks out, a pocket too deep for its width, a hole too deep for its diameter. Each is answered no, by its name, with the value, its bound, the worst place and the record of the face there. The place is within a stated distance of the planted one |
| 178 | A design that meets everything | Every requirement is answered yes, and each yes has a bound that proves it |
| 179 | No verdict without proof | With limits set inside the bound of the value, the answer is "cannot say". A yes or a no without a bound that proves it: 0, over seeded designs and limits |
| 180 | A batch of versions | 100 versions in one call give, for every version, the bytes that version gives alone |
| 181 | The same bytes | The same design and requirements give the same bytes on every run, with any number of threads, and from MSVC and clang-cl |
| 182 | Targets | After an edit that removes the target of a requirement, it is reported as "no target", never as yes. After any edit the earlier verdicts are marked stale |
| 183 | One form of verdict | The verdict holds yes, no or cannot say, the value, its bound, the place and the record, and nothing that only a design has. C3's draft marks e and f use it later |
| 184 | From everywhere | Python, the `fg` command and the service give the bytes of the API |
| 185 | Time | The time of one call on the test designs, and of the batch of 100 versions, is reported |

## What the owner answered (U61)

- **The marks:** accepted as written, by the word to start building.
- **The kinds:** seven. The five of the first proposal, and the two ratios the pass over
  published checklists added.
- **The page:** not in this step. The list of verdicts on the page comes with #30.

## Where the build differs from the plan

Built on 2026-12-11. The results are in [reports/STEP_34.md](../reports/STEP_34.md), the reasons
in `DECISIONS.md`, G107 to G118.

- **"No target" is an answer, not a refusal.** Mark 176 asks that a target that does not exist
  is refused with the name and the reason. Whether a feature or a body exists is known only
  when the file meets a design. So the file is read, and the requirement is answered "no
  target" with its name and the reason, and counted apart. What is wrong in the file itself is
  refused when it is read (G108).
- **Two kinds of proof.** A verdict says what it rests on: `everywhere`, or `at_points` with
  the number of points and their spacing. Clearance and hole depth are proven everywhere. Wall
  thickness, corner radius, reach, feature state and pocket depth are proven at the points
  that were looked at (G107).
- **The state of a feature has no number.** Its verdict holds the state, the face that shows
  it and a place on it.
- **Reach is a share.** The limit of a reach requirement is the share of the points of each
  face that must be reached, 1 when none is given. Points that no line can be started for
  make the share an interval (G115).
- **A clearance is narrowed only as far as its limit needs** (G116). Its bound proves the
  answer and can be wide.
- **The batch is in the API and in Python.** `fg require` takes one version, with `--set`.
  The service answers one version a call, as mark 133 keeps batches out of it (G112, G118).
- **A corner that could not be told** from a smooth join gives cannot say (G114).

## Second part: three kinds proven everywhere (U62)

**Status: started on 2026-12-11.** The owner agreed to this part on 2026-12-11
(`DECISIONS.md`, U62) and confirmed marks 186 to 193 as written the same day (U63). It stands
before the first part of #21.

**Why.** Five of the seven kinds look at points of the part, 0.625 mm apart on the test
plate. What is smaller than the spacing can be missed, so their yes is weaker than a yes that
is proven everywhere. Three of the five can be read from the faces of the design itself,
which the engine already holds exactly for a design without offsets (the table of faces and
edges behind exact distances, and the solid the round features are read from). Reading them
is also far cheaper than looking at points: the corner check takes 9.31 s of a call today.

**What it builds (Planned / Roadmap, not measured).**

- **Corner radius** from the faces and edges of the design's exact solid: the radius of every
  hollow round face along the tool in closed form, and every concave edge along the tool with
  its angle. Proof: everywhere.
- **The state of a feature** from the same solid: whether each face a feature names is there,
  and whether a wall goes all the way round. Proof: everywhere.
- **The width of a pocket** from the outline of its floor, for straight and round walls, by
  the same definition as today: the shortest way across through the middle of the floor. The
  depth is exact already. Proof: everywhere.
- **Sign-off.** A requirements file may say `"proof": "everywhere"`. A yes that rests on points
  is then answered cannot say, with the reason. A no stays a no: one place proves it.
- **Where the exact solid does not exist** (a design with offsets, an imported part without
  the faces needed) the answer of the first part stays, labelled `at_points`.

| Mark | What is measured | Pass |
|---|---|---|
| 186 | Corners from the faces | On seeded plates with pockets of known corner radius, the radius is the known one within one part in a thousand million, and the proof is `everywhere`. Planted corners that the points miss at the engine's own spacing (a round corner of 0.2 mm, a sharp notch 0.1 mm wide) are each answered no, with the place. Missed: 0 |
| 187 | Feature state from the faces | A hole whose wall breaks out of the part by 0.01 mm is answered no, with the place. A hole that stays inside by 0.01 mm is answered yes. Both are proven `everywhere`. The same for a pocket floor that is cut away |
| 188 | Pocket width from the outline | On seeded pockets with straight and round walls the width is the known one within one part in a thousand million, and the proof is `everywhere`. A pocket with an island in its middle is answered cannot say |
| 189 | Agreement with the first part | On the test plate, the seven planted violations and the seeded plates of mark 179: wherever the first part answered yes or no, the second part gives the same answer. Contradictions: 0. With the limit at the true value the answer is cannot say |
| 190 | An honest fallback | A design with an offset, and an imported part, get the answer of the first part for these three kinds, labelled `at_points`. An answer labelled `everywhere` without the exact solid: 0 |
| 191 | Sign-off | With `"proof": "everywhere"` in the file, every yes that rests on points becomes cannot say, with the reason. Every no stays a no. A file without the member gives the bytes it gives today |
| 192 | The same bytes | The marks 180 and 181 again: a batch gives each version the bytes it gives alone, and the bytes are the same from 1, 2 and 3 threads and from MSVC and clang-cl |
| 193 | Time | Corner radius, feature state and pocket depth together take under 1 s on the test plate at the engine's own spacing. Asked alone they take 9.31 s, 0.37 s and 2.69 s today. The time of one call with all seven, 13.20 s today, is reported |

**What this part leaves for later, with C3 (U62):** wall thickness and reach proven
everywhere by a search over boxes; points skipped where a range shows that nothing can
matter; points kept between versions; lines followed on the GPU. The targets for all of it,
about 1 s a version on the processor and about 0.1 s with the GPU, are targets and not
measurements.

## What it does not give

- Tolerances of a drawing (GD&T). They are requirements too, and they come with Q4 and Q5.
- Requirements on a cut. C3 uses the same form of verdict for its flags.
- A search. This step referees. The search that proposes versions is the caller's, steered by
  the derivatives of #21.
