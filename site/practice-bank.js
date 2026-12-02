/* Interactive self-check and one-click copy for Practice workbook. All state stays in localStorage. */
(() => {
  const STORAGE_KEY = 'shuttle_practice_mcq_v1';
  const cards = Array.from(document.querySelectorAll('.mcq-card'));
  const units = Array.from(document.querySelectorAll('section.unit-section'));

  function loadState() {
    try {
      const raw = window.localStorage.getItem(STORAGE_KEY);
      if (!raw) return {};
      const parsed = JSON.parse(raw);
      return (parsed && typeof parsed === 'object') ? parsed : {};
    } catch (_) {
      return {};
    }
  }

  function saveState(state) {
    try {
      window.localStorage.setItem(STORAGE_KEY, JSON.stringify(state));
    } catch (_) {
      /* Ignore storage quota or private-mode errors. */
    }
  }

  const state = loadState();

  function renderCard(card) {
    const qid = card.dataset.qid;
    const answer = card.dataset.answer;
    const picked = state[qid] || null;
    const buttons = Array.from(card.querySelectorAll('.mcq-opt'));
    const fb = card.querySelector('.mcq-feedback');
    const explain = card.querySelector('.mcq-explain');
    const resetBtn = card.querySelector('.mcq-reset-one');

    buttons.forEach((btn) => {
      const ch = btn.dataset.choice;
      btn.classList.remove('is-correct', 'is-wrong', 'is-reveal');
      btn.setAttribute('aria-pressed', picked === ch ? 'true' : 'false');
      if (picked) {
        if (ch === picked && ch === answer) {
          btn.classList.add('is-correct');
        } else if (ch === picked && ch !== answer) {
          btn.classList.add('is-wrong');
        } else if (ch === answer) {
          btn.classList.add('is-reveal');
        }
      }
    });

    if (picked) {
      const ok = picked === answer;
      fb.hidden = false;
      fb.className = 'mcq-feedback ' + (ok ? 'is-pass' : 'is-fault');
      fb.textContent = ok
        ? '✓ 回答正确（' + answer + '）'
        : '✗ 回答有误：你选了 ' + picked + '，正确答案为 ' + answer;
      explain.hidden = false;
      if (resetBtn) resetBtn.hidden = false;
    } else {
      fb.hidden = true;
      fb.textContent = '';
      if (card.dataset.manualReveal !== '1') {
        explain.hidden = true;
      }
      if (resetBtn) resetBtn.hidden = true;
    }
  }

  function updateSummary() {
    let answered = 0;
    let correct = 0;
    cards.forEach((card) => {
      const picked = state[card.dataset.qid];
      if (picked) {
        answered += 1;
        if (picked === card.dataset.answer) correct += 1;
      }
    });

    const summaryEl = document.getElementById('pb-quiz-summary');
    if (summaryEl) {
      summaryEl.textContent =
        '选择题自测进度：已答 ' + answered + ' / ' + cards.length + ' 题 · 答对 ' + correct + ' 题';
    }

    units.forEach((unit) => {
      const uCards = Array.from(unit.querySelectorAll('.mcq-card'));
      let uOk = 0;
      let uDone = 0;
      uCards.forEach((c) => {
        const p = state[c.dataset.qid];
        if (p) {
          uDone += 1;
          if (p === c.dataset.answer) uOk += 1;
        }
      });
      const badge = unit.querySelector('.unit-mcq-score');
      if (badge) {
        badge.textContent = uDone
          ? '单选自测 ' + uOk + '/' + uCards.length + '（已答 ' + uDone + '）'
          : '单选自测 0/' + uCards.length;
      }
    });
  }

  cards.forEach((card) => {
    const qid = card.dataset.qid;
    card.querySelectorAll('.mcq-opt').forEach((btn) => {
      btn.addEventListener('click', () => {
        state[qid] = btn.dataset.choice;
        delete card.dataset.manualReveal;
        saveState(state);
        renderCard(card);
        updateSummary();
      });
    });

    const resetBtn = card.querySelector('.mcq-reset-one');
    if (resetBtn) {
      resetBtn.addEventListener('click', () => {
        delete state[qid];
        delete card.dataset.manualReveal;
        saveState(state);
        renderCard(card);
        updateSummary();
      });
    }

    const revealBtn = card.querySelector('.mcq-reveal-btn');
    if (revealBtn) {
      revealBtn.addEventListener('click', () => {
        const explain = card.querySelector('.mcq-explain');
        const nextHidden = !explain.hidden;
        explain.hidden = nextHidden;
        card.dataset.manualReveal = nextHidden ? '0' : '1';
      });
    }

    renderCard(card);
  });

  const resetAllBtn = document.getElementById('pb-reset-all');
  if (resetAllBtn) {
    resetAllBtn.addEventListener('click', () => {
      Object.keys(state).forEach((k) => delete state[k]);
      saveState(state);
      cards.forEach((card) => {
        delete card.dataset.manualReveal;
        renderCard(card);
      });
      updateSummary();
    });
  }

  updateSummary();

  /* One-click copy buttons (with fallback for non-HTTPS / file:// contexts). */
  function copyText(text) {
    if (navigator.clipboard && navigator.clipboard.writeText) {
      return navigator.clipboard.writeText(text).catch(() => fallbackCopy(text));
    }
    return fallbackCopy(text);
  }

  function fallbackCopy(text) {
    return new Promise((resolve) => {
      const ta = document.createElement('textarea');
      ta.value = text;
      ta.setAttribute('readonly', '');
      ta.style.position = 'fixed';
      ta.style.opacity = '0';
      document.body.appendChild(ta);
      ta.select();
      try { document.execCommand('copy'); } catch (_) {}
      document.body.removeChild(ta);
      resolve();
    });
  }

  document.querySelectorAll('.pb-copy-btn').forEach((btn) => {
    const original = btn.textContent;
    btn.addEventListener('click', () => {
      let text = '';
      if (btn.dataset.copy !== undefined) {
        text = btn.dataset.copy;
      } else {
        const wrap = btn.closest('.pb-code-wrap');
        const code = wrap ? wrap.querySelector('code') : null;
        text = code ? code.innerText : '';
      }
      copyText(text).then(() => {
        btn.textContent = '已复制 ✓';
        btn.classList.add('is-copied');
        window.setTimeout(() => {
          btn.textContent = original;
          btn.classList.remove('is-copied');
        }, 1500);
      });
    });
  });

  /* Unit filter pills (default: all units visible; click a unit pill to focus). */
  const filterBtns = Array.from(document.querySelectorAll('.pb-unit-pill'));

  function applyFilter(targetUnit) {
    filterBtns.forEach((b) => {
      const active = b.dataset.unit === targetUnit;
      b.classList.toggle('is-active', active);
      b.setAttribute('aria-pressed', active ? 'true' : 'false');
    });
    units.forEach((u) => {
      const show = targetUnit === 'all' || u.dataset.unit === targetUnit;
      u.hidden = !show;
    });
  }

  filterBtns.forEach((btn) => {
    btn.addEventListener('click', () => {
      const target = btn.dataset.unit;
      const alreadyActive = btn.classList.contains('is-active') && target !== 'all';
      applyFilter(alreadyActive ? 'all' : target);
    });
  });

  /* If a TOC or hash anchor targets a hidden unit, reveal all units before scrolling. */
  function revealAnchorTarget(hash) {
    if (!hash || hash.length < 2) return;
    const el = document.getElementById(hash.slice(1));
    if (!el) return;
    const parentUnit = el.closest('section.unit-section');
    if (parentUnit && parentUnit.hidden) {
      applyFilter('all');
    }
  }

  window.addEventListener('hashchange', () => revealAnchorTarget(window.location.hash));
  document.querySelectorAll('a[href^="#"]').forEach((a) => {
    a.addEventListener('click', () => revealAnchorTarget(a.getAttribute('href')));
  });
  revealAnchorTarget(window.location.hash);
})();
