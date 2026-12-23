// src/f4staging/f4blk_140390000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14039d030
namespace f4m_14039d030 {
extern uint32_t DAT_1436d6810;

struct Value {
    uint32_t tag;
    uint32_t field04;
    uint32_t id;
    uint32_t kind;
};

struct Handler {
    void** vtable;
};

struct Holder {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    Handler* handler;
};

bool FUN_1401547e0(Handler* handler, uint32_t id);

bool FUN_14039d030(Holder* self, Value* value, bool flag)
{
    if (value && value->tag == DAT_1436d6810) {
        uint32_t kind = value->kind;
        Handler* handler = self->handler;
        switch (kind) {
        case 6:
            if (!flag)
                return false;
        case 8:
        case 9:
            if (FUN_1401547e0(handler, value->id))
                return (bool)(value->kind != 8);
            return false;
        default:
            if (!flag)
                return false;
            return ((bool (*)(Handler*, Value*, bool))handler->vtable[0x1b8 / 8])(handler, value, flag);
        }
    }
    return false;
}
}   // namespace f4m_14039d030

// @f4 0x14039d0a0
namespace f4m_14039d0a0 {
struct FORM {
    unsigned form, length, flags, iFormID, iVersionControl;
    unsigned short sFormVersion, sVCVersion;
};
struct FORM_GROUP {
    FORM GroupData;
    unsigned __int64 iGroupOffset;
};

class TESForm {
public:
    virtual ~TESForm();
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESChildCell {
public:
    virtual ~TESChildCell();
};
class TESObjectCELL : public TESForm {
public:
    unsigned GetGroupSubBlockKey();
};
class TESObjectLAND : public TESForm, public TESChildCell {
public:
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    unsigned Data;
    TESObjectCELL* pParentCell;
};

extern const unsigned DAT_1436d6810;
enum GroupType { InteriorSubBlock = 3, ExteriorSubBlock = 5, CellChildren = 6, TemporaryChildren = 9 };

// src: PC_PDB_2019 0x14039d0a0
void TESObjectLAND::CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup)
{
    if (!apOutGroupFORM)
        return;
    apOutGroupFORM->form = 0;
    if (!apParentGroup)
        return;

    // Q14: The separate cell and ID reads and the group field store order affect code generation.
    TESObjectCELL* cell = pParentCell;
    const unsigned cellID = pParentCell->iFormID;
    switch (apParentGroup->GroupData.iFormID) {
    case InteriorSubBlock:
    case ExteriorSubBlock:
        if (apParentGroup->GroupData.flags == cell->GetGroupSubBlockKey()) {
            apOutGroupFORM->form = DAT_1436d6810;
            apOutGroupFORM->iFormID = CellChildren;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->flags = cellID;
            apOutGroupFORM->length = 0;
        }
        break;
    case CellChildren:
        if (apParentGroup->GroupData.flags == cellID) {
            apOutGroupFORM->form = DAT_1436d6810;
            apOutGroupFORM->iFormID = TemporaryChildren;
            apOutGroupFORM->flags = pParentCell->iFormID;
            apOutGroupFORM->iVersionControl = 0;
            apOutGroupFORM->length = 0;
        }
        break;
    }
}
}   // namespace f4m_14039d0a0

// @f4 0x14039d150
namespace f4m_14039d150 {
class TESDataHandler;
class TESWorldSpace;
class TESObjectLAND;

struct LandLoadedData {
    unsigned char pad[0x6560];
    int cellX;
    int cellY;
};

class TESObjectCELL {
public:
    unsigned char pad0[0x40];
    unsigned char cellFlags;
    unsigned char pad1[0x87];
    TESWorldSpace *pWorld;
    void GetDataXandY(int &arX, int &arY) const;
    TESObjectLAND *GetLand();
};

class TESObjectLAND {
public:
    unsigned char pad0[0x30];
    TESObjectCELL *pParentCell;
    unsigned char pad1[0x8];
    LandLoadedData *pLoadedData;

    bool LoadVertices(bool abLoad3D, bool abCreateHavokData);
    void FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded);
};

class TESDataHandler {
public:
    TESObjectCELL *GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace *apWorldSpace, bool abCreateCell);
};

extern TESDataHandler *DAT_1458cf080;

