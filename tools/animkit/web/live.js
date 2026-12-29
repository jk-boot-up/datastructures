/* Audio and themes for the pages whose steps depend on what the viewer types, so that no clip can
   be recorded in advance. The browser's own voice reads the note of each step. Added by
   tools/animkit/animkit.sh controls, which never changes the page's own code:
     - an Audio on/off switch; Play waits until a step has been read;
     - a Light / Medium / Dark switch. Both are remembered. */
(function () {
  "use strict";
  var LIGHT = {
    "0f1420": "#f4f6fb", "171d2b": "#ffffff", "1e2637": "#eef2f8", "e6ecf7": "#0f172a", "93a1bd": "#475569",
    "2b3549": "#cfd6e2", "5cc8ff": "#0369a1", "ffb454": "#a15c07", "7ee787": "#15803d", "ff7b72": "#c0262d",
    "243049": "#e3eaf5", "2a3d2c": "#dcf7e3", "3a2530": "#fde8e8", "101828": "#ffffff", "1d4e6b": "#cdebfb",
    "20304a": "#dbeafe", "33291090": "#fdf1d6", "3d4d6d": "#8fa0bd", "4e6b52": "#6b9a72", "5d6b87": "#64748b",
    "6b3b45": "#d08a95", "6f7f9c": "#64748b", "6f88b5": "#47608f", "7c88a0": "#64748b", "8ad6ff": "#0e7490",
    "8b93a6": "#64748b", "b9d6ee": "#334e68", "c792ea": "#7e22ce", "c9d6ee": "#1e293b", "ff9ec8": "#be185d",
    "ffe2b8": "#7c4a03", "fff": "#0f172a", "1b2233": "#eef2f8", "5c6b82": "#64748b", "1d2c3f": "#e0ecf7",
    "212b3d": "#e8edf5", "3f5a74": "#9db4cc", "cfe0f5": "#1e3a5f", "cfe6f7": "#1e3a5f"
  };
  var MEDIUM = {
    "0f1420": "#263044", "171d2b": "#2e3950", "1e2637": "#38455f", "e6ecf7": "#f1f5f9", "93a1bd": "#bac6d8",
    "2b3549": "#4b5a73", "243049": "#3d4c6c", "101828": "#1f293c", "20304a": "#3a5075", "2a3d2c": "#3a5740",
    "3a2530": "#57394a", "5d6b87": "#93a1bd", "6f7f9c": "#a3b1c9", "1b2233": "#38455f", "212b3d": "#38455f",
    "1d2c3f": "#38506b"
  };
  var THEMES = { light: LIGHT, dim: MEDIUM, dark: {} };
  var LABELS = { light: "☀ Light", dim: "◐ Medium", dark: "☾ Dark" };
  function keep(k, v) { try { localStorage.setItem(k, v); } catch (e) {} }
  function kept(k) { try { return localStorage.getItem(k); } catch (e) { return null; } }

  // ---------- themes: the page's own colours, exchanged one by one ----------
  var sheet = document.querySelector("style"), plain = sheet.textContent;
  var styled = [].map.call(document.querySelectorAll("[style]"), function (el) { return [el, el.getAttribute("style")]; });
  var extra = document.head.appendChild(document.createElement("style"));
  function recolour(text, map) {
    return text.replace(/#([0-9a-f]{8}|[0-9a-f]{6}|[0-9a-f]{3})\b/gi, function (all, hex) { return map[hex.toLowerCase()] || all; });
  }
  function applyTheme(name) {
    var map = THEMES[name];
    sheet.textContent = recolour(plain, map);
    styled.forEach(function (s) { s[0].setAttribute("style", recolour(s[1], map)); });
    extra.textContent = [
      "#lv-top{display:flex;gap:7px;flex-wrap:wrap}",
      "#lv-top button{cursor:pointer;border:1px solid var(--line);background:var(--panel2);color:var(--ink);",
      "  border-radius:999px;padding:6px 12px;font-size:12.8px;min-height:32px}",
      "#lv-top button[aria-pressed=true]{background:#6d28d9;border-color:#6d28d9;color:#fff}",
      "#lv-top button:focus-visible{outline:3px solid #a78bfa;outline-offset:2px}",
      name === "light" ? ".box.active{stroke:#a15c07}" : ""
    ].concat(Object.keys(map).map(function (k) {        // colours that the page's script writes into its picture
      return '[fill="#' + k + '"]{fill:' + map[k] + '}[stroke="#' + k + '"]{stroke:' + map[k] + "}";
    })).join("\n");
    document.documentElement.style.colorScheme = name === "light" ? "light" : "dark";
    [].forEach.call(document.querySelectorAll("#lv-top [data-theme]"), function (b) {
      b.setAttribute("aria-pressed", String(b.dataset.theme === name));
    });
    keep("vk-theme", name);
  }

  var top = document.createElement("div");
  top.id = "lv-top";
  function button(text) {
    var b = document.createElement("button");
    b.type = "button"; b.textContent = text;
    top.appendChild(b);
    return b;
  }

  // ---------- audio ----------
  var note = document.getElementById("note"), synth = window.speechSynthesis;
  if (note && !document.getElementById("btnAudio")) {      // one page has a switch of its own
    var on = kept("vk-narration") !== "off", spoken = null;
    var audio = button("");
    audio.id = "vk-narration";
    var label = function () {
      audio.textContent = !synth ? "🔇 No voice in this browser" : on ? "🔊 Audio: on" : "🔇 Audio: off";
      audio.setAttribute("aria-pressed", String(on && !!synth));
      audio.title = on ? "Turn the narration off" : "Turn the narration on";
      audio.disabled = !synth;
    };
    var hush = function () { if (spoken) { spoken = null; synth.cancel(); } };
    var words = function () {                              // the number of a source line is not read out
      return note.textContent.replace(/^\s*line \d+\s*[—–-]\s*/i, "").replace(/\s+/g, " ").trim();
    };
    var speak = function () {
      hush();
      var active = !navigator.userActivation || navigator.userActivation.hasBeenActive;
      if (!on || !synth || !active || !words()) return;
      var u = new SpeechSynthesisUtterance(words());
      var voices = synth.getVoices().filter(function (v) { return /^en/i.test(v.lang); });
      u.voice = voices.filter(function (v) { return /samantha|female|zira|jenny|aria/i.test(v.name); })[0] || voices[0] || null;
      u.lang = "en-US"; u.rate = 0.9;
      u.onend = u.onerror = function () { if (spoken === u) spoken = null; };
      spoken = u;
      synth.speak(u);
    };
    audio.addEventListener("click", function () {
      on = !on;
      keep("vk-narration", on ? "on" : "off");
      if (on) speak(); else hush();
      label();
    });
    // The page plays by a timer. A tick waits while a step is still being read.
    var realInterval = window.setInterval;
    window.setInterval = function (fn, ms) {
      if (typeof fn !== "function") return realInterval.apply(window, arguments);
      return realInterval.call(window, function () { if (!spoken) fn(); }, ms);
    };
    var play = document.getElementById("btnPlay");
    if (play) play.addEventListener("click", function () { if (/pause/i.test(play.textContent)) hush(); }, true);
    new MutationObserver(speak).observe(note, { childList: true, subtree: true, characterData: true });
    window.addEventListener("pagehide", hush);
    label();
  }

  ["light", "dim", "dark"].forEach(function (name) {
    var b = button(LABELS[name]);
    b.dataset.theme = name;
    b.addEventListener("click", function () { applyTheme(name); });
  });
  // Beside Play, because these pages scroll down to the source code by themselves.
  (document.querySelector(".ctrls") || document.body).appendChild(top);
  var saved = kept("vk-theme");
  applyTheme(THEMES[saved] ? saved : window.matchMedia("(prefers-color-scheme: light)").matches ? "light" : "dark");
})();
