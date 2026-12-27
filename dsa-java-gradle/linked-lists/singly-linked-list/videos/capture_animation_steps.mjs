#!/usr/bin/env node
//
// Captures docs/animation.html one *step at a time*, for the animation
// walkthrough video.
//
// This is the sibling of capture_animation.mjs. That one takes a handful of
// framed stills to illustrate a slide deck; this one walks every operation in
// the sidebar from its first step to its last and photographs each one, so the
// finished video is the tool actually running rather than a description of it.
//
// It also returns what the page would *say* at each step. The animation has a
// narration toggle that reads the step note aloud through the browser's speech
// synthesiser; a headless capture cannot record that audio, so the page's own
// `speakable()` is called to get the exact text and the build narrates it with
// the same voice the rest of the series uses.
//
// Headless Chrome is driven over the DevTools Protocol — no npm packages. Every
// frame is a clip of the page rendered at output scale, so text stays crisp
// instead of being enlarged after the fact.
//
// Usage:  node capture_animation_steps.mjs <plan.json> <out_dir> <manifest.json>
//
//   plan.json  [{op, values, arg}, ...] plus {panel: "costs"|"compare"|"tour"}
//              entries for the fixed shots of the page furniture
//   out_dir    where the PNGs are written, one per step
//   manifest   what was captured: key, op, step, total and the spoken note

import { spawn } from "node:child_process";
import { readFile, writeFile, mkdir } from "node:fs/promises";
import path from "node:path";

const CHROME = process.env.CHROME_BIN
  || "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome";
const PAGE = path.resolve(path.dirname(new URL(import.meta.url).pathname),
                          "../docs/animation.html");
const PORT = 9334;

// The page is laid out at this width, and every clip is taken from it. 1500
// leaves the 300px sidebar plus a 1200px main column, which is the narrowest
// the node diagram fits at without the stage scrolling a five-node list out of
// frame.
const CSS_W = 1500;
const CSS_H = 1700;
const SIDEBAR = 300;

// The step band: the main column from the top of the diagram to the bottom of
// the code panel. One clip rather than two, so the diagram, the step note and
// the highlighted statement keep their real spatial relationship — the viewer
// sees the page, not a montage of it.
const BAND_X = SIDEBAR + 8;
const BAND_W = 1184;
const BAND_PAD = 2;

// Whole-page shots, for the scenes that introduce the tool rather than run it.
const PANELS = {
  tour:    { x: 0, width: CSS_W, anchor: "header",   align: "top" },
  controls: { x: SIDEBAR, width: CSS_W - SIDEBAR, anchor: ".meta", align: "top", pad: 10 },
  sidebar: { x: 0, width: 760, anchor: "header", align: "top", pad: 0 },
  costs:   { x: 0, width: CSS_W, anchor: "#costs",   align: "top", pad: 12 },
  compare: { x: 0, width: CSS_W, anchor: "#compare", align: "top", pad: 12 },
};
const PANEL_H = 9 / 16;

// The video frame the band has to sit inside, once the caption bar at the top
// and the footer at the bottom have taken their share. The band is rendered at
// exactly the size it will be pasted at, so nothing is ever resampled.
const FRAME_W = 1920;
const FRAME_H = 1080;
const HEADER = 84;
const FOOTER = 46;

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
    "--user-data-dir=/tmp/chrome-animation-steps",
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
  return { proc, ws, send: (m, p) => call(m, p, sessionId) };
}

// Pointer flags slide and flipped arrows flash. Waiting two frames plus the
// transition length means no shot catches a marker halfway to where it belongs.
const SETTLE = `new Promise(done => requestAnimationFrame(
     () => requestAnimationFrame(() => setTimeout(done, 380))))`;

// The page is pinned into a fixed shape before anything is measured, because
// the band has to be the same rectangle in every frame of every operation. Two
// parts of it are elastic and both are nailed down here.
//
// The step note runs to one line on some steps and three on others, and the
// code panel underneath moves down when it does. It gets a fixed height, and
// the column stops breathing.
//
// The code panel itself grows to fit whatever method is on screen — nine lines
// for `addFirst`, twenty-two for `removeIf`. It is pinned to a fixed number of
// lines and scrolls the highlighted statement into the middle of that window
// instead. The type inside it is also set larger than the page uses: a browser
// is read from an arm's length away and a video is watched from further off,
// sometimes on a phone.
const CODE_LINE = 26;
const CODE_LINES = 10;
const PIN_LAYOUT = `
  (() => {
    const s = document.createElement("style");
    s.textContent = "#note{height:86px;box-sizing:border-box;overflow:hidden}"
                  + "#code{font-size:17px;line-height:${CODE_LINE}px;"
                  + "box-sizing:content-box;height:${CODE_LINE * CODE_LINES}px;"
                  // The bottom padding of a scroll container is only painted
                  // at the far end of the scroll, so leaving it on shows a
                  // sliver of the eleventh line at the top of the range.
                  + "padding-bottom:0;overflow:hidden}";
    document.head.appendChild(s);
  })()`;

// Centre the highlighted statement, then snap the scroll to a whole line: a
// strip of half-height glyphs along the top edge reads as a rendering fault
// rather than as a listing that has been scrolled.
const CENTRE_CODE = `
  (() => {
    const pre = document.getElementById("code");
    const on = pre.querySelector(".cl.on");
    if (!on) return;
    // Offsets are measured against the listing's own first line. The panel is
    // not a positioned ancestor, so offsetTop is relative to something further
    // up the page and cannot be used as a scroll position directly.
    const first = pre.querySelector(".cl");
    const want = (on.offsetTop - first.offsetTop)
               - pre.clientHeight / 2 + on.offsetHeight / 2;
    pre.scrollTop = Math.round(want / ${CODE_LINE}) * ${CODE_LINE};
  })()`;

