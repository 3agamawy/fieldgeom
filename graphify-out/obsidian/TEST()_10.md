---
source_file: "tests/bricks_test.cpp"
type: "code"
community: "Community 184"
location: "L163"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_test.cpp]] · [tests/bricks_test.cpp:163](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:163)

graphify keeps one node for all the test cases of a file. They are:

- [`Bricks.EveryAnswerIsWithinItsBoundOfTheReference`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:163)
- [`Bricks.TheGraphicsCardGivesTheSameBits`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:177): The graphics card runs the same kernel and gives the same bits, answer for answer. Skipped on a computer without one, and in a build without the CUDA toolkit.
- [`Bricks.TheGraphicsCardBuildsTheSameBricks`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bricks_test.cpp:206): The card also builds the bricks, with the same steps and the same bits.
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[EveryAnswerIsWithinItsBoundOfTheReference]] - `references` [EXTRACTED]
- [[TheGraphicsCardBuildsTheSameBricks]] - `references` [EXTRACTED]
- [[TheGraphicsCardGivesTheSameBits]] - `references` [EXTRACTED]
- [[brick_tables()]] - `calls` [INFERRED]
- [[bricks_of()]] - `calls` [EXTRACTED]
- [[bricks_test.cpp]] - `contains` [EXTRACTED]
- [[compare()]] - `calls` [EXTRACTED]
- [[full_tier()]] - `calls` [INFERRED]
- [[points_of()]] - `calls` [EXTRACTED]
- [[report()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184