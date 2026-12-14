/**
 * Data defined in D2Game/PLAYER/PlayerMsg.cpp that other translation units name.
 * Binary: Game.exe
 */

#pragma once
#if defined(D2_MODULE_LIBRARIES) && defined(D2_MODULE_STRICT) && !defined(D2_GATE_FROM_ROOT) && !defined(D2_SEES_D2Game)
#error "D2Game header included by a module that may not use D2Game (original DLL import graph; see module-gates.tsv)"
#endif

#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"
#include "Source/D2CMP/Draw.h"
#include "Source/D2CMP/Src/Codec.h"
#include "Source/D2CMP/Src/LRUCache.h"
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

// Forward declarations
struct D2UnitStrc;
struct SGAMEDATA;
typedef eD2ServerIncomingStatus (__fastcall *D2NET_SERVER_CLTtoD2GS)(::SGAMEDATA * pGame, D2UnitStrc * pUnit, char * pBytes, uint32_t nSize);

extern D2NET_SERVER_D2GS_ClientToServer NET_D2GS_SERVER_INCOMING[103];
