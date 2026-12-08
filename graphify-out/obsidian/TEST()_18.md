---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 56"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:141)

graphify keeps one node for all the test cases of a file. They are:

- [`Boundary.EveryDesignAgreesWithItsFormula`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:141)
- [`Boundary.APocketDrawnInPiecesBecomesOneShape`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:158): Pockets that are drawn as boxes, cylinders, rings and balls become one shape in the formula, in whatever direction they go, and its answers are those of the table. With one piece a little off they stay as they are drawn, and are right too.
- [`Boundary.ManyDesignsAreScoredByTheirFormulas`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:295): Designs on the GPU by their formulas alone, many at once, with a solid beside them whose bricks were made before: the GPU gives the bits of the processor, and the true least clearance of every motion is where its score says.
- [`Boundary.EdgesWithoutAClosedFormAreFitted`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:453): Edges that are no line, circle or ellipse: two holes of different size that cross, a hole beside a ball, and a wall that cuts a ring.
- [`Boundary.ADesignGivesTheDistancesOfItsStepVersion`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:475): The pass mark of the item: no wrong answer against the STEP version of the same part, which Open CASCADE wrote, and a distance within 0.001 mm at 99% of the points or more.
- [`Boundary.ATableOfARandomDesignIsRight`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:507): Designs nobody would draw. Sizes and places are whole and half millimetres and most turns are quarter turns, so that faces often coincide, touch or meet in one corner. A design may be refused, but a table that is given must be right.
- [`Boundary.ADesignWithoutATableSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:615)
<!-- context:end -->

## Connections
- [[ADesignGivesTheDistancesOfItsStepVersion]] - `references` [EXTRACTED]
- [[ADesignWithoutATableSaysWhy]] - `references` [EXTRACTED]
- [[APocketDrawnInPiecesBecomesOneShape]] - `references` [EXTRACTED]
- [[ATableOfARandomDesignIsRight]] - `references` [EXTRACTED]
- [[Boundary_1]] - `references` [EXTRACTED]
- [[EdgesWithoutAClosedFormAreFitted]] - `references` [EXTRACTED]
- [[EveryDesignAgreesWithItsFormula]] - `references` [EXTRACTED]
- [[ManyDesignsAreScoredByTheirFormulas]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `calls` [EXTRACTED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[design()]] - `calls` [EXTRACTED]
- [[half_2]] - `calls` [INFERRED]
- [[points_around()]] - `calls` [EXTRACTED]
- [[put()_1]] - `calls` [INFERRED]
- [[to_string()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_56