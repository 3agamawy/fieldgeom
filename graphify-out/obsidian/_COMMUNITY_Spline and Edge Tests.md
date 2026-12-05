---
type: community
members: 26
---

# Spline and Edge Tests

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 22
- [[spline_test.cpp|tests/spline_test.cpp]]: 4
<!-- context:end -->

## Members
- [[ACircleOrEllipseEdgeStaysWithinTheChordTolerance]] - code
- [[AClosedEdgeOnACurveThatDoesNotCloseIsReportedAndDrawnAlongTheWholeCurve]] - code
- [[AClosedEdgeStartsAtItsVertexAndGoesOnceAroundItsCurve]] - code
- [[ACurveThatCannotBeReadIsReportedAndItsEdgeIsKept]] - code
- [[ACurveWhoseDataDoNotFitTogetherGivesTheOriginAndIsNotDrawn]] - code
- [[ALineEdgeIsItsTwoEnds]] - code
- [[ARationalCurveOfDegreeTwoIsAnExactQuarterCircle]] - code
- [[ASplineEdgeStaysWithinTheChordTolerance]] - code
- [[AnEdgeOverTheStartOfAClosedCurveGoesAround]] - code
- [[AnEdgeRunsFromItsFirstParameterToItsSecondAlsoDownwardsAndInside]] - code
- [[AnEdgeWithoutACurveThatCanBeEvaluatedIsNotDrawn]] - code
- [[ClosedMeansThatTheCurveEndsWhereItStarts]] - code
- [[CountsTheFacesThatCanReachBeyondTheirEdges]] - code
- [[EvaluationAgreesWithTheDefinitionOfTheBasisFunctions]] - code
- [[EveryFormOfABSplineCurveIsReadAsItIsWritten]] - code
- [[IncludesASplineEdgeThatLeavesTheBox]] - code
- [[OfASolidWithCircleEdgesIsTheBoxOfItsCircles]] - code
- [[ParameterOfFindsTheNearestPointAndTheEndsExactly]] - code
- [[Polyline]] - code
- [[Spline_1]] - code
- [[SplineReader]] - code
- [[TEST()_3]] - code - tests/spline_test.cpp
- [[TheEdgeOverTheStartOfAClosedCurveIsDrawnThroughIt]] - code
- [[by_definition()]] - code - tests/spline_test.cpp
- [[high()]] - code - tests/spline_test.cpp
- [[low()]] - code - tests/spline_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Spline_and_Edge_Tests
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Edge Tessellation]]
- 5 edges to [[_COMMUNITY_Reader Test Helpers]]
- 4 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Vectors and Frames]]
- 2 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 2 edges to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Diagnostics Test Helpers]]

## Top bridge nodes
- [[TEST()_3]] - degree 42, connects to 8 communities
- [[by_definition()]] - degree 7, connects to 4 communities
- [[high()]] - degree 4, connects to 2 communities
- [[low()]] - degree 4, connects to 2 communities