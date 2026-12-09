import assert from 'node:assert/strict';
import { test } from 'node:test';

import { gpuLine, memoryLine } from '../src/gpu.ts';

const shares = (line: string) => /^GPU: ([0-9.]+)% of the points, processor: ([0-9.]+)%$/.exec(line)!.slice(1).map(Number);

test('the line gives both shares, and they add up to 100%', () => {
  assert.equal(gpuLine({ used: true, why: '', points: 1000, left: 13 }), 'GPU: 98.7% of the points, processor: 1.3%');
  assert.equal(gpuLine({ used: true, why: '', points: 500, left: 0 }), 'GPU: 100% of the points, processor: 0%');
  for (const [points, left] of [[878297, 987], [3, 1], [7, 6], [1e6, 1], [1e6, 999999], [12345, 6789]]) {
    const [card, processor] = shares(gpuLine({ used: true, why: '', points: points!, left: left! }));
    assert.ok(Math.abs(card! + processor! - 100) < 1e-9, `${points} and ${left}: ${card} + ${processor}`);
    // Neither share that is something shows as nothing.
    assert.ok(card! > 0 && processor! > 0, `${points} and ${left}`);
  }
});

test('without the graphics card the line says why', () => {
  assert.equal(gpuLine({ used: false, why: 'the engine was started without the graphics card', points: 0, left: 0 }),
    'Processor only: the engine was started without the graphics card');
  assert.equal(gpuLine({ used: true, why: 'out of memory', points: 40, left: 40 }), 'Processor only: out of memory');
  // A reason is always given, even when the service had none.
  assert.match(gpuLine({ used: false, why: '', points: 0, left: 0 }), /^Processor only: \S/);
  assert.equal(gpuLine(undefined), '');
});

test('a file left to the processor for memory says how much it would need', () => {
  assert.equal(gpuLine({ used: false, why: 'not enough memory for its bricks', points: 0, left: 0, needed: 3 * 2 ** 30 }),
    'Processor only: not enough memory for its bricks, they would need at least 3072 MB');
  assert.equal(gpuLine({ used: false, why: 'x', points: 0, left: 0, needed: 0 }), 'Processor only: x');
});

test('the memory line gives what is used of what is allowed', () => {
  assert.equal(memoryLine({ used: 5 * 2 ** 20, allowed: 2 ** 30, from: 'given' }), 'memory: 5.0 MB used of 1024 MB allowed');
  assert.equal(memoryLine({ used: 0, allowed: 0, from: 'the engine was started without the graphics card' }),
    'memory: none for the GPU (the engine was started without the graphics card)');
  assert.equal(memoryLine(undefined), '');
});
