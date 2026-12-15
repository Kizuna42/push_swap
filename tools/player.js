"use strict";

const el = id => document.getElementById(id);
const pageSize = 20;
let timeline;
let rank;
let current = 0;
let timer;
let page = -1;

function buttonText(playing) {
  el("verb").textContent = playing ? "停止" : "再生";
  el("play").firstElementChild.textContent = playing ? "Ⅱ" : "▶";
}

function pause() {
  clearInterval(timer);
  timer = undefined;
  buttonText(false);
}

function drawStack(name, stack) {
  const rows = document.createDocumentFragment();
  el("count-" + name).textContent = stack.length + " 個";
  for (const value of stack) {
    const row = document.createElement("li");
    const bar = document.createElement("span");
    const label = document.createElement("strong");
    bar.style.width = (rank.get(value) / rank.size * 100) + "%";
    label.textContent = value;
    row.append(bar, label);
    rows.append(row);
  }
  if (!stack.length) {
    const empty = document.createElement("li");
    empty.className = "empty";
    empty.textContent = "空のスタック";
    rows.append(empty);
  }
  el(name).replaceChildren(rows);
  el(name).scrollTop = 0;
}

function drawCommands() {
  const list = el("command-list");
  const index = Math.floor(Math.max(0, current - 1) / pageSize);
  if (index !== page) {
    const focused = list.contains(document.activeElement);
    page = index;
    const rows = document.createDocumentFragment();
    const first = index * pageSize;
    timeline.steps.slice(first, first + pageSize).forEach((op, offset) => {
      const number = first + offset + 1;
      const button = document.createElement("button");
      const step = document.createElement("span");
      const command = document.createElement("code");
      step.textContent = String(number).padStart(2, "0");
      command.textContent = op;
      button.type = "button";
      button.title = help[op];
      button.setAttribute("aria-label", number + "手目 " + op + " " + help[op]);
      button.dataset.index = number;
      button.append(step, command);
      button.onclick = () => seek(number);
      rows.append(button);
    });
    list.replaceChildren(rows);
    if (!timeline.steps.length) list.textContent = "命令はありません";
    if (focused) list.focus({ preventScroll: true });
  }
  for (const button of list.children) {
    const i = Number(button.dataset.index);
    button.classList.toggle("done", i < current);
    if (i === current) button.setAttribute("aria-current", "step");
    else button.removeAttribute("aria-current");
  }
  const size = timeline.steps.length;
  el("total").textContent = size > pageSize
    ? (page * pageSize + 1) + "–" + Math.min((page + 1) * pageSize, size) + " / " + size
    : size + " 手";
}

function render(index) {
  current = index;
  const state = timeline.at(index);
  const length = timeline.steps.length;
  const op = timeline.steps[index - 1];
  const rows = Math.max(5, Math.min(8, Math.max(state.a.length, state.b.length)));
  document.querySelector(".graphs").style.setProperty("--rows", rows);
  drawStack("a", state.a);
  drawStack("b", state.b);
  drawCommands();
  el("op").textContent = op || "00";
  el("action").textContent = op ? help[op] : "初期状態";
  el("progress").textContent = index + " / " + length + " 手";
  el("time").value = index;
  el("time").setAttribute("aria-valuetext", index + "手目 / 全" + length + "手");
  el("time").disabled = el("play").disabled = length === 0;
  el("start").disabled = el("prev").disabled = index === 0;
  el("end").disabled = el("next").disabled = index === length;
  el("verdict").textContent = "";
  if (index === length) {
    pause();
    const ok = sorted(state);
    el("verdict").className = ok ? "ok" : "incomplete";
    el("verdict").textContent = ok ? "整列完了" : state.b.length ? "B に残りあり" : "未整列";
  }
}

function seek(index) {
  pause();
  render(index);
}

function play() {
  if (current === timeline.steps.length) render(0);
  buttonText(true);
  timer = setInterval(() => render(current + 1), Number(el("speed").value));
}

function load(input, commands, cursor) {
  const next = replay(input, commands);
  pause();
  timeline = next;
  rank = new Map([...timeline.values].sort((a, b) => a - b).map((v, i) => [v, i + 1]));
  el("time").max = timeline.steps.length;
  el("values").textContent = timeline.values.join("  ");
  const isSample = input === sample.input && timeline.steps.join(" ") === sample.commands;
  el("origin").textContent = (isSample ? "サンプル" : "入力データ") + "　" + timeline.values.length + " 個の整数";
  page = -1;
  render(cursor);
}

el("start").onclick = () => seek(0);
el("prev").onclick = () => seek(current - 1);
el("next").onclick = () => seek(current + 1);
el("end").onclick = () => seek(timeline.steps.length);
el("time").oninput = event => seek(Number(event.target.value));
el("play").onclick = () => timer === undefined ? play() : pause();
el("speed").onchange = () => {
  if (timer !== undefined) {
    pause();
    play();
  }
};
el("edit").onclick = () => {
  pause();
  el("error").textContent = "";
  el("numbers").value = timeline.values.join(" ");
  el("commands").value = timeline.steps.join(" ");
  el("dialog").showModal();
};
el("cancel").onclick = () => el("dialog").close();
el("example").onclick = () => {
  el("numbers").value = sample.input;
  el("commands").value = sample.commands;
  el("error").textContent = "";
};
el("import").onsubmit = event => {
  event.preventDefault();
  try {
    load(el("numbers").value.trim(), el("commands").value, 0);
    el("dialog").close();
  } catch (error) {
    el("error").textContent = error.message;
  }
};
document.addEventListener("visibilitychange", () => {
  if (document.hidden) pause();
});
load(sample.input, sample.commands, 6);
