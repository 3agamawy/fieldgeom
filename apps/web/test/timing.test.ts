import assert from 'node:assert/strict';
import { test } from 'node:test';

import { Timings } from '../src/timing.ts';

test('a file counts its times from the start of its own load, once', () => {
  const t = new Timings();
  t.opened(1, 1000);
  assert.deepEqual(t.mark(1, 'outline', 1500), { outline: 500 });
  // Shown again later: the time that was measured stays.
  assert.deepEqual(t.mark(1, 'outline', 9000), { outline: 500 });
  assert.deepEqual(t.mark(1, 'solid', 4000), { outline: 500, solid: 3000 });
  assert.deepEqual(t.get(1), { outline: 500, solid: 3000 });
  // A second file opened 5 s later counts from its own start, not from the page's or the first's.
  t.opened(2, 6000);
  assert.deepEqual(t.mark(2, 'outline', 6200), { outline: 200 });
  assert.deepEqual(t.get(1), { outline: 500, solid: 3000 });
});

test('a file the page did not open has no times', () => {
  const t = new Timings();
  assert.deepEqual(t.mark(7, 'outline', 1234), {});
  assert.deepEqual(t.get(7), {});
  t.opened(7, 100);
  t.forget(7);
  assert.deepEqual(t.mark(7, 'solid', 900), {});
});
