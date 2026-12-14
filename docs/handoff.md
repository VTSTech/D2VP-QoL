HISTORY-REV-195-BELOW
# sync12 branch — handoff (rev 196, 2026-12-13 — **field round 7b: three of four restored (ilvl ✓ camera_zoom ✓ alt_toggle ✓); the resolution slider's "does nothing" was the sync12-era storage STUBS' interim kRenderableMax clamp folding every stop > 800x600 back — removed + pDC6SubImages [4]->[6] at `31732ef1f`; HAZARD CLASS: grep for sync12-era stubs ("interim", "lives only on the F: tree") before porting anything — the stub era planted several and their removal conditions trigger as campaigns land**): 2026-12-13 — **field round 7 verdict: the four reported-dead features (item ilvl, Show Items toggle, resolution ladder, camera zoom) died because their CLIENT-side hook call sites were dropped by the merge — all re-planted at `56586d757`, 28/28 targets, 0 errors; the known-unported client tail = unlock-fps R142/R149 subsystem + whatever the next field round surfaces; the ~702-conflict campaign is effectively UNDERWAY now, driven by field reports**): rev 194's content is preserved in git at `d626b7b16` (`git show d626b7b16:docs/handoff.md`).

## 0. Field round 7 (2026-12-13): what died and why — READ THIS PATTERN FIRST

Owner: "item ilvl, items toggle, resolution ladder, camera zoom all not working". Root cause (one shape, four instances): the fork-owned files (VanillaPlusCore/Options.cpp) survived the merge WITH implementations AND declarations, but the **call sites in upstream-resolved files were dropped** — upstream-whole resolution kept upstream's version of D2Client/Game/Inv/View/D2GFX files, erasing the fork's hook insertions in them. Diagnosis method that found all of them: for each feature symbol (ITEMILVL_AppendNameSuffix, ALTTOGGLE_*, VANILLAPLUS_CameraZoom*, VPRES_IsWideLayoutMode), grep the REF for call sites OUTSIDE the fork-owned files, then check each in the worktree. Everything re-planted at `56586d757`:

- **resolution ladder**: D2GFX `GetWindowSizeByResolutionMode` lacked stops 4/5/6 — retail `default:` HALTED the process (UnrecoverableInternalErrorHalt 0x6d) on any wide stop. This was the actual client-side killer (the D2Client probes + slider row + SetVideoMode chain were all present).
- **item ilvl**: 3× `ITEMILVL_AppendNameSuffix` calls in Inv.cpp (wide 0x100 name path ~6793, post-spell-desc 0x100 ~7365, shop 0x80 else ~7163).
- **items toggle (alt_toggle)**: `CmdSetHoldAlt` flip + `CmdReleaseHoldAltAndClearSelection` converge (D2ClientRoot.cpp), click/activation converge branch (Game.cpp HandleMouseButtonEvent).
- **camera zoom**: `VANILLAPLUS_CameraZoomFrame()` per-frame publish in Game.cpp InGameDraw (without it the factor stayed retail 0x100 forever — the render-side blocks saw nothing), cursor-inverse in Select.cpp (hover/click) + Player.cpp ClickMap (walk/cast).
- **wide-UI correctness layer** (same files, needed for 720p+ to LOOK right): R93 border-3 scene list + R94 re-opened draw pass (both-panels black), R122 rcExtendedView re-fit (1080p bottom band), site-5 summit cloud row, R96/R97 triage marks (View.cpp ViewDraw2/PrepareScene).

KNOWN still-missing client tail (deferred, not reported broken yet): unlock-fps R142 hunks (D2GFX 2s-poll reader + 1ms budget) + R149 perspective-warp interpolation (View.cpp, needs `UNLOCKFPS_GetPlayerRenderOffsetOrigin`). Expect the same dropped-call-site shape for ANY fork feature the next field round flags — grep the ref for the call sites first.

## 0b. Field round 7b (2026-12-13): the resolution slider clamp

Owner: the three other features restored; clicking the Resolution row did nothing. Root cause: NOT a dropped hook this time — the row was fully wired (trio callbacks + the generic cycle advancing `nImageIndex` through `nSubImageCount-1`) — but the sync12-era **storage stubs** of `UI_SLIDER_ApplyResolution`/`UI_SLIDER_LoadAndApplyResolution` carried an INTERIM `kRenderableMax = 1` clamp (their comment: "remove when the Direct3D.cpp/Glide.cpp conflict campaign lands"). That condition was met by `e2bf188e2`+`56586d757`; clamps removed at `31732ef1f`, bodies now byte-match the ref. Also `D2EscMenuItemStrc::pDC6SubImages` [4]->[6] (ref R115 form) — the sixth stop's blank attach was writing past a 4-slot array. Stop order: 640x480 / 800x600 / 1280x720 / 1344x700 / 1366x768 / 1920x1080. **Field note: a stale registry `Resolution`=2 enters 1280x720 at boot; the CLIENT probe snaps it back if the driver lists neither the stop nor a host.** Sweep result: no other sync12 stub markers remain in Source/ except the known realm-stash interim pool key (VanillaPlusStash.cpp R214, unrelated).

## 0c. Field round 7c (2026-12-13): "game does not boot" - the mixed-object signature

Owner's build of `31732ef1f` died at the boot self-check: "gaEscMenuOptionsTable row-10 click callback not wired (or duplicated)". **The tree is verified correct** (relocation-level proof in EscMenu.cpp.obj: exactly ONE .data reloc to ESCMENU_ShowVanillaPlusOptions, landing at table+0x1560 = row 4 (of 6) × stride 0x558 + 0x114 fpClickCallback, with the init/draw pair at +0x118/+0x11C right behind it). The failure signature is a **mixed-object build**: i386 pointers are 4-byte aligned, so the [4]->[6] slot-array growth changed `sizeof(D2EscMenuItemStrc)` 0x540 -> 0x558; a stale VanillaPlusCore.obj (0x540 stride) reading the new EscMenu.obj's table probes `i*0x540+0x114` and every probe lands off the wired slot -> nWired=0 -> exactly this death. Root hazard = the extract-over-F:\ sync + persistent build dir: any TU whose depfile missed EscMenu.h kept old-layout objects. **Fix: delete the build dir, rebuild clean.** Hardened the 45 pDC6SubImages row initializers to `{}` (`a36bedd4a`) so slot-count growth can never need a 45-site edit again. UPDATE (round 7c, 2nd attempt): the owner's CLEAN rebuild still trips the check - it is REAL on their toolchain (MSYS2 gcc 16.2; my cross gcc 13 passes, relocation-verified). The death now dumps all six rows' click/init/draw callbacks + the expected address + nWired into d2boot.log before exiting (`de75f0512`) - next boot names the mechanism. Read those lines FIRST next session. **TRUE ROOT CAUSE (round 7c, final - `40aaba48c`): D2EscMenuItemStrc has TWO definitions behind the SAME include guard D2_DEFINED_D2EscMenuItemStrc - UI/EscMenu.h and D2Client.h:893 (upstream's public-header-split copy). 31732ef1f widened only the EscMenu.h copy to pDC6SubImages[6]; D2Client.h stayed [4]. EscMenu.cpp includes EscMenu.h first (writer stride 0x558); VanillaPlusCore.cpp includes D2Client.h first (reader stride 0x550). The self-check walked a 0x558 table at 0x550 - the dump's fingerprint (row0.click + row1.draw-as-click, rows 2-5 zeros, 0x49 delta matching the stored row0/row1 click offsets) proves it. Created by 31732ef1f (before it, both copies were [4] - why round 7 booted). Fixed: D2Client.h copy widened with a KEEP-IN-SYNC note. BOTH prior theories (mixed objects, gcc-16 char-list truncation) are DEAD - but the string-literal conversion (b68f04f48, byte-identical output) and the selfcheck dump (de75f0512) both stay: the dump found it, the conversion is strictly better shape. LESSON for the campaign: **same-guard struct copies exist across D2Client.h/UI headers and upstream's split - ANY struct widen must grep ALL copies first** (`grep -rn 'D2_DEFINED_<name>' Source/ --include='*.h'`). The tree has dozens of same-guard multi-copy structs (audit listed: BetaScreenEntry, ButtonImplementation family, CMDPARAMS, D2AiParamStrc, D2ArenaControlStrc, ...) - the fork kept them in sync by discipline; a future struct-change sweep should diff them all. FINAL ROOT CAUSE (round 7c, third attempt - `b68f04f48`): the owner wiped the repo and rebuilt fresh and STILL failed -> NOT stale files. The findstr checks proved the sources correct. Real mechanism: the sync12 merge re-spelled the esc-menu table paths as PER-CHAR BRACED LISTS (57,448 elements in EscMenu.cpp); GCC 13 (cross build) compiles that, the owner's MSYS2 GCC 16.2 SILENTLY TRUNCATES it (table built with only row0.click + row1.draw). The FORK's own file used STRING LITERALS and built fine on gcc 16.2 - the merge's re-spelling was the regression. Fix: converted every char list to a string literal (60k lines -> 2.6k), verified byte-for-byte identical compiled .data (objdump cmp, 124,687 hex chars). LESSON for the whole campaign: **never let a merge re-spell giant initializers; string literals are the portable form - gcc 16 has a silent truncation limit on braced char-element counts.** D2HellRoot.cpp has one 260-element char array (small, unfixed). The two stale narratives in this section (mixed-object, stale-tree) are both DEAD - keep them as the audit trail of what was ruled out. DUMP ANALYSIS (owner boot 2026-12-13): rows 2-5 ALL-ZERO callbacks, only row0.click + row1.draw wired, nWired=0 - that layout matches NO committed EscMenu.cpp (every commit since d2b170ba6 wires exactly one row to ShowVanillaPlusOptions; verified 56586d757 and d0cb15c77 both have it), while the reader side IS current (the dump code only exists in de75f0512). VERDICT: the owner's F:\ tree carries a stale/pre-d2b170ba6 Source/D2Client/UI/EscMenu.cpp that extract-over silently kept (locked-file skip class; d2b170ba6's own title - 'contain the F:-tree-only feature surfaces' - is this same hazard from the fork era). FIX GIVEN: fresh FOLDER (rename old, extract fresh), then findstr both 'ESCMENU_ShowVanillaPlusOptions' (EscMenu.cpp) and 'pDC6SubImages[6]' (EscMenu.h) before building.

