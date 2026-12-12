# Step #21, first part: first derivatives by a size and by a toolpath number

**Status: proposal for milestone 3 of Phase 2. Nothing of it is built.** The owner moved the
first part of #21 up from Phase 4 on 2026-12-11 (`DECISIONS.md`, U58), and the same day set what
it holds for toolpaths (`DECISIONS.md`, U60). The marks below are a draft: they get their numbers
when the step starts, and they are the owner's to change. No code is written before they are
confirmed. The rest of #21, boundary integrals and inverse fitting, stays in Phase 4.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

## Goal, in plain language

A search over designs or over toolpaths asks one thing again and again: if this number changes a
little, how does the answer change? Today the engine can only try the number and look. This step
gives the slope with the answer, so that a search is steered and not guessed.

"This number" is a named size of a design, or a number of a toolpath: where a cutter location
is, how far apart the passes are, how large the tool is. "The answer" is a distance, or a check
of #34 that is built from distances.

## What exists (Implemented & Measured)

- Every answer of the float64 reference carries the gradient in space: the direction to the
  nearest surface, taken from the piece that wins at the point. On a cut stock too.
- Sizes of a design have names and are changed by command. A size changed in place is evaluated
  again without a rebuild (#26).
- A record on every answer names the piece that won. On a cut surface it names the move and the
  stage of the tool (`DECISIONS.md`, G90).
- No derivative by a size or by a toolpath number is computed.

## What is to be built (Planned / Roadmap: modelled, not yet measured)

1. **The derivative of a distance by each named size of a design**, carried forward through the
   tree by the rule the gradient in space follows: at a min or a max the answer takes the
   derivative of the piece that wins. It is kept apart from the gradient in space. One more pass
   for each size, and no stored tape.
2. **The derivative of each check of #34** by each size, from the derivatives of the distances
   the check is built from.
3. **As intervals over a range of sizes:** an interval that holds the derivative for every size
   between two values. With it a requirement can be proven for a whole range at once.
4. **By the numbers of a toolpath (U60).** On a cut stock, the first derivative of a distance
   and of each check by:
   - a cutter location: the three coordinates of an end of the move that wins;
   - a stepover: the number of a raster that sets how far apart its passes are, through the
     cutter locations it moves;
   - the radius of the tool: a number of the stage that wins.

   It is given where one move wins and the contact is smooth.
5. **Ridges are flagged, never crossed (U60).** Where the move that wins changes, the record
   changes, and there is no single derivative. The answer is flagged as a ridge and names the
   two records. Nothing is differentiated across a min or a max, and no average of two sides is
   ever given. The same holds on a design where the winning piece changes.
6. **First order only (`DECISIONS.md`, X9).** No second derivative by a size or by a toolpath
   number. An optimiser over these derivatives uses first-order methods, or builds its
   second-order estimate from first derivatives: Gauss-Newton, L-BFGS. Curvature in space stays
   what #10 gives, leaf by leaf (X4).

## Draft pass marks

| Draft | What is measured | Pass |
|---|---|---|
| a | By a size, at points | At seeded points, for each named size of seeded designs: the derivative of the distance agrees with central differences of the float64 reference within the bound the answer states. Compared only where one piece wins on both sides of the difference |
| b | Checks | The derivative of each check of #34 by each size agrees with differences in the same way |
| c | Intervals over a range | For seeded ranges of a size: the interval holds the derivative at every sampled size of the range. Outside: 0 |
| d | A proof over a range | A requirement proven for a whole range of sizes holds at every sampled size in it. Failures: 0 |
| e | Where the winner changes, on a design | At seeded points where the winning piece changes, the answer says so and gives no derivative. Derivatives given there: 0 |
| f | By a toolpath number (U60) | On a cut stock, at seeded points where one move wins and the contact is smooth: the derivative of the distance by a cutter location, by the stepover of a raster and by the tool radius agrees with differences of the float64 reference, the stock built again with the number changed, within the stated bound |
| g | Ridges (U60) | At seeded points on the ridges of the cusp case of C1: each is flagged as a ridge with its two records. Derivatives given across a ridge: 0 |
| h | First order only (X9) | The interface holds no second derivative by a size or by a toolpath number |
| i | Cost | The time for the derivatives by `n` sizes against the time of the value alone is reported, for `n` of 1, 10 and 50. No tape is stored, counted |
| j | Both compilers | The derivatives of the reference are the same bits from MSVC and from clang-cl |

## Asked of the owner before it starts

- **Which numbers of a toolpath come first.** The proposal is the three of U60: cutter location,
  stepover and tool radius. The direction of the tool axis follows with 3+2 in C3.
- **Whether these derivatives are asked on the GPU as well**, or on the float64 reference only
  at first. The proposal: the reference first, as for every step, and the GPU when a search
  shows that it needs them there.

## What it does not give

- It steers numbers, not structure: how many holes there are, or how many passes, still needs a
  search.
- It is local. A slope says nothing about a better answer far away.
- On a ridge there is no slope, by design. A search that sits on ridges gets flags and has to
  step off them.
