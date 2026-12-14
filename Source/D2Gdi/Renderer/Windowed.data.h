/**
 * Data defined in D2Gdi/Renderer/Windowed.cpp that other translation units name.
 * Binary: Game.exe
 */

#pragma once
#if defined(D2_MODULE_LIBRARIES) && defined(D2_MODULE_STRICT) && !defined(D2_GATE_FROM_ROOT) && !defined(D2_SEES_D2Gdi)
#error "D2Gdi header included by a module that may not use D2Gdi (original DLL import graph; see module-gates.tsv)"
#endif

#include "Source/D2Headers/d2_platform.h"
#include "Source/globals/globals.h"
#include "Source/D2CMP/Draw.h"
#include "Source/D2CMP/Src/Codec.h"
#include "Source/D2CMP/Src/LRUCache.h"
#include "Source/D2Hell/D2Hell.h"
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

// prgbq parameter of SetDIBColorTable
extern RGBQUAD gaWindowedPalette[256];
extern HPALETTE RENDERER_WINDOWED_hPalette;