## 0d. Field round 8 (2026-12-13): the resolution ladder WORKS; belt/potions misaligned at wide stops — the wide-UI UI-layer campaign starts

Owner: builds, higher resolutions work, but potions/belt slots misaligned. Cause: the fork's wide-UI bottom-HUD layer dropped from Panel.cpp (68 VP hunks ref-side, 5 survived). Ported at `765f65c57` onto the upstream-restructured functions (PANEL_* renamed bare, statics s-prefixed): belt draw/hit-test/hover/index (`DrawBeltSlots`, `sGetBeltBoxAtPoint`, `sHighlightBeltSlot`, `CalcBeltSlotIndex` virtual-space fix), `DrawBottomPanel` belt rects/items/hotkeys, `DrawPanelLayout` orb texts, both border frames, both orbs, `InputPanelLeftClickDown/Up` bands (worktree's flat else-if chain kept in POSITIVE form — the fork's negated shape is for its nested structure; blindly copying it breaks the branch order). REMAINING Panel.cpp: BordersAndOrbsAndFillers transparent-hud skip-set + wide border gating. REMAINING UI campaign: ui.cpp (67 ref hunks vs 5), Inv.cpp (77 vs 4), Draw.cpp (19 vs 0), MiniPanel (1 vs 0) — same hunk-port method, fork-vs-worktree per function. The UI_FLAG struct pair rule (§5) now has a sibling: **same-guard struct copies across D2Client.h/UI headers — grep all copies before any struct change** (the D2EscMenuItemStrc [6] drift cost a boot cycle).

## 0e. Field round 9 (2026-12-13): alignment CONFIRMED everywhere; black panel wedges + extended stats fixed

Owner: "everything appears properly aligned now at higher resolutions" - the round-3 trio (orb glass, inventory grid, panel anchor) field-verified. Two follow-ups fixed at `30b90e632`: (1) black wedges on panel open = DrawBordersAndOrbsAndFillers still gated the 800BorderFrame frames on mode==2 (the per-frame offsets ported in 765f65c57 never ran); wide arm ported. (2) extended stats = VPEXTSTATS_* impl survived in VanillaPlusCore.cpp but all 3 call sites dropped (mousedown-first in char.cpp InputStatScreenMouseDown, DrawStatWindowI tail overlay, ui.cpp UI-pass tab after the border art under CharStat). CAMPAIGN STATE: Panel.cpp done (both gates + all offsets); Inv.cpp grid done; ui.cpp panel anchor done; REMAINING known drops: ui.cpp stat +button hover restructures (Draw_UI_NewStatPoints pair - chrome), DRAW_UI_Inventory trade-Y hunks, Draw.cpp remaining hunks, MiniPanel (1). Field-test this round: wedges gone, extended-stats tab visible on the char sheet with extended_stats=1, tab flips pages, body hold doesn't arm +buttons.

## 0f. Field round 10 (2026-12-13): wedge REAL root cause + the terminator bug

Owner: wedges STILL present after the border gate (that port treated a symptom - kept, it covers seams once the world renders), and ext-stats showed '0' at label ends / '%%' at value ends. BOTH fixed at `95ad1913a`:

1. **Wedges**: Path.cpp TypeOfUiOverlayOverWorld - retail CUTS the world-view rect by a quarter on panel open (cases 1/2); at wide stops the panel floats inboard so the cut blackened the outer margin ("black triangles all black outside of panel", issue #26). Ported the fork's arms: R92 (case 1 wide: left edge -quarter + rcExtendedView.right widening), R92+R93 (case 2 wide: left edge STAYS +quarter - it is the non-perspective wall-tile pan origin; right edge +3*quarter + rcExtendedView.left widening), R95 (no_panel_shift ini: single panel takes the border-0 rect verbatim, no camera slide, clicking stays active). Path.cpp needed VanillaPlusCore.h + D2GameViewStrc.h includes (full struct for rcExtendedView deref).

2. **'0'/'%%' artifacts**: the sync12 inline mirror of STRING_CopyCharToWCharWithSetMaxSize (D2Lang/Unicode/UNISYS.h) copied chars but NEVER NUL-terminated; the fork's UNISYS.cpp original always terminates (truncated -> overwrite last char; full -> append). VPEXTSTATS copies labels/values into stack buffers with it and VPSHAREDUI_DrawOutlinedText reads to NUL -> stack garbage as stray glyphs. Mirror restored to the fork's exact semantics. **RULE: audit every '[VP sync12 mirror]' inline in UNISYS.h against the fork original - this class of silent semantic drift hits every caller.**

Field-test: wedges gone on panel open (both single-panel and both-panels), ext-stats page clean (no stray glyphs), tab flips, no_panel_shift=0 vs 1 both work.

## 0g. Field round 11 (2026-12-13): one-panel wedges = the floor-walk subsystem; ported

Owner: both-panels wedges GONE, ext-stats clean; ONE panel still wedged. Root cause: the fork's ENTIRE wide-view floor subsystem (GAME/Draw.cpp R117/R118/R121, ~350 lines) was dropped - upstream's restructure moved the pass to Source/D2Client/Draw/dFloor.cpp with NO wide walk (retail loop draws the player's room + one hop; at 720p+ the screen reaches 2-3 rooms out, past the 3x3 block the cleared backbuffer showed as the black rim; single-panel view-rect cuts made it worse on the cut side). Ported at `398dce549`: DRAW_DrawWideViewRoomFloors helper + DrawFloorByViewAndFloor wholesale (BFS room collection 4 hops via the new Wall2 CollectRoomsBeyondAdjacency, R117/R119/R121 resolution-scaled edge-void band fill with snapshot trigger bounds), plus R95 PANELSHIFT_BorderForWorld guards on DRoofDraw / sWall2DrawUnderFloorTiles / Wall2DrawWallTilesWithAlpha / DShadowPass (single panel draws like border 0 - no half-screen pan). Naming map used: GnRecordingIndex / FloatPassthrough / GetCurrentLevelWeatherFlags / GetPlayerUnitUI / UnitGetControlUnit(=fork GetPlayerUnit_Net) / DrawGetTypeOfBorder / LevelsGetLine / DrlgRoom* family / DrawEdgeFloorTile. REMAINING UI-campaign drops: ui.cpp stat +button hover restructures, DRAW_UI_Inventory trade-Y hunks, Draw.cpp(UI, 20), QuestLog (20), Party (55), Help (110), SpellSel (7), Waypoint (12), Text (5), ListBox (3), CUnit (8), Engine.cpp (19), D2Client.cpp (6), GAME/Game.cpp remainder, MiniPanel (1) - the wide-UI layers for those screens are still retail. Field-test: single-panel wedges gone (left and right), floors/walls/shadows render to the screen edges, no_panel_shift=1 gives the unpanned world.

## 0h. Field round 12 (2026-12-13): no-panel-shift unit-draw call sites wrapped

Owner asked for 'no world panel shift'. The gate infra (PANELSHIFT_* + ini row) survived fork-side and Path.cpp/floor-pass arms were in, but the UNIT DRAW call sites were dropped: with no_panel_shift=1 the world stayed unpanned while sprites/COF layers/shadows/particles/overhead text/ground-item labels/automap kept the retail quarter-slide (drawn detached from the world). Wrapped 12 border getters at `789496f74`: Engine/Gfx.cpp x7 (DrawUnitStates, sDrawUnitComponents, DrawUnitShadow/Shadows, DrawUnitColoredShape/SelectionShape, DRAW_WORLD_Unit site), GfxUtil GetUnitCofDirectionOnScreen, Text.cpp x2 (monster/object hover), Automap DrawCellTree, ShowItems DrawAltItems x2. VanillaPlusCore.h include added per TU. NOTE: the worktree files list MORE raw border sites than the ref wraps (e.g. Gfx.cpp has 7 raw, ref wraps 7 - matched by function; Text.cpp raw at 2611/2765/6530/6595 of which ref wraps only the two hover fns) - matched per fork function, not blanket.

Field-test: no_panel_shift=1 - world static, sprites/text/items/automap anchored to it; =0 - retail slide.

## 0i. Field round 13 (2026-12-14): no-panel-shift confirmed; merc text + 60FPS landed

Owner: panel shift fixed. Two follow-ups at `0f583eebb`: (1) merc panel text = the hireling stat-label draw + hireling name draw were missing the site-6 Y ride (+VPRES_GetWideUiOffsetY after -gnPanelOffsetY); X was already right. (2) 60FPS = the unlock-fps subsystem (R142-R151): infra survived in VanillaPlusCore (gate/pacer/interp engine) + Options rows, ALL consumers dropped - ported: Game.cpp present pacer (60 Hz draw cadence on UNLOCKFPS_ShouldPresent, sim 25 Hz byte-exact, NoteClientTick snapshot BEFORE the draw per R143.2 sawtooth fix), D2GFX EndScene budget 5->1 ms under unlock_fps (local 2s-poll reader), interp consumers (top-down camera glide in Game.cpp, perspective warp-origin glide in View.cpp, Wall2 R150 player-sprite warp-input cancel + top-down sprite glide, SkillsBar R151 trail-anchor glide). Enable: [features] unlock_fps=1; unlock_fps_interp=1 default (motion smoothing). SkillsPal has no interp fork-side. D2GFX R142 reader = local, no D2Client imports across the renderer boundary. Field-test: merc panel text on the panel art at wide stops; unlock_fps=1 gives 60 presents/sec with smooth motion; off = retail 25 Hz byte-exact.

## 0j. Field round 14 (2026-12-14): no-panel-shift confirmed; auto-gold + quest panel landed

Owner: no-panel-shift works. Two follow-ups at `e862c0477`: (1) auto_gold dead - AUTO_GOLD_Tick survived in VanillaPlusCore but its per-frame call site was dropped; planted in ui.cpp's UI pass after the HelpMenu block close, OUTSIDE the AltShowItems gate (R47 lesson: a brace re-parent once made it only run under the help overlay - issue #10). (2) quest panel misaligned - QuestLog.cpp's 20 hunks: DrawQuest icon/title/description Y rides site-6 (7+2 sites); OnMouseDown wide margin + panel-relative Y with the site-6 term; OnMouseUp same. REMAINING wide-UI drops (same recipe): Party (55), Help (110), Waypoint (12), SpellSel (7), Text (5 non-panelshift), ListBox (3), CUnit (8), Engine.cpp (19), D2Client.cpp (6), MiniPanel (1), DRAW_UI_Inventory trade-Y, ui.cpp stat +button hover, Draw.cpp(UI) remainder. Field-test: auto_gold=1 walks over gold and picks it up (never walk-to-item), quest panel icons/text/tabs aligned, tab clicks and icon selection land right.

## 0k. Field round 15 (2026-12-14): shared stash re-planted; SP vs realm split

Owner took the stash. State at `0464c6e44`: VanillaPlusStash.cpp (2012
lines, the D2Game/PLAYER server-side stash) survived with only naming drift
already adapted; what dropped was the WIRING - re-planted: Inv.cpp
VPSHAREDUI_DrawTab after DrawGold(0) in the stash branch + VPSHAREDUI_HandleStashClick before the deposit reset; PlayerTrade.cpp ClickButton
intercept (SP server's button-id dispatcher) via VPSHARED_ShouldIntercept/
OnClickButton + VanillaPlusStash.h include. SP-vs-realm split (fork design,
unchanged): SP runs the D2Game server in-process, shared pool = local
<save-dir>/_d2vp_shared.sss via Fog GetAndCreateSavePath (portable_save
respected) - fully client-tree now; realms use the per-account file handled
by the realm server = the Pi's d2-opensource-server (SEPARATE repo,
~/workspace/d2-opensource-server, deploys via pi/up.sh) - the R246
item-order fix is applied there; its Pi save path (/tmp write, /save empty)
is the known OPEN item and is server-repo work, not this tree.
Field-test (SP): shared_stash=1, stash tab visible next to the gold row,
click flips to the shared page and back, deposited items/gold survive
character switch, .sss lands in the save dir (portable_save=1 -> next to
d2vp.ini). Realm test waits on the Pi server fix.

## 0l. Field round 15 addendum: hireling stat-value rows

Owner: gold pickup works, shared stash building, but hireling panel still misaligned. The leftover piece was sDrawHirelingStats' VALUE rows (name + labels were fixed in round 13): row Y lacked the site-6 term. Ported; the hireling equipment grid already rides the shifted coords from the InitializeiInventoryPages port (all 11 body slots verified). Next likely field targets from the remaining-drops list: Party (55), Waypoint (12), Help (110), SpellSel (7), Text (5), ListBox (3), trade-Y in DRAW_UI_Inventory, stat +button hover.

## 0m. shift_compare: the D2WinFont compare channel + draw call ported

Owner: shift_compare (`Shift Item Compare`, `[features] shift_compare=1`,
R125/R126) was half-recovered: the Inv.cpp trigger call after the
LoadItemDesc publish, the core hook (VanillaPlusCore.cpp
SHIFTCOMPARE_Active / SHIFTCOMPARE_ClickModifierDown / SHIFTCOMPARE_ResolveSlot
incl. the R126 same-kind arm pick / SHIFTCOMPARE_CompareForHover), the
Options row, the ini template entry and the VanillaPlusCore.h decls were
already present, but the D2WinFont side was the sync12 "mirror" stub (the
wrong-signature TEXT_CompareTooltipSetAttributes routed into the primary
channel and no compare draw existed). Ported from the ref (full working
source in D2VP-QoL-ref): the VP-BEGIN [shift-compare] block in
Source/D2Win/Src/D2WinFont.cpp (VPSHIFTCOMPARE_TooltipStrc channel,
gVpCompareTooltip, real TEXT_CompareTooltipSetAttributes with the ref
signature (nPrimaryX/nPrimaryY/nPrimaryColor/nPrimaryCenterFlag/nCompareColor),
DRAW_CompareTooltipUnderCursor), the wrong tail stub removed, the D2WinFont.h
decls corrected (compare signature + DRAW_CompareTooltipUnderCursor), and
the draw call placed in ui.cpp's UI pass right after DrawUnitNameUnderCursor
(and before DrawMonsterUnderCursorImmunites/DrawStoredTooltip), matching
the ref's Draw.cpp frame order (capture mid-frame in
SHIFTCOMPARE_CompareForHover; draw self-clears). Block and core-hook diffs
vs the ref are IDENTICAL after the rename table (sTextCalcTextWidth/Height,
D2gfx::D2GFX::GetScreenSize/DrawSolidRectEx, sDrawWideString,
UNISYS strlen/strcpy). Full build green.

## 0n. automap alvl (R148) + automap clock call sites (R147/R148) + gamble refresh (R237–R241)

Owner: "now do automap alvl and sess/sys time and gamble refresh". The
automap-clock core (VPCLOCK gate/ResetSession/Draw, statics, ini template,
Options row 13, page reflow to two columns of nine) and the shift_compare
work from §0m were already ported; this round closed the remaining call
sites and ported gamble refresh (R237–R241), all diffed against the ref
(D2VP-QoL-ref) with the rename table applied:

- **Automap alvl (R148)**: `DrawLevelName` (`Automap.cpp`) gains the
  area's effective level - a " (n)" tail via
  `LevelsGetMonLvlForDifficulty` (the same levels.txt MonLvl lookup the
  drop code uses). Always-on display QoL (no toggle/ini), suppressed
  where the table reads <= 0 (towns).
- **Automap clock (R147/R148)**: `VPCLOCK_Draw(&AUTOMAP_TextHeightOffset,
  SpellSel::WindowSizeX)` call site added in `AUTOMAP_Draw`'s font-1
  overlay stack (after the build-tag line, before the difficulty), and
  the session anchor `VPCLOCK_ResetSession()` added to `InitUI()`'s
  wholesale reset - with the ALTTOGGLE_Reset / VPSHAREDUI_ResetForNewGame
  blocks restored around it, matching the ref's InitializeUI order.
- **Gamble refresh (R237/R238/R239/R241)**, client side (Inv.cpp):
  `sSetNpcButtonRefresh` (slot 2: wStringId 0x102e, nActionType 1,
  nIconId 3, wCurrentSelection 0x12, nSelectedState 1), `INV_IsGambleRefreshNpc`
  (0x93/0xc7/0xfe/0x195/0x200/0x202), slot-2 set/clear in
  InitNpcButtonsByClass gated on `GAMBLEUI_FeatureActive() &&
  INV_IsGambleRefreshNpc(pNpcUnit->nClassId)`, a "Refresh" tooltip
  substitute for the 0x102e/0x12 pair in shop mode, and the
  HandleShopLeftClick 0x12 branch keyed on the NPC class (gamble
  vendors send `GAME::Msg::D2GSSendIntIntInt(0x38, 2, nRefreshNpcGuid,
  D2VP_GAMBLE_REFRESH_PARAM)` and clear the draw callbacks; repair
  NPCs keep the retail Repair All path).
- **Gamble refresh**, server side (SUNITNPC.cpp + .h): `GambleRefreshEnabled`
  (the same 2 s d2vp.ini poll), `GambleRefresh` (queue the carried
  items out via UNITFLAGEX_ITEMINIT + UpsertToUpdateList +
  EditItemDataD2ItemCmd(ITEMCMD_DELETE), SendProxyItemsToClient,
  RemovePlayerProxyInventory, CheckNpcInteraction; then re-queue the
  regenerated items via UNITFLAGEX_ISVENDORITEM + UpsertToUpdateList,
  SendProxyItemsToClient, FreeUpdatesFromInventory + clear the flag)
  and the UseMenu QUESTSTATE_Step0x02 dispatch (`nGuid ==
  D2VP_GAMBLE_REFRESH_PARAM`).
- **sunitproxy param order**: verified the worktree's
  SendProxyItemsToClient / GetPlayerProxyInventory already carry the
  corrected arg semantics (GetPlayerProxyInventory(pGame, pPlayer,
  pNpcUnit)); no Item.cpp/sunitproxy.cpp change needed.
- Full build green (D2Client incl. D2Game, D2Win, d2 — 0 errors).

## 0o. Field round 16: Save&Exit crash = the stale R113/R115 esc-menu guard; feature gates for the next zip

Owner field run (build from a zip taken before this round's automap/gamble
edits landed): no alvl/clock/gamble-refresh visible, and **Save&Exit
crashed** — d2boot.log `halt report: line=1381` (= 0x565) then a secondary
VEH garbage-exec dump on the exit path.

- **Root cause (EscMenu.cpp, pre-existing since the six-stop resolution
  work — NOT this round's regressions)**: `Shutdown()` →
  `FreeLoadedImages` still had the retail sub-image-count guard
  `> 0 && <= 4`, but the VP Resolution row mutates `nSubImageCount` to 6
  on the STATIC table at every boot (the R112/R115 runtime stop blanks
  attach in the init callback), so EVERY menu teardown halted at 0x565.
  The ref widened this exact guard in R113/R115; the sync12 merge kept
  the retail form. Also fixed the sibling load-walk guard
  (retail-fatal 0x4fe/0x501 → the ref's R61 clamp + walk-cap-4 +
  empty-path-keep-prior-DC6, the ref issue #19 "second game entry died
  in this loader" fix). Both ported; build green.
- **Feature gates (why "nothing appeared")**: `gamble_refresh` and
  `automap_clock` ship default OFF (ini template 0). Enable via the
  in-game Vanilla+ Options panel (rows **Automap Clock** / **Gamble
  Refresh**) or `[features]` in d2vp.ini. **alvl is always-on** but
  draws on the automap overlay (TAB) as "Blood Moor (3)".
- **Stale-zip check before building** (the zip carries uncommitted
  working-tree state; no push needed): in the EXTRACTED tree run
  `findstr /m "GambleRefresh" Source\D2Game\Unit\SUNITNPC.cpp`,
  `findstr /m "sSetNpcButtonRefresh" Source\D2Client\UI\Inv.cpp`,
  `findstr /m "VPCLOCK_Draw" Source\D2Client\UI\Automap.cpp`,
  `findstr /m "area-level" Source\D2Client\UI\Automap.cpp` — each must
  print its file name. A miss = the zip predates the edits; re-zip.

## 0p. mana burn (R106/R108) + palette_37 (R168): the last three gated sites ported

Owner: "gamble refresh field verified. alvl sess/sys timer restored. now
just mana burn fix and palette37". The already-present halves matched the
ref byte-for-byte (VanillaPlusCombat.{h,cpp} gate TU, PALSHIFT37_Active,
both ini template entries, both Options rows — Mana Burn Fix row 8 /
Palette 37 Tints row 17); the missing pieces were the three functional
call sites:

- **SUnitDmg.cpp** (`Source/D2Game/Unit/`): the [manaburn-fix]
  drain-roll shim (`sDamageRollDrainStatFixedPoint` — gate off routes to
  the retail elemental roll, gate on rolls the raw mana fixed-point
  stats through `sDamageRollPhysicalDamageRange`) plus the three drain
  call sites (life/mana/stam leech, hit flags 4/8/0x10), each with the
  retail-form comment. Include of `Source/D2Game/UNIT/VanillaPlusCombat.h`
  added. Adaptation: the worktree's physical-roll helper reorders the
  first two params (minPctBonus, pUnit, min, range, …) vs the ref
  (range, minPctBonus, pUnit, min, …) — the shim call passes the same
  values under the worktree order (zero pct bonuses, min = drain min,
  range = drain max).
- **PalShift.cpp** (`Source/D2Client/Game/`): the R168 roll alignment in
  `GenerateShiftDuration` — `PALSHIFT37_Active()` returns
  `% 0x1e + 8` (8..37, the full RandTransforms window) vs retail
  `+ 9` (9..38, one row past the table). VanillaPlusCore.h include added.
- **CUnit.cpp** (`Source/D2Client/Unit/`): the R168 create-time clamp —
  gate on `>= 0x26 → 2` (pure safety net; retail's `>= 0x1e` discarded
  live tint rows 30..37), gate off byte-retail. VanillaPlusCore.h
  include added.

Both features default OFF (`mana_burn_fix=0`, `palette_37=0` in the ini
template; the Options rows flip them in-game). Full build green (d2.exe
links; the gate TU's `MANABURN_FixActive` resolves).

## 0q. Field round 17: portal-click + fps + waypoint + zoom-ground, four drop-port batches

Owner field report: "with items toggle on, i cant click the portal to
tristam. waypoint panel still misaligned. fps is rather low, about 10.
camera zoom ... makes the npc's and player larger, but leaves the
rendered view/ground unchanged". All four were dropped merge hunks
(three parallel port batches; palette37 "randomness" is by design —
uniform 1/30 per champion tint, seeds re-roll per game):

- **Alt-toggle click-through** (CUnit.cpp + ShowItems.cpp): the
  `ALTTOGGLE_LabelClickThrough()` gate function existed but had ZERO
  consumers. Ported: the HitTestScreen UNIT_ITEM split
  (non-Run reject, then `UI_HOLDALT && !clickThrough` reject — latched
  toggle lets sprite clicks reach the world = the Tristram portal fix),
  the DrawAltItems label-selection spare (toggle mode + sprite-hit
  spares the item from color-by-quality), and the stale-selection
  revoke at the clear-selected tail (toggle mode clears only a
  non-hovered ground-item selection). CUnit.h include added.
- **unlock-fps consumers** (Message.cpp + Path.cpp — MISSED by the
  round-12/13 re-plant): the message-loop idle-sleep gate
  (`UNLOCKFPS_IdleSleepMs()` — without it the main loop throttled at the
  retail cadence = the ~10 fps) and the [R143.2] player-sprite interp
  rider in `DrawUpdateMouseWorldOffsets` (before the shake early-return).
- **Waypoint.cpp**: all 12 [resolution site-6] hunks (draw Y offsets +
  the mouse-down/up panel-relative hit-test inputs ride
  `VPRES_GetWideUiOffsetY()`).
- **Camera-zoom ground** (`Draw/dFloor.cpp` — root cause NOT renderer
  side): the renderer zoom blocks (D3D d3dSprite/d3dWall/d3dPerspective,
  Glide glSprite/Glide.cpp/glPerspective) were all INTACT from
  `e2bf188e2`; the dropped hunks were the client top-down floor/roof
  light-grid cell-scale sites (ortho roof-light-grid functions whose
  6x6 cell positions ARE DrawGroundTile's vertex positions) — ported
  4 hunks (factor read + cell scale, floor + roof mirrors) from ref
  GAME/Draw.cpp into the restructured dFloor.cpp.
- **Bonus (flagged by the zoom diff)**: the R240 null-`pTileLibraryEntry`
  guard ported into dFloor.cpp `DrawFloorTile` (acts 3/4 leave
  sTileCache all-zero → -act4/-act5 first-frame fault at the wide stops;
  skip the tile like the retail 640x480 path).
- Known-remaining CUnit.cpp ref hunks (NOT this round, flagged): [unit-free
  R153, issue #37] choke-point unlink and [issue #26/R92] wide-UI
  panel-half click gate in HitTestScreen.
- Full build green (d2.exe links).

## 0r. Field round 18: build tag (R139) + the BNET version gate (R190/R196/R197)

Owner: "D2VP Rxx is not reported on title screen/automap. Connecting to
Bnet reports 'incorrect version' (connecting to d2vp.vts-tech.org) — this
was solved by spoofing 1.14d". Both were dropped port pieces:

- **Build tag [R139]**: the title screen (MainMenus.cpp) and the automap
  version line (Automap.cpp DrawVersion) still printed the retail
  hardcode "v 1.14d"; both now read `D2VP_BUILD_TAG` ("D2VP-R245" from
  D2VP/d2_boot.h — d2_boot.h itself was already ported, it just had zero
  consumers). The title's retail " 71" internal-build append retired
  with the old text, per the ref.
- **CheckRevision bypass [R190/R196]** (the user's "spoofing 1.14d",
  made permanent): `PerformCheckRevision` (BnDownload.cpp) early-outs
  with the standard 1.14d versionid 0x00010064 / checksum 0 / empty
  exe-info statstring behind file-scope `s_bCheckRevisionBypass = TRUE`
  (retail chain intact behind FALSE) — the retail chain can never
  succeed for a fork exe (no Blizzard-signed CheckRevision DLL), and
  before the bypass it returned 0 so 0x51 AUTH_CHECK was never sent.
  The 0x51 patch-filename wait (net_sid.cpp SendAuthCheck) now skips
  under the bypass (needs no MPQ) with the 20 s bound kept for the
  retail chain. Plus [bn-versionfile-progress] (the "Checking Versions"
  progress sentinel also raises on -0x7fffffff, the version archive —
  required so the version stage clears on an MPQ-less server).
- **R197 riders**: key-state marks + NULL-key guards in the key-hash
  path (sPrepareCDKeyHash/HashCDKeyByType, BnSend.cpp/.h), the three
  key-decode D2BOOT marks (grid.cpp), and the [bn-authcheck-marks] step
  marks in SendAuthCheck — the region the bypass newly enables.
- Sweep result: the rest of the R190-R203 campaign is either already
  present in the worktree (R198 Sha1_Pump rewrite upstream-adopted,
  R196 handler-loop arith upstream-rewritten count-based, R236 frame
  group, R169 SRP global init, VERSIONINFO resource wired) or belongs
  to other campaigns still ledger-PENDING (BnSend connect infra
  R169-R179/R192-R195, MCP R200-R203 — NOT needed for closed-realm
  login which already field-worked). One cheap follow-up flagged:
  [bn-patchlist-clamp] (ref net_sid.cpp 1316-1323).
- Full build green (d2.exe links).

## 0s. Field round 19 (2026-12-14): CI on D2VP + the deferred glide-perf tail LANDED (f1/f2/f3/f5)

Owner: "R245 released; the CI job fails referencing the non-existent Redivivus folder; FPS is not quite 60 but above 25." Two work fronts:

- **CI**: the workflows were upstream-era and referenced infrastructure this fork deleted or renamed. `build.yml`: deleted the `lint-literal-sizes` job (asm_matching/lint gone with the R245 cleanup), dropped the `Redivivus/tools/check-build.sh` step + the module-gate report steps from `mingw-i686` (the script and its report files no longer exist; the in-tree cmake build + exe/map artifacts remain — configure verified locally), fixed `Redivivus/Server/` → `D2VP/Server/` in the d2host job and dropped the dead `docs/server-api.md` copy. `linux.yml`: `'Redivivus/**'` triggers → `'D2VP/**'`, syms/include paths → D2VP/, artifact/dir renamed `d2vp-linux-<arch>`, dead server-api.md copy dropped. DELETED `oracle.yml`, `oracle-windows.yml`, `vc8.yml` (asm_matching/msvc8 audit infra removed from the tree - these can never pass again) and `progress.yml` (progress/report.json gone). `PULL_REQUEST_TEMPLATE.md` rewritten without the oracle/Ghidra/redivivus.app machinery. macos/msvc jobs kept (their presets/options/targets all still exist). **Never restore a Redivivus folder - the tree is D2VP.**
- **Linux include case bug (found BY the full build, fixes the CI job too)**: `SUnitDmg.cpp` / `VanillaPlusCombat.cpp` included `Source/D2Game/UNIT/VanillaPlusCombat.h` and `PlayerTrade.cpp` / `VanillaPlusStash.cpp` included `Source/D2Game/PLAYER/VanillaPlusStash.h` - the files live at `Unit/` and `Player/`. Windows (owner MSYS2) is case-insensitive so R245 built; every Linux compile (CI mingw-i686, local cross) failed. Four one-line case fixes; a tree-wide sweep then verified ALL quoted `Source/`+`D2VP/`+`3rdparty/` includes resolve case-sensitively (no other mismatches).
- **glide-perf f1/f2/f3/f5 ported** (the §6.2 deferred tail, all from ref `Source/D2Glide/Renderer/Glide.cpp` onto the worktree's same-path remainder TU):
  - **f2 batched light map** (`DrawLightMap`): retail issues per cell one `grConstantColorValue` + 8 `grDrawPoint` = 20,736 wrapper calls/frame - the single largest Glide call source (D3D's DrawLight is an empty stub and never pays this). Now the 18,432-point vertex array builds once (static, offsets from the same tables `sDrawLightRadialPoints` uses) and per frame only `dwColor` is refreshed (identical packed-color math) and ONE `grDrawVertexArrayContiguous(0=GR_POINTS, 18432, ..., 0x1c)` submits. Uses the cached `SetColorCombine(2)` (= raw `grColorCombine(1,0,1,2,0)` FUNCTION_LOCAL/ITERATED, and keeps `gnGlideColorCombineMode` truthful). **A/B GATE: assumes Glide3xVK honours per-vertex dwColor for GR_POINTS - if the light map renders single-color or vanishes on the field build, that wrapper forces constant color for points; revert f2 or batch per distinct color.**
  - **f5 uniform-light floor collapse** (`DrawGroundTile` tail): when the 36-vertex fill produces identical dwColor, every one of the 50 grid triangles interpolates the same constant, so the retail 4-corner mode-5 fan (v0/v5/v35/v30 - same corners/state as the bLowQuality branch) covers the same diamond for 2 triangles instead of 50; tiles near light pools keep the full grid.
  - **f1 merged ground strip**: `gapGlideGroundStripVertexPtrsMerged[0x44]` built lazily from the 60-pointer table - five 12-pointer TRIANGLE_STRIP groups joined by 2-pointer degenerate bridges (dup of prev group's last + next group's first; a single dup would weld a cross-seam triangle) - submitted as TWO pointer-array legs 0x28 + 0x1c because the wrapper's `g3x_frame_draw_pointers` clamps count at 64. Two calls per tile instead of five.
  - **f3 merged wall/shadow strip**: `gapGlideStripVertexPtrsMerged[0x16]` (A's 10 pointers + 2-pointer bridge + B's 10) replaces the back-to-back `grDrawVertexArray(4,10,A)+(4,10,B)` pairs at BOTH perspective subtile sites (DrawShadowTilePerspective + the wall perspective path) via `sDrawMergedPerspectiveStrip()` - one call per subtile instead of two. The historical "world went black" was a CONTIGUOUS mode-4 build: the wrapper's `grDrawVertexArrayContiguous` rasterizes ONLY mode-5 fans; the pointer-array `grDrawVertexArray` is the rasterized export for strips - this port uses the pointer-array form, so that mechanism does not apply.
- **FPS diagnosis**: the unlock-fps pipeline is intact in the worktree (Game.cpp present pacer + NoteClientTick-before-draw, Message.cpp sleep-to-deadline idle gate, D2GFX EndScene budget 1ms under the gate - a self-contained 2s-poll ini reader, no UNLOCKFPS_ imports). The pacer can only LIMIT, never lift: steady-state fps = min(62.5, 1000/frame-time). Above-25-but-below-60 therefore = frame capacity on the owner's box/resolution, which is exactly what f1/f2/f3/f5 attack (light map + ground + wall/shadow are the per-frame bulk). The d2boot.log telemetry already in the tree names it: `unlock-fps: presents %u in %u ms (~%u/s), client ticks %u (~%u/s)` - read presents/s per 5 s window. If still < 60 after this round ON GLIDE, the next suspects are the wrapper-side present path and (D3D users) a D3D frame-budget follow-up - these four hunks are Glide-only.
- **CI trim (owner directive, round 19 follow-up)**: the first push still failed - the CMake build system itself carried functional `Redivivus/` paths (`cmake/server-library.cmake:23 D2_SERVER_LIB_DIR` = the exact `file(STRINGS .../redivivus_server.syms)` configure error the owner hit; plus `linux-modern.cmake`/`mac-modern.cmake` x64 media sources and comment refs) - all fixed to `D2VP/` (lowercase `redivivus/` include-dir names are real on-disk names and stay). The server configure then passes and the x64 server build surfaced a PRE-EXISTING x64-only break (`D2VP/d2_hangwatch.cpp` is 32-bit-only: `ctx.Eip/Ebp/Esp`, `unsigned long` addresses, map resolve at 0x400000 - the i686 diagnostic was never field-proven at 64-bit). Owner verdict: "all of the linux, mac and msvc jobs are failing, only mingw-i686 passes. remove the failing jobs" - so CI is now ONE job: `build.yml` = mingw-i686 only (the release build). DELETED: `linux.yml` (whole workflow), and from build.yml the `mingw-x86_64-d2host` / `macos-arm64` / `msvc` jobs. The cmake path fixes stay committed (truthful paths regardless). If the x64 tree is ever wanted again: hangwatch needs an `_WIN64` stub-or-port, and the linux/mac jobs need the full upstream-port QA - not D2VP scope.
- Full build green: 28 targets incl. D2Glide + d2.exe link (pei-i386), 0 errors.

Field-test this round: Glide world render unchanged (walls/shadows/floors, esp. around light pools and dark corridors for f5), light map looks per-vertex lit not single-color (f2 A/B gate), fps on the same scene/resolution vs the R245 build, and the CI run on the next push.

## 0t. Field round 19b (2026-12-14): the 45-fps diagnosis + presents unlocked under unlock_fps + draw-cost telemetry

Owner field: "current source, Glide, 45 FPS, better than 25, but not quite 60. D3D could use some FPS work too." Diagnosis + fix, all landed (build green, d2.exe relinked, round bumped to R246 in `D2VP/d2_boot.h`):

- **Diagnosis**: the f-campaign cut the frame time to near one vblank (16.7 ms), but the present is VSYNC-LOCKED: `bVSync` defaults 1, is set unconditionally at boot (`D2GFX.cpp:297 EnableVSync`-only, no disable path, no ini row), and BOTH renderers honor it (Glide `glCore.cpp EndScene2` -> `grBufferSwap(bVSync)`; D3D `Direct3D.cpp EndScene2` + the four d3dCore Flip sites -> `Flip(vsync ? 1 : 9)`). With the frame time near one vblank, every present jitterily makes/misses: alternating 16.7/33.3 ms periods average to ~45 fps - the classic vblank-edge beat, present on the fork ref too (it never solved vsync; at the retail 25 Hz draw cadence nobody could see it). Not frame capacity: that would read ~60-capable headroom, and 45 is precisely the beat average.
- **Fix [R246]**: under `[features] unlock_fps` the presents go UNLOCKED - the pacer owns the cadence, a vsync'd swap fighting its 16 ms grid is self-contradictory. Shared gate `D2VP_PresentUnlocked()` (d2_boot.cpp, 2 s-poll `[features] unlock_fps` ini read, the R142 budget-reader shape; `d2_boot.h` decl so Glide + Direct3D need no per-TU reader copies; `[R161 SEC-03]` bounded-append discipline). Gated sites: `glCore.cpp EndScene2` (`grBufferSwap(bVSync && !unlocked)`), `Direct3D.cpp EndScene2` (the per-frame D3D present), and d3dCore's ClearAndFlip / RendererCreateWindow / PlayCutScene / ResizeWindow flips (`bVSync && !D2VP_PresentUnlocked() ? 1 : 9`). Gate off = retail vsync byte-exact. D3D gets the same fix as Glide in the same commit - there is no separate D3D perf work needed for THIS symptom; if the draw itself is slow on D3D after this, the telemetry below will say so.
- **Draw-cost telemetry [R246]**: `UNLOCKFPS_NotePresent(unsigned long dwFrameCostMs)` - Game.cpp times `CurrentDrawFunction` per paced frame (GetTickCount, 1 ms granularity under the pacer's timeBeginPeriod), the 5 s stats mark now reads `... draw avg %u ms`. Field read: presents ~60/s + draw avg well under 16 = healthy; presents ~45/s + draw avg ~16-17 = still vblank-edge (should be gone with the unlock); presents ~45/s + draw avg ~22 = frame capacity, next round attacks more draw cost.
- Gate-off behavior unchanged everywhere (retail 25 Hz, vsync'd Flip, byte-exact); unlock_fps_interp untouched (its alpha clock is pacer-independent).

Field-test: unlock_fps=1 on BOTH renderers - expect a flat ~60 (or the true capacity number), no beat; check d2boot.log for the new `draw avg` figure; tearing under unlock_fps is expected/acceptable (uncapped presents); vsync stays on with the gate off.

## 1. Topology and gates

- **Branch** `sync12/upstream-100`, HEAD = rev-195 handoff on `56586d757`; **verified green**: 28 targets (incl. `D2Direct3D`, `D2Glide`, `d2`), 0 errors (Linux i686-w64-mingw32 cross build in `/tmp/build-sync12` — `/tmp` VOLATILE, rebuild command in §5).
- `main` = untouched fork tip `d4327058` (the R244 state, on GitHub). `upstream` remote = `jaenster/redivivus` (`upstream/main d645118fd` = 100.00%, 14887 functions).
- **Reference clone** `/home/vtstech/workspace/D2VP-QoL-ref` = `d4327058` = THE COMPLETE WORKING FORK SOURCE (fork layout: D3D/Glide renderer monoliths at `Source/<Mod>/Renderer/`, no `Src/` subdirs; glide gl* cache files at `Source/D2Glide/` top level).
- Build self-ID `Vanilla+0.0.9-R245` (`D2VP/d2_boot.h`). Owner build: zip the Linux repo → extract over `F:\Coding\Code\C++\D2VP-QoL` → `tools/build-local-win11.ps1` (MSYS2 MINGW32 gcc 16.2).
- Owner: "You dont need to build. I can build." — agent runs per-TU `-fsyntax-only` gates + full local builds only for link verification.

## 2. Field status (rounds 1-8)

| Feature | Status |
| --- | --- |
| d2vp.ini auto-generation | **WORKING** |
| -nointro | **WORKING** |
| Vanilla+ Options panel | **WORKING** |
| transparent_hud | **WORKING** (log line confirmed round 7) |
| persistent globes | **WORKING** |
| Glide renderer + Shader Overlay | **WORKING — field-confirmed round 8** (owner: "glide/overlay/shaders are working"; the -3dfx path + Glide3xVK shader stack survived the sync on the owner build) |
| item ilvl | **RESTORED round 7** (Inv.cpp hook re-plant) |
| Show Items Toggle (alt_toggle) | **RESTORED round 7** (keydown/click hooks re-planted) |
| camera_zoom | **RESTORED round 7 + log-confirmed on D3D** (owner log: factor steps 1.25/1.50/1.00 on renderer=6; the per-frame publish + cursor inverse + render blocks all live) |
| Resolution slider (6 stops) | **clamp removed round 7b (`31732ef1f`) — owner building that change now** |
| portable_save | **PORTED** (Fog block on upstream's SFile, 100% types) — awaiting field |
| 720p+ rendering | render side IN (`e2bf188e2`+`56586d757`); owner field test pending alongside the slider fix |
| Alt+F4 | **REVERTED per owner** ("forget alt f4" — PostQuitMessage impl crashed the game; a working impl needs the game's graceful-exit path, research "Exit Diablo II" menu flow first) |
| gamble refresh / stash client / shift-compare UI / font fix / BNet path | gamble refresh PORTED this round (R237–R241: Inv.cpp Refresh button/predicate/click branch + tooltip, SUNITNPC.cpp GambleRefresh + dispatch, gate halves already in); stash client / shift-compare UI / font fix / BNet path still need field |

## 3. READ FIRST — the three corrected narratives

1. **Nothing was ever lost or "Windows-tree-only".** The fork's COMPLETE working source is committed at `d4327058` (= `origin/main` = the ref clone). Recovery = three-way per fork-touched file: base = `a633e56a` (sync-11), theirs = ref/`d4327058`, ours = worktree, via `git merge-file -p --diff3` (base marker is 7 pipes).
2. **Always verify fork paths with `git ls-tree d4327058 -- <dir>` before declaring a file absent** (fork layout lacks upstream's `Src/` subdirs).
3. **NEW (rev 194): wholesale renderer adoption is WRONG for both renderers — the upstream split is the better base.** Upstream split the fork's D3D/Glide monoliths into per-TU files (`Src/d3dCore.cpp`+8, `Src/glCore.cpp`+10, remainder TUs) and its split TUs carry NEWER 100%-gen content the fork monolith lacks (Bink frame drawing, DrawWallTileWithPerspective, perspective LUT builders, debug-font gen, paletted quads). Attempt: adopted the ref D3D trio wholesale → gated clean alone but broke all 8 sibling D3D TUs at build (94 header redefinitions, 112 not-declared) and d2.exe only "linked" because D2Direct3D.dll is LoadLibrary'd, not imported. Reverted; the fork content ports as hunks onto the split instead (done, `e2bf188e2`). Normalized function-coverage check that decided it: fork monolith 115 fns ≈ split (only 2 trivial callbacks differ), split has ~30 fns the monolith lacks.

## 4. What landed in `e2bf188e2` (17 files, +1146/-59)

- **D3D ladder R110-R115** (`Src/d3dCore.cpp`): mode table `GetWindowSizeByResolutionMode` (0=640x480 … 3=1344x700, 4=1280x720, 5=1366x768, 6=1920x1080), persp=1 for modes 0/2/3/4/5/6 (upstream's switch has no skip path — the fork's goto black-screen trap can't occur), hosted-stop negotiation (`VPRES3D_IsDisplayModeListed` EnumDisplaySettingsA probe → host 1366x768/1360x768, `VPRES3D_PresentHostedFrame` stretch-Blt present, `SetPresentationStretch` arm in InitDevice + clear in ReleaseDevice), hosted guards on all three present sites (ClearAndFlip, CreateWindow, ResizeWindow).
- **Glide ladder** (`Src/glCore.cpp` sInitWindow): mode table with grSstWinOpen enum 16=1280x720, 17=1344x700, 18=1366x768, 19=1920x1080 (owner round 8: **Glide3xVK is unchanged and already handled every stop with the fork's ladder — no wrapper-side work is expected**; older-wrapper soft-fail notes below are historical), persp cases 0/2/3/4/5/6.
- **camera-zoom R155/R156 render application, both renderers**: `RENDERER_D3D_/RENDERER_GLIDE_VPZoomFactor/VPZoomScalePoint` TU-private statics (one copy per TU with zoom sites — D3D: d3dPerspective, d3dSprite, d3dWall; Glide: glPerspective, glSprite, Glide.cpp remainder), quad blocks (DrawShadowQuad/DrawPalettedQuad/sDrawShadowQuad/sDrawPalettedQuad), subtile blocks (BuildShadowTileVertices/BuildWallTileVerticesNoPerspective/DrawShadowTileSimple/sDrawWallTileSimple), funnel blocks (AdjustPerspectivePosition W/2,H/2-0x20; PerspectiveScalePosition W/2,H/2-0x10 both branches).
- **issue #26 wide-UI R92/R93/R94**: D3D CalcViewportRect persp branch + BuildShadowTileVertices + BuildWallTileVerticesNoPerspective (RECT guards); Glide sCalcScreenBounds (upstream funneled the bounds there — one place covers all tile paths) + DrawShadowTileSimple's own RECT; R98 subtile probe in the D3D flat wall builder (the R98 widening itself is already upstream-faithful — typed indexing).
- **Cache correctness**: glide fix 2 (stale node-index validation: `pSlotNode->pHashTable != pCellNode || nHashIndex != nMode` → drop slot) + fix 3 (class-range guard) on upstream's typed spellings; D3D fix 21 (same class guard in UploadTextureToCache); fix 15 (clamped contrast weight in glCore SetGamma); fix 27 (D3D transpose-palette family flush: `FlushTransposedTextureNodes` + `ComputeLutFamilyStamp` in d3dSprite, `g_Palette32Bit` un-static'd + extern'd in Direct3D.data.h, `VP_GetTransposeBase` re-planted in D2WinPalette).
- **glide-perf f4**: cached dither/chromakey setters (`GlideSetDitherModeCached`/`GlideSetChromakeyModeCached`, sentinel -1), planted per-TU (glSprite: 7 dither sites; Glide.cpp/glCore/glEngine: 12 chromakey sites).
- **Support**: `d2_crt_support.cpp` took the ref's newer form (CRT_ReturnValue = ATL AtlThrow semantics throwing `ATL::CAtlException{HRESULT}`, x87 `CRT_CICos/CISin/CILog/CILog10/CIPow`, `CRT_Floor` asm-label trick, MSVC alternatename path) with the worktree's MSVC-x64 `_except_handler4` stub kept as an `#elif defined(_M_X64)` branch (worktree ATL::CAtlException in d2_platform.h reused — no local redefinition); `CRT_ReturnValue` declared in d2_platform.h; D2GFX `SetPresentationStretch`/`GetPresentationStretch` planted (TU-statics + header decls, fork D2GFX.cpp:636 form).

## 5. Commands and hazards (all field-proven)

- Fresh verify: `cmake -S . -B /tmp/build-sync12 -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-i686.cmake && cmake --build /tmp/build-sync12 -j8 -- -k` (`/tmp` volatile — recreate freely).
- Per-TU gate template: `i686-w64-mingw32-g++ -fsyntax-only -w -std=c++17 -fms-extensions -fwrapv -DD2_MODULE_LIBRARIES -DD2_MODULE_<M> -DD2_SEES_* -DD2_OS_WIN=1 -DD2_ARCH_X86=1 -DD2_TARGET_CLIENT=1 -I. -I Source/D2Headers -include Source/D2Headers/d2_platform.h -include D2VP/d2_hand.h <file>` (SEES lists in `Source/modules.cmake`, e.g. D2Direct3D: `Fog Storm D2gfx D2Sound D2Hell D2CMP D2Direct3D D2Headers D2VP`).
- **Include resolver** `/tmp/resolve-includes.sh` (recreate from §4.1 of rev 193 if gone: MOVES map + basename-unique fallback, iterate to fixpoint — ref include paths `Source/D2CMP/SRC/`→`Src/`, `Source/D2Client/GAME/`→`Game/`, `3rdparty/Storm/Source/`→`Source/Storm/Source/`, `Source/D2Direct3D/d3d`→`Src/d3d`, `Source/D2Glide/gl`→`Src/gl` top-level files, `OOGUtilities.h`→`D2Multi.h` for D2SmackerContextStrc; fork's own `Source/Fog/Source/` DOES exist).
- **Ref-name → worktree-name rename classes** (proven sed table in `git show e2bf188e2`): `LOGFILE_WriteStringToFile`→`LogFileWriteStringToFile` (extern "C" — d3dCore needed `Fog::Src::LogManager::` + include), `ERROR_UnrecoverableInternalError_Halt`→`UnrecoverableInternalErrorHalt`, `D3D{FLOOR,SUBTILE,TEXCACHE}_{Free,Initialize,InvalidateByIndex,EnsureAvailableNode}`→`{Free,Init,InvalidateByIndex,EnsureAvailableNode}`, `RENDERER_D3D_InitializeTextureCachePool`→`RendererInitTextureCachePool`, `D3D_RenderSubtileToTexture`→`DrawSubtileToTexture`, `SPRITECACHE_{AllocEntry,GetOrLoadSprite}`→`{AllocEntry,GetOrLoadSprite}`, `GFX_SetSpriteCacheMaxSize(X)`→`GfxSetSpriteCacheFreeCallback((pfnLruFreeEntry)(uintptr_t)X)` (semantically the callback setter; typedef pfnLruFreeEntry is GLOBAL scope in CelCmp.h, not D2CMP::SRC), `D2GFX_{Get,Set}CameraZoom*/GetPresentationStretch`→unprefixed, `D2GfxRendereInitFunctionsStrc` stays A GLOBAL (D2GfxHelperStrc*) — do NOT rename it to the type name (collides).
- Fork statics that upstream made TU-private need **one copy per TU with call sites** (zoom helpers, f4 setters) — namespace them identically, they're static.
- `goto fail` TU shapes: keep new local declarations in an inner `{ }` scope or above all gotos (C++ forbids crossing initializations).
- When a python replace includes a declaration line in `old`, CARRY IT INTO `new` (dropped `pModeCache` decl once — caught by gate).
- After planting a helper, grep-swap carefully: the helper's own body contains the raw call — repair self-calls (bit once with f4; gate catches it, `GlideSetDitherModeCached(nMode)` recursing).
- **After any `git checkout upstream/main -- <file>`**: re-run the `Redivivus/`→`D2VP/` include sed.
- diff3 base marker is 7 pipes; error logs use UNICODE quotes; never version-gate on `__MINGW64_VERSION_MAJOR`; UI-flag structs live in BOTH D2Client.globals.h and globals.h; stray old-case dirs (`Monster/AI`, `PLAYER`, …) delete on sight but `D2Game/Monsters`/`D2Common/Monsters` are LEGIT.
- Owner registry unbrick: `HKCU\Software\Blizzard Entertainment\Diablo II\Resolution` → 2 or delete.

## 6. Remaining work, in order

1. **Owner field QA (next round)**: 720p/1366x768/1080p stops on D3D AND Glide, camera_zoom slider in-game (both renderers), hosted-stop stretch ("center and stretch it") on a 1344x700-less driver, fix-27 text under palette loads. Owner builds via `tools/build-local-win11.ps1`.
2. **Deferred renderer tail — f1/f2/f3/f5 LANDED round 19 (§0s, awaiting field)**; what remains of this tail is diagnostics only: glide upload-halt dump (fork Glide.cpp ~sUploadTextureToCache), PlayerSmacker shadow-diag accessor (fork Glide.cpp:4805 → glSmack.cpp). f2 carries the A/B gate: if the light map renders single-color/vanishes on Glide3xVK, the wrapper forces constant color for GR_POINTS — revert f2 or batch per distinct color.
3. **The ~702-conflict campaign** (fork hunks colliding with upstream rewrites, module by module, same 3-way discipline) + the ~219 unmapped-path tail.
4. `tools/sync12_ledger.py` VP-block ledger — SUBSUMED by the 3-way for processed files; walk the remainder only where conflicts show VP blocks.
5. Phase 3: fork-vs-port diff sweep until zero unexplained deltas. Phase 4: owner field QA → merge to main → push.

## 7. First moves for the next session

1. Read this file; `git log --oneline -3` = handoff rev 194 + `e2bf188e2` + `cf27094fe`; ref clone exists at §1 path.
2. Chase the owner's field results from (1). If 720p works on both renderers and camera_zoom scales correctly: §6.2 deferred tail, then §6.3.
3. If D3D wide stops misbehave: d2boot.log `[vanilla-plus vpres]` lines name the path taken (hosted vs exclusive).