// src: PC_PDB_2019 0x14039d150
void TESObjectLAND::FillLands8(TESObjectLAND **pL8, bool abForceLoad, bool *apLoaded)
{
    if (!pL8)
        return;

    int iy, ix;
    (void)iy;
    if (pLoadedData) {
        ix = pLoadedData->cellX;
        iy = pLoadedData->cellY;
    } else if (pParentCell) {
        pParentCell->GetDataXandY(ix, iy);
    } else {
        ix = 0;
        iy = 0;
    }

    TESObjectCELL *pCell;
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[0] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[0] = pCell->GetLand();
            pL8[0]->LoadVertices(false, true);
            apLoaded[0] = true;
        } else {
            pL8[0] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[1] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[1] = pCell->GetLand();
            pL8[1]->LoadVertices(false, true);
            apLoaded[1] = true;
        } else {
            pL8[1] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy + 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[2] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[2] = pCell->GetLand();
            pL8[2]->LoadVertices(false, true);
            apLoaded[2] = true;
        } else {
            pL8[2] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[3] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[3] = pCell->GetLand();
            pL8[3]->LoadVertices(false, true);
            apLoaded[3] = true;
        } else {
            pL8[3] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[4] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[4] = pCell->GetLand();
            pL8[4]->LoadVertices(false, true);
            apLoaded[4] = true;
        } else {
            pL8[4] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix - 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[5] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[5] = pCell->GetLand();
            pL8[5]->LoadVertices(false, true);
            apLoaded[5] = true;
        } else {
            pL8[5] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[6] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[6] = pCell->GetLand();
            pL8[6]->LoadVertices(false, true);
            apLoaded[6] = true;
        } else {
            pL8[6] = 0;
        }
    }
    {
        TESDataHandler *pDH = DAT_1458cf080;
        TESWorldSpace *pW = (pParentCell && !(pParentCell->cellFlags & 1)) ? pParentCell->pWorld : 0;
        pCell = pDH->GetCellFromCellCoord((short)(ix + 1), (short)(iy - 1), pW, false);
        if (pCell && pCell->GetLand()->pLoadedData) {
            pL8[7] = pCell->GetLand();
        } else if (pCell && !pCell->GetLand()->pLoadedData && abForceLoad && apLoaded) {
            pL8[7] = pCell->GetLand();
            pL8[7]->LoadVertices(false, true);
            apLoaded[7] = true;
        } else {
            pL8[7] = 0;
        }
    }
}
}   // namespace f4m_14039d150

// @f4 0x14039d6c0
namespace f4m_14039d6c0 {
// Reads the record into the local buffer.  src: reasoned name
extern "C" bool FUN_1403a2390(void* aSelf, void* aOut, void* a2, int aSize);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0x28];
    unsigned int m_uFlags28;  // 0x28
};

// The record buffer.  src: reasoned name
struct Record
{
    char m_auData[0x50];
};

// Reads the record and marks the object as updated.
// src: reasoned name
void FUN_14039d6c0(Self* self, void* a2)
{
    Record record;
    if (FUN_1403a2390(self, &record, a2, 8))
        self->m_uFlags28 |= 4;
}
}   // namespace f4m_14039d6c0

// @f4 0x14039d760
namespace f4m_14039d760 {
extern "C" bool FUN_1403a2390(void* self, void* out, void* arg, int count);
extern "C" int FUN_14039d7b0(void* self, unsigned char b, unsigned short w);

struct Local14039d760 {
    void* a; void* b; void* c;
    char d;
    int e; int f; int g; int h; int i; int j; int k; int l;
    unsigned short n;
    long long tail1; long long tail2;
};

struct Self14039d760 { void* unused; };

int FUN_14039d760(Self14039d760* self, void* arg)
{
    Local14039d760 local;
    if (FUN_1403a2390(self, &local, arg, 6))
        return FUN_14039d7b0(self, (unsigned char)local.d, (unsigned short)local.n);
    return 0;
}
}   // namespace f4m_14039d760

// @f4 0x14039d7b0
namespace f4m_14039d7b0 {
// Per-slot data: weights for 4 groups x 289 entries x 12 choices, then the chosen objects.
struct WeightData_14039d7b0
{
    char pad0[0x1230];
    uint8_t weights[4][0x121][12];   // 0x1230
    char pad4860[0x63c0 - 0x4860];
    void* fallback[4];               // 0x63c0
    void* choices[4][12];            // 0x63e0
};

class WeightTable_14039d7b0
{
public:
    float Weight(uint8_t group, uint16_t entry, uint16_t choice) const
    {
        float weight = 0.0f;
        if (choice < 12 && data)
            weight = data->weights[group][entry][choice] * (1.0f / 255.0f);
        return weight;
    }

    void* Choice(uint8_t group, uint16_t choice) const
    {
        void* result = 0;
        if (choice < 12 && data)
            result = data->choices[group][choice];
        return result;
    }

    void* Fallback(uint8_t group) const
    {
        void* result = 0;
        if (data)
            result = data->fallback[group];
        return result;
    }

    void* FUN_14039d7b0(uint8_t group, uint16_t entry);

