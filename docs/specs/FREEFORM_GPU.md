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
