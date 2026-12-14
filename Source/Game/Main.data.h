/**
 * Data defined in Game/Main.cpp that other translation units name.
 * Binary: Game.exe
 */

#pragma once
#if defined(D2_MODULE_LIBRARIES) && defined(D2_MODULE_STRICT) && !defined(D2_GATE_FROM_ROOT) && !defined(D2_SEES_Game)
#error "Game header included by a module that may not use Game (original DLL import graph; see module-gates.tsv)"
#endif

#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"
#include "Source/D2CMP/Draw.h"
#include "Source/D2CMP/Src/Codec.h"
#include "Source/D2CMP/Src/LRUCache.h"
#include "Source/D2Client/ClientModeInGame.h"
#include "Source/D2Client/Engine/Cursor.h"
#include "Source/D2Client/D2BNetGatewayAccessStr.h"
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
#include "Source/D2Hell/D2Hell.h"
#include "Source/D2Lang/D2Lang.h"
#include "Source/D2Lang/StrTable/strtable.h"
#include "Source/D2Launch/Src/MainMenus.h"
#include "Source/D2Multi/OOGUtilities.h"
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
#include "Source/Game/Main.h"

// Forward declarations
struct D2IniConfigStrc;
struct D2IniConfigValuesStrc;
typedef int32_t (__fastcall *fnAppModeRun)(D2IniConfigStrc * pD2IniConfig);

namespace Game::Main {
extern D2IniConfigValuesStrc D2IniConfigValues[58];
// lpServiceStatus parameter of SetServiceStatus
#if defined(_WIN32)
extern _SERVICE_STATUS gServiceStatus;
#endif
extern fnAppModeRun * CurrentApplication;
extern eD2ApplicationMode geModState;
#if defined(_WIN32)
extern SERVICE_STATUS_HANDLE ghServiceCtrlHandler;
#endif
extern HINSTANCE WinMain_hInstance;
extern uint32_t gnServiceRunning;
} // namespace Game::Main
