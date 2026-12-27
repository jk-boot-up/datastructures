#!/usr/bin/env node
//
// Screenshots docs/animation.html *while it is running*, so the video can show
// the real tool rather than a redrawing of it.
//
// Headless Chrome is driven over the DevTools Protocol — no npm packages, no
// browser automation library. The page is loaded from file://, its own
// functions (`selectOp`, `show`) are called to put it in a given state, and a
// clipped screenshot is taken. Clipping is done in CSS pixels with a scale
// factor, so Chrome *renders* at the final resolution: a shot of the stage
// alone comes out crisp at 1920x1080 rather than being a blurry enlargement.
//
// Two bits of the animation's own chrome are patched out before every shot:
// the step note prints "line 465 — ..." and the header prints
// "SinglyLinkedList.java:460". Line numbers mean nothing to a viewer and drift
// the moment the source file is edited, so neither belongs in a video. The
// gutter numbers inside the code listing are left alone — those are part of
// showing source code, not a number read out at the audience.
//
// Usage:  node capture_animation.mjs <shots.json> <out_dir>
//
// where shots.json is [{key, op, step, region, values?, arg?}, ...] — written
// by build_video.sh out of scenes.py, so the shot list and the narration
// spoken over it stay in the same file.

import { spawn } from "node:child_process";
import { readFile, writeFile, mkdir } from "node:fs/promises";
import path from "node:path";

const CHROME = process.env.CHROME_BIN
  || "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome";
const PAGE = path.resolve(path.dirname(new URL(import.meta.url).pathname),
                          "../docs/animation.html");
const PORT = 9333;
const W = 1920;
const H = 1080;

// Layout width the page is rendered at. 1400 is the narrowest width at which
// the node diagram (960 CSS px for a five-node list plus its sentinel) still
// fits the stage without the container scrolling and cropping it.
const CSS_W = 1400;
const CSS_H = 1600;
const SIDEBAR = 300; // .side is a fixed 300px grid column

// Every shot is a 16:9 window onto the page, given as a fixed horizontal band
// plus a selector that decides how far down the window sits. Fixing the width
// rather than fitting it to the content keeps the zoom level steady from shot
// to shot — the frame moves around the page, it does not breathe in and out.
//
// The narrower the band, the larger the UI appears: the sidebar shots are
// three times life size, the stage shots about 1.75.
const REGIONS = {
  // The whole tool, as it looks when the file is opened.
  tour:     { x: 0,           width: CSS_W,           anchor: "header",   align: "top" },
  // The whole tool again, but scrolled so the pointers table is centred.
  vars:     { x: 0,           width: CSS_W,           anchor: "#vars",    align: "center" },
  // The main column: buttons and step counter, or the diagram, or the note.
  controls: { x: SIDEBAR,     width: CSS_W - SIDEBAR, anchor: ".meta",    align: "top", pad: 10 },
  stage:    { x: SIDEBAR,     width: CSS_W - SIDEBAR, anchor: ".stage",   align: "center" },
  // Tighter, because the code panel is the one place the type must be biggest.
  code:     { x: SIDEBAR + 8, width: 830,             anchor: ".codehdr", align: "top", pad: 8 },
};

const sleep = (ms) => new Promise((r) => setTimeout(r, ms));

async function connect() {
  const proc = spawn(CHROME, [
    "--headless=new",
    `--remote-debugging-port=${PORT}`,
    "--hide-scrollbars",
    "--disable-gpu",
    "--no-first-run",
    "--no-default-browser-check",
    "--force-device-scale-factor=1",
    "--user-data-dir=/tmp/chrome-animation-capture",
    "about:blank",
  ], { stdio: "ignore" });

  let version;
  for (let i = 0; i < 60; i++) {
    try {
      version = await (await fetch(`http://127.0.0.1:${PORT}/json/version`)).json();
      break;
    } catch {
      await sleep(250);
    }
  }
  if (!version) throw new Error("Chrome did not come up on port " + PORT);

  const ws = new WebSocket(version.webSocketDebuggerUrl);
  await new Promise((res, rej) => { ws.onopen = res; ws.onerror = rej; });

  let seq = 0;
  const pending = new Map();
  ws.onmessage = (e) => {
    const msg = JSON.parse(e.data);
    if (msg.id && pending.has(msg.id)) {
      pending.get(msg.id)(msg);
      pending.delete(msg.id);
    }
  };
  const call = (method, params = {}, sessionId) =>
    new Promise((res) => {
      const id = ++seq;
      pending.set(id, res);
      ws.send(JSON.stringify({ id, method, params, sessionId }));
    });

  const { targetId } = (await call("Target.createTarget", { url: "about:blank" })).result;
  const { sessionId } = (await call("Target.attachToTarget", { targetId, flatten: true })).result;
  const send = (m, p) => call(m, p, sessionId);

  return { proc, ws, send };
}