    char pad0[0x40];
    WeightData_14039d7b0* data;   // 0x40
};

// Picks the heaviest of the 12 choices for an entry; when it does not outweigh the rest, the group's fallback.
void* WeightTable_14039d7b0::FUN_14039d7b0(uint8_t group, uint16_t entry)
{
    void* result = 0;
    if (group < 4 && entry < 0x121)
    {
        float best = -FLT_MAX;
        uint16_t bestChoice = 0;
        float total = 0.0f;
        for (uint16_t i = 0; i < 12; ++i)
        {
            float weight = Weight(group, entry, i);
            if (weight > best)
            {
                best = weight;
                bestChoice = i;
            }
            total += weight;
        }
        if (best > 1.0f - total)
            result = Choice(group, bestChoice);
        else
            result = Fallback(group);
    }
    return result;
}
}   // namespace f4m_14039d7b0

// @f4 0x14039d910
namespace f4m_14039d910 {
uint32_t FUN_14039d910(int64_t argument1,uint8_t argument2,int64_t argument3)



{

  uint32_t value1;

  int64_t *destination2;

  

  if (((argument3 != 0) && (argument2 < 4)) && (*(int64_t *)(argument1 + 0x40) != 0)) {

    value1 = 0;

    destination2 = (int64_t *)(*(int64_t *)(argument1 + 0x40) + 0x63e0 + (uint64_t)argument2 * 0x60);

    do {

      if (*destination2 == argument3) {

        return value1;

      }

      value1 = value1 + 1;

      destination2 = destination2 + 1;

    } while (value1 < 0xc);

  }

  return 0xffffffff;

}
}   // namespace f4m_14039d910

