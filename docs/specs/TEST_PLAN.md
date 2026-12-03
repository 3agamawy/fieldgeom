# Test plan (M0 and M1)

**Status: M0 part in force. M1 part is a proposal, awaiting approval with `M1.md`.**

## Rules

1. **Tests before implementation.** For each M1 module the tests are written and committed first.
   They fail, then the implementation makes them pass.
2. **Every tolerance is derived, not chosen.** A comparison uses the bound that the code under test
   reports, plus the stated accuracy of the reference. No bare "1e-6".
3. **References are independent.** A value is checked against a different formula, a brute-force
   computation with a known error, or a closed form. Never against the same code path.
4. **Everything random is seeded.** Seeds are constants in the test source. A failing case prints
   its seed and the scene, so it can be rerun alone.
5. **A number in a document comes from a test or benchmark that was run.** Reports quote the
   command and its output.

## Tiers

| Tier | CTest label | Runs | Budget | Contents |
|---|---|---|---|---|
| Unit | `unit` | every build | seconds | kernels, intervals, graph rules, validation |
| Property, quick | `property` | every build | under a minute | each property on a small number of scenes |
| Property, full | `property-full` | before a milestone report, and on request | minutes | the sizes named in the pass criteria |
| Benchmark | not a test | `./tools/build.ps1 -Bench` | as needed | timing, memory and accuracy to JSON |

Budgets are intentions. Actual times will be recorded when the tests exist.

## M0

| Test | Checks |
|---|---|
| `smoke.version` | the library links and reports the version set in CMake |
| `bench.empty_harness` | `fg_bench` runs with no benchmarks and writes a parsable JSON file with an empty result list |

## M1, by module

| Module | Tests |
|---|---|
| core / `Interval` | enclosure of each operation by error-free transformations (two-sum, two-product); monotonicity; behaviour at zero and at infinities; floating-point environment check |
| prim | per primitive: hand-computed values, sign on each side, gradient against central differences, closest point, face numbers, range encloses, range narrows as the box shrinks |
| prim / profile | a quarter-circle-and-line profile revolved equals the sphere and cylinder it should; profile distance against a brute-force polyline |
| graph | class of every node kind against the table in the architecture; random trees; validation rejects the invalid offset; parameter edit changes only what depends on it |
| compile | the tape evaluates to the same value as a direct recursive evaluation of the graph, bit for bit; tie-break by lower leaf index |
| sweep | ball sweep equals capsule; ball-end sweep against dense time sampling; error bound covers the difference |
| eval | status follows the class; batch evaluation equals one-at-a-time evaluation bit for bit; thread count does not change results |
| query | the height search on shapes with known answers (sphere top, box top, two overlapping spheres) before it is used on the cusp |
| end to end | the cusp test and its three side checks |

## M1 brute-force reference, sizes

Proposed for the full tier: scene extent about 4 mm, surface sample spacing `h` = 0.02 mm, sign-check
step `delta` = 1e-6 mm, at least 100 scenes and 200 query points per scene. The quick tier uses 10
scenes. These sizes are estimates of what fits the budget and will be fixed, with measured run
times, when the tests are written.

## What a milestone report contains

The command lines, the test and benchmark output, the machine (from `ENVIRONMENT.md`), the commit
hash, each pass criterion with its measured value, and anything that could not be verified.

## Looking ahead to M2

The M2 criterion "results with culling are identical to results without" will be a bit-for-bit
comparison of value, gradient, patch id and status between the cached and uncached evaluators on
the M1 random scenes and on the 500,000-move workload. The M1 tests are written so that the same
suites can be run against a second evaluator without change.
