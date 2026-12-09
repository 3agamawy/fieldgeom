# Freeform faces on the GPU

Started 2026-12-08 on the user's word. Today a freeform face on the GPU is a set of boxes that say
"ask the processor" (`docs/ARCHITECTURE.md`, 4.10, and decision G42). So every simulation that comes
near such a face waits for the processor.

Three parts, each only if the one before it was worth it:

1. A trial: the search for the nearest point of a part's freeform faces, on the GPU, timed against
   the processor.
2. The search itself, in the engine.
3. Solids that overlap.

## The trial

Both sides get the same job: the same parts, the same points, the distance to the freeform faces as
an interval that holds the exact one. The processor uses 8 threads. Points are taken all around the
part and within 1 mm of its freeform faces. Parts are public ones, easy and hard.

A point that the GPU cannot settle is handed back to the processor, and that time counts as the
GPU's.

| Mark | What is measured | Pass |
|---|---|---|
| T1 | The GPU's interval and the processor's overlap, at every point the GPU settles | no exception |
| T2 | How wide the settled intervals are | at most 0.0001 mm |
| T3 | Points handed back | at most 2% on the part in the middle; the worst part is reported |
| T4 | How many times faster the GPU is than 8 threads, with the points handed back counted in | see below |

T4 decides what comes next, on the part in the middle:

- 10 times or more: go on with part 2.
- 3 to 10 times: report, and the user decides.
- Less than 3 times: stop. Freeform faces stay on the processor.

The trial also measures how much of a whole answer the search is. If the rest (edges, inside or
outside) takes most of the time, a fast search alone does not help, and the report says so.

### Result, 2026-12-08

GTX 1080 against 8 threads of an i7-8700K. One part from each family of the public benchmark that
has freeform faces, 11 in all. 300,000 points a run on the GPU, the first 5,000 of them compared with
the processor. Three of the 22 runs gave no number, because a limit of 280 s a part ended them (both
of the worm screw, one of the pan head screw). They count as the worst below.

| Mark | All around the part | Within 1 mm of the faces |
|---|---|---|
| T1, points where the two disagree | 0 | 0 |
| T2, the widest settled interval | 0.000087 mm | 0.0001 mm |
| T3, handed back, the part in the middle | 0.4% | 1.8% (0.1% of the runs that ended) |
| T4, times faster, the part in the middle | 12.1 | 13.3 |

| Part | Handed back, around / near | Times faster, around / near |
|---|---|---|
| Helical gear | 0.34% / 1.8% | 84 / 30 |
| Torsion spring | 0.19% / 0.01% | 55 / 26 |
| Bevel gear | 0.004% / 0.03% | 35 / 31 |
| Coil spring | 0.57% / 0.004% | 18 / 13 |
| Rivet | 0.10% / 4.6% | 16 / 3.4 |
| Sloped frame | 0.01% / 0.1% | 12 / 28 |
| Sloped nut | 0.42% / 0.03% | 5.3 / 27 |
| Twisted drill | 6.3% / 3.3% | 2.0 / 5.3 |
| Pan head screw | 44% / no number | 1.0 / no number |
| Cotter pin | 60% / 18% | 1.0 / 1.1 |
| Worm screw | no number | no number |

What else it showed:

- The processor's method copied to the GPU was not worth it: 1 to 2 times faster on a bevel gear, and
  up to 18% handed back. What works is to cut the faces beforehand into small pieces of one kind
  (`bench/freeform_trial.h`). The first 5 parts tried were also used to find that form, so for them
  the numbers are not a blind test.
- How well a piece stands in for the face is measured at 81 places here, not proven. The engine needs
  the proof.
- On the processor the search is the smaller part of a whole answer: 3% to 39% of the time (cotter pin aside), where the
  nearest edge is known beforehand, as it was here. The edges and the question inside or outside take
  the rest. So the GPU has to give the whole answer, as it does for the other faces. A fast search
  that still waits for the processor gains little.
- On the cotter pin the processor's whole answer is faster than the search alone: other faces are
  nearer, and in the trial they were left out. In the engine such points cost less.
