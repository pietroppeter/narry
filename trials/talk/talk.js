// A trial of a Talk button for the review mode: press it once, then scroll, speak and tap.
// The browser writes down the words (SpeechRecognition); this file puts beside them what was on
// the screen and what was tapped, in the order it happened, as one text to paste to an agent.
// It works on any page with headings, figures and paragraphs. `compose` is plain and testable.
(function () {
  'use strict';

  // ---- the text, from what was heard and what happened

  // A phrase is { shots: [{ t, text }], text }: the browser's guesses while a phrase was spoken, and
  // its last word on it. A mark is { t, kind: 'tap' | 'view', ... }. Words reach the page a little
  // after they are said, so a mark is placed after the words that had arrived LAG later.
  var LAG = 500;
  function words(s) { return s.trim().split(/\s+/).filter(Boolean); }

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
      if (!now) { now = { where: 'At the top', sees: '', t: talk.began, text: [], taps: [] }; parts.push(now); }
      if (piece.words) now.text.push(piece.words);
      else { now.text.push('[tap ' + piece.mark.n + ']'); now.taps.push(piece.mark); }
    });
    // a place that was only scrolled past, with no word and no tap, is not worth a section
    parts = parts.filter(function (p) { return p.text.length; });
    var out = ['# Talk about “' + talk.title + '”', '', '```yaml', 'format: nimib-talk/0',
      'page: ' + JSON.stringify(talk.page), 'language: ' + JSON.stringify(talk.language),
      'began: ' + JSON.stringify(new Date(talk.began).toISOString()),
      'lasted: ' + JSON.stringify(clock(talk.ended - talk.began)),
      'taps: ' + talk.marks.filter(function (m) { return m.kind === 'tap'; }).length,
      '```', ''];
    if (!parts.length) out.push('(No words and no taps.)', '');
    parts.forEach(function (p, i) {
      out.push('## ' + (i + 1) + '. ' + p.where + ', at ' + clock(p.t - talk.began), '');
      if (p.sees) out.push('On the screen: “' + p.sees + '”', '');
      out.push(p.text.join(' '), '');
      p.taps.forEach(function (m) {
        out.push('- tap ' + m.n + ', at ' + clock(m.t - talk.began) + ': ' + m.what +
          (m.where !== p.where ? ' (' + m.where + ')' : ''));
      });
      if (p.taps.length) out.push('');
    });
    out.push('## What the phone did', '', '~~~text');
    talk.log.forEach(function (l) { out.push(((l.t - talk.began) / 1000).toFixed(1) + 's ' + l.what); });
    out.push(talk.browser, '~~~');
    return out.join('\n');
  }

  if (typeof module === 'object' && module.exports) { module.exports = { compose: compose, weave: weave }; return; }

  // ---- where on the page

  function flat(s) { return (s || '').replace(/\s+/g, ' ').trim(); }
  function short(s, n) { s = flat(s); return s.length > n ? s.slice(0, n).replace(/\s\S*$/, '') + '…' : s; }
  function ours(el) { return !!(el && el.closest && el.closest('.talk')); }

  function whereOf(el, y) {
    // the last heading at or above this place, and the figure around it
    var head = null;
    document.querySelectorAll('h2, h3').forEach(function (h) {
      if (!ours(h) && h.getBoundingClientRect().top <= y) head = h;
    });
    var fig = el && el.closest ? el.closest('figure') : null, where = 'At the top';
    if (head) {
      where = 'In “' + flat(head.textContent) + '”' + (head.id ? ' (#' + head.id + ')' : '');
    }
    if (fig) {
      var number = [].indexOf.call(document.querySelectorAll('figure'), fig) + 1;
      where += ', figure ' + number;
    }
    return where;
  }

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

  function whatIs(el, x, y) {
    var named = el.closest('[data-talk]'), control = el.closest('button, a, input, select, summary, label');
    var svg = el.closest('svg, canvas, img, video');
    if (named) return named.getAttribute('data-talk');
    if (control) {
      var kind = control.tagName === 'A' ? 'the link' : control.tagName === 'BUTTON' ? 'the button' : 'the control';
      return kind + ' “' + short(control.getAttribute('aria-label') || control.textContent || control.name || control.type, 60) + '”';
    }
    if (svg) {
      var box = svg.getBoundingClientRect(), own = el.tagName.toLowerCase() === 'text' ? flat(el.textContent) : '';
      return (own ? 'the text “' + own + '” in ' : '') + 'the picture, ' + Math.round(100 * (x - box.left) / box.width) +
        '% from its left and ' + Math.round(100 * (y - box.top) / box.height) + '% from its top';
    }
    var word = wordAt(x, y);
    if (word) return (el.closest('pre') ? 'the code ' : 'the words ') + word;
    var block = el.closest('p, li, h1, h2, h3, pre, table, figure');
    return block ? 'beside “' + short(block.textContent, 60) + '”' : 'an empty place';
  }

  // ---- the bar

  var bar = document.createElement('div');
  bar.className = 'talk';
  bar.innerHTML = '<p class="talk-says" aria-live="polite"></p><div class="talk-row">' +
    '<select aria-label="Language"><option value="en-US">English</option><option value="it-IT">Italiano</option></select>' +
    '<button type="button" class="talk-read" hidden>Read it</button>' +
    '<button type="button" class="talk-go">Talk</button></div>';
  document.body.appendChild(bar);
  var says = bar.querySelector('.talk-says'), go = bar.querySelector('.talk-go'),
      lang = bar.querySelector('select'), read = bar.querySelector('.talk-read');

  var sheet = document.createElement('dialog');
  sheet.className = 'talk talk-sheet';
  sheet.innerHTML = '<form method="dialog"><p><b>What I heard and what you tapped.</b> Copy it, then paste it in the chat.</p>' +
    '<textarea spellcheck="false" aria-label="The text to copy"></textarea><div class="talk-row">' +
    '<button value="close">Close</button><button type="button" class="talk-copy" autofocus>Copy</button></div></form>';
  document.body.appendChild(sheet);
  var area = sheet.querySelector('textarea'), copy = sheet.querySelector('.talk-copy');

  function store(key, value) {
    try { if (value === undefined) return localStorage.getItem(key); localStorage.setItem(key, value); } catch (e) { }
    return null;
  }
  if (store('talk-lang')) lang.value = store('talk-lang');
  lang.addEventListener('change', function () { store('talk-lang', lang.value); });

  function say(text) { says.textContent = text; }

  // ---- listening

  var Recognition = window.SpeechRecognition || window.webkitSpeechRecognition;
  var talk = null, rec = null, on = false, session = null, trouble = 0, waiting = 0, ending = 0, ended = 0;

  function log(what) { if (talk) talk.log.push({ t: Date.now(), what: what }); }

  function heard(s, i, text, final) {
    text = text.trim();
    var p = s.phrases[i], t = Date.now();
    if (!text) return;   // Safari sometimes ends a phrase with nothing: keep the last guess
    if (p && !final) {
      // Safari may start a phrase over after a pause and drop what it had: keep both
      var had = words(p.text), has = words(text);
      if (had.length >= 4 && has.length <= had.length / 2 && had[0].toLowerCase() !== has[0].toLowerCase()) {
        log('phrase started over: kept ' + had.length + ' words');
        (s.kept[i] = s.kept[i] || []).push(p);
        p = null;
      }
    }
    if (final && s.kept[i]) {   // the final text may hold the kept words again
      var start = words(text).slice(0, 3).join(' ').toLowerCase();
      if (words(s.kept[i][0].text).slice(0, 3).join(' ').toLowerCase() === start) {
        var all = s.kept[i].concat(p ? [p] : []), shots = [], before = 0;
        all.forEach(function (k) {   // the guesses of each piece, counted from the start of the whole
          var most = 0;
          k.shots.forEach(function (shot) {
            var n = words(shot.text).length; most = Math.max(most, n);
            shots.push({ t: shot.t, text: words(text).slice(0, before + n).join(' ') });
          });
          before += most;
          talk.phrases = talk.phrases.filter(function (q) { return q !== k; });
        });
        p = { shots: shots, text: text };
        talk.phrases.push(p);
        s.kept[i] = null;
      }
    }
    if (!p) { p = { shots: [], text: '' }; talk.phrases.push(p); }
    s.phrases[i] = p;
    // a final text that comes long after the last guess must not swallow the marks in between
    if (!final || !p.shots.length) p.shots.push({ t: t, text: text });
    p.text = text;
    say(words(text).slice(-12).join(' '));
  }

  function listen() {
    var mine = { phrases: [], kept: [], results: 0, began: Date.now() };
    session = mine;
    rec = new Recognition();
    var r = rec;
    r.lang = lang.value; r.continuous = true; r.interimResults = true;
    r.onstart = function () { log('listening' + (ended ? ', ' + (Date.now() - ended) + ' ms after the last stop' : '')); if (on) say('Listening. Scroll, speak, tap.'); };
    r.onaudiostart = function () { log('microphone on'); };
    r.onresult = function (e) {
      if (!talk || mine !== session) return;
      if (!mine.results++) log('first words');
      trouble = 0;
      for (var i = e.resultIndex; i < e.results.length; i++) heard(mine, i, e.results[i][0].transcript, e.results[i].isFinal);
      save();
    };
    r.onerror = function (e) {
      log('error: ' + e.error + (e.message ? ' (' + e.message + ')' : ''));
      mine.error = e.error;
      if (e.error === 'no-speech' || e.error === 'aborted') return;
      trouble++;
      var help = {
        'not-allowed': 'The microphone was refused. Tap the page menu beside Safari’s address, then Website Settings, and allow the microphone. Then tap Talk again.',
        'service-not-allowed': 'Speech recognition is not available here. Open this page in Safari itself, and check that Dictation is on (Settings, General, Keyboard).',
        'audio-capture': 'No microphone answered. Is another app using it?',
        'network': 'Speech recognition could not reach its service. Is the phone online?',
        'language-not-supported': 'This language is not available for speech here.'
      }[e.error];
      if (help) { mine.help = help; if (e.error !== 'network') on = false; }
    };
    r.onend = function () {
      if (mine !== session) return;
      ended = Date.now();
      log('stopped by itself or by you, after ' + ((ended - mine.began) / 1000).toFixed(1) + ' s and ' + mine.results + ' results');
      if (!on) return finish(mine.help);
      if (ended - mine.began < 1000 && !mine.results) trouble++;
      if (trouble >= 4) { on = false; return finish(mine.help || 'The phone keeps stopping the microphone.'); }
      setTimeout(function () { if (on && mine === session) listen(); else if (mine === session) finish(mine.help); }, 150);
    };
    try { r.start(); log('asked to listen'); }
    catch (e) { log('could not start: ' + e.message); on = false; finish('Could not start: ' + e.message); }
  }

  function begin() {
    talk = { title: document.title, page: location.href, language: lang.value, began: Date.now(), ended: 0,
      phrases: [], marks: [], log: [], browser: navigator.userAgent };
    document.querySelectorAll('.talk-dot').forEach(function (d) { d.remove(); });
    trouble = 0; ended = 0;
    read.hidden = true; lang.disabled = true;
    go.textContent = 'Stop'; bar.classList.add('talk-on');
    look();
    if (!Recognition) {
      log('this browser has no speech recognition');
      return finish('This browser has no speech recognition. Open the page in Safari itself, not inside another app.');
    }
    on = true;
    say('Asking for the microphone…');
    clearTimeout(waiting);
    waiting = setTimeout(function () {
      if (on && !talk.phrases.length) { log('10 s without a word'); say('No words yet. If you are speaking, tap Stop and send me the text anyway.'); }
    }, 10000);
    listen();
  }

  function stop() {
    if (!on) return;
    on = false; log('you tapped Stop'); say('Waiting for the last words…');
    try { rec.stop(); } catch (e) { }
    clearTimeout(ending);
    ending = setTimeout(function () { log('no answer to Stop after 3 s'); try { rec.abort(); } catch (e) { } finish(); }, 3000);
  }

  function finish(problem) {
    if (!talk || talk.ended) return;
    clearTimeout(ending); clearTimeout(waiting);
    on = false; session = null; talk.ended = Date.now();
    if (problem) log('told you: ' + problem);
    bar.classList.remove('talk-on'); go.textContent = 'Talk'; lang.disabled = false; read.hidden = false;
    area.value = compose(talk);
    save();
    if (problem) say(problem);
    else { say('Done.'); open(); }
  }

  function save() {   // a reload must not lose what was said
    var t = Object.assign({}, talk); if (!t.ended) t.ended = Date.now();
    store('talk-last', compose(t));
  }

  function open() { copy.textContent = 'Copy'; sheet.showModal(); area.scrollTop = 0; }
  go.addEventListener('click', function () { if (on) stop(); else if (!talk || talk.ended) begin(); });
  read.addEventListener('click', open);
  copy.addEventListener('click', function () {
    function done(ok) { copy.textContent = ok ? 'Copied' : 'Select the text and copy it'; }
    if (navigator.clipboard) navigator.clipboard.writeText(area.value).then(function () { done(true); }, function () { area.select(); done(false); });
    else { area.select(); done(false); }
  });
  if (store('talk-last')) { area.value = store('talk-last'); read.hidden = false; }
  say('Tap Talk, allow the microphone, then scroll, speak and tap.');

  // ---- what is on the screen, and what is tapped

  function look() {
    if (!talk || talk.ended) return;
    var y = window.innerHeight * 0.4, el = document.elementFromPoint(window.innerWidth / 2, y);
    if (!el || ours(el)) return;
    var where = whereOf(el, y), last = null;
    talk.marks.forEach(function (m) { if (m.kind === 'view') last = m; });
    if (last && last.where === where) return;
    var block = el.closest('figure') ? el.closest('figure').querySelector('figcaption') : el.closest('p, li, pre, h1, h2, h3, table');
    talk.marks.push({ t: Date.now(), kind: 'view', where: where, sees: block ? short(block.textContent, 90) : '' });
  }
  var still = 0;
  window.addEventListener('scroll', function () { clearTimeout(still); still = setTimeout(look, 250); }, { passive: true });

  // A click never reaches the document in Safari on a phone unless what was tapped is a control, so
  // a tap is read from the finger: down and up in one place, quickly.
  var down = null;
  document.addEventListener('pointerdown', function (e) {
    down = on && e.isPrimary && !ours(e.target) ? { x: e.clientX, y: e.clientY, t: Date.now(), el: e.target } : null;
  }, true);
  document.addEventListener('pointercancel', function () { down = null; }, true);
  document.addEventListener('pointerup', function (e) {
    var d = down; down = null;
    if (!d || !on || Math.abs(e.clientX - d.x) + Math.abs(e.clientY - d.y) > 12 || Date.now() - d.t > 700) return;
    var n = talk.marks.filter(function (m) { return m.kind === 'tap'; }).length + 1;
    talk.marks.push({ t: d.t, kind: 'tap', n: n, where: whereOf(d.el, d.y), what: whatIs(d.el, d.x, d.y) });
    var dot = document.createElement('span');
    dot.className = 'talk-dot'; dot.textContent = n; dot.setAttribute('aria-hidden', 'true');
    dot.style.left = (d.x + window.scrollX) + 'px'; dot.style.top = (d.y + window.scrollY) + 'px';
    document.body.appendChild(dot);
    save();
  }, true);
  document.addEventListener('click', function (e) {   // while talking, a link is pointed at, not followed
    if (on && !ours(e.target) && e.target.closest && e.target.closest('a')) e.preventDefault();
  }, true);
  document.addEventListener('visibilitychange', function () { if (on) log(document.hidden ? 'page hidden' : 'page back'); });
})();
