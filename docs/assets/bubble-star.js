// Bubble Star 0.1.0: comment on any web page, by writing or by talking, and copy the review as Markdown.
// https://github.com/pietroppeter/bubble-star · MIT License, Copyright (c) 2026 Pietro Peterlongo
// Made from src/ by tools/build.mjs: change it there.
(function () {
'use strict';
var VERSION = "0.1.0";
var STYLE = "#bubble-star, mark.bs-mark {\n\
--bs-paper: var(--bubble-star-paper, #fffdf8); --bs-ink: var(--bubble-star-ink, #1f1f1f); --bs-accent: var(--bubble-star-accent, #f2b632);\n\
--bs-tap: var(--bubble-star-tap, #a0309a); --bs-warning: var(--bubble-star-warning, #d9a91e);\n\
--bs-font: var(--bubble-star-font, system-ui, sans-serif); --bs-mono: ui-monospace, monospace;\n\
--bs-line: color-mix(in srgb, var(--bs-ink) 25%, var(--bs-paper)); --bs-muted: color-mix(in srgb, var(--bs-ink) 65%, var(--bs-paper)); }\n\
#bubble-star { all: initial; position: absolute; z-index: 2147483000; left: 0; top: 0; width: 0; height: 0; color: var(--bs-ink); font: 400 16px/1.45 var(--bs-font); }\n\
#bubble-star :not(svg, svg *) { all: revert; box-sizing: border-box; }\n\
#bubble-star [contenteditable] { -webkit-user-modify: read-write; }   \n\
#bubble-star :not(svg *)[hidden] { display: none !important; }\n\
#bubble-star .bs-bubble { position: fixed; z-index: 45; display: flex; align-items: center; justify-content: center; width: 48px; height: 48px; padding: 0;\n\
color: var(--bs-ink); background: var(--bs-paper); border: 1px solid var(--bs-ink); cursor: pointer; touch-action: none; }\n\
.bs-line { font-size: .92rem; }\n\
[data-bubble-star], #bubble-star { -webkit-tap-highlight-color: transparent; }   \n\
[data-bubble-star][aria-pressed=\"true\"] .bs-icon :first-child { fill: var(--bubble-star-open, var(--bubble-star-tap, #a0309a)); stroke: var(--bubble-star-open-line, var(--bubble-star-open, var(--bubble-star-tap, #a0309a))); }\n\
[data-bubble-star][aria-pressed=\"true\"] .bs-icon :last-child { stroke: var(--bubble-star-open-star, var(--bubble-star-paper, #fffdf8)); }\n\
mark.bs-mark { all: unset; background: color-mix(in srgb, var(--bs-accent) 32%, transparent); color: inherit; box-shadow: 0 2px 0 var(--bs-accent); cursor: pointer; }\n\
mark.bs-mark.bs-current { background: color-mix(in srgb, var(--bs-accent) 62%, transparent); }\n\
#bubble-star .bs-bar { position: fixed; z-index: 50; display: flex; flex-wrap: wrap; align-items: center; justify-content: flex-end; width: max-content;\n\
max-width: calc(100vw - 20px); background: var(--bs-paper); border: 1px solid var(--bs-ink); font: 400 15px/1.2 var(--bs-font); touch-action: none; cursor: grab;\n\
-webkit-user-select: none; user-select: none; }\n\
#bubble-star .bs-bar button { font: inherit; color: var(--bs-ink); background: transparent; border: 0; border-radius: 0; min-height: 44px; min-width: 44px;\n\
padding: 0 .65rem; cursor: pointer; white-space: nowrap; touch-action: none; }\n\
#bubble-star .bs-bar button[data-do=\"mode\"] { font-size: 1.2rem; padding: 0; }\n\
#bubble-star .bs-bar .bs-clear { color: var(--bs-tap); }\n\
#bubble-star .bs-bar .bs-count { color: var(--bs-ink); font-weight: 700; }\n\
#bubble-star .bs-sheet button { font: inherit; color: var(--bs-ink); background: var(--bs-paper); border: 1px solid var(--bs-line);\n\
border-radius: 0; min-height: 44px; min-width: 44px; padding: 0 .7rem; cursor: pointer; white-space: nowrap; }\n\
#bubble-star .bs-sheet .bs-save { background: var(--bs-ink); color: var(--bs-paper); border-color: var(--bs-ink); font-weight: 700; }\n\
#bubble-star .bs-bar .bs-add.bs-selected { background: var(--bs-accent); color: var(--bs-ink); font-weight: 700; }\n\
#bubble-star dialog.bs-sheet { width: 100%; max-width: 40rem; margin: 0 auto auto; padding: 1rem max(1rem, env(safe-area-inset-right, 0px)) 1rem max(1rem, env(safe-area-inset-left, 0px));\n\
border: 0; border-bottom: 1px solid var(--bs-ink); background: var(--bs-paper); color: var(--bs-ink); font: 400 16px/1.45 var(--bs-font);\n\
max-height: 90vh; overflow-y: auto; }\n\
#bubble-star dialog.bs-sheet::backdrop { background: color-mix(in oklab, var(--bs-ink) 30%, transparent); }\n\
#bubble-star .bs-sheet .bs-where { margin: 0 0 .4rem; font-weight: 700; }\n\
#bubble-star .bs-sheet textarea { display: block; width: 100%; margin-top: .2rem; font: 16px/1.4 var(--bs-font); color: var(--bs-ink);\n\
background: var(--bs-paper); border: 1px solid var(--bs-line); border-radius: 0; padding: .5rem; }\n\
#bubble-star .bs-export textarea { font: 16px/1.45 var(--bs-mono); white-space: pre-wrap; }   \n\
#bubble-star .bs-sheet .bs-actions { display: flex; flex-wrap: wrap; gap: .4rem; justify-content: flex-end; }\n\
#bubble-star .bs-panel { position: fixed; z-index: 60; width: min(30rem, calc(100vw - 20px)); background: var(--bs-paper); border: 1px solid var(--bs-ink);\n\
color: var(--bs-ink); font: 400 16px/1.45 var(--bs-font); }\n\
#bubble-star .bs-panel[hidden] { display: none; }\n\
#bubble-star .bs-head { display: flex; align-items: center; min-height: 40px; font-size: .9rem; touch-action: none; cursor: grab; -webkit-user-select: none; user-select: none; }\n\
#bubble-star .bs-head button { min-width: 40px; min-height: 40px; padding: 0 .6rem; font: inherit; color: var(--bs-ink); background: transparent; border: 0; cursor: pointer; touch-action: none; }\n\
#bubble-star .bs-head [data-do=\"prev\"], #bubble-star .bs-head [data-do=\"next\"] { font-size: 1.3rem; }\n\
#bubble-star .bs-head button:disabled { color: var(--bs-line); cursor: default; }\n\
#bubble-star .bs-head .bs-which, #bubble-star .bs-head .bs-whole { color: var(--bs-muted); white-space: nowrap; }\n\
#bubble-star .bs-head .bs-whole { margin-left: .4rem; }\n\
#bubble-star .bs-head .bs-danger { margin-left: auto; color: var(--bs-tap); }\n\
#bubble-star .bs-head [data-do=\"done\"] { font-weight: 700; }\n\
#bubble-star .bs-panel .bs-note { border-width: 1px 0 0; min-height: 3.4rem; }\n\
#bubble-star .bs-panel .bs-note:focus { outline: 0; box-shadow: inset 3px 0 0 var(--bs-accent); }\n\
#bubble-star .bs-panel .bs-thumbs { padding: .5rem; }\n\
#bubble-star dialog.bs-zoom { width: 100vw; height: 100vh; max-width: 100vw; max-height: 100vh; margin: 0; padding: 0; border: 0; background: transparent; }\n\
#bubble-star dialog.bs-zoom[open] { display: flex; align-items: center; justify-content: center; }\n\
#bubble-star dialog.bs-zoom::backdrop { background: color-mix(in oklab, var(--bs-ink) 88%, transparent); }\n\
#bubble-star dialog.bs-zoom .bs-copy-image { top: auto; right: auto; bottom: max(1rem, env(safe-area-inset-bottom, 0px)); padding: 0 1rem; font: 400 16px/1.2 var(--bs-font); }\n\
#bubble-star dialog.bs-zoom .bs-copy-image[hidden] { display: none; }\n\
#bubble-star dialog.bs-zoom img { max-width: 100%; max-height: 100%; object-fit: contain; }\n\
#bubble-star dialog.bs-zoom button { position: fixed; top: max(.5rem, env(safe-area-inset-top, 0px)); right: .5rem; min-width: 44px; min-height: 44px;\n\
font-size: 1.5rem; color: var(--bs-ink); background: var(--bs-paper); border: 1px solid var(--bs-line); border-radius: 0; }\n\
#bubble-star .bs-thumb img { cursor: zoom-in; }\n\
#bubble-star dialog.bs-sheet[open] { animation: bs-down .2s ease-out; }\n\
@keyframes bs-down { from { transform: translateY(-100%); } }\n\
#bubble-star .bs-note { min-height: 3.2rem; max-height: 9rem; overflow-y: auto; padding: .5rem; font: 16px/1.4 var(--bs-font);\n\
background: var(--bs-paper); border: 1px solid var(--bs-line); white-space: pre-wrap; overflow-wrap: anywhere; }\n\
#bubble-star .bs-note:empty::before { content: attr(data-placeholder); color: var(--bs-muted); }\n\
#bubble-star .bs-note:focus { outline: 2px solid var(--bs-accent); outline-offset: -1px; }\n\
#bubble-star .bs-thumbs[hidden] { display: none; }\n\
#bubble-star .bs-thumbs { display: flex; flex-wrap: wrap; gap: .5rem; }\n\
#bubble-star .bs-thumb { position: relative; }\n\
#bubble-star .bs-thumb img { display: block; height: 4.5rem; width: auto; border: 1px solid var(--bs-line); }\n\
#bubble-star .bs-thumb button { position: absolute; top: 0; right: 0; min-height: 32px; min-width: 32px; padding: 0; font-size: 1.1rem; }\n\
#bubble-star .bs-bar [hidden], #bubble-star .bs-bar:not(.bs-talking) .bs-heard, #bubble-star .bs-bar:not(.bs-talking) .bs-while { display: none; }\n\
#bubble-star .bs-bar.bs-talking > :not(.bs-heard):not(.bs-while):not([data-do=\"talk\"]) { display: none; }\n\
#bubble-star .bs-bar.bs-talking { width: min(22rem, calc(100vw - 20px)); flex-wrap: nowrap; }\n\
#bubble-star .bs-bar .bs-heard { flex: 1; padding: .4rem 0 .4rem .7rem; line-height: 1.3; }\n\
#bubble-star .bs-bar.bs-deaf { border-width: 3px; border-color: var(--bs-warning); }\n\
#bubble-star .bs-bar.bs-deaf .bs-heard { font-weight: 700; }\n\
#bubble-star .bs-bar .bs-ask { font-weight: 700; border-right: 1px solid var(--bs-line); }\n\
#bubble-star dialog:is(.bs-help, .bs-long) { width: min(26rem, calc(100vw - 2rem)); margin: auto; border: 1px solid var(--bs-ink); }\n\
#bubble-star dialog:is(.bs-help, .bs-long) p, #bubble-star dialog:is(.bs-help, .bs-long) ul { margin: 0 0 .8rem; }\n\
#bubble-star dialog:is(.bs-help, .bs-long) ul { padding-left: 1.2rem; }\n\
#bubble-star dialog:is(.bs-help, .bs-long) a { color: var(--bs-ink); }\n\
#bubble-star dialog:is(.bs-help, .bs-long) li { margin: 0 0 .4rem; }\n\
#bubble-star dialog:is(.bs-help, .bs-long) .bs-go { display: inline-flex; align-items: center; min-height: 44px; padding: 0 .9rem; background: var(--bs-ink); color: var(--bs-paper); font-weight: 700; text-decoration: none; }\n\
#bubble-star dialog:is(.bs-help, .bs-long) .bs-actions { align-items: center; justify-content: space-between; }\n\
#bubble-star .bs-bar .bs-stop { background: var(--bs-ink); color: var(--bs-paper); font-weight: 700; }\n\
html.bs-pointing body { touch-action: manipulation; }\n\
#bubble-star .bs-dot { --tap: var(--bs-tap); position: absolute; z-index: 40; width: 44px; height: 44px; margin: -22px 0 0 -22px;\n\
cursor: grab; touch-action: none; -webkit-user-select: none; user-select: none; -webkit-touch-callout: none;\n\
border: 2px solid color-mix(in oklab, var(--tap) 60%, transparent); background: color-mix(in oklab, var(--tap) 14%, transparent); }\n\
#bubble-star .bs-dot b { position: absolute; right: 0; top: 0; padding: 2px 3px; color: var(--tap); font: 700 11px/1 var(--bs-font); }\n\
#bubble-star .bs-dot.bs-over { pointer-events: none; }\n\
html:not(.bs-on) #bubble-star .bs-dot { display: none; }\n\
html:not(.bs-pointing) #bubble-star .bs-dot, html:not(.bs-pointing) #bubble-star .bs-dot b { pointer-events: none; }   \n\
#bubble-star .bs-dot.bs-over b { pointer-events: auto; }\n\
#bubble-star .bs-dot.bs-over b::after { content: \"\"; position: absolute; right: -14px; top: -14px; width: 36px; height: 36px; }";

// Talk: speak about a page while reading it, and point at things with a finger. The browser turns
// the speech into words (SpeechRecognition); this file puts beside them what was on the screen and
// what was tapped, in the order it happened, as Markdown for a coding agent.
//
// It knows nothing of the review that uses it (review.js). It gives one function:
//
//   var talker = makeTalker({
//     root: the element that holds the page's text,
//     host: the element that holds what Bubble Star draws, the squares too,
//     languages: ['en-US', 'it-IT'],           the first is the default
//     where: function (element, y) -> string,  the words for a place: a section, a figure
//     say: function (text, warn) {},           what to show while it listens; warn when it hears nothing
//     change: function (talk) {},              the talk so far, to keep: { at, language, lasted, taps, text }
//     done: function (talk, problem) {},       it stopped; talk is null when nothing was said or tapped
//     before: function () -> number            how many taps earlier talks of this page have, to count on from there
//   });
//   talker.start(); talker.stop(); talker.talking(); talker.language(); talker.nextLanguage();
//   talker.listening()                         false while it waits for the last words after stop()
//   talker.forget()                            the next start begins a new talk
//   talker.point(what, where, { x, y })        something else the reader pointed at, such as a selection
//
// After stop(), start() goes on with the same talk, as often as one likes: its taps keep their squares and
// their numbers. A talk ends with forget(), or when the page is left.
//
// A tap inside an element with data-no-talk, such as the buttons of the tool that uses this, is not noted.
//
// Chrome and Safari may send the sound to their maker's service to recognise it. This file sends nothing.
var makeTalker = (function () {

  // ---- the text, from what was heard and what happened

  // A phrase is { shots: [{ t, text }], text }: the browser's guesses while it was spoken, and its last
  // word on it. A mark is { t, kind: 'tap' | 'view', ... }. Words reach the page after they are said, so a
  // mark goes after the words that had arrived LAG later. On an iPhone, in the first trial, half a
  // second left the marks a few words early.
  var LAG = 1200;
  function words(s) { return s.trim().split(/\s+/).filter(Boolean); }

  function plain(s) { return words(s.toLowerCase().replace(/[.,;:!?“”"’']/g, '')); }
  function holds(text, guess) {   // is at least half of a guess in this text? One or two words are too few to tell
    var there = plain(text), asked = plain(guess);
    var found = asked.filter(function (w) { var i = there.indexOf(w); if (i >= 0) there.splice(i, 1); return i >= 0; }).length;
    return asked.length < 3 || found >= asked.length / 2;
  }

  function weave(phrases, marks) {
    var out = [], left = marks.slice().sort(function (a, b) { return a.t - b.t; });
    phrases.slice().sort(function (a, b) { return a.shots[0].t - b.shots[0].t; }).forEach(function (p) {
      var said = words(p.text), from = 0, last = p.shots[p.shots.length - 1].t;
      while (left.length && left[0].t <= last) {
        var m = left.shift(), n = 0;
        p.shots.forEach(function (s) { if (s.t <= m.t + LAG) n = words(s.text).length; });
        n = Math.max(from, Math.min(n, said.length));
        if (n > from) out.push({ words: said.slice(from, n).join(' ') });
        out.push({ mark: m });
        from = n;
      }
      if (from < said.length) out.push({ words: said.slice(from).join(' ') });
    });
    left.forEach(function (m) { out.push({ mark: m }); });
    return out;
  }

  function clock(ms) {
    var s = Math.max(0, Math.round(ms / 1000));
    return Math.floor(s / 60) + ':' + ('0' + s % 60).slice(-2);
  }

  function compose(talk) {
    var parts = [], now = null;
    weave(talk.phrases, talk.marks).forEach(function (piece) {
      if (piece.mark && piece.mark.kind === 'view') {
        if (now && now.where === piece.mark.where) return;
        now = { where: piece.mark.where, sees: piece.mark.sees, t: piece.mark.t, text: [], taps: [] };
        parts.push(now);
        return;
      }
      if (!now) {   // words that came before the first look was placed belong to what was on the screen when it began
        var first = talk.marks.filter(function (m) { return m.kind === 'view'; })[0] || { where: 'At the top', sees: '' };
        now = { where: first.where, sees: first.sees, t: talk.began, text: [], taps: [] }; parts.push(now);
      }
      if (piece.words) now.text.push(piece.words);
      else { now.text.push('[tap ' + piece.mark.n + ']'); now.taps.push(piece.mark); }
    });
    var out = [];
    parts.filter(function (p) { return p.text.length; }).forEach(function (p, i) {   // not a place only scrolled past
      out.push('### ' + (i + 1) + '. ' + p.where + ', at ' + clock(p.t - talk.began), '');
      if (p.sees) out.push('On the screen: “' + p.sees + '”', '');
      out.push(p.text.join(' '), '');
      p.taps.forEach(function (m) {
        out.push('- tap ' + m.n + ', at ' + clock(m.t - talk.began) + ': ' + m.what + (m.where !== p.where ? ' (' + m.where + ')' : ''));
      });
      if (p.taps.length) out.push('');
    });
    if (talk.trouble.length) {
      out.push('What went wrong: ' + talk.trouble.map(function (l) { return 'at ' + clock(l.t - talk.began) + ', ' + l.what; }).join('; ') + '.', '');
    }
    return out.join('\n').trim();
  }

  // ---- what is under a finger

  function flat(s) { return (s || '').replace(/\s+/g, ' ').trim(); }
  function short(s, n) { s = flat(s); return s.length > n ? s.slice(0, n).replace(/\s\S*$/, '') + '…' : s; }

  function wordAt(x, y) {   // the word under the finger, between ⟦ ⟧, with some words around it
    var node, at, r;
    if (document.caretPositionFromPoint) {
      r = document.caretPositionFromPoint(x, y); if (r) { node = r.offsetNode; at = r.offset; }
    } else if (document.caretRangeFromPoint) {
      r = document.caretRangeFromPoint(x, y); if (r) { node = r.startContainer; at = r.startOffset; }
    }
    if (!node || node.nodeType !== 3) return '';
    var s = node.data, a = at, b = at;
    while (a > 0 && /\S/.test(s[a - 1])) a--;
    while (b < s.length && /\S/.test(s[b])) b++;
    if (a === b) return '';
    var range = document.createRange(); range.setStart(node, a); range.setEnd(node, b);
    var box = range.getBoundingClientRect();
    if (x < box.left - 12 || x > box.right + 12 || y < box.top - 12 || y > box.bottom + 12) return '';
    var block = node.parentElement.closest('p, li, h1, h2, h3, td, th, pre, figcaption, blockquote, div') || node.parentElement;
    var pre = document.createRange(); pre.setStart(block, 0); pre.setEnd(node, a);
    var post = document.createRange(); post.setStart(node, b); post.setEnd(block, block.childNodes.length);
    return '“…' + pre.toString().replace(/\s+/g, ' ').slice(-40) + '⟦' + s.slice(a, b) + '⟧' +
      post.toString().replace(/\s+/g, ' ').slice(0, 40) + '…”';
  }

  function nameOf(control) {
    var img = control.querySelector('img[alt]');
    return short(control.getAttribute('aria-label') || control.textContent || (img && img.alt) || control.title || control.name || control.type, 60);
  }

  function writtenNear(svg, x, y) {   // what a drawing says at this place, such as the number in a tile
    var best = '', least = 30;
    svg.querySelectorAll('text').forEach(function (t) {
      var b = t.getBoundingClientRect();
      var far = Math.hypot(Math.max(b.left - x, 0, x - b.right), Math.max(b.top - y, 0, y - b.bottom));
      if (far < least && flat(t.textContent)) { least = far; best = flat(t.textContent); }
    });
    return best;
  }

  function whatIs(el, x, y) {
    var control = el.closest('button, a, input, select, textarea, summary, label');
    if (control) {
      return (control.tagName === 'A' ? 'the link' : control.tagName === 'BUTTON' ? 'the button' :
        control.type === 'range' ? 'the slider' : control.tagName === 'SUMMARY' ? 'the fold' : 'the control') + ' “' + nameOf(control) + '”';
    }
    var picture = el.closest('svg, canvas, img, video');
    if (picture) {
      while (picture.parentElement && picture.parentElement.closest('svg')) picture = picture.parentElement.closest('svg');
      var box = picture.getBoundingClientRect(), name = short(picture.getAttribute('aria-label') || picture.alt, 60);
      var near = picture.tagName.toLowerCase() === 'svg' ? short(writtenNear(picture, x, y), 60) : '';
      return (near ? '“' + near + '” in ' : '') + 'the picture' + (name ? ' “' + name + '”' : '') + ', ' +
        Math.round(100 * (x - box.left) / box.width) + '% from its left and ' + Math.round(100 * (y - box.top) / box.height) + '% from its top';
    }
    var word = wordAt(x, y);
    if (word) return (el.closest('pre') ? 'the code ' : 'the words ') + word;
    var block = el.closest('p, li, h1, h2, h3, pre, table, figure');
    return block ? 'beside “' + short(block.textContent, 60) + '”' : 'an empty place';
  }

  // ---- listening

  function makeTalker(options) {
    var Recognition = window.SpeechRecognition || window.webkitSpeechRecognition;
    var root = options.root, host = options.host, languages = options.languages && options.languages.length ? options.languages : ['en-US'];
    function ofPage(node) { return root.contains(node) && !host.contains(node); }
    var KEY = 'bubble-star-language', language = languages[0];
    try { if (languages.indexOf(localStorage.getItem(KEY)) >= 0) language = localStorage.getItem(KEY); } catch (e) {}
    var talk = null, rec = null, on = false, session = null, failures = 0, waiting = 0, ending = 0, kept = 0, last = 0;
    var deaf = false, seen = [];   // the last start gave no words; what each recogniser since this start told us
    var worked = false, tries = 0, any = false;   // the microphone has worked on this page; starts that gave nothing; words since the last start

    function now(t) { return (t || Date.now()) - talk.away; }   // the talk's own time, without its pauses

    function wrong(what) { if (talk) talk.trouble.push({ t: now(), what: what }); }
    function made() {
      if (!talk.phrases.length && !talk.marks.some(function (m) { return m.kind === 'tap'; })) return null;
      return { at: new Date(talk.began).toISOString(), language: talk.languages.join(', '),
        lasted: clock((talk.ended || now()) - talk.began),
        taps: talk.marks.filter(function (m) { return m.kind === 'tap'; }).length, text: compose(talk) };
    }
    function keep() {   // now and then, so that a reload does not lose what was said
      if (Date.now() - kept < 2000) return;
      kept = Date.now();
      var t = made();
      if (t && options.change) options.change(t);
    }

    function heard(s, i, text, final) {
      text = text.trim();
      var p = s.phrases[i], t = now();
      if (!text) return;   // Safari sometimes ends a phrase with nothing: keep the last guess
      if (p && !final) {
        // Safari may start a phrase over after a pause and drop what it had: keep both
        var had = words(p.text), has = words(text);
        if ((had.length >= 4 && has.length <= had.length / 2 && had[0].toLowerCase() !== has[0].toLowerCase()) || !holds(text, p.text)) {
          (s.kept[i] = s.kept[i] || []).push(p);
          p = null;
        }
      }
      if (final && p) {
        // The browser's last word may be about only a part of what it guessed: the pieces it holds become
        // one phrase, and a piece it does not hold stays as it was guessed, or its words would be lost.
        var pieces = (s.kept[i] || []).concat([p]), inside = pieces.filter(function (k) { return holds(text, k.text); });
        s.kept[i] = null;
        p = inside[0];
        if (inside.length > 1) {
          var shots = [], before = 0;
          inside.forEach(function (k) {   // the guesses of each piece, counted from the start of the whole
            var most = 0;
            k.shots.forEach(function (shot) {
              var n = words(shot.text).length; most = Math.max(most, n);
              shots.push({ t: shot.t, text: words(text).slice(0, before + n).join(' ') });
            });
            before += most;
          });
          talk.phrases = talk.phrases.filter(function (q) { return inside.indexOf(q) < 0; });
          p = { shots: shots, text: text };
          talk.phrases.push(p);
        }
      }
      if (!p) { p = { shots: [], text: '' }; talk.phrases.push(p); }
      s.phrases[i] = p;
      // a final text that comes long after the last guess must not swallow the marks in between
      if (!final || !p.shots.length) p.shots.push({ t: t, text: text });
      p.text = text;
      options.say(words(text).slice(-12).join(' '));
    }

    function listen() {
      var mine = { phrases: [], kept: [], results: 0, began: Date.now(), help: '', told: [] };
      session = mine;
      seen.push(mine); if (seen.length > 6) seen.splice(1, 1);
      var r = rec = new Recognition();
      r.lang = language; r.continuous = true; r.interimResults = true;
      ['start', 'audiostart', 'soundstart', 'speechstart', 'speechend', 'audioend', 'end', 'nomatch', 'error'].forEach(function (name) {
        r.addEventListener(name, function (e) {   // for the export, when no words come: how far the microphone got
          if (mine.told.length < 12) mine.told.push(name === 'error' ? e.error : name);
          if (name === 'speechstart') mine.speech = true;
        });
      });
      r.onstart = r.onaudiostart = function () {
        if (mine !== session) return;
        mine.started = worked = true;
        if (on && !any && !seen.renewed) options.say('Listening: scroll, speak, tap');
      };
      r.onresult = function (e) {
        if (!talk || mine !== session) return;
        mine.results++; mine.started = worked = any = true;
        failures = tries = 0; last = Date.now();
        for (var i = e.resultIndex; i < e.results.length; i++) heard(mine, i, e.results[i][0].transcript, e.results[i].isFinal);
        keep();
      };
      r.onerror = function (e) {
        if (mine !== session || e.error === 'no-speech' || e.error === 'aborted') return;
        wrong('the browser said ' + e.error);
        failures++;
        mine.help = {
          'not-allowed': 'The microphone was refused. Allow it for this site in the browser’s settings, then tap Talk again.',
          'service-not-allowed': 'Speech is not available here. Open the page in Safari itself, with Dictation on (Settings, General, Keyboard).',
          'audio-capture': 'No microphone answered. Is another app using it?',
          'network': 'The speech service did not answer. Is the phone online?',
          'language-not-supported': 'This language is not available for speech here.'
        }[e.error] || '';
        if (mine.help && e.error !== 'network') {
          on = false;
          setTimeout(function () { if (mine === session) finish(mine.help); }, 1000);   // when no end follows
        }
      };
      r.onend = function () {   // it may stop by itself, after a silence: then it starts again
        if (mine !== session) return;
        if (!on) return finish(mine.help);
        if (!mine.results && Date.now() - mine.began < 1000) failures++;
        if (failures >= 4) return finish(mine.help || 'The browser keeps stopping the microphone. ' + AGAIN);
        setTimeout(function () { if (mine === session) { if (on) listen(); else finish(mine.help); } }, 150);
      };
      try { r.start(); } catch (e) { return finish('The microphone could not start: ' + e.message + '. ' + AGAIN); }
      // On an iPhone a later start may give nothing: no start, no words, no error, no end. Then a new
      // recogniser is tried, and if that is silent too the reader is told. The first start of a page
      // is left alone, because the browser may be asking for the microphone.
      if (worked) setTimeout(function () { if (mine === session && on && !mine.started) stuck(); }, 4000);
      // It may also say that it started, and then give no words however long one speaks. Nothing tells
      // that from a reader who is silent, so a new one is tried, once, and then the reader is told.
      setTimeout(function check() {
        if (mine !== session || !on || mine.results || !mine.started) return;
        if (mine.speech && !mine.waited) { mine.waited = true; setTimeout(check, 3000); return; }   // words may be on their way
        if (seen.renewed) { unheard(); return; }
        seen.renewed = true;
        if (!any) options.say('No words yet. Trying the microphone again…', true);
        drop();
        sessionFor('play-and-record');
        setTimeout(function () { if (on && !session) listen(); }, 300);
      }, 5000);
    }
    var AGAIN = 'Press Talk to try again. If it stays silent, reload the page: what you said is kept.';
    function stuck() {
      wrong('the microphone did not answer');
      if (++tries >= 2) return finish('The microphone did not start. ' + AGAIN);
      options.say('The microphone did not answer. Trying again…');
      drop();
      setTimeout(function () { if (on && !session) listen(); }, 300);
    }
    function unheard() {
      if (any) { options.say('No new words for a while. If you are speaking, press Stop, then Talk.'); return; }
      deaf = true;
      options.say('No words are coming. If you are speaking, press Stop, then Talk.', true);
    }
    function sessionFor(type) {   // Safari's name for what the page does with sound; 'auto' leaves it to the browser
      try { if (navigator.audioSession) navigator.audioSession.type = type; } catch (e) {}
    }
    function reopen(then) {   // after a start that heard nothing: open the microphone in another way and close it, so that the browser sets it up again
      var over = false, go = function (what) {
        if (over) return;
        over = true; seen.reopened = what;
        if (on && !session) then();
      };
      if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) return go('not possible');
      setTimeout(function () { go('no answer'); }, 8000);   // the browser may be asking the reader
      navigator.mediaDevices.getUserMedia({ audio: true }).then(function (stream) {
        setTimeout(function () {
          var track = stream.getTracks()[0], what = track && track.muted ? 'muted' : 'open';
          stream.getTracks().forEach(function (k) { k.stop(); });
          setTimeout(function () { go(what); }, 200);
        }, 300);
      }, function (e) { go(e.name); });
    }
    function history() {   // what the recognisers of this start told us, in a line
      var agent = /(Version|Chrome|CriOS|Firefox)\/[\d.]+/.exec(navigator.userAgent);
      return (agent ? agent[0] + '; ' : '') + (seen.reopened ? 'microphone opened again: ' + seen.reopened + '; ' : '') +
        seen.map(function (s, i) { return 'try ' + (i + 1) + ': ' + (s.told.join(' ') || 'nothing') + (s.results ? ' and ' + s.results + ' results' : ''); }).join(', ');
    }
    function drop() {   // let go of a recogniser, so that the next one finds the microphone free
      var r = rec; session = null; rec = null;
      if (!r) return;
      r.onstart = r.onaudiostart = r.onresult = r.onerror = r.onend = null;
      try { r.abort(); } catch (e) {}
    }

    function start() {
      if (talk && !talk.ended) return;
      if (talk) {   // go on: a pause counts two seconds, however long it was, which keeps the taps before it from the words after it
        talk.away += Date.now() - talk.stopped - 2000;
        talk.ended = 0;
        if (talk.languages.indexOf(language) < 0) talk.languages.push(language);
      } else {
        talk = { began: Date.now(), away: 0, ended: 0, stopped: 0, languages: [language], phrases: [], marks: [], trouble: [],
                 before: options.before ? options.before() : 0 };
      }
      failures = 0; kept = 0; tries = 0; any = false; last = Date.now(); seen = [];
      if (!Recognition) return finish('This browser cannot turn speech into text. Try the page in Safari or Chrome itself, not inside another app.');
      on = true;
      look();
      options.say('Starting the microphone…');
      waiting = setTimeout(function () { if (on && !any) options.say('No words yet. If you are speaking, press Stop, then Talk.', true); }, 11000);
      if (deaf) { deaf = false; session = null; reopen(listen); } else listen();
    }

    function stop() {
      if (!on) {   // pressed again while it waits for the last words: go on at once
        if (talk && !talk.ended) { finish(); start(); }
        return;
      }
      on = false;
      if (!session) return finish();   // between two recognisers there are no last words to wait for
      options.say('Waiting for the last words…');
      try { rec.stop(); } catch (e) {}
      ending = setTimeout(function () { finish(); }, 2000);
    }

    function finish(problem) {
      if (!talk || talk.ended) return;
      clearTimeout(ending); clearTimeout(waiting);
      // said in the text, so that a microphone that stopped hearing is not taken for a reader who was silent
      var silent = Math.round((Date.now() - last) / 1000);
      if (!problem && silent >= 10) wrong('no words had come for ' + silent + ' seconds (' + history() + ')');
      if (!problem && silent >= 5 && !any && Recognition) {
        deaf = true;
        problem = 'No words were heard. If you were speaking, press Talk again. If that does not help, reload the page: your taps are kept.';
      }
      on = false; talk.ended = now(); talk.stopped = Date.now();
      drop(); sessionFor('auto');
      options.done(made(), problem || '');
    }

    function forget() {
      if (on || (talk && !talk.ended)) finish();
      if (talk) talk.marks.forEach(function (m) { if (m.dot) m.dot.remove(); });
      talk = null; latest = null;
    }

    function nextLanguage() {   // also in the middle of a talk: it goes on in the other language
      language = languages[(languages.indexOf(language) + 1) % languages.length];
      try { localStorage.setItem(KEY, language); } catch (e) {}
      if (on) {
        var old = rec, was = session;
        session = null;   // the last guess of the old one is already kept
        if (talk.languages.indexOf(language) < 0) talk.languages.push(language);
        if (was) was.help = '';
        old.onend = function () { if (on && !session) listen(); };
        try { old.abort(); } catch (e) {}
        setTimeout(function () { if (on && !session) listen(); }, 1500);
      }
      return language;
    }

    // ---- what is on the screen, and what is tapped

    function look(settled) {
      if (!talk || talk.ended) return;
      var y = window.innerHeight * 0.4, el = document.elementsFromPoint(window.innerWidth / 2, y).filter(function (x) { return !host.contains(x); })[0];
      if (!el) return;
      var where = options.where(el, y), last = null;
      talk.marks.forEach(function (m) { if (m.kind === 'view') last = m; });
      if (last && last.where === where) return;
      var figure = el.closest('figure'), block = figure ? figure.querySelector('figcaption') || figure : el.closest('p, li, pre, h1, h2, h3, table');
      talk.marks.push({ t: now() - (settled ? 250 : 0), kind: 'view', where: where, sees: block && root.contains(block) ? short(block.textContent, 90) : '' });
    }
    var still = 0;
    window.addEventListener('scroll', function () { clearTimeout(still); if (on) still = setTimeout(function () { look(true); }, 250); }, { passive: true });

    function point(what, where, at, t, over) {
      if (!on) return null;
      var m = { t: now(t), kind: 'tap', n: 0, where: where, what: what };
      talk.marks.push(m);
      if (at) square(m, at, over);
      count();
      keep();
      return m;
    }
    function count() {   // 1, 2, 3, with no gap, also after one was taken back, and on from the taps of earlier talks
      var n = talk.before;
      talk.marks.forEach(function (m) { if (m.kind === 'tap') { m.n = ++n; if (m.dot) m.dot.firstChild.textContent = n; } });
    }
    function square(m, at, over) {   // the square around the place, with its number
      var dot = m.dot = document.createElement('span');
      dot.mark = m; dot.setAttribute('aria-hidden', 'true');
      dot.appendChild(document.createElement('b'));
      host.appendChild(dot);
      stand(dot, at, over);
    }
    function stand(dot, at, over) {
      dot.className = 'bs-dot' + (over ? ' bs-over' : '');
      var zero = host.getBoundingClientRect();   // the squares are placed from the host, wherever the page's own styles put it
      dot.style.left = (at.x - zero.left) + 'px'; dot.style.top = (at.y - zero.top) + 'px';
    }

    // Safari on a phone gives no click for a tap on plain text, so a tap is read from the finger: down
    // and up in one place, quickly. It leaves a square with its number around the place. A tap on that
    // square takes the tap back, and a drag moves it to what was meant. Over something that answers a finger
    // only the number does, so that a slider or a figure can still be used.
    var USED = 'button, a, input, select, textarea, summary, label, svg, canvas, video';
    function takeBack(dot) {
      talk.marks = talk.marks.filter(function (m) { return m !== dot.mark; });
      if (latest && latest.mark === dot.mark) latest = null;
      dot.remove();
      count();
      kept = 0; keep();
    }
    function under(x, y) {   // the page's own element there, below the squares
      return document.elementsFromPoint(x, y).filter(function (el) { return ofPage(el) && !el.closest('[data-no-talk]'); })[0];
    }
    function meant(dot, x, y) {   // a square was dragged: its tap is about what is there now
      var el = under(x, y);
      if (!el) return false;
      dot.style.visibility = 'hidden';   // the word is looked for under it
      dot.mark.what = whatIs(el, x, y); dot.mark.where = options.where(el, y);
      dot.style.visibility = '';
      stand(dot, { x: x, y: y }, !!el.closest(USED));
      kept = 0; keep();
      return true;
    }
    var down = null, latest = null;
    document.addEventListener('pointerdown', function (e) {
      var dot = e.target.closest && e.target.closest('.bs-dot');
      if (on && e.isPrimary && dot) {
        var b = dot.getBoundingClientRect();
        down = { x: e.clientX, y: e.clientY, t: Date.now(), dot: dot, from: { x: b.left + b.width / 2, y: b.top + b.height / 2 } };
        e.preventDefault();
        return;
      }
      down = on && e.isPrimary && ofPage(e.target) && !e.target.closest('[data-no-talk]') ? { x: e.clientX, y: e.clientY, t: Date.now(), el: e.target } : null;
      if (down) { down.what = whatIs(e.target, e.clientX, e.clientY); down.where = options.where(e.target, e.clientY); }   // before the press changes it
    }, true);
    document.addEventListener('pointermove', function (e) {
      if (!down || !down.dot || !e.isPrimary || !on) return;
      var dx = e.clientX - down.x, dy = e.clientY - down.y;
      if (!down.moved && Math.hypot(dx, dy) < 8) return;
      down.moved = true;
      stand(down.dot, { x: down.from.x + dx, y: down.from.y + dy }, down.dot.classList.contains('bs-over'));
    }, true);
    document.addEventListener('pointercancel', function () {
      if (down && down.moved) stand(down.dot, down.from, down.dot.classList.contains('bs-over'));
      down = null;
    }, true);
    document.addEventListener('pointerup', function (e) {
      var d = down; down = null;
      if (d && d.dot && d.moved && on) {   // dropped off the page's text, it goes back
        if (!meant(d.dot, d.from.x + e.clientX - d.x, d.from.y + e.clientY - d.y)) stand(d.dot, d.from, d.dot.classList.contains('bs-over'));
        return;
      }
      if (!d || !on || Math.hypot(e.clientX - d.x, e.clientY - d.y) > 12 || Date.now() - d.t > 500) return;
      if (d.dot) { takeBack(d.dot); return; }
      latest = { mark: point(d.what, d.where, d, d.t, !!d.el.closest(USED)), el: d.el, t: Date.now() };
    }, true);
    root.addEventListener('change', function (e) {   // a slider that was moved, a choice that was made
      var el = e.target;
      if (!on || !ofPage(el) || !el.matches('input, select') || el.closest('[data-no-talk]')) return;
      var chosen = el.tagName === 'SELECT' ? flat(el.selectedOptions[0] && el.selectedOptions[0].textContent) : /checkbox|radio/.test(el.type) ? (el.checked ? 'on' : 'off') : el.value;
      var what = whatIs(el, 0, 0) + ', now at ' + chosen;
      if (latest && latest.mark && (latest.el === el || (latest.el.closest('label') || {}).control === el) && Date.now() - latest.t < 1000) latest.mark.what = what;
      else {
        var b = el.getBoundingClientRect();
        point(what, options.where(el, b.top), { x: b.left + b.width / 2, y: b.top + b.height / 2 }, 0, true);
      }
    }, true);
    document.addEventListener('click', function (e) {   // while talking, a link is pointed at, not followed
      if (on && ofPage(e.target) && e.target.closest('a')) e.preventDefault();
    }, true);

    return { start: start, stop: stop, forget: forget, point: point, listening: function () { return on; }, nextLanguage: nextLanguage,
      talking: function () { return !!talk && !talk.ended; }, language: function () { return language; } };
  }
  return makeTalker;
})();

// The review: select text, comment on it, keep the comments in this browser, export them as Markdown with a
// YAML block for a person or a coding agent. `root` is the element that holds the page's text, `host` the one
// that holds what Bubble Star draws, `page` the settings (start.js).
// Each part is between `// part:` lines.
function review(root, host) {
  function ofPage(node) { return root.contains(node) && !host.contains(node); }   // the root may be the whole body

  // part: anchor
  // A comment points at the text it quotes, with a few words around it (as a W3C text quote
  // selector does), and the heading it is under. Not at an element: the page is rebuilt from its
  // source, and the text is what stays. The text of the page is its text nodes, in order.
  var CONTEXT = 32;
  var BLOCKS = 'p, li, h1, h2, h3, h4, pre, td, th, caption, blockquote, summary, dt, dd, div, nav';
  function textIndex() {
    // a line break between blocks, so the words around a quote read "page Select", not "pageSelect"
    var nodes = [], text = '', last = null;
    var walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT, {
      acceptNode: function (n) {
        var p = n.parentNode.closest('script, style, noscript, template, #bubble-star, .bs-line');
        return p ? NodeFilter.FILTER_REJECT : NodeFilter.FILTER_ACCEPT;
      }
    });
    for (var n = walker.nextNode(); n; n = walker.nextNode()) {
      var block = n.parentNode.closest(BLOCKS);
      if (nodes.length && block !== last) text += '\n';
      last = block;
      nodes.push({ node: n, start: text.length });
      text += n.data;
    }
    return { nodes: nodes, text: text };
  }
  function pointToIndex(idx, container, offset) {
    if (container.nodeType === 3) {
      for (var i = 0; i < idx.nodes.length; i++)
        if (idx.nodes[i].node === container) return idx.nodes[i].start + offset;
    }
    var at = document.createRange();
    at.setStart(container, offset);
    for (var j = 0; j < idx.nodes.length; j++)   // the first text node after the point
      if (at.comparePoint(idx.nodes[j].node, 0) >= 0) return idx.nodes[j].start;
    return idx.text.length;
  }
  function sectionOf(node) {
    var found = { title: '', id: '' };
    root.querySelectorAll('h1, h2, h3').forEach(function (h) {
      if (!host.contains(h) && h.compareDocumentPosition(node) & Node.DOCUMENT_POSITION_FOLLOWING)
        found = { title: h.textContent.trim(), id: h.id || '' };
    });
    return found;
  }
  // the number a numbered page shows at a heading (2, or 2.1), counted as its style counts it;
  // '' on a page without numbers. Asked when exporting, so an older comment gets it too.
  function sectionNumber(id) {
    var section = 0, part = 0, number = '';
    if (!id) return number;
    root.querySelectorAll('h2.numbered, h3.numbered').forEach(function (h) {
      if (number) return;
      if (h.tagName === 'H2') { section += 1; part = 0; } else part += 1;
      if (h.id === id) number = part ? section + '.' + part : String(section);
    });
    return number;
  }
  // the number of the figure a selection is in ('3' for #figure-3), or ''
  function figureOf(node) {
    var el = node && node.nodeType === 1 ? node : node && node.parentElement;
    var fig = el && el.closest ? el.closest('[id^="figure-"]') : null;
    return fig ? fig.id.slice(7) : '';
  }
  function describe(range) {
    var idx = textIndex();
    var s = pointToIndex(idx, range.startContainer, range.startOffset);
    var e = pointToIndex(idx, range.endContainer, range.endOffset);
    var quote = idx.text.slice(s, e);
    if (!quote.trim()) return null;
    return { quote: quote, prefix: idx.text.slice(Math.max(0, s - CONTEXT), s),
             suffix: idx.text.slice(e, e + CONTEXT), section: sectionOf(range.startContainer),
             figure: figureOf(range.startContainer) };
  }
  function locate(note, idx) {
    // every place the quote is, scored by how much of its context matches; the best wins
    var best = null, bestScore = -1;
    for (var at = idx.text.indexOf(note.quote); at >= 0; at = idx.text.indexOf(note.quote, at + 1)) {
      var before = idx.text.slice(Math.max(0, at - note.prefix.length), at);
      var after = idx.text.slice(at + note.quote.length, at + note.quote.length + note.suffix.length);
      var score = common(before, note.prefix, true) + common(after, note.suffix, false);
      if (score > bestScore) { best = at; bestScore = score; }
    }
    return best === null ? null : { start: best, end: best + note.quote.length };
  }
  function common(a, b, fromEnd) {
    var n = 0;
    while (n < a.length && n < b.length &&
           (fromEnd ? a[a.length - 1 - n] === b[b.length - 1 - n] : a[n] === b[n])) n++;
    return n;
  }

  // part: mark
  // A located comment is drawn with <mark> around each piece of text it covers (a quote can
  // cross a link or a paragraph). Marks only wrap text, so the text of the page stays the same.
  function mark(note) {
    if (!note.quote) return;   // a comment on the whole page has nothing to mark
    var idx = textIndex(), at = locate(note, idx);
    note.found = !!at;
    if (!at) return;
    idx.nodes.forEach(function (n) {
      var a = Math.max(at.start, n.start) - n.start;
      var b = Math.min(at.end, n.start + n.node.data.length) - n.start;
      if (b <= a || !n.node.data.slice(a, b).trim()) return;
      if (n.node.parentNode.closest('table') && !n.node.parentNode.closest('td, th, caption')) return;
      var t = n.node;
      if (b < t.data.length) t.splitText(b);
      if (a > 0) t = t.splitText(a);
      var m = document.createElement('mark');
      m.className = 'bs-mark';
      m.dataset.id = note.id;
      t.parentNode.replaceChild(m, t);
      m.appendChild(t);
    });
  }
  function unmarkAll() {
    root.querySelectorAll('mark.bs-mark').forEach(function (m) {
      var p = m.parentNode;
      while (m.firstChild) p.insertBefore(m.firstChild, m);
      p.removeChild(m);
      p.normalize();
    });
  }
  function drawAll() {
    unmarkAll();
    notes.forEach(mark);
    var idx = textIndex();
    function place(note) {   // the page's order: a comment on the whole page first, one not found last
      if (!note.quote) return -1;
      var m = root.querySelector('mark.bs-mark[data-id="' + note.id + '"]');
      return m ? pointToIndex(idx, m.firstChild, 0) : Infinity;
    }
    notes.sort(function (a, b) { return place(a) - place(b); });
  }

  // part: store
  // The comments of a page live in this browser's localStorage, one key per page and revision,
  // so a new version starts with no comments and the old ones stay with the version they are on.
  // Whether the review mode is open is kept too, so a page opens the way it was left.
  var PREFIX = 'bubble-star:', KEY = PREFIX + page.page + '@v' + page.version;
  var MODE = 'bubble-star-open:' + page.page;
  function read(key) {
    try { return JSON.parse(localStorage.getItem(key)) || []; } catch (e) { return []; }
  }
  function save() {
    copiedAll = false;
    try {
      localStorage.setItem(KEY, JSON.stringify(notes.map(function (n) {
        return { id: n.id, quote: n.quote, prefix: n.prefix, suffix: n.suffix,
                 section: n.section, figure: n.figure || '', text: n.text, at: n.at, images: n.images,
                 commit: n.commit || page.commit || '' };
      })));
      full = false;
    } catch (e) { full = true; }   // the browser's storage is full: screenshots take the most
  }
  function remember(on) {
    try { if (on) localStorage.setItem(MODE, '1'); else localStorage.removeItem(MODE); } catch (e) {}
  }
  // A site that had the review mode before it was Bubble Star names the page's old key (`data-old-page`). What a reader
  // left there is copied once, and stays where it was too: two sites on one domain may have used the same old key.
  var MOVED = 'bubble-star-moved:' + page.page;
  if (page.oldPage) try {
    if (!localStorage.getItem(MOVED)) {
      var olds = {};
      olds['nimib-review:' + page.oldPage + '@v'] = PREFIX + page.page + '@v';
      olds['nimib-talks:' + page.oldPage + '@v'] = 'bubble-star-talks:' + page.page + '@v';
      olds['nimib-review-copied:' + page.oldPage] = 'bubble-star-copied:' + page.page;
      Object.keys(localStorage).forEach(function (k) {
        Object.keys(olds).forEach(function (start) {
          var name = olds[start] + k.slice(start.length);
          if (k.indexOf(start) === 0 && localStorage.getItem(name) === null) localStorage.setItem(name, localStorage.getItem(k));
        });
      });
      localStorage.setItem(MOVED, '1');
    }
  } catch (e) {}   // no room for a copy: the old ones are still there, and the next visit tries again
  var notes = read(KEY);
  var current = -1, full = false, on = false;
  var copiedAll = false;   // nothing changed since the last export

  // part: mode
  // Reading is the default: no bar and no marks, only a bubble with a star, which opens the review.
  // It is the page's own button, `<button data-bubble-star></button>` anywhere, such as in a header, or, on a page
  // that has none, a small one that floats in a corner and can be dragged. The page can also leave it out
  // (`data-button="none"`): then only a link to page/?review opens the review.
  // A page that says its revision shows it, *Page revision 12 · edited 10 Nov 2026*, in its
  // element with `data-bubble-star-revision`, or under its lede or title.
  // The drawing sits a little low in its square, so that the star, and not the tail, is level with the icons beside it.
  var STAR = '<svg class="bs-icon" viewBox="0 -1.5 24 24" width="24" height="24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">' +
    '<path d="M4 3h16a1 1 0 0 1 1 1v12a1 1 0 0 1-1 1h-9l-5 4v-4H4a1 1 0 0 1-1-1V4a1 1 0 0 1 1-1z"/><path d="M12 6.4v7.2M8.9 8.2l6.2 3.6M15.1 8.2l-6.2 3.6"/></svg>';
  if (page.version) {
    var slot = document.querySelector('[data-bubble-star-revision]');
    if (!slot) {
      slot = document.createElement('p');
      var after = root.querySelector('.lede') || root.querySelector('h1');
      if (after) after.insertAdjacentElement('afterend', slot); else root.prepend(slot);
    }
    slot.classList.add('bs-line');
    slot.textContent = 'Page revision ' + page.version + (page.updated ? ' · edited ' + page.updated : '') +
      (page.library ? ' · written for ' + page.library : '');
  }
  var toggle = document.querySelector('[data-bubble-star]'), own = !toggle;   // the page's own button, or one that floats
  if (own) {
    toggle = document.createElement('button');
    toggle.type = 'button';
    toggle.className = 'bs-bubble';
    host.appendChild(toggle);
  }
  if (!toggle.firstElementChild && !toggle.textContent.trim()) toggle.innerHTML = STAR;
  toggle.setAttribute('data-no-talk', '');
  toggle.addEventListener('click', function () { setMode(!on); });
  function setMode(open) {
    on = open;
    remember(on);
    document.documentElement.classList.toggle('bs-on', on);
    toggle.title = on ? 'Close the review' : 'Comment on this page';
    toggle.setAttribute('aria-label', toggle.title);
    toggle.setAttribute('aria-pressed', on ? 'true' : 'false');
    toggle.hidden = own && (on || page.button === 'none');   // the bar takes the place of the floating one
    bar.hidden = !on;
    if (on) drawAll(); else { if (talker.listening()) talker.stop(); leave(); unmarkAll(); pending = null; }
    putAll();
    show();
    if (on && !explained()) explain();
  }

  // part: move
  // The bubble, the bar and the comment's box float over the page and can be dragged, from anywhere that is not
  // text. Where they are is kept as a share of the free room, 0 to 1 each way, so that 1, 1 is the
  // bottom right corner of any screen, however wide the bar is. The room is what is really in sight
  // (visualViewport): on a phone the keyboard takes half of it, and Safari pushes what is fixed to the
  // top of the page out of sight when it opens.
  var ROOM = 10, movers = [];
  var places = {};   // by key: the bubble and the bar share one, so that one stands where the other did
  function movable(el, key, start, grip) {
    var drag = null, moved = false;
    if (!places[key]) {
      places[key] = start;
      try { places[key] = JSON.parse(localStorage.getItem(key)) || start; } catch (e) {}
    }
    function sight() {
      var v = window.visualViewport;
      return v ? { x: v.offsetLeft, y: v.offsetTop, w: v.width, h: v.height } : { x: 0, y: 0, w: window.innerWidth, h: window.innerHeight };
    }
    function free(s) { return { w: Math.max(1, s.w - el.offsetWidth - 2 * ROOM), h: Math.max(1, s.h - el.offsetHeight - 2 * ROOM) }; }
    function put() {
      if (el.hidden) return;
      var s = sight(), f = free(s);
      el.style.left = Math.round(s.x + ROOM + places[key].x * f.w) + 'px';
      el.style.top = Math.round(s.y + ROOM + places[key].y * f.h) + 'px';
    }
    el.addEventListener('pointerdown', function (e) {
      moved = false;
      if (!e.isPrimary || !e.target.closest(grip)) return;
      e.preventDefault();   // and a selection on the page stays
      drag = { x: e.clientX, y: e.clientY, at: places[key] };
    });
    window.addEventListener('pointermove', function (e) {
      if (!drag || !e.isPrimary) return;
      var dx = e.clientX - drag.x, dy = e.clientY - drag.y;
      if (!moved && Math.hypot(dx, dy) < 8) return;
      moved = true;
      var f = free(sight());
      places[key] = { x: Math.min(1, Math.max(0, drag.at.x + dx / f.w)), y: Math.min(1, Math.max(0, drag.at.y + dy / f.h)) };
      put();
    });
    function drop() {
      if (drag && moved) { try { localStorage.setItem(key, JSON.stringify(places[key])); } catch (e) {} }
      drag = null;
    }
    window.addEventListener('pointerup', drop);
    window.addEventListener('pointercancel', drop);
    el.addEventListener('click', function (e) {   // the end of a drag is not a press
      if (moved) { e.stopImmediatePropagation(); e.preventDefault(); moved = false; }
    }, true);
    if (window.ResizeObserver) new ResizeObserver(put).observe(el);
    movers.push(put);
    return put;
  }
  function putAll() { movers.forEach(function (put) { put(); }); }
  window.addEventListener('resize', putAll);
  if (window.visualViewport) {
    window.visualViewport.addEventListener('resize', putAll);
    window.visualViewport.addEventListener('scroll', putAll);
  }

  // part: bar
  // A small bar floats over the page, at the bottom right until it is moved.
  // It is there only while the review is open: *Note* writes one on the whole page (*Comment ✓* on the words
  // selected), Talk listens, the count opens the first comment, and Export, there when there is
  // something to export, copies everything at once, and Send, when the page names an address, opens them there; after either, Clear can empty the page for the next round. A selection is kept as soon as it is made, because tapping a button can clear it.
  var bar = document.createElement('div');
  bar.className = 'bs-bar';
  bar.hidden = true;
  bar.setAttribute('role', 'toolbar');
  bar.setAttribute('aria-label', 'Review mode');
  bar.innerHTML =
    '<span class="bs-heard" aria-live="polite"></span>' +
    (own ? '<button type="button" data-do="mode" aria-label="Close review">×</button>' : '') +   // a button of the page's own closes it too
    '<button type="button" data-do="help" class="bs-ask" aria-label="What is this bar?">?</button>' +
    '<button type="button" data-do="add" class="bs-add">Note</button>' +
    '<button type="button" data-do="language" class="bs-while"></button>' +
    '<button type="button" data-do="told" class="bs-while">OK</button>' +
    '<button type="button" data-do="talk" aria-label="Talk about the page while you read it">Talk</button>' +
    '<button type="button" data-do="next" class="bs-count"></button>' +
    '<button type="button" data-do="export">Export</button>' +
    (page.send ? '<button type="button" data-do="send">Send</button>' : '') +   // the page names where a review goes
    '<button type="button" data-do="clear" class="bs-clear">Clear</button>';
  host.appendChild(bar);
  movable(bar, 'bubble-star-bar', { x: 1, y: 1 }, '*');
  if (own) movable(toggle, 'bubble-star-bar', { x: 1, y: 1 }, '*');
  var pending = null;
  document.addEventListener('selectionchange', function () {
    if (!on) return;
    var sel = document.getSelection();
    if (talker.talking()) { pointAtSelection(sel); return; }
    if (sel.rangeCount && !sel.isCollapsed && ofPage(sel.getRangeAt(0).commonAncestorContainer)) {
      pending = describe(sel.getRangeAt(0));
    } else {
      setTimeout(function () { if (document.getSelection().isCollapsed) { pending = null; show(); } }, 400);
    }
    show();
  });
  bar.addEventListener('click', function (e) {
    var b = e.target.closest('button');
    if (!b) return;
    var act = b.dataset.do;
    if (act === 'mode') setMode(!on);
    if (act === 'help') explain();
    if (act === 'next') step(1);
    if (act === 'add') add();
    if (act === 'export') copyAll(b);
    if (act === 'send') sendAll();
    if (act === 'clear') { if (b.dataset.sure) clearAll(); else { b.dataset.sure = 'yes'; b.textContent = 'Clear all?'; } }
    if (act === 'talk') { if (talker.talking()) { talker.stop(); showTalk(); } else startTalk(); }
    if (act === 'language') { talker.nextLanguage(); showTalk(); }
    if (act === 'told') { told = ''; bar.classList.remove('bs-deaf'); showTalk(); }
  });
  root.addEventListener('click', function (e) {   // a tap on marked words opens them, anywhere else closes
    if (!on || !ofPage(e.target) || talker.talking() || !document.getSelection().isCollapsed) return;
    var m = e.target.closest('mark.bs-mark');
    if (m) {
      var n = notes.find(function (x) { return x.id === m.dataset.id; });
      if (n) select(n);
    } else if (current >= 0 && !e.target.closest('a, button')) leave();
  });
  function show() {
    var c = bar.querySelector('.bs-count');
    c.textContent = full ? 'Storage full: export' : notes.length;
    c.hidden = !full && !notes.length;
    c.setAttribute('aria-label', counted(notes.length, 'comment') + ': open the first');
    var nothing = !notes.length && !talks.length && !waiting().length;
    bar.querySelectorAll('[data-do="export"], [data-do="send"]').forEach(function (b) { b.hidden = nothing; });
    var clear = bar.querySelector('.bs-clear');
    clear.hidden = !copiedAll;
    clear.textContent = 'Clear';
    delete clear.dataset.sure;
    var add = bar.querySelector('.bs-add');
    add.textContent = pending ? 'Comment ✓' : 'Note';   // says what it will do: on the words, or on the page
    add.classList.toggle('bs-selected', !!pending);
    add.setAttribute('aria-label', pending ? 'Comment on the selected text' : 'Comment on the whole page');
    sheet.querySelector('.bs-which').textContent = (current + 1) + ' of ' + notes.length;
    sheet.querySelectorAll('[data-do="prev"], [data-do="next"]').forEach(function (b) { b.disabled = notes.length < 2; });
  }

  // part: talk
  // Talk, in the bar, listens while the reader scrolls and points at things (talk.js). The bar then shows the last words heard, the language, and
  // Stop. A talk is kept like the comments, one list per page and version, and goes in the same export.
  var TALKS = 'bubble-star-talks:' + page.page + '@v', talks = read(TALKS + page.version), told = '', going = '';
  var talker = makeTalker({
    root: root,
    host: host,
    languages: (page.talkLanguages || 'en-US').split(' '),
    where: function (el, y) {   // the last heading above this height, and the figure this is in
      var found = null;
      root.querySelectorAll('h2, h3').forEach(function (h) {
        if (!host.contains(h) && h.getClientRects().length && h.getBoundingClientRect().top <= y) found = h;
      });
      return place({ title: found ? found.textContent.trim() : '', id: found ? found.id : '' }, figureOf(el));
    },
    say: function (text, warn) { bar.querySelector('.bs-heard').textContent = text; bar.classList.toggle('bs-deaf', !!warn); },
    change: function (t) { keepTalk(t); },
    before: function () { return talks.reduce(function (n, t) { return n + t.taps; }, 0); },
    done: function (t, problem) {
      if (t) keepTalk(t); else talks = talks.filter(function (x) { return x.at !== going; });   // every tap was taken back
      told = problem;
      bar.classList.toggle('bs-deaf', !!problem);
      showTalk(); show();
    }
  });
  function counted(n, what) { return n + ' ' + what + (n === 1 ? '' : 's'); }
  function keepTalk(t) {   // the talk that is going on takes its own place in the list
    copiedAll = false; going = t.at;
    talks = talks.filter(function (x) { return x.at !== t.at; }).concat([t]);
    try { localStorage.setItem(TALKS + page.version, JSON.stringify(talks)); full = false; } catch (e) { full = true; }
  }
  function startTalk() {
    if (current >= 0) leave();
    document.getSelection().removeAllRanges();
    pending = null; told = '';
    bar.classList.remove('bs-deaf');
    talker.start();
    showTalk();
  }
  function showTalk() {
    var talking = talker.talking();
    bar.classList.toggle('bs-talking', talking || !!told);
    document.documentElement.classList.toggle('bs-pointing', talking);
    bar.querySelector('[data-do="talk"]').textContent = talker.listening() ? 'Stop' : 'Talk';
    bar.querySelector('[data-do="talk"]').classList.toggle('bs-stop', talker.listening());
    bar.querySelector('[data-do="told"]').hidden = talking;
    var b = bar.querySelector('[data-do="language"]'), language = talker.language();
    b.hidden = !talking || (page.talkLanguages || '').indexOf(' ') < 0;
    b.textContent = language.slice(0, 2).toUpperCase();
    b.setAttribute('aria-label', 'Listening for ' + language + '. Change the language');
    if (told) bar.querySelector('.bs-heard').textContent = told;
  }
  var choosing = 0;
  function pointAtSelection(sel) {   // words selected while talking are pointed at, once the selection rests
    clearTimeout(choosing);
    if (!sel.rangeCount || sel.isCollapsed || !ofPage(sel.getRangeAt(0).commonAncestorContainer)) return;
    var d = describe(sel.getRangeAt(0)), at = sel.getRangeAt(0);
    if (d) choosing = setTimeout(function () {
      var b = at.getClientRects()[0] || at.getBoundingClientRect();
      talker.point('selected “' + flat(d.quote).trim() + '”', place(d.section, d.figure), { x: b.left + b.width / 2, y: b.top + b.height / 2 });
    }, 900);
  }
  function talkText(list) {
    var out = [];
    list.forEach(function (t, i) {
      out.push('## Talk ' + (i + 1) + ', ' + t.at.slice(0, 16).replace('T', ' ') + ' UTC, ' + t.lasted + ' long', '');
      if (t.from) out.push('From page revision ' + t.from + '.', '');
      out.push(t.text, '');
    });
    return out;
  }

  // part: sheet
  // The comment that is open is in a small box, at the top of what is in sight until it is moved, by
  // the line of buttons on it: ‹ and › for the comment before and after, Delete, and Done, which a tap
  // on the page does too. There is no Save and no Cancel: what is typed is kept as it is typed, and a
  // comment left empty is dropped. The words it is about stay in view under it, marked. There
  // are no kinds: to replace the words, the note says so ("Replace with: ..."), or "Remove". A
  // screenshot is pasted in the note, like text: the note is an editable box, so a phone offers
  // to paste an image there. While the sheet is open the page may not zoom.
  var viewport = document.querySelector('meta[name="viewport"]');
  var looseViewport = viewport ? viewport.content : '';
  function noZoom(yes) {
    if (viewport) viewport.content = yes ? looseViewport + ', maximum-scale=1' : looseViewport;
  }
  var sheet = document.createElement('div');
  sheet.className = 'bs-panel';
  sheet.hidden = true;
  sheet.innerHTML =
    '<div class="bs-head"><button type="button" data-do="prev" aria-label="Previous comment">‹</button>' +
    '<span class="bs-which" aria-live="polite"></span>' +
    '<button type="button" data-do="next" aria-label="Next comment">›</button>' +
    '<span class="bs-whole">whole page</span>' +
    '<button type="button" data-do="delete" class="bs-danger" aria-label="Delete this comment">Delete</button>' +
    '<button type="button" data-do="done">Done</button></div>' +
    '<div class="bs-note" contenteditable="true" role="textbox" aria-multiline="true" aria-label="Comment"' +
    ' data-placeholder="What should change, and why. To replace the words: Replace with: and the new text; ' +
    'to drop them: Remove. Paste a screenshot here too."></div>' +
    '<div class="bs-thumbs"></div>';
  host.appendChild(sheet);
  var noteBox = sheet.querySelector('.bs-note');
  var putSheet = movable(sheet, 'bubble-star-box', { x: 0.5, y: 0 }, '.bs-head');
  sheet.querySelector('.bs-head').addEventListener('click', function (e) {
    var b = e.target.closest('button');
    if (!b) return;
    if (b.dataset.do === 'prev') step(-1);
    if (b.dataset.do === 'next') step(1);
    if (b.dataset.do === 'delete' && notes[current]) remove(notes[current]);
    if (b.dataset.do === 'done') leave();
  });
  noteBox.addEventListener('focus', function () {   // the keyboard takes a moment to rise: follow it, then show the words
    var until = Date.now() + 700;
    (function follow() { putAll(); if (Date.now() < until) requestAnimationFrame(follow); else keepInView(); })();
  });
  function add() {
    var n = Object.assign({ text: '', quote: '', prefix: '', suffix: '', section: { title: '', id: '' } }, pending || {});
    n.id = 'c' + Date.now().toString(36);
    n.at = new Date().toISOString();
    notes.push(n);
    document.getSelection().removeAllRanges();
    pending = null;
    select(n);
    noteBox.focus({ preventScroll: true });
  }
  function select(n) {
    var was = notes[current];
    if (was && was !== n) drop(was);
    drawAll();
    current = notes.indexOf(n);
    root.querySelectorAll('mark.bs-current').forEach(function (m) { m.classList.remove('bs-current'); });
    var ms = root.querySelectorAll('mark.bs-mark[data-id="' + n.id + '"]');
    ms.forEach(function (m) { m.classList.add('bs-current'); });
    sheet.querySelector('.bs-whole').hidden = !!n.quote;
    noteBox.textContent = n.text || '';
    thumbs();
    sheet.hidden = false;
    putSheet();
    noZoom(true);
    keepInView();
    show();
  }
  function step(d) {
    if (!notes.length) return;
    var target = notes[((current < 0 ? (d > 0 ? -1 : 0) : current) + d + notes.length) % notes.length];
    if (target !== notes[current]) select(target);
  }
  function leave() {   // close the sheet; an empty comment goes
    var n = notes[current];
    current = -1;
    sheet.hidden = true;
    noZoom(false);
    if (n) drop(n);
    root.querySelectorAll('mark.bs-current').forEach(function (m) { m.classList.remove('bs-current'); });
    show();
  }
  function empty(n) { return !(n.text || '').trim() && !(n.images || []).length; }
  function drop(n) { if (empty(n)) { notes = notes.filter(function (x) { return x !== n; }); save(); drawAll(); } }
  function remove(n) {
    notes = notes.filter(function (x) { return x !== n; });
    save();
    current = -1;
    sheet.hidden = true;
    noZoom(false);
    drawAll();
    show();
  }
  function keepInView() {   // the marked words, where the box and the keyboard do not cover them
    var m = root.querySelector('mark.bs-current'), v = window.visualViewport;
    if (!m || sheet.hidden) return;
    var top = v ? v.offsetTop : 0, bottom = top + (v ? v.height : window.innerHeight);
    var box = sheet.getBoundingClientRect(), words = m.getBoundingClientRect();
    if (box.top - top < bottom - box.bottom) top = box.bottom; else bottom = box.top;
    if (words.top >= top + 8 && words.bottom <= bottom - 8) return;
    window.scrollBy({ top: words.top - top - 24, behavior: 'smooth' });
  }
  noteBox.addEventListener('input', function () {
    var n = notes[current];
    if (!n) return;
    n.text = noteBox.innerText.trim();
    save();
    show();
  });
  function thumbs() {
    var n = notes[current], shots = (n && n.images) || [];
    var box = sheet.querySelector('.bs-thumbs');
    box.innerHTML = '';
    box.hidden = !shots.length;
    shots.forEach(function (src, i) {
      var t = document.createElement('div');
      t.className = 'bs-thumb';
      t.innerHTML = '<img alt="screenshot ' + (i + 1) + '"><button type="button" aria-label="Remove screenshot ' + (i + 1) + '">×</button>';
      t.querySelector('img').src = src;
      t.querySelector('img').addEventListener('click', function () { zoom(src); });
      t.querySelector('button').addEventListener('click', function () {
        shots.splice(i, 1);
        n.images = shots.length ? shots : undefined;
        save(); thumbs();
      });
      box.appendChild(t);
    });
  }
  function shrink(blob, width, quality) {   // an image as a JPEG at most `width` pixels wide
    return new Promise(function (ok, ko) {
      var img = new Image(), url = URL.createObjectURL(blob);
      img.onload = function () {
        var k = Math.min(1, width / img.naturalWidth), c = document.createElement('canvas');
        c.width = Math.round(img.naturalWidth * k); c.height = Math.round(img.naturalHeight * k);
        c.getContext('2d').drawImage(img, 0, 0, c.width, c.height);
        URL.revokeObjectURL(url);
        ok(c.toDataURL('image/jpeg', quality));
      };
      img.onerror = ko;
      img.src = url;
    });
  }
  noteBox.addEventListener('paste', function (e) {   // an image goes to the screenshots, text stays plain text
    e.preventDefault();
    var n = notes[current];
    var files = [].filter.call(e.clipboardData.files || [], function (f) { return /^image\//.test(f.type); });
    Promise.all(files.map(function (b) { return shrink(b, 900, 0.72); })).then(function (srcs) {
      if (!srcs.length || !n) return;
      n.images = (n.images || []).concat(srcs);
      save(); thumbs(); keepInView(); show();
    });
    var text = e.clipboardData.getData('text/plain');
    if (text) document.execCommand('insertText', false, text);
  });
  noteBox.addEventListener('drop', function (e) { e.preventDefault(); });   // no images inside the text

  // part: zoom
  // A tap on a screenshot shows it as large as the screen allows, with Copy image: an export is text
  // and only names the screenshots, so each is pasted after it.
  var lens = document.createElement('dialog');
  lens.className = 'bs-zoom';
  lens.innerHTML = '<button type="button" aria-label="Close">×</button><img alt="screenshot"><button type="button" class="bs-copy-image">Copy image</button>';
  host.appendChild(lens);
  lens.addEventListener('click', function () { lens.close(); });
  lens.querySelector('.bs-copy-image').hidden = !(navigator.clipboard && window.ClipboardItem);
  lens.querySelector('.bs-copy-image').addEventListener('click', function (e) {
    e.stopPropagation();
    var b = e.target, src = lens.querySelector('img').src;
    navigator.clipboard.write([new ClipboardItem({ 'image/png': png(src) })])
      .then(function () { say(b, 'Copied ✓'); }, function () { say(b, 'Blocked'); });
  });
  function say(button, word) {   // a button answers in its own place, for a moment
    var label = button.dataset.label || button.textContent;
    button.dataset.label = label;
    button.textContent = word;
    clearTimeout(button.saying);
    button.saying = setTimeout(function () { button.textContent = label; }, 2000);
  }
  function png(src) {   // the clipboard takes PNG images everywhere, JPEG not always
    return new Promise(function (ok, ko) {
      var img = new Image();
      img.onload = function () {
        var c = document.createElement('canvas');
        c.width = img.naturalWidth; c.height = img.naturalHeight;
        c.getContext('2d').drawImage(img, 0, 0);
        c.toBlob(ok, 'image/png');
      };
      img.onerror = ko;
      img.src = src;
    });
  }
  function zoom(src) { lens.querySelector('img').src = src; lens.showModal(); }

  // part: export
  // The comments as one text, for a person and for an agent: a title, a YAML block that says which
  // page, version and source they are on, then one Markdown section per comment, in page order.
  // A press on Export copies all of it, and nothing opens: the reader edits it where it is pasted.
  // The comments and talks of an older revision of the page that were never copied come along, each
  // with the revision it was made on. Only when the browser refuses to copy does the text open, to
  // be copied by hand.
  function yaml(s) { return JSON.stringify(String(s)); }   // a JSON string is a YAML string
  function flat(s) { return s.replace(/\s+/g, ' '); }
  function quoted(s) { return flat(s).trim(); }
  function shotName(i, k) { return 'review-' + (page.version ? 'r' + page.version + '-' : '') + (i + 1) + '-' + (k + 1) + '.jpg'; }
  function place(section, figure) {   // 'In “The memory” (#the-memory), section 2.1, figure 3'
    var number = section ? sectionNumber(section.id) : '';
    return (section && section.title ? 'In “' + section.title + '”' + (section.id ? ' (#' + section.id + ')' : '') : 'At the top') +
      (number ? ', section ' + number : '') + (figure ? ', figure ' + figure : '');
  }
  function exportText(list, spoken) {
    // a chat shows a pasted text as Markdown: a yaml fence is a tidy box under the title.
    var out = ['# Review of “' + page.title + '”' + (page.version ? ', page revision ' + page.version : ''), '',
      '```yaml',
      'format: bubble-star/1',
      'title: ' + yaml(page.title),
      'page: ' + yaml(location.origin + location.pathname),
      'exported: ' + yaml(new Date().toISOString()),
      'comments: ' + list.length,
      'talks: ' + spoken.length,
      'made_with: ' + yaml('Bubble Star ' + VERSION)];
    // only what the page said of itself, before the date
    ['commit', 'version', 'source'].forEach(function (name) { if (page[name]) out.splice(6, 0, name + ': ' + yaml(page[name])); });
    out.push('```', '');
    list.forEach(function (n, i) {
      var where = n.quote ? place(n.section, n.figure) : 'On the whole page';
      out.push('## ' + (i + 1) + '. ' + where, '');
      if (n.from) out.push('From page revision ' + n.from + (n.commit ? ' (commit ' + n.commit + ')' : '') + '.', '');
      if (n.quote) {
        out.push('> ' + quoted(n.quote), '');
        out.push('Around it: “…' + flat(n.prefix) + '⟦' + flat(n.quote) + '⟧' + flat(n.suffix) + '…”', '');
        if (n.found === false) out.push('(Not found on the page any more.)', '');
      }
      if (n.text) out.push(n.text, '');
      if (n.images) out.push('Screenshots: ' + n.images.map(function (src, k) { return shotName(i, k); }).join(', '), '');
    });
    return out.concat(talkText(spoken)).join('\n');
  }
  var COPIED = 'bubble-star-copied:' + page.page;   // when the last export of this page was copied
  function waiting() {
    // what older revisions of this page left in this browser and no export has copied yet, the
    // newest revision first: [{ version, notes, talks }]
    var since = '', found = {};
    try {
      since = localStorage.getItem(COPIED) || '';
      Object.keys(localStorage).forEach(function (k) {
        [PREFIX + page.page + '@v', TALKS].forEach(function (start, i) {
          var v = k.slice(start.length);
          if (k.indexOf(start) !== 0 || v === page.version) return;
          var fresh = read(k).filter(function (x) { return x.at > since; });
          fresh.forEach(function (x) { x.from = v; });
          if (!fresh.length) return;
          found[v] = found[v] || { version: v, notes: [], talks: [] };
          found[v][i ? 'talks' : 'notes'] = fresh;
        });
      });
    } catch (e) {}
    return Object.keys(found).map(function (v) { return found[v]; })
      .sort(function (a, b) { return (parseInt(b.version, 10) || 0) - (parseInt(a.version, 10) || 0); });
  }
  function wholeReview() {   // everything not yet copied, as one text
    if (current >= 0) leave();
    var idx = textIndex(), list = notes.slice(), spoken = talks.slice();
    waiting().forEach(function (old) {
      old.notes.forEach(function (n) { if (n.quote) n.found = !!locate(n, idx); });
      list = list.concat(old.notes);
      spoken = spoken.concat(old.talks);
    });
    return exportText(list, spoken);
  }
  // Send opens the address of data-send in a new tab, with the review in it. Bubble Star itself makes no request: the reader
  // sees the text there, signs in there, and presses the button that makes it public. Two kinds of address are known:
  //   a new issue on GitHub (…/issues/new), which takes the title and the text after the ?, up to a limit;
  //   any other, such as pan-pan, which gets them after the #. A browser never sends that part to a server: the page there reads it.
  // Nothing here is deleted or marked as copied, because nobody tells this page whether the review was sent in the end.
  //
  // GitHub's limit, measured on 31 December 2026. Signed in, an address can have 8,195 characters. A reader who is not signed in goes through
  // the page that signs them in, which gets the address encoded once more and forgets it when that is longer than 7,680.
  // Nobody here knows which reader this is, so the second limit holds. A space costs one character as + and five as %20, so what may
  // stand in an address as it is does.
  var ON_GITHUB = 7680;
  function brief(value) {
    return encodeURIComponent(value).replace(/%20/g, '+').replace(/%(3A|2F|2C|40|3F)/g, function (c) { return decodeURIComponent(c); });
  }
  function sendAll() {
    var text = wholeReview(), to = page.send, title = 'Review of “' + page.title + '”';
    if (/\/issues\/new\/?(\?|$)/.test(to)) {
      var start = to + (to.indexOf('?') < 0 ? '?' : '&') + 'title=' + brief(title) + '&body=', whole = start + brief(text);
      if (encodeURIComponent(whole).length > ON_GITHUB) {
        tooLong(text, start + brief('(Paste your review here, in place of this line.)'));
        return;
      }
      to = whole;
    } else to += '#title=' + encodeURIComponent(title) + '&review=' + encodeURIComponent(text);
    var a = document.createElement('a');
    a.href = to; a.target = '_blank'; a.rel = 'noopener';
    a.click();
    sent();
  }
  function sent() { copiedAll = true; show(); }   // Clear appears
  function tooLong(text, to) {   // the review is copied, and a window says to paste it, before anything opens
    toClipboard(text, function () {
      long.querySelector('a').href = to;
      long.showModal();
    });
  }
  function copyAll(button) {
    toClipboard(wholeReview(), function () {
      try { localStorage.setItem(COPIED, new Date().toISOString()); } catch (e) {}
      copiedAll = true;
      show();
      say(button, 'Copied ✓');
    });
  }
  function toClipboard(text, done) {
    function byHand() {   // no clipboard here (a page inside another may have none): the old way, then the text itself
      area.value = text;
      box.showModal();
      area.select();
      var ok = false;
      try { ok = document.execCommand('copy'); } catch (e) {}
      if (ok) { box.close(); done(); }
    }
    if (navigator.clipboard) navigator.clipboard.writeText(text).then(done, byHand); else byHand();
  }
  function clearAll() {   // every comment and talk on this page, those of older revisions too
    if (current >= 0) leave();
    notes = []; talks = [];
    talker.forget();
    talks = [];   // stopping it may have kept it once more
    try {
      Object.keys(localStorage).forEach(function (k) {
        if (k.indexOf(PREFIX + page.page + '@v') === 0 || k.indexOf(TALKS) === 0) localStorage.removeItem(k);
      });
    } catch (e) {}
    full = false; copiedAll = false;
    drawAll(); show();
  }
  var box = document.createElement('dialog');
  box.className = 'bs-sheet bs-export';
  box.innerHTML = '<form method="dialog"><p class="bs-where">This browser did not let the page copy. Copy the text from here.</p>' +
    '<textarea rows="12" spellcheck="false" readonly></textarea><div class="bs-actions"><button class="bs-save">Close</button></div></form>';
  host.appendChild(box);
  var area = box.querySelector('textarea');
  var long = document.createElement('dialog');
  long.className = 'bs-sheet bs-long';
  long.setAttribute('aria-label', 'A long review');
  long.innerHTML = '<form method="dialog"><p class="bs-where">A long review</p>' +
    '<p>Your review is too long to travel in a link to GitHub, so <b>it has been copied</b>. Open the new issue and paste it there, in place of the line you find.</p>' +
    '<div class="bs-actions"><button>Not now</button><a class="bs-go" target="_blank" rel="noopener">Open the issue</a></div></form>';
  host.appendChild(long);
  long.querySelector('a').addEventListener('click', function () { long.close(); sent(); });

  // part: help
  // A small window says what the bar is for. It opens by itself the first time a review is opened in
  // this browser, on any page of the site, and after that only from the ? in the bar.
  var HELPED = 'bubble-star-explained', known = false;
  var help = document.createElement('dialog');
  help.className = 'bs-sheet bs-help';
  help.setAttribute('aria-label', 'Bubble Star');
  help.innerHTML = '<form method="dialog"><p class="bs-where">Bubble Star</p>' +
    '<p>This is how you comment on a page. With the small bar you can tell the author what you think while you read. Nothing on the page changes for other readers, and nobody sees your comments until you send them.</p>' +
    '<ul><li><b>Note</b>: write a comment. Select some words first to comment on them.</li>' +
    '<li><b>Talk</b>: say what you think, and tap what you are talking about.</li>' +
    '<li><b>Export</b>: copy all your comments, to send them. It appears after your first one.</li>' +
    (page.send ? '<li><b>Send</b>: open them in a new tab, where you can read them once more and send them to the author.</li>' : '') + '</ul>' +
    '<p>You can drag the bar out of the way.</p>' +
    '<div class="bs-actions"><a target="_blank" rel="noopener">How it works</a><button class="bs-save">Got it</button></div></form>';
  host.appendChild(help);
  if (page.help !== 'none') help.querySelector('a').href = page.help; else help.querySelector('a').remove();
  help.addEventListener('click', function (e) { if (e.target === help) help.close(); });   // beside the window
  function explained() {
    try { return known || localStorage.getItem(HELPED) === '1'; } catch (e) { return known; }
  }
  function explain() {
    known = true;
    try { localStorage.setItem(HELPED, '1'); } catch (e) {}
    help.showModal();
  }

  var wasOn = false;
  try { wasOn = localStorage.getItem(MODE) === '1'; } catch (e) {}
  if (new URLSearchParams(location.search).has('review')) wasOn = true;   // a link to page/?review opens the review
  setMode(wasOn);
}

// The settings, and the start. Everything is optional: they are attributes of the script tag.
//   data-page       the key the comments are kept under in the browser; without it, the page's path
//   data-title      the page's title in the export; without it, the document's
//   data-source     the file the page is made from, for whoever changes it
//   data-version, data-commit, data-updated   the page's revision, the commit it was built from and its day
//   data-library    what the page was written for, such as "narry 0.3.1"
//   data-talk-languages   "en-US it-IT": what a reader can speak, the default first
//   data-old-page   the key of the page's comments in the review mode before Bubble Star (nimib-review), to bring them along
//   data-root       a selector: the element that holds the text; without it, <main>, or else the whole body
//   data-help       the page the ? window links to; "none" for no link
//   data-send       where a review goes: a new issue on GitHub (https://github.com/OWNER/REPO/issues/new) or a pan-pan server; adds the button Send
//   data-button     "none": no bubble that floats, on a page without a button of its own
var tag = document.currentScript, page = {};
Object.keys(tag ? tag.dataset : {}).forEach(function (k) { page[k] = tag.dataset[k]; });
page.page = page.page || location.pathname.replace(/index\.html$/, '');
page.version = page.version || '';
page.help = page.help || 'https://pietroppeter.github.io/bubble-star/how-to-review/';

function begin() {
  if (document.getElementById('bubble-star')) return;   // the script is on the page twice
  page.title = page.title || document.title || location.pathname;
  // what Bubble Star draws is in one element of its own, which its styles keep apart from the page's
  var host = document.createElement('div');
  host.id = 'bubble-star';
  host.setAttribute('data-no-talk', '');
  document.body.appendChild(host);
  var style = document.createElement('style');
  style.textContent = STYLE;
  document.head.appendChild(style);
  var root = (page.root && document.querySelector(page.root)) || document.querySelector('main') || document.body;
  review(root, host);
}
if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', begin); else begin();
})();