// The animation animates: pointer flags slide, flipped arrows flash. Waiting
// two animation frames plus the transition length means a shot never catches
// a marker halfway to where it belongs.
const SETTLE = `new Promise(done => requestAnimationFrame(
     () => requestAnimationFrame(() => setTimeout(done, 420))))`;

const STRIP_LINE_NUMBERS = `
  (() => {
    const note = document.getElementById("note");
    note.innerHTML = note.innerHTML.replace(/^<b>line\\s+\\d+<\\/b>\\s*(&mdash;|—)\\s*/i, "");
    const where = document.getElementById("opWhere");
    where.innerHTML = where.innerHTML
        .replace(/SinglyLinkedList\\.java:\\d+/, "SinglyLinkedList.java");
    const src = document.getElementById("srcLink");
    src.textContent = src.textContent.replace(/SinglyLinkedList\\.java:\\d+/,
                                              "SinglyLinkedList.java");
    // The panel scrolls the highlighted line just into view, which leaves it
    // pinned to the bottom edge. Centre it instead, so a code shot has context
    // on both sides of the line being talked about.
    const pre = document.getElementById("code");
    const on = pre.querySelector(".cl.on");
    if (on) pre.scrollTop = on.offsetTop - pre.clientHeight / 2 + on.offsetHeight / 2;
  })()`;

async function main() {
  const [shotsFile, outDir] = process.argv.slice(2);
  if (!shotsFile || !outDir) {
    console.error("usage: node capture_animation.mjs <shots.json> <out_dir>");
    process.exit(2);
  }
  const shots = JSON.parse(await readFile(shotsFile, "utf8"));
  await mkdir(outDir, { recursive: true });

  const { proc, ws, send } = await connect();
  const evalJs = async (expression, awaitPromise = false) => {
    const r = await send("Runtime.evaluate", {
      expression, returnByValue: true, awaitPromise,
    });
    if (r.result.exceptionDetails) {
      throw new Error(r.result.exceptionDetails.exception?.description || "page error");
    }
    return r.result.result.value;
  };

  try {
    await send("Page.enable");
    await send("Runtime.enable");
    await send("Emulation.setDeviceMetricsOverride", {
      width: CSS_W, height: CSS_H, deviceScaleFactor: 1, mobile: false,
    });
    await send("Page.navigate", { url: "file://" + PAGE });
    await sleep(1200);

    let state = { op: null, values: null, arg: null };

    for (const shot of shots) {
      const values = shot.values ?? "A,B,C,D,E";
      const arg = shot.arg ?? null;

      if (shot.op !== state.op) {
        await evalJs(`selectOp(OPS.find(o => o.id === ${JSON.stringify(shot.op)}))`);
        state = { op: shot.op, values: null, arg: null };
      }
      if (values !== state.values || arg !== state.arg) {
        await evalJs(`
          document.getElementById("values").value = ${JSON.stringify(values)};
          ${arg === null ? "" :
            `document.getElementById("arg").value = ${JSON.stringify(arg)};`}
          rebuild();
        `);
        state.values = values;
        state.arg = arg;
      }

      const total = await evalJs("steps.length");
      const index = Math.min(Math.max(shot.step, 1), total) - 1;
      // Step in from the previous frame rather than jumping, so the drawing
      // shows the same transitions a viewer would see pressing Step.
      await evalJs(`show(${index}); ${SETTLE}`, true);
      await evalJs(STRIP_LINE_NUMBERS);

      const region = REGIONS[shot.region];
      if (!region) throw new Error("unknown region: " + shot.region);

      const box = await evalJs(`
        (() => {
          const el = document.querySelector(${JSON.stringify(region.anchor)});
          const q = el.getBoundingClientRect();
          return JSON.stringify({top: q.top + scrollY, height: q.height,
                                 ph: document.documentElement.scrollHeight});
        })()`);
      const { top, height, ph } = JSON.parse(box);

      const w = region.width;
      const h = w * H / W;
      const x = region.x;
      let y = region.align === "center"
        ? top + height / 2 - h / 2
        : top - (region.pad ?? 0);
      y = Math.max(0, Math.min(y, Math.max(0, ph - h)));

      const { data } = (await send("Page.captureScreenshot", {
        format: "png",
        captureBeyondViewport: true,
        clip: { x, y, width: w, height: h, scale: W / w },
      })).result;

      const file = path.join(outDir, shot.key + ".png");
      await writeFile(file, Buffer.from(data, "base64"));
      console.log("shot   -> %s  (%s step %d/%d, %s)",
                  path.basename(file), shot.op, index + 1, total, shot.region);
    }
  } finally {
    ws.close();
    proc.kill();
  }
}

await main();
