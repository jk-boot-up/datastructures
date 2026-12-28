/* videokit narration player: an Audio on/off switch and a play/pause
   button for the current step. It watches the page's own narration text,
   works out which step is showing, and plays audio/step-N.m4a beside the
   page (rendered by tools/videokit; not embedded, so the page stays small).
   The clips are not in git, so where one is missing the browser's own voice
   reads the step instead.
   If the page already plays its own clips, only the pause button is added. */
(function () {
  "use strict";
  var STEPS = __VK_STEPS__;
  var norm = function (s) { return String(s || "").replace(/\s+/g, " ").trim(); };
  var box = document.getElementById("narration") || document.querySelector(".narration");
  if (!box || !STEPS.length) return;

  var pageOwnsAudio = !!document.getElementById("audio");
  var current = null, step = -1, on = true;
  try { on = localStorage.getItem("vk-narration") !== "off"; } catch (e) {}
  var synth = window.speechSynthesis || null, spoken = null, readUntil = 0;

  // Remember whichever clip the page (or this script) last started.
  var realPlay = HTMLMediaElement.prototype.play;
  HTMLMediaElement.prototype.play = function () {
    // While the UX layer jumps across several steps, nothing speaks.
    if (window.vkQuiet) return Promise.resolve();
    if (current && current !== this) { try { current.pause(); } catch (e) {} }
    current = this;
    this.addEventListener("play", label);
    this.addEventListener("pause", label);
    this.addEventListener("ended", label);
    var p = realPlay.apply(this, arguments);
    label();
    return p;
  };

  // Lets a page's Play button wait for the step's narration to finish.
  // A paused clip counts as well: the page must not run on without it.
  // With the audio off it waits as long as reading the text takes.
  window.vkSpeaking = function () {
    return !!(current && !current.ended) || !!spoken || (!on && Date.now() < readUntil);
  };

  var bar = document.querySelector(".controls") || box.parentNode;
  function button(id, text) {
    var b = document.createElement("button");
    b.id = id; b.type = "button"; b.textContent = text;
    bar.appendChild(b);
    return b;
  }
  var narrBtn = pageOwnsAudio ? null : button("vk-narration", "");
  var stepBtn = button("vk-step-audio", "");
  var note = document.createElement("span");
  note.id = "vk-note";
  note.style.cssText = "color:#94a3b8;font-size:.8rem;margin-left:8px";
  bar.appendChild(note);

  function stepFor(text) {
    var t = norm(text);
    for (var i = 0; i < STEPS.length; i++) {
      var s = norm(STEPS[i]);
      if (s && t.indexOf(s.slice(0, 60)) !== -1) return i;
    }
    return -1;
  }
  function stop() {
    if (current) { try { current.pause(); } catch (e) {} }
    current = null;
    if (spoken) { spoken = null; synth.cancel(); }
    label();
  }
  // The browser's own voice, for a page whose clips are not there.
  function speak(i) {
    if (!synth || !window.SpeechSynthesisUtterance) {
      note.textContent = "Narration audio not found, and this browser has no voice of its own.";
      return;
    }
    var u = new SpeechSynthesisUtterance(norm(STEPS[i]));
    var voices = synth.getVoices().filter(function (v) { return /^en/i.test(v.lang); });
    u.voice = voices.filter(function (v) { return /samantha|female|zira|jenny|aria/i.test(v.name); })[0] || voices[0] || null;
    u.lang = "en-US"; u.rate = 0.85;
    u.onend = u.onerror = function () { if (spoken === u) { spoken = null; label(); } };
    spoken = u;
    note.textContent = "";
    synth.cancel(); synth.resume(); synth.speak(u);
    label();
  }
  function play(i) {
    if (i < 0) return;
    var a = new Audio("__VK_AUDIO_DIR__/step-" + (i + 1) + ".m4a");
    a.play().then(function () { note.textContent = ""; }, function (e) {
      if (current !== a) return;                 // stopped, or another step by now
      if (e && e.name === "NotAllowedError") {
        note.textContent = "Click Play step to hear this step.";
        current = null;
      } else { current = null; speak(i); }
      label();
    });
  }
  function label() {
    if (narrBtn) narrBtn.textContent = (on ? "🔊 Audio: on" : "🔇 Audio: off");
    if (narrBtn) narrBtn.setAttribute("aria-pressed", String(on));
    if (narrBtn) narrBtn.title = on ? "Turn the narration off" : "Turn the narration on";
    var playing = spoken ? !synth.paused : current && !current.paused && !current.ended;
    var paused = spoken ? synth.paused : current && current.paused && !current.ended;
    stepBtn.textContent = playing ? "⏸ Pause step" : paused ? "▶ Resume step" : "▶ Play step";
    stepBtn.disabled = step < 0;
  }

  if (narrBtn) narrBtn.addEventListener("click", function () {
    on = !on;
    try { localStorage.setItem("vk-narration", on ? "on" : "off"); } catch (e) {}
    if (on) { if (step >= 0) play(step); } else stop();
    label();
  });
  stepBtn.addEventListener("click", function () {
    if (spoken) {
      if (synth.paused) synth.resume(); else synth.pause();
      setTimeout(label, 150);
    } else if (current && !current.ended) {
      if (current.paused) current.play(); else current.pause();
    } else play(step);
  });

  // The page's own Play / Pause button pauses and resumes the voice too.
  var pagePlay = pageOwnsAudio ? null : document.getElementById("play");
  if (pagePlay) pagePlay.addEventListener("click", function () {
    var pausing = /pause/i.test(pagePlay.textContent);
    if (spoken) { if (pausing) synth.pause(); else synth.resume(); setTimeout(label, 150); }
    else if (current && !current.ended && current.paused !== pausing) { if (pausing) current.pause(); else current.play(); }
  }, true);

  function changed() {
    var i = stepFor(box.textContent);
    if (i === step) return;
    step = i;
    window.vkStep = i;
    readUntil = i < 0 ? 0 : Date.now() + norm(STEPS[i]).split(" ").length * 330;
    if (!window.vkQuiet && !pageOwnsAudio) { stop(); if (on) play(i); }
    label();
    try { document.dispatchEvent(new CustomEvent("vk:step", { detail: i })); } catch (e) {}
  }
  // After a jump, speak the step that is now showing (if narration is on).
  window.vkReplay = function () { if (!pageOwnsAudio) { stop(); if (on) play(step); } };
  window.vkStepCount = STEPS.length;
  window.vkStepTexts = STEPS;
  new MutationObserver(changed).observe(box, { childList: true, subtree: true, characterData: true });
  window.addEventListener("pagehide", stop);
  changed();
  label();
})();