// @f4 0x14039d960
namespace f4m_14039d960 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14039d960Allocator {
    void FUN_141b114b0();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14039d960Functor {
    const void* const* vtable;
    Unknown14039d960Allocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSScrapArray of pointers.
struct Unknown14039d960Array {
    Unknown14039d960Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    void Clear()
    {
        if (allocator.data) {
            allocator.FUN_141b114b0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void** Data() const { return static_cast<void**>(allocator.data); }

    uint32_t Add(void* value)
    {
        Unknown14039d960Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (Data() + index) void*(value);
        return index;
    }

    void Push(void* value)
    {
        Unknown14039d960Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (Data() + index) void*(value);
        }
    }

    uint32_t GetItemIndex(void* value) const
    {
        uint32_t result = 0xffffffff;
        for (uint32_t i = 0; i < base.size && result == 0xffffffff; ++i) {
            if (Data()[i] == value) {
                result = i;
            }
        }
        return result;
    }

    Unknown14039d960Allocator allocator;
    BSTArrayBase base;
};

// An entry whose identity is the pointer at +0x20.
struct Unknown14039d960Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern Unknown14039d960Entry* DAT_1459d6b78;

struct Unknown14039d960Block100 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
};

struct Unknown14039d960Block1000 {
    Unknown14039d960Block100 unk000;
    Unknown14039d960Block100 unk100;
    Unknown14039d960Block100 unk200;
    Unknown14039d960Block100 unk300;
    Unknown14039d960Block100 unk400;
    Unknown14039d960Block100 unk500;
    Unknown14039d960Block100 unk600;
    Unknown14039d960Block100 unk700;
    Unknown14039d960Block100 unk800;
    Unknown14039d960Block100 unk900;
    Unknown14039d960Block100 unka00;
    Unknown14039d960Block100 unkb00;
    Unknown14039d960Block100 unkc00;
    Unknown14039d960Block100 unkd00;
    Unknown14039d960Block100 unke00;
    Unknown14039d960Block100 unkf00;
};

// The object holding four main entries and four rows of twelve entries.
struct Unknown14039d960Owner {
    Unknown14039d960Block1000 unk00000;
    Unknown14039d960Block1000 unk01000;
    Unknown14039d960Block1000 unk02000;
    Unknown14039d960Block1000 unk03000;
    Unknown14039d960Block1000 unk04000;
    Unknown14039d960Block1000 unk05000;
    Unknown14039d960Block100 unk06000;
    Unknown14039d960Block100 unk06100;
    Unknown14039d960Block100 unk06200;
    uint64_t unk06300;
    uint64_t unk06308;
    uint64_t unk06310;
    uint64_t unk06318;
    uint64_t unk06320;
    uint64_t unk06328;
    uint64_t unk06330;
    uint64_t unk06338;
    uint64_t unk06340;
    uint64_t unk06348;
    uint64_t unk06350;
    uint64_t unk06358;
    uint64_t unk06360;
    uint64_t unk06368;
    uint64_t unk06370;
    uint64_t unk06378;
    uint64_t unk06380;
    uint64_t unk06388;
    uint64_t unk06390;
    uint64_t unk06398;
    uint64_t unk063a0;
    uint64_t unk063a8;
    uint64_t unk063b0;
    uint64_t unk063b8;
    Unknown14039d960Entry* unk063c0[4];
    Unknown14039d960Entry* unk063e0[4][12];
};

class Unknown14039d960 {
public:
    int32_t FUN_14039d960(uint8_t row, Unknown14039d960Entry* entry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown14039d960Owner* unk40;
};

// Collects the distinct entries of a row (its main entry first) and returns the first empty column of the row; -1
// when the row is full, out of range, or when more than three distinct entries are found and entry is not among them.
int32_t Unknown14039d960::FUN_14039d960(uint8_t row, Unknown14039d960Entry* entry)
{
    int32_t result = -1;
    if (row < 4 && unk40) {
        Unknown14039d960Array entries;
        Unknown14039d960Entry* main = unk40->unk063c0[row];
        if (!main) {
            main = DAT_1459d6b78;
        }
        entries.Add(main->unk20);
        for (uint32_t i = 0; i < 12; ++i) {
            Unknown14039d960Entry* column = unk40->unk063e0[row][i];
            if (!column) {
                if (result == -1) {
                    result = i;
                }
            } else {
                void* value = column->unk20;
                if (entries.GetItemIndex(value) == 0xffffffff) {
                    entries.Push(value);
                }
            }
        }
        if (result != -1 && entries.base.size > 3) {
            void* value = entry->unk20;
            if (entries.GetItemIndex(value) == 0xffffffff) {
                result = -1;
            }
        }
        entries.Clear();
    }
    return result;
}
}   // namespace f4m_14039d960

// @f4 0x14039dbd0
namespace f4m_14039dbd0 {
struct TerrainWeights
{
    char terrainData[0x1230];
    uint8_t weights[4 * 289 * 12];
};

struct Terrain
{
    char terrainState[0x40];
    TerrainWeights* layerWeights;

    float FUN_14039dbd0(int32_t quadrant, int32_t vertex) const;
};

float Terrain::FUN_14039dbd0(int32_t quadrant, int32_t vertex) const
{
    float total = 0.0f;
    if (quadrant < 4 && vertex < 289 && layerWeights)
    {
        const uint8_t* rows = layerWeights->weights + 2;
        const ptrdiff_t index = static_cast<ptrdiff_t>(quadrant) * 289 + vertex;
        // Each vertex stores twelve layer weights in two groups of six.
        const uint8_t* group = rows + index * 12;
        for (size_t remaining = 2; remaining; --remaining, group += 6)
        {
            total += group[-2] * (1.0f / 255.0f);
            total += group[-1] * (1.0f / 255.0f);
            total += group[0] * (1.0f / 255.0f);
            total += group[1] * (1.0f / 255.0f);
            total += group[2] * (1.0f / 255.0f);
            total += group[3] * (1.0f / 255.0f);
        }
        return 1.0f - total;
    }
    return total;
}
}   // namespace f4m_14039dbd0

// @f4 0x14039dcd0
namespace f4m_14039dcd0 {
// addr: 0x14039dcd0
// src: reasoned

struct LandAlphaData_14039dcd0 {
    uint8_t unk00[0x1230];
    uint8_t alpha[4][0x121][12];
};

struct LandTexture_14039dcd0 {
    float FUN_14039dcd0(uint8_t quadrant, uint16_t vertex, uint16_t layer);

    uint8_t unk00[0x40];
    LandAlphaData_14039dcd0* data;
};

float LandTexture_14039dcd0::FUN_14039dcd0(uint8_t quadrant, uint16_t vertex, uint16_t layer) {
    float result = 0.0f;
    if (quadrant < 4 && vertex < 0x121 && layer < 12 && data) {
        result = static_cast<float>(data->alpha[quadrant][vertex][layer]) * (1.0f / 255.0f);
    }
    return result;
}
}   // namespace f4m_14039dcd0

// @f4 0x14039dd40
namespace f4m_14039dd40 {
// addr: 0x14039dd40
// src: reasoned

struct WeightTable_14039dd40 {
    uint8_t unk0000[0x1230];
    uint8_t weights[4][0x121][12];
};

struct WeightOwner_14039dd40 {
    void FUN_14039dd40(uint8_t group, uint16_t index, uint16_t slot, float weight);

    uint8_t unk00[0x40];
    WeightTable_14039dd40* table;
};

// Stores a scaled weight byte into the weight table when indices and pointer are valid.
void WeightOwner_14039dd40::FUN_14039dd40(uint8_t group, uint16_t index, uint16_t slot, float weight) {
    if (group < 4 && index < 0x121 && slot < 0xc && table) {
        if (weight > 0.0f) {
            table->weights[group][index][slot] = static_cast<uint8_t>(weight * 255.0f);
        } else {
            table->weights[group][index][slot] = 0;
        }
    }
}
}   // namespace f4m_14039dd40
