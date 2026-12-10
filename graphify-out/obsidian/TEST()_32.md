---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Community 70"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_70
---

# TEST()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:152](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:152)

graphify keeps one node for all the test cases of a file. They are:

- [`Spline.ARationalCurveOfDegreeTwoIsAnExactQuarterCircle`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:152)
- [`Spline.EvaluationAgreesWithTheDefinitionOfTheBasisFunctions`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:170)
- [`Spline.ACurveWhoseDataDoNotFitTogetherGivesTheOriginAndIsNotDrawn`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:186)
- [`Spline.ParameterOfFindsTheNearestPointAndTheEndsExactly`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:198)
- [`Spline.ClosedMeansThatTheCurveEndsWhereItStarts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:229)
- [`Polyline.ALineEdgeIsItsTwoEnds`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:237)
- [`Polyline.ACircleOrEllipseEdgeStaysWithinTheChordTolerance`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:250)
- [`Polyline.ASplineEdgeStaysWithinTheChordTolerance`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:295)
- [`Polyline.AnEdgeRunsFromItsFirstParameterToItsSecondAlsoDownwardsAndInside`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:330)
- [`Polyline.AnEdgeOverTheStartOfAClosedCurveGoesAround`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:350)
- [`Polyline.AnEdgeWithoutACurveThatCanBeEvaluatedIsNotDrawn`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:381)
- [`SplineReader.EveryFormOfABSplineCurveIsReadAsItIsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:540)
- [`SplineReader.TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:679)
- [`SplineReader.ACurveThatCannotBeReadIsReportedAndItsEdgeIsKept`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:700)
- [`SplineReader.AClosedEdgeStartsAtItsVertexAndGoesOnceAroundItsCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:847)
- [`SplineReader.AClosedEdgeOnACurveThatDoesNotCloseIsReportedAndDrawnAlongTheWholeCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:875)
- [`Extent.OfASolidWithCircleEdgesIsTheBoxOfItsCircles`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:891)
- [`Extent.CountsTheFacesThatCanReachBeyondTheirEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:931)
- [`Extent.IncludesASplineEdgeThatLeavesTheBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:942)
<!-- context:end -->

## Connections
- [[ACircleOrEllipseEdgeStaysWithinTheChordTolerance]] - `references` [EXTRACTED]
- [[AClosedEdgeOnACurveThatDoesNotCloseIsReportedAndDrawnAlongTheWholeCurve]] - `references` [EXTRACTED]
- [[AClosedEdgeStartsAtItsVertexAndGoesOnceAroundItsCurve]] - `references` [EXTRACTED]
- [[ACurveThatCannotBeReadIsReportedAndItsEdgeIsKept]] - `references` [EXTRACTED]
- [[ACurveWhoseDataDoNotFitTogetherGivesTheOriginAndIsNotDrawn]] - `references` [EXTRACTED]
- [[ALineEdgeIsItsTwoEnds]] - `references` [EXTRACTED]
- [[ARationalCurveOfDegreeTwoIsAnExactQuarterCircle]] - `references` [EXTRACTED]
- [[ASplineEdgeStaysWithinTheChordTolerance]] - `references` [EXTRACTED]
- [[AnEdgeOverTheStartOfAClosedCurveGoesAround]] - `references` [EXTRACTED]
- [[AnEdgeRunsFromItsFirstParameterToItsSecondAlsoDownwardsAndInside]] - `references` [EXTRACTED]
- [[AnEdgeWithoutACurveThatCanBeEvaluatedIsNotDrawn]] - `references` [EXTRACTED]
- [[ClosedMeansThatTheCurveEndsWhereItStarts]] - `references` [EXTRACTED]
- [[CountsTheFacesThatCanReachBeyondTheirEdges]] - `references` [EXTRACTED]
- [[EvaluationAgreesWithTheDefinitionOfTheBasisFunctions]] - `references` [EXTRACTED]
- [[EveryFormOfABSplineCurveIsReadAsItIsWritten]] - `references` [EXTRACTED]
- [[Extent]] - `references` [EXTRACTED]
- [[IncludesASplineEdgeThatLeavesTheBox]] - `references` [EXTRACTED]
- [[OfASolidWithCircleEdgesIsTheBoxOfItsCircles]] - `references` [EXTRACTED]
- [[ParameterOfFindsTheNearestPointAndTheEndsExactly]] - `references` [EXTRACTED]
- [[Polyline]] - `references` [EXTRACTED]
- [[Spline_2]] - `references` [EXTRACTED]
- [[SplineReader]] - `references` [EXTRACTED]
- [[TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt]] - `references` [EXTRACTED]
- [[all_diagnostics()]] - `calls` [EXTRACTED]
- [[by_definition()_1]] - `calls` [EXTRACTED]
- [[circle()]] - `calls` [EXTRACTED]
- [[count_at()]] - `calls` [EXTRACTED]
- [[cubic()]] - `calls` [EXTRACTED]
- [[distance_to_polyline()]] - `calls` [EXTRACTED]
- [[distance_to_segment()]] - `calls` [EXTRACTED]
- [[find_curve()]] - `calls` [EXTRACTED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[import_text()]] - `calls` [EXTRACTED]
- [[length_of()]] - `calls` [EXTRACTED]
- [[low()_2]] - `calls` [EXTRACTED]
- [[one_edge()]] - `calls` [EXTRACTED]
- [[one_spline_edge()]] - `calls` [EXTRACTED]
- [[quarter()]] - `calls` [EXTRACTED]
- [[read_file()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uniform()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_70