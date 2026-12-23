// src/f4staging/f4blk_140390000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140392250
namespace f4m_140392250 {
extern void FUN_140391db0(void *owner, uint32_t mode, void *object,
    uint16_t kind, uint16_t subtype, uint8_t options, uint32_t extra,
    bool immediate);
// src: reasoned forwarding with the default mode, extra value and delivery option.
void DispatchDefaultObjectRequest(void *owner, void *object, uint16_t kind,
                                  uint16_t subtype, uint8_t options) {
  FUN_140391db0(owner, 0, object, kind, subtype, options, 0, false);
}
}   // namespace f4m_140392250

// @f4 0x140392290
namespace f4m_140392290 {
void FUN_140393240();

void FUN_140392290(void)
{
    FUN_140393240();
    return;
}
}   // namespace f4m_140392290

// @f4 0x140392ed0
namespace f4m_140392ed0 {
// addr: 0x140392ed0
// src: reasoned

struct Task140392ed0
{
    void** vtbl;
    char pad08[0x28];
    volatile long refCount;
    char pad34[0x24];
    long state;
};

struct Functor140392ed0
{
    Task140392ed0** out;
};

struct Map140392ed0 { char pad[0x20]; void* table; };
struct Loader140392ed0
{
    char lock[0x10];
    char map[0x20];
    void* table;
};

void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
void FUN_141b107a0(unsigned int& out, unsigned int key, unsigned int extra);
void FUN_1403939f0(void* map, void* table, unsigned int hash, const unsigned int& key, Functor140392ed0& f);

void FUN_140392ed0(Loader140392ed0* self, unsigned int key)
{
    unsigned int k = key;
    Map140392ed0* m = (Map140392ed0*)self->map;
    FUN_141b109b0(self);
    unsigned int crc;
    Task140392ed0* task = 0;
    FUN_141b107a0(crc, k, 0);
    Functor140392ed0 f = { &task };
    FUN_1403939f0(m, m->table, crc, key, f);
    if (task)
    {
        _InterlockedCompareExchange(&task->state, 6, 0);
        Task140392ed0* t = task;
        if (t && _InterlockedDecrement(&t->refCount) == 0)
            ((void (*)(Task140392ed0*, int))t->vtbl[0])(t, 1);
    }
    if (self) FUN_141b10c00(self);
}
}   // namespace f4m_140392ed0

// @f4 0x140392f80
namespace f4m_140392f80 {
struct Obj {
    char m_pad_0x0[0x14];
    int m_a;
    int m_b;
};
int FUN_140392f80(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140392f80

// @f4 0x140392f90
namespace f4m_140392f90 {
extern "C" void* DAT_145fff088;
extern "C" void  FUN_141ca3a10(void* a, uint32_t b);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uField14;  // 0x14
    uint32_t m_uField18;  // 0x18
};

// src: reasoned name — drains the queue until the two indices meet.
void FUN_140392f90(Self* self)
{
    while ((self->m_uField14 - self->m_uField18) != 0)
        FUN_141ca3a10(DAT_145fff088, 0);
}
}   // namespace f4m_140392f90

// @f4 0x140392fd0
namespace f4m_140392fd0 {
// src: PC_PDB_2019 0x140392fd0

class NiNode;
class TESObjectLAND;
class TESWorldSpace;
class TESObjectCELL;
class TESDataHandler;
class BGSAutoWater;

class NiPoint2
{
public:
    float x;
    float y;
};

struct CELL_LOAD_DATA
{
    TESWorldSpace* pWorld;      // 0x00
    TESObjectCELL* pCell;       // 0x08
    int iX;                     // 0x10
    int iY;                     // 0x14
    unsigned int uiState;       // 0x18
    bool bFull3D;               // 0x1c
    bool bInterior;             // 0x1d
    bool bPreload;              // 0x1e
};

struct LandBorderSettings
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unkA0;
    unsigned int unkA4;
    unsigned int unkA8;
    unsigned int unkAC;
    unsigned int unkB0;
    unsigned int unkB4;
    unsigned int unkB8;
    unsigned int unkBC;
    unsigned char unkC0;
    bool bLandBorder;           // 0xc1
};

struct CellFlags40
{
    unsigned short bInterior : 1;
    unsigned short bWater : 1;
    unsigned short rest : 14;
};

class TESObjectCELL
{
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    CellFlags40 flags;          // 0x40
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char uc45;         // 0x45

    bool LoadAllTempData();
    NiNode* Load3D();
    TESObjectLAND* GetLand();
    float GetExteriorWaterHeight();
};

class TESObjectLAND
{
public:
    bool LoadVertices(bool abFirst, bool abSecond);
    void DrawLandBorder(bool abBorder, unsigned int auiColor);
    NiPoint2 GetMinMaxLandHeight();
};

class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorld);
};

class BGSAutoWater
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL* apCell);
};

extern TESDataHandler* DAT_1458cf080;
extern BGSAutoWater* DAT_1458d0ab8;
extern bool DAT_14374a5c0;
extern LandBorderSettings* DAT_145aa4288;

class ExteriorCellLoader
{
public:
    static void LoadCellData(CELL_LOAD_DATA& arCellData);
};

// src: PC_PDB_2019 0x140392fd0
void ExteriorCellLoader::LoadCellData(CELL_LOAD_DATA& arCellData)
{
    if (arCellData.bInterior)
    {
        arCellData.pCell->LoadAllTempData();
    }
    else if (!arCellData.pCell)
    {
        arCellData.pCell = arCellData.pWorld->LoadCell(arCellData.iX, arCellData.iY);
    }

    if (!arCellData.pCell)
    {
        arCellData.pCell = DAT_1458cf080->NewCell(0, arCellData.iX, arCellData.iY, arCellData.pWorld);
    }

    if (!arCellData.pCell)
        return;

    arCellData.pCell->Load3D();

    if (arCellData.bInterior)
        return;

    TESObjectLAND* pLand = arCellData.pCell->GetLand();
    if (pLand)
    {
        pLand->LoadVertices(true, true);
        pLand->DrawLandBorder(DAT_145aa4288->bLandBorder, 0);
    }

    if (arCellData.pCell->uc45)
        return;

    NiPoint2 extents = arCellData.pCell->GetLand()->GetMinMaxLandHeight();
    float fWaterHeight = arCellData.pCell->GetExteriorWaterHeight();
    TESObjectCELL* pCell = arCellData.pCell;
    bool bWater = fWaterHeight > extents.x;
    if (bWater)
        pCell->flags.bWater = 1;
    if (!bWater)
        pCell->flags.bWater = 0;

    bool bHasWater = arCellData.pCell->flags.bWater;
    if (DAT_14374a5c0 && bHasWater && !arCellData.pCell->uc45)
    {
        DAT_1458d0ab8->GeneratePlaceableWaterForCell(arCellData.pCell);
    }

    arCellData.pCell->uc45 = 1;
}
}   // namespace f4m_140392fd0
