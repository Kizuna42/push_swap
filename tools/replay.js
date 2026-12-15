"use strict";

const sample = {
  input: "5 3 7 8 1 2 6 4",
  commands: "pb pb pb rb pb rb pb sa ra pa rrb pa rrb pa rrr pa rra pa rra rra",
};

const help = {
  pa: "B の先頭を A に移す",
  pb: "A の先頭を B に移す",
  sa: "A の先頭の2つを交換",
  sb: "B の先頭の2つを交換",
  ss: "両方の先頭の2つを交換",
  ra: "A の先頭を末尾に移す",
  rb: "B の先頭を末尾に移す",
  rr: "両方の先頭を末尾に移す",
  rra: "A の末尾を先頭に移す",
  rrb: "B の末尾を先頭に移す",
  rrr: "両方の末尾を先頭に移す",
};

function apply({ a, b }, op) {
  if (op === "pa" && b.length) a.unshift(b.shift());
  if (op === "pb" && a.length) b.unshift(a.shift());
  if ((op === "sa" || op === "ss") && a.length > 1) [a[0], a[1]] = [a[1], a[0]];
  if ((op === "sb" || op === "ss") && b.length > 1) [b[0], b[1]] = [b[1], b[0]];
  if ((op === "ra" || op === "rr") && a.length > 1) a.push(a.shift());
  if ((op === "rb" || op === "rr") && b.length > 1) b.push(b.shift());
  if ((op === "rra" || op === "rrr") && a.length > 1) a.unshift(a.pop());
  if ((op === "rrb" || op === "rrr") && b.length > 1) b.unshift(b.pop());
}

function sorted({ a, b }) {
  return b.length === 0 && a.every((value, i) => !i || a[i - 1] < value);
}

function copy({ a, b }) {
  return { a: a.slice(), b: b.slice() };
}

// Sparse snapshots keep backward seeks bounded without storing every frame.
function replay(input, commands) {
  const numbers = input.trim().split(/\s+/);
  if (numbers.length > 500) throw new Error("整数は500個まで入力できます。");
  const values = numbers.map((token, i) => {
    const value = Number(token);
    if (!/^[+-]?\d+$/.test(token) || value < -2147483648 || value > 2147483647) {
      throw new Error((i + 1) + "番目の値を32ビット符号付き整数で入力してください。");
    }
    return value;
  });
  if (new Set(values).size !== values.length) throw new Error("整数に重複があります。");
  const steps = commands.trim() ? commands.trim().split(/\s+/) : [];
  if (steps.length > 10000) throw new Error("命令は10,000手まで読み込めます。");
  const state = { a: values.slice(), b: [] };
  const snapshots = [copy(state)];
  const interval = 128;
  steps.forEach((op, i) => {
    if (!Object.hasOwn(help, op)) throw new Error((i + 1) + "手目の命令が不明です。");
    apply(state, op);
    if ((i + 1) % interval === 0) snapshots.push(copy(state));
  });
  return {
    values, steps,
    at(index) {
      if (!Number.isInteger(index) || index < 0 || index > steps.length) throw new RangeError("不正な手数");
      const page = Math.floor(index / interval);
      const frame = copy(snapshots[page]);
      for (let i = page * interval; i < index; i++) apply(frame, steps[i]);
      return frame;
    },
  };
}

if (typeof module !== "undefined") module.exports = { replay, sample, apply, sorted };