async function main() {
  const [planFile, outDir, manifestFile] = process.argv.slice(2);
  if (!planFile || !outDir || !manifestFile) {
    console.error("usage: node capture_animation_steps.mjs <plan.json> <out_dir> <manifest.json>");
    process.exit(2);
  }
  const plan = JSON.parse(await readFile(planFile, "utf8"));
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

  const manifest = [];
  const ops = {};
  let BAND = null;
  try {
    await send("Page.enable");
    await send("Runtime.enable");
    await send("Emulation.setDeviceMetricsOverride", {
      width: CSS_W, height: CSS_H, deviceScaleFactor: 1, mobile: false,
    });
    await send("Page.navigate", { url: "file://" + PAGE });
    await sleep(1400);
    await evalJs(PIN_LAYOUT);

    // Band geometry is measured once, from the page in its opening state, and
    // then reused for every frame of every operation. Measuring per shot would
    // let the zoom level drift by a pixel or two between steps, which reads as
    // a shudder when the frames are played back at 30 fps.
    const geom = JSON.parse(await evalJs(`
      (() => {
        const top = document.querySelector(".stage").getBoundingClientRect().top + scrollY;
        const code = document.getElementById("code").getBoundingClientRect();
        return JSON.stringify({ y: top - ${BAND_PAD},
                                h: code.bottom + scrollY - top + ${BAND_PAD} * 2 });
      })()`));
    // As large as the band can be drawn without either overflowing the frame
    // sideways or colliding with the caption bar and the footer.
    const bandScale = Math.min(FRAME_W / BAND_W,
                               (FRAME_H - HEADER - FOOTER) / geom.h);
    BAND = {
      width: Math.round(BAND_W * bandScale),
      height: Math.round(geom.h * bandScale),
      scale: bandScale,
      header: HEADER,
      footer: FOOTER,
    };
    console.log("band   -> %dx%d css px at %sx  ->  %dx%d",
                BAND_W, geom.h, bandScale.toFixed(3), BAND.width, BAND.height);

    for (const item of plan) {
      if (item.panel) {
        const region = PANELS[item.panel];
        if (!region) throw new Error("unknown panel: " + item.panel);
        if (item.op) {
          await evalJs(`__selectOp(__OPS.find(o => o.id === ${JSON.stringify(item.op)}))`);
          await sleep(250);
        }
        const box = JSON.parse(await evalJs(`
          (() => {
            const q = document.querySelector(${JSON.stringify(region.anchor)}).getBoundingClientRect();
            return JSON.stringify({top: q.top + scrollY,
                                   ph: document.documentElement.scrollHeight});
          })()`));
        const w = region.width;
        const h = Math.round(w * PANEL_H);
        const y = Math.max(0, Math.min(box.top - (region.pad ?? 0), Math.max(0, box.ph - h)));
        const { data } = (await send("Page.captureScreenshot", {
          format: "png",
          captureBeyondViewport: true,
          clip: { x: region.x, y, width: w, height: h, scale: 1920 / w },
        })).result;
        await writeFile(path.join(outDir, item.key + ".png"), Buffer.from(data, "base64"));
        manifest.push({ key: item.key, panel: item.panel, kind: "panel" });
        console.log("panel  -> %s.png  (%s)", item.key, item.panel);
        continue;
      }

      await evalJs(`__selectOp(__OPS.find(o => o.id === ${JSON.stringify(item.op)}))`);
      // The operation's name, group, cost line and one-line description are
      // taken from the page rather than restated in the script, so the video's
      // chapter cards cannot drift out of step with the tool they are showing.
      const meta = JSON.parse(await evalJs(`
        (() => {
          const o = __OPS.find(o => o.id === ${JSON.stringify(item.op)});
          return JSON.stringify({ id: o.id, name: o.name, group: o.group,
                                  big: o.big, blurb: o.blurb });
        })()`));
      await evalJs(`
        document.getElementById("values").value = ${JSON.stringify(item.values)};
        ${item.arg === null || item.arg === undefined ? "" :
          `document.getElementById("arg").value = ${JSON.stringify(item.arg)};`}
        __rebuild();
      `);
      const total = await evalJs("steps.length");
      ops[item.key] = { ...meta, total };

      for (let i = 0; i < total; i++) {
        // Stepped into, never jumped to, so each frame shows the same
        // transition a viewer would see pressing Step.
        await evalJs(`__show(${i}); ${SETTLE}`, true);
        await evalJs(CENTRE_CODE);
        const spoken = await evalJs(`speakable(steps[${i}].note)`);
        const key = `${item.key}-${String(i + 1).padStart(2, "0")}`;
        const { data } = (await send("Page.captureScreenshot", {
          format: "png",
          captureBeyondViewport: true,
          clip: { x: BAND_X, y: geom.y, width: BAND_W, height: geom.h, scale: bandScale },
        })).result;
        await writeFile(path.join(outDir, key + ".png"), Buffer.from(data, "base64"));
        manifest.push({
          key, kind: "step", op: item.op, opKey: item.key,
          step: i + 1, total, note: spoken,
        });
      }
      console.log("steps  -> %s  (%s, %d frames)", item.key, item.op, total);
    }
  } finally {
    ws.close();
    proc.kill();
  }

  await writeFile(manifestFile,
                  JSON.stringify({ band: BAND, ops, frames: manifest }, null, 2));
  console.log("manifest -> %s  (%d frames)", path.basename(manifestFile), manifest.length);
}

main().catch((e) => { console.error(e); process.exit(1); });
