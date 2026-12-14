/* D2VP Vanilla+ onboarding — interactions + shared feature data */
(function () {
  "use strict";

  // Single source of truth for the 18 shipped features (mirrors README.md).
  var FEATURES = [
    { icon: "👁", name: "Show Items Toggle", key: "alt_toggle",
      desc: "Alt press flips ground-item labels on and off — labels stay clickable to pick up." },
    { icon: "💾", name: "Portable Saves", key: "portable_save",
      desc: "Saves read and write to <game folder>\\save. The registry is left untouched. On by default." },
    { icon: "🪙", name: "Auto Gold Pickup", key: "auto_gold",
      desc: "Gold is collected automatically when you walk over a pile." },
    { icon: "❤️", name: "Persistent Globe Text", key: "globe_persistent",
      desc: "Life and mana readouts stay visible without having to hover the globes." },
    { icon: "🔢", name: "Item Level Tooltips", key: "item_ilvl",
      desc: "Appends the item level (N) to an item's name on the tooltip." },
    { icon: "📦", name: "Shared Stash", key: "shared_stash",
      desc: "100 shared stash pages. On realms each account gets its own private pool — shared across your characters, never with other players." },
    { icon: "🧭", name: "No Panel World Shift", key: "no_panel_shift",
      desc: "The world stays put when panels open instead of sliding around. On by default." },
    { icon: "🔥", name: "Mana Burn Fix", key: "mana_burn_fix",
      desc: "Fixes retail's Mana Burn bug to match Diablo II: Resurrected post-2.4." },
    { icon: "⚖️", name: "Shift Item Compare", key: "shift_compare",
      desc: "Shift + hover shows a comparison against your equipped item." },
    { icon: "🖱️", name: "Ctrl+Click Transfer", key: "ctrl_click_xfer",
      desc: "Ctrl + Click moves items between inventory and stash (D2R parity), Horadric Cube included." },
    { icon: "📊", name: "Extended Stats", key: "extended_stats",
      desc: "Character screen gains an Extended tab showing the twelve stats retail hides — Magic Find, Gold Find, +% XP, FRW, IAS, FCR and more." },
    { icon: "🎞️", name: "Unlock FPS", key: "unlock_fps",
      desc: "~60 FPS presentation while the game logic stays at 25 Hz. On by default." },
    { icon: "🌊", name: "FPS Interpolation", key: "unlock_fps_interp",
      desc: "The world glides smoothly between game ticks. On by default." },
    { icon: "🕒", name: "Automap Clock", key: "automap_clock",
      desc: "Shows session time and the system clock on the automap." },
    { icon: "🪟", name: "Transparent HUD", key: "transparent_hud",
      desc: "Bottom bar background plus the run and menu buttons are hidden for a clean view." },
    { icon: "🔍", name: "Camera Zoom", key: "camera_zoom",
      desc: "Press Z to zoom the world 1.0 → 1.25 → 1.5 → 1.0, anchored on your character." },
    { icon: "🎨", name: "Palette 37 Tints", key: "palette_37",
      desc: "Full tint table: the eight tint rows retail never rendered now appear on champions and uniques." },
    { icon: "🎲", name: "Gamble Refresh", key: "gamble_refresh",
      desc: "The gamble panel's blank 3rd slot becomes a Refresh button that re-rolls the vendor's whole inventory — Gheed, Elzix, Alkor, Jamella and Larzuk." },
    { icon: "🌈", name: "Shader Overlay", key: "Shift+V · -3dfx",
      desc: "The launcher installs the libretro shader pack and writes d2slangvk.conf for you. Run with -3dfx, then press Shift+V to browse and switch shaders live; Ctrl+Left/Right cycles presets." }
  ];

  function el(tag, cls, html) {
    var n = document.createElement(tag);
    if (cls) n.className = cls;
    if (html != null) n.innerHTML = html;
    return n;
  }

  // Feature cards
  var grid = document.querySelector("[data-feature-grid]");
  if (grid) {
    FEATURES.forEach(function (f) {
      var card = el("article", "fcard");
      card.appendChild(el("div", "ficon", f.icon));
      card.appendChild(el("h3", null, f.name));
      card.appendChild(el("p", null, f.desc));
      card.appendChild(el("code", null, "[features] " + f.key));
      grid.appendChild(card);
    });
  }

  // Config table body
  var tbody = document.querySelector("[data-config-body]");
  if (tbody) {
    FEATURES.forEach(function (f) {
      var tr = document.createElement("tr");
      tr.appendChild(el("td", null, f.name));
      var tdKey = el("td");
      tdKey.appendChild(el("code", null, f.key));
      tr.appendChild(tdKey);
      tr.appendChild(el("td", null, f.desc));
      tbody.appendChild(tr);
    });
  }

  // Realm status strip — realm-status.json is published on the Pi by
  // scripts/realm-status.sh (realmd's admin API is LAN-only, so it is parsed
  // there and served as a static file by Caddy).
  var statusEl = document.querySelector("[data-realm-status]");
  if (statusEl) {
    var dot = statusEl.querySelector("[data-rs-dot]");
    var text = statusEl.querySelector("[data-rs-text]");
    var counts = statusEl.querySelector("[data-rs-counts]");

    var render = function (d) {
      var state, label;
      if (d.rebuilding) {
        state = "rebuilding";
        label = "Realm is rebuilding — back shortly";
      } else if (!d.ok || !d.gameservers) {
        state = "down";
        label = "Realm is offline";
      } else {
        state = "up";
        label = "Realm is live";
      }
      statusEl.setAttribute("data-state", state);
      if (dot) dot.setAttribute("data-state", state);
      if (text) text.textContent = label;
      if (counts) {
        counts.textContent = d.ok
          ? d.accounts + " accounts · " + d.players + " players · " +
            d.games + " game" + (d.games === 1 ? "" : "s")
          : "";
      }
      statusEl.hidden = false;
    };

    var load = function () {
      fetch("realm-status.json", { cache: "no-store" })
        .then(function (r) { return r.ok ? r.json() : Promise.reject(); })
        .then(render)
        .catch(function () { /* publisher not running yet */ });
    };
    load();
    setInterval(load, 30000);
  }

  // Header eyebrow mirrors the same status: "Realm is live · d2vp.vts-tech.org
  // · 2 accounts · 0 players · 1 game".
  var headText = document.querySelector("[data-rs-header-text]");
  var headCounts = document.querySelector("[data-rs-header-counts]");
  if (headText || headCounts) {
    var renderHead = function () {
      fetch("realm-status.json", { cache: "no-store" })
        .then(function (r) { return r.ok ? r.json() : Promise.reject(); })
        .then(function (d) {
          var label = d.rebuilding ? "Realm is rebuilding"
            : (!d.ok || !d.gameservers) ? "Realm is offline" : "Realm is live";
          if (headText) headText.textContent = label;
          if (headCounts) {
            headCounts.textContent = d.ok
              ? " · " + d.accounts + " accounts · " + d.players + " players · " +
                d.games + " game" + (d.games === 1 ? "" : "s")
              : "";
          }
        })
        .catch(function () { /* publisher not running yet */ });
    };
    renderHead();
    setInterval(renderHead, 30000);
  }

  // Mobile nav toggle
  var toggle = document.querySelector("[data-nav-toggle]");
  var nav = document.querySelector(".nav");
  if (toggle && nav) {
    toggle.addEventListener("click", function () {
      var open = nav.classList.toggle("open");
      toggle.setAttribute("aria-expanded", open ? "true" : "false");
    });
    nav.addEventListener("click", function (e) {
      if (e.target.tagName === "A") {
        nav.classList.remove("open");
        toggle.setAttribute("aria-expanded", "false");
      }
    });
  }

  // Copy-to-clipboard buttons
  document.querySelectorAll("[data-copy]").forEach(function (btn) {
    btn.addEventListener("click", function () {
      var text = btn.getAttribute("data-copy");
      var done = function () {
        var old = btn.textContent;
        btn.textContent = "Copied!";
        setTimeout(function () { btn.textContent = old; }, 1600);
      };
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(text).then(done, function () { fallbackCopy(text, done); });
      } else {
        fallbackCopy(text, done);
      }
    });
  });

  function fallbackCopy(text, done) {
    var ta = document.createElement("textarea");
    ta.value = text;
    ta.style.position = "fixed";
    ta.style.opacity = "0";
    document.body.appendChild(ta);
    ta.select();
    try { document.execCommand("copy"); done(); } catch (e) { /* ignore */ }
    document.body.removeChild(ta);
  }
})();