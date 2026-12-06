---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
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
- [`Spline.ClosedMeansThatTheCurveEndsWhereItStarts`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:219)
- [`Polyline.ALineEdgeIsItsTwoEnds`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:227)
- [`Polyline.ACircleOrEllipseEdgeStaysWithinTheChordTolerance`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:240)
- [`Polyline.ASplineEdgeStaysWithinTheChordTolerance`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:285)
- [`Polyline.AnEdgeRunsFromItsFirstParameterToItsSecondAlsoDownwardsAndInside`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:320)
- [`Polyline.AnEdgeOverTheStartOfAClosedCurveGoesAround`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:340)
- [`Polyline.AnEdgeWithoutACurveThatCanBeEvaluatedIsNotDrawn`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:371)
- [`SplineReader.EveryFormOfABSplineCurveIsReadAsItIsWritten`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:530)
- [`SplineReader.TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:668)
- [`SplineReader.ACurveThatCannotBeReadIsReportedAndItsEdgeIsKept`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:689)
- [`SplineReader.AClosedEdgeStartsAtItsVertexAndGoesOnceAroundItsCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:835)
- [`SplineReader.AClosedEdgeOnACurveThatDoesNotCloseIsReportedAndDrawnAlongTheWholeCurve`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:863)
- [`Extent.OfASolidWithCircleEdgesIsTheBoxOfItsCircles`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:879)
- [`Extent.CountsTheFacesThatCanReachBeyondTheirEdges`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:919)
- [`Extent.IncludesASplineEdgeThatLeavesTheBox`](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:930)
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
- [[Spline]] - `references` [EXTRACTED]
- [[SplineReader]] - `references` [EXTRACTED]
- [[TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt]] - `references` [EXTRACTED]
- [[all_diagnostics()]] - `calls` [EXTRACTED]
- [[by_definition()]] - `calls` [EXTRACTED]
- [[circle()]] - `calls` [EXTRACTED]
- [[count_at()]] - `calls` [EXTRACTED]
- [[cubic()]] - `calls` [EXTRACTED]
- [[distance_to_polyline()]] - `calls` [EXTRACTED]
- [[distance_to_segment()]] - `calls` [EXTRACTED]
- [[find_curve()]] - `calls` [EXTRACTED]
- [[high()]] - `calls` [EXTRACTED]
- [[import_text()]] - `calls` [EXTRACTED]
- [[length_of()]] - `calls` [EXTRACTED]
- [[low()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [INFERRED]
- [[one_edge()]] - `calls` [EXTRACTED]
- [[one_spline_edge()]] - `calls` [EXTRACTED]
- [[quarter()]] - `calls` [EXTRACTED]
- [[read_file()_4]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uniform()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders