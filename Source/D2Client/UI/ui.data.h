/**
 * Data defined in D2Client/UI/ui.cpp that other translation units name.
 * Binary: Game.exe
 */

#pragma once
#if defined(D2_MODULE_LIBRARIES) && defined(D2_MODULE_STRICT) && !defined(D2_GATE_FROM_ROOT) && !defined(D2_SEES_D2Client)
#error "D2Client header included by a module that may not use D2Client (original DLL import graph; see module-gates.tsv)"
#endif

#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"
#include "Source/Bnclient/BnSend.h"
#include "Source/Bnclient/SRP/SRP.h"
#include "Source/Bnclient/net_sid.h"
#include "Source/D2CMP/Draw.h"
#include "Source/D2CMP/Src/Codec.h"
#include "Source/D2CMP/Src/LRUCache.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2BNetGatewayAccessStr.h"
#include "Source/D2Client/D2Client.globals.h"
#include "Source/D2Client/D2GSPacketSrv0x2A.h"
#include "Source/D2Client/D2GfxMemoryStrc.h"
#include "Source/D2Client/D2GfxSettingsStrc.h"
#include "Source/D2Client/D2IniConfigStrc.h"
#include "Source/D2Client/Draw/dLightMap.h"
#include "Source/D2Client/Game/Env.h" // [VP sync12] Weather refiled here
#include "Source/D2Client/Engine/Gfx.h"
#include "Source/D2Client/Game/Draw.h"
#include "Source/D2Client/Game/Game.h"
#include "Source/D2Client/Game/Record.h"
#include "Source/D2Client/Game/SCmd.h"
#include "Source/D2Client/Game/Sound.h"
#include "Source/D2Client/Sound/Sound.h"
#include "Source/D2Client/UI/Automap.h"
#include "Source/D2Client/UI/Chat.h"
#include "Source/D2Client/UI/CmdTbl.h"
#include "Source/D2Client/UI/EscMenu.h"
#include "Source/D2Client/UI/Inv.h"
#include "Source/D2Client/UI/Path.h"
#include "Source/D2Client/UI/QuestLog.h"
#include "Source/D2Client/UI/ShowItems.h"
#include "Source/D2Client/UI/SkillDesc.h"
#include "Source/D2Client/UI/SpellSel.h"
#include "Source/D2Client/UI/Text.h"
#include "Source/D2Client/UI/UseItem.h"
#include "Source/D2Client/UI/Waypoint.h"
#include "Source/D2Client/UI/npcmenu.h"
#include "Source/D2Client/UI/npcmenu/Merc.h"
#include "Source/D2Client/UI/ui.h"
#include "Source/D2Client/Unit/Item.h"
#include "Source/D2Client/Unit/Missile.h"
#include "Source/D2Client/Unit/Monster.h"
#include "Source/D2Client/Unit/Object.h"
#include "Source/D2Client/Unit/Player.h"
#include "Source/D2Client/Unit/PlrSkills.h"
#include "Source/D2Client/Unit/UnitSnd.h"
#include "Source/D2Client/Warden/WardenClient.h"
#include "Source/D2Common/Composit/Composit.h"
#include "Source/D2Common/D2SeedStrc.h"
#include "Source/D2Common/DataTbls/ItemTbls.h"
#include "Source/D2Common/DataTbls/MonsterTbls.h"
#include "Source/D2Common/Dungeon/Dungeon.h"
#include "Source/D2Common/Drlg/D2DrlgLevelDataList.h"
#include "Source/D2Common/Drlg/D2DrlgReplaceRoomStrc.h"
#include "Source/D2Common/Drlg/Drlg.h"
#include "Source/D2Common/Drlg/OutSiege.h"
#include "Source/D2Common/Inventory/Inventory.h"
#include "Source/D2Common/Items/ItemMods.h"
#include "Source/D2Common/Items/Items.h"
#include "Source/D2Common/Logging/ProfCore.h"
#include "Source/D2Common/Merc.h"
#include "Source/D2Common/Skills/Skills.h"
#include "Source/D2Common/Unit.h"
#include "Source/D2Game/D2QuestDataStrc.h"
#include "Source/D2Game/Game/Arena.h"
#include "Source/D2Game/Game/Task.h"
#include "Source/D2Game/Monster/Ai/AI.h"
#include "Source/D2Game/Monster/Ai/Baal.h"
#include "Source/D2Game/Monster/MonsterMode.h"
#include "Source/D2Game/Objects/Objects.h"
#include "Source/D2Game/Player/PlayerMsg.h"
#include "Source/D2Game/Quests/QUESTS.h"
#include "Source/D2Game/Skills/Items.h"
#include "Source/D2Game/Skills/SkillAss.h"
#include "Source/D2Game/Unit/SUnitDmg.h"
#include "Source/D2Game/Unit/sunitproxy.h"
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Lang/StrTable/strtable.h"
#include "Source/D2Win/D2WinAnimImage.h"
#include "Source/D2Win/Src/D2Comp.h"
#include "Source/D2Win/Src/D2WinFont.h"
#include "Source/D2gfx/Src/D2GFX.h"
#include "Source/Fog/D2MemoryManagerStrc.h"
#include "Source/Fog/D2PoolManagerStrc.h"
#include "Source/Fog/D2QServerStrc.h"
#include "Source/Fog/Memory.h"
#include "Source/Fog/Save.h"
#include "Source/Fog/Source/SFile.h"
#include "Source/Fog/Source/SSComp.h"
#include "Source/Fog/Src/LogManager.h"
#include "Source/Storm/3rdparty/zlib/deflate.h"
#include "Source/Storm/H/stpl.h"
#include "Source/Storm/Source/SCMD.h"
#include "Source/Storm/Source/SComp.h"
#include "Source/Storm/Source/SErr.h"
#include "Source/Storm/Source/SMem.h"
#include "Source/Storm/Storm.h"
#include "Source/D2Headers/d2_platform.h"
#include "Source/D2Client/UI/ui.h"

// Forward declarations
struct D2ConfigControlDescStrc;
struct D2UIFlagInitStrc;
struct D2UIMouseMsgStrc;
struct DC6;
typedef void (__stdcall *fnD2InitUIFlagFunction)(D2UIMouseMsgStrc * param_1);

extern D2UIFlagInitStrc g_UIFlagInitDrawUnknown[2];
extern D2UIFlagInitStrc gsUIDrawFlagInit0[5];
extern D2UIFlagInitStrc gsUIDrawFlagInit1[2];
extern D2UIFlagInitStrc gaUIFlagInitNpcShopHandlers[8];
extern D2UIFlagInitStrc gUIFlagDrawGoldInit[7];
extern D2UIFlagInitStrc gUIFlagDrawInventoryInit[13];
extern int gnUIFlagCount;
extern D2UIFlagInitStrc gUIFlagDrawInfoInit[8];
extern D2UIFlagInitStrc gaUIFlagInitCubeHandlers[7];
extern D2UIFlagInitStrc g_UIFlagInitDrawPanel1[2];
extern D2UIFlagDescStrc gaUIFlagDescs[38];
extern D2UIFlagDescStrc * gUIFlagDismissModeTable[39]; // VP: vanilla-plus 38 -> 39, entry 38 aliases UI_CONFIG's row (identical dismiss semantics)
extern D2ConfigControlDescStrc gaConfigControlBindings[51];
extern DC6 * DC6_EnteredAreaName;
extern DC6 * pDC6_Frame;
extern uint32_t gnLastOpenPanelId;
extern DC6 * gpUiCursorFocus16DC6;
extern DC6 * pUi_Panel_buysellbtn;
extern DC6 * gpLoadingScreenDC6;
extern uint16_t gU16ImmunityStringBuffer1[256];
extern DC6 * gpUIStatLevelUpPanelImages;
extern DC6 * gpUIStatLevelUpButtonImages;

namespace D2Client::UI::ui {
extern DC6 * gpDC6CursorIcon;
} // namespace D2Client::UI::ui
