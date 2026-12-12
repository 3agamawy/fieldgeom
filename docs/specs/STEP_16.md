# Step #16: integrals with bounds, cutter engagement, and roughness as a number

**Status: proposal for milestone 3 of Phase 2. Nothing of it is built.** The step is one of the
22 the owner added on 2026-12-10, and the owner named it again on 2026-12-11 (`DECISIONS.md`,
U56). The same day the owner put roughness into it as a query for measuring (`DECISIONS.md`,
U60). The marks below are a draft: they get their numbers when the step starts, and they are
the owner's to change. No code is written before they are confirmed.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

## Goal, in plain language

Numbers that are sums over a whole shape or a whole surface: how much volume, how much stock
was removed, where the centre of mass is, how much of the cutter is in the material, how rough
the cut surface is. Each is given as an interval that holds the true value, never as one number
from samples.

## What exists (Implemented & Measured)

- The stock as a field with a status on every answer (#31), and frames (#32).
- The height of one ridge between two passes, by a certified search (C1 and C2).
- Curvature on faces of designs and of imported parts (#10). Its extension to cut surfaces is
  planned with C3.
- The build check that keeps every term of motion out of the geometry modules (#6).
- No integral with a bound, no engagement and no roughness is computed.

## What is to be built (Planned / Roadmap: modelled, not yet measured)

1. **Volume, mass, centre of mass and inertia** from an octree pruned by intervals, with the
   divergence theorem. A cell that is certainly inside is added in closed form. The cells the
   surface passes through set the width of the interval, and refining them narrows it.
2. **Removed stock**: the same for the stock before and after a cut.
3. **Cutter engagement and removal rate as geometry**: from rays and arcs along the envelope of
   the cutter against the stock field. Feed and speed are not in it (#6).
4. **The coupling of curvature to the motion of the machine**, `a_n = k_n * v^2`, belongs to the
   motion planner and stays outside the kernel.
5. **Roughness as a certified number, asked when wanted (U60).**
   - `Ra` along a line: the mean of the absolute height of the cut surface from its mean line.
   - `Rz` along a line: the height from the lowest valley to the highest ridge.
   - The same two over a patch of the surface.
   - Heights are measured from the nominal surface, so a curved part is not called rough for
     being curved.
   - Each is an integral or a search with an interval that holds the true value.
   - It is a query for measuring, run on demand for a line or a patch. Nothing of it is
     computed during playback.

**What the split is (U60).** The picture of the finish is C3's: the signed map of deviation and
the map of scallop height, over the faces of the nominal part, for the eye. The numbers are
this step's.

**What roughness means here.** It is the roughness of the simulated geometry: what the shape of
the tool and the path leave. Chatter, wear, built-up edge and the material are not in it. So a
surface measured on the machine can differ from this number.

## Draft pass marks

| Draft | What is measured | Pass |
|---|---|---|
| a | Volume, centre of mass, inertia | For shapes with closed forms (a box, a ball, a cylinder with a hole, a torus): every interval holds the closed form. The half-width against the value is reported for three depths of the octree |
| b | Refining narrows | At each of the three depths the interval lies in the one before and is narrower |
| c | Removed stock | A block cut by a flat end along known moves, a slot with a closed form: the interval of the removed volume holds it |
| d | Engagement | A flat end in a full slot and along a shoulder of known width: the angle of engagement along the arc of the cutter holds the closed form within its bound |
| e | Status | Where the stock is bound-only, the interval is wider, never narrower. Every quantity says whether it rests on certified values |
| f | Roughness along a line (U60) | On the cusp case of C1, a line across the passes: the interval of `Rz` holds the closed form of the cusp height, and the interval of `Ra` holds the value of the arc profile, worked out apart from the engine. The half-widths are reported |
| g | Roughness over a patch (U60) | On the same surface, a rectangle of whole passes: `Ra` and `Rz` of the patch hold the values of the line, because the surface does not change along the passes |
| h | From the nominal surface (U60) | On the dome of C2: `Rz` holds the cusp height that the ball, the stepover and the curvature of the dome give in closed form. Measured from a plane it would not, and the test shows that too |
| i | On demand (U60) | Roughness evaluations during a playback without a roughness query: 0, counted |
| j | Layering | The build check passes: no term of motion in the geometry modules |
| k | Both compilers | Every interval of the reference is the same bits from MSVC and from clang-cl |

## Asked of the owner before it starts

- **Which rules of a standard `Ra` and `Rz` follow.** A standard also fixes a sampling length
  and a filter. The proposal for the first version: no filter, the whole line asked is one
  length, and the answer says so. Then the rules of the standard the owner names, ASME or ISO.
- **Density**, for mass and inertia: an input of the job, as the limit of a gouge is. The engine
  fixes none.

## What it does not give

- No roughness of a real surface: see above.
- No removal rate in volume per time: that needs the feed, which is outside the kernel.
