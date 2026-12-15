const { test } = require("node:test");
const assert = require("node:assert/strict");
const { execFileSync } = require("node:child_process");
const path = require("node:path");
const { replay, sample, sorted, apply } = require("../tools/replay.js");

test("the example uses the exact output from the C executable", () => {
  const binary = path.join(__dirname, "..", "push_swap");
  const output = execFileSync(binary, sample.input.split(" "), { encoding: "utf8" });
  assert.equal(sample.commands, output.trim().split(/\s+/).join(" "));
  const demo = replay(sample.input, output);
  assert.deepEqual(demo.at(0), { a: [5, 3, 7, 8, 1, 2, 6, 4], b: [] });
  assert.equal(sorted(demo.at(demo.steps.length)), true);
  assert.equal(sorted(demo.at(4)), false);
  assert.equal(demo.at(6).a.length, 4);
});

test("all eleven operations work and do not change a previous frame", () => {
  const examples = {
    sa: [[2,1,3],[4,5,6]], sb: [[1,2,3],[5,4,6]], ss: [[2,1,3],[5,4,6]],
    pa: [[4,1,2,3],[5,6]], pb: [[2,3],[1,4,5,6]],
    ra: [[2,3,1],[4,5,6]], rb: [[1,2,3],[5,6,4]], rr: [[2,3,1],[5,6,4]],
    rra: [[3,1,2],[4,5,6]], rrb: [[1,2,3],[6,4,5]], rrr: [[3,1,2],[6,4,5]],
  };
  for (const [op, [a,b]] of Object.entries(examples)) {
    const state = { a: [1,2,3], b: [4,5,6] };
    apply(state, op);
    assert.deepEqual(state, { a,b }, op);
  }
  const demo = replay("1", "sa pa rr rrr pb pb ss rb");
  assert.deepEqual(demo.at(7), { a: [], b: [1] });
  assert.deepEqual(demo.at(1), { a: [1], b: [] });
  assert.equal(sorted(demo.at(7)), false);
});

test("invalid numbers and unknown steps are not silently dropped", () => {
  for (const values of ["", "1 +01", "0 -0", "2.1", "-2147483649", "2147483648", "3a"]) {
    assert.throws(() => replay(values, "sa"));
  }
  assert.throws(() => replay("1 2", "sa\nxx"), /2/);
  assert.throws(() => replay("1", "rr ".repeat(10001)));
  assert.throws(() => replay(Array.from({length: 501}, (_, n) => n).join(" "), ""));
  assert.equal(sorted(replay("-2147483648\t+0 2147483647", "").at(0)), true);
});

test("seeking to any step, including repeated jumps, replays the same order", () => {
  const timeline = replay("3 4 1 2", "pb pb ss rr rrr pa pa ra ".repeat(1000));
  for (const i of [0, 127, 128, 129, 4001, 8000, 129, 1]) {
    const state = { a: [3, 4, 1, 2], b: [] };
    for (const command of timeline.steps.slice(0, i)) apply(state, command);
    assert.deepEqual(timeline.at(i), state);
    timeline.at(i).a.push(-1);
    assert.deepEqual(timeline.at(i), state);
  }
  assert.throws(() => timeline.at(-1));
  assert.throws(() => timeline.at(8001));
});
