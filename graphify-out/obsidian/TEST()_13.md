---
source_file: "tests/boundary_test.cpp"
type: "code"
community: "Community 250"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_250
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[boundary_test.cpp]] · [tests/boundary_test.cpp:172](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:172)

graphify keeps one node for all the test cases of a file. They are:

- [`Boundary.EveryDesignAgreesWithItsFormula`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:172)
- [`Boundary.APocketDrawnInPiecesBecomesOneShape`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:191): Pockets that are drawn as boxes, cylinders, rings and balls become one shape in the formula, in whatever direction they go, and its answers are those of the table. With one piece a little off they stay as they are drawn, and are right too.
- [`Boundary.ManyDesignsAreScoredByTheirFormulas`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:328): Designs on the GPU by their formulas alone, many at once, with a solid beside them whose bricks were made before: the GPU gives the bits of the processor, and the true least clearance of every motion is where its score says.
- [`Boundary.AChangedSizeGivesTheSameTableAsStartingOver`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:521): A design with one size changed, again and again: with what is remembered from the version before, and on several threads, the table is the one that a fresh start gives, to the last bit.
- [`Boundary.EdgesWithoutAClosedFormAreFitted`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:580): Edges that are no line, circle or ellipse: two holes of different size that cross, a hole beside a ball, and a wall that cuts a ring.
- [`Boundary.ADesignGivesTheDistancesOfItsStepVersion`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:603): The pass mark of the item: no wrong answer against the STEP version of the same part, which Open CASCADE wrote, and a distance within 0.001 mm at 99% of the points or more.
- [`Boundary.ATableOfARandomDesignIsRight`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:693): A design may be refused, but a table that is given must be right.
- [`Boundary.AFaceThatCannotBeEvaluatedLeavesTheRest`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:782): Number 332 of them has a face that cannot be evaluated. The table is kept, and near that face the engine says no less than the formula does. The picture has no hole there.
- [`Boundary.ADesignWithoutATableSaysWhy`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/boundary_test.cpp:833)
<!-- context:end -->

## Connections
- [[dot-plate()]] - `calls` [INFERRED]
- [[AChangedSizeGivesTheSameTableAsStartingOver]] - `references` [EXTRACTED]
- [[ADesignGivesTheDistancesOfItsStepVersion]] - `references` [EXTRACTED]
- [[ADesignWithoutATableSaysWhy]] - `references` [EXTRACTED]
- [[AFaceThatCannotBeEvaluatedLeavesTheRest]] - `references` [EXTRACTED]
- [[APocketDrawnInPiecesBecomesOneShape]] - `references` [EXTRACTED]
- [[ATableOfARandomDesignIsRight]] - `references` [EXTRACTED]
- [[Boundary_1]] - `references` [EXTRACTED]
- [[EdgesWithoutAClosedFormAreFitted]] - `references` [EXTRACTED]
- [[EveryDesignAgreesWithItsFormula]] - `references` [EXTRACTED]
- [[ManyDesignsAreScoredByTheirFormulas]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `calls` [EXTRACTED]
- [[between()]] - `calls` [INFERRED]
- [[boundary_test.cpp]] - `contains` [EXTRACTED]
- [[design()]] - `calls` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[points_around()_1]] - `calls` [EXTRACTED]
- [[put()]] - `calls` [INFERRED]
- [[random_design()]] - `calls` [EXTRACTED]
- [[to_string()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_250