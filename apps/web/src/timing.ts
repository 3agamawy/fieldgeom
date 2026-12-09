// How long a file took to its outline, to the first picture of its solid while that is drawn, and
// to its solid, counted from the start of its own load.
// Each time is measured once: a tab that is shown again keeps what was measured then, and a file
// that this page did not open (one found after a reload) has no start and so no times.
export interface Times { outline?: number; picture?: number; solid?: number }

export class Timings {
  private readonly starts = new Map<number, number>();
  private readonly times = new Map<number, Times>();

  opened(model: number, at: number): void {
    this.starts.set(model, at);
    this.times.set(model, {});
  }

  forget(model: number): void {
    this.starts.delete(model);
    this.times.delete(model);
  }

  // What was measured so far.
  get(model: number): Times {
    return { ...this.times.get(model) };
  }

  // `what` happened at `now` (milliseconds, as the start), unless it was measured before.
  mark(model: number, what: keyof Times, now: number): Times {
    const start = this.starts.get(model);
    const times = this.times.get(model);
    if (start === undefined || times === undefined) return {};
    if (times[what] === undefined) times[what] = Math.max(0, now - start);
    return { ...times };
  }
}
