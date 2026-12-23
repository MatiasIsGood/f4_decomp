// src/f4staging/f4blk_1400f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x1400f90e0
namespace f4m_1400f90e0 {
extern unsigned __int64 DAT_145aa4388;
extern unsigned __int64 DAT_145fff088;
extern unsigned __int64 DAT_1458d0ac0;
extern unsigned __int64 DAT_1458cee98;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void FUN_140e9a990(unsigned __int64, unsigned int, unsigned __int64);
void FUN_141ca3a10(unsigned __int64, unsigned int);
void FUN_140d1d850(unsigned __int64, float);
void FUN_140f03c70(unsigned __int64);
void FUN_140f041e0(unsigned __int64);
void FUN_140f05d90(unsigned __int64);
void FUN_140f06020(unsigned __int64);
void FUN_140f06090(unsigned __int64);

void FUN_1400f90e0(void*, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	GetTickCount64();
	FUN_140e9a990(DAT_145aa4388, 0, auiArg1);
	FUN_141ca3a10(DAT_145fff088, 5);
	GetTickCount64();
	GetTickCount64();
	FUN_140d1d850(DAT_1458d0ac0, 120.0f);
	FUN_140f03c70(DAT_1458cee98);
	FUN_140f041e0(DAT_1458cee98);
	FUN_140f03c70(DAT_1458cee98);
	FUN_140f05d90(DAT_1458cee98);
	FUN_140f06020(DAT_1458cee98);
	FUN_140f06090(DAT_1458cee98);
	}
}
}   // namespace f4m_1400f90e0

// @f4 0x1400f9190
namespace f4m_1400f9190 {
// addr: 0x1400f9190
// src: Fallout 4 PC 2019 public symbols 0x1400f9190
// void TES::CreateTextureImage(char const* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
// bool abArchiveOnly, bool abSRGB): loads a texture through the texture database.

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject_1400f9190
{
public:
    virtual ~NiRefObject_1400f9190();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019 (NiTexture, reduced)
class NiTexture final : public NiRefObject_1400f9190
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer final
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aPtr) { return operator=(aPtr.m_pObject); }

    T* m_pObject;
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode : int
    {
        RC_OK = 0
    };
}

// src: PC_PDB_2019 (BSTextureDB)
namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiTexture>& aspTexture, bool abLoose, bool abFlag2,
                                 unsigned int auiFlags, bool abFlag4, bool abSRGB, bool abFlag6);
}

// src: PC_PDB_2019 (TES, reduced)
class TES_1400f9190
{
public:
    void FUN_1400f9190(const char* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
                       bool abArchiveOnly, bool abSRGB) throw();
};

// src: PC_PDB_2019 (locals: the texture pointer and its adjacent reserved word)
struct LocalTexture_1400f9190
{
    NiPointer<NiTexture> tex;
    char reserved[8];
};

void TES_1400f9190::FUN_1400f9190(const char* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
                                  bool abArchiveOnly, bool abSRGB) throw()
{
    aspSourceTexture = 0;
    LocalTexture_1400f9190 sptexture;
    if (BSTextureDB::Demand(apfilename, sptexture.tex, !abArchiveOnly, false, 0, false, abSRGB, true) == BSResource::RC_OK)
        aspSourceTexture = sptexture.tex;
}
}   // namespace f4m_1400f9190

// @f4 0x1400f9270
namespace f4m_1400f9270 {
struct ExteriorCell
{
    uint8_t formData[0x40];
    uint8_t cellFlags;
};

struct CellGrid
{
    uint8_t gridData[0x48];
    int32_t centerX;
    int32_t centerY;
};

extern int32_t DAT_1436d9b50;
void FUN_1403b1080(const ExteriorCell* cell, int32_t* x, int32_t* y);
void FUN_1400ff750(CellGrid* grid, int32_t indexX, int32_t indexY, int32_t cellX, int32_t cellY);

void FUN_1400f9270(CellGrid* grid, const ExteriorCell* cell)
{
    if (cell->cellFlags & 1)
    {
        return;
    }

    int32_t cellX;
    int32_t cellY;
    FUN_1403b1080(cell, &cellX, &cellY);
    const int32_t width = DAT_1436d9b50;
    const int32_t radius = static_cast<uint32_t>(width) / 2;
    const int32_t indexX = radius - grid->centerX + cellX;
    const int32_t indexY = radius - grid->centerY + cellY;
    if (indexX >= 0 && indexX < width && indexY >= 0 && indexY < width)
    {
        int32_t updatedX;
        int32_t updatedY;
        FUN_1403b1080(cell, &updatedX, &updatedY);
        FUN_1400ff750(grid, indexX, indexY, updatedX, updatedY);
    }
}
}   // namespace f4m_1400f9270

// @f4 0x1400f9310
namespace f4m_1400f9310 {
extern void* DAT_1458d0888;
extern void* DAT_1459d66b0;
void FUN_14018c5b0(void*);
void FUN_140392290(void*);

void FUN_1400f9310()
{
    FUN_140392290(DAT_1459d66b0);
    FUN_14018c5b0(DAT_1458d0888);
}
}   // namespace f4m_1400f9310

// @f4 0x1400f9340
namespace f4m_1400f9340 {
extern void* DAT_1458d0888;

void FUN_14018c890(void* object);

void FUN_1400f9340()
{
    FUN_14018c890(DAT_1458d0888);
}
}   // namespace f4m_1400f9340

// @f4 0x1400f9360
namespace f4m_1400f9360 {
// The grid the scan walks: it holds the centre cell (unk48 column, unk4C row),
// a lookup table at unk18 and an optional secondary grid at unkD8.
struct MapGrid_1400f9360
{
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    int32_t unk48;    // 0x48
    int32_t unk4C;    // 0x4c
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t unk98;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    void* unkD8;      // 0xd8
};

// Scan radius in cells, and the side of the square lookup table.
extern int32_t DAT_1458d4710;
extern int32_t DAT_1436d9b50;
extern void* DAT_1458cf080;

void** FUN_1401d2d00(void* table, int32_t x, int32_t y);
void* FUN_140113480(void* manager, int32_t x, int32_t y, void* grid, bool flag);
void FUN_1400f4420(void* item);

void FUN_1400f9360(MapGrid_1400f9360* grid)
{
    int32_t radius = DAT_1458d4710;
    for (int32_t row = grid->unk4C - radius; row <= grid->unk4C + radius; ++row)
    {
        for (int32_t col = grid->unk48 - radius; col <= grid->unk48 + radius; ++col)
        {
            int32_t size = DAT_1436d9b50;
            int32_t x = (int32_t)((uint32_t)size >> 1) - grid->unk48 + col;
            int32_t y = (int32_t)((uint32_t)size >> 1) - grid->unk4C + row;
            void* hit = 0;
            if (x < size && y < size && x >= 0 && y >= 0)
            {
                hit = *FUN_1401d2d00(grid->unk18, x, y);
                if (hit != 0)
                    goto found;
            }
            if (grid->unkD8 != 0)
                hit = FUN_140113480(DAT_1458cf080, (int16_t)col, (int16_t)row, grid->unkD8, false);
        found:
            if (hit != 0)
                FUN_1400f4420(hit);
        }
    }
}
}   // namespace f4m_1400f9360

// @f4 0x1400f9460
namespace f4m_1400f9460 {
// The grid the scan walks: it holds the centre cell (unk48 column, unk4C row),
// a lookup table at unk18 and an optional secondary grid at unkD8.
struct MapGrid
{
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    int32_t unk48;    // 0x48
    int32_t unk4C;    // 0x4c
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t unk80;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t unk98;   // 0x98
    uint64_t unkA0;   // 0xa0
    uint64_t unkA8;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t unkB8;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    void* unkD8;      // 0xd8
};

// Scan radius in cells, and the side of the square lookup table.
extern int32_t DAT_1458d4710;
extern int32_t DAT_1436d9b50;
extern void* DAT_1458cf080;
extern void* DAT_1458d0a98;

void** FUN_1401d2d00(void* table, int32_t x, int32_t y);
void* FUN_140113480(void* manager, int32_t x, int32_t y, void* grid, bool flag);
void FUN_1401915b0(void* manager, void* item);

void FUN_1400f9460(MapGrid* grid)
{
    int32_t radius = DAT_1458d4710;
    for (int32_t row = grid->unk4C - radius; row <= grid->unk4C + radius; ++row)
    {
        for (int32_t col = grid->unk48 - radius; col <= grid->unk48 + radius; ++col)
        {
            int32_t size = DAT_1436d9b50;
            int32_t x = (int32_t)((uint32_t)size >> 1) - grid->unk48 + col;
            int32_t y = (int32_t)((uint32_t)size >> 1) - grid->unk4C + row;
            void* hit = 0;
            if (x < size && y < size && x >= 0 && y >= 0)
            {
                hit = *FUN_1401d2d00(grid->unk18, x, y);
                if (hit != 0)
                    goto found;
            }
            if (grid->unkD8 != 0)
                hit = FUN_140113480(DAT_1458cf080, (int16_t)col, (int16_t)row, grid->unkD8, false);
        found:
            if (hit != 0)
                FUN_1401915b0(DAT_1458d0a98, hit);
        }
    }
}
}   // namespace f4m_1400f9460

// @f4 0x1400f95e0
namespace f4m_1400f95e0 {
struct Item_1400f95e0
{
    void* key;
    uint16_t value;

    bool operator==(const Item_1400f95e0& other) const { return key == other.key; }
};

struct TES_1400f95e0;

extern "C" {
uint16_t FUN_1400f95e0(TES_1400f95e0* self, void* key);
}

struct Iterator_1400f95e0
{
    Item_1400f95e0* p;

    Iterator_1400f95e0(Item_1400f95e0* cur) : p(cur) {}
    bool operator!=(const Iterator_1400f95e0& other) const { return p != other.p; }
    void operator++() { ++p; }
    Item_1400f95e0& operator*() const { return *p; }
};

struct TES_1400f95e0
{
    char pad[0xe0];
    Item_1400f95e0* __restrict items;
    uint64_t capacity;
    uint32_t count;

    Iterator_1400f95e0 begin() { return Iterator_1400f95e0(count == 0 ? 0 : items); }
    Iterator_1400f95e0 end() { return Iterator_1400f95e0(count == 0 ? 0 : items + count); }

    uint16_t FUN_1400f95e0(void* key);
};

uint16_t TES_1400f95e0::FUN_1400f95e0(void* key)
{
    Iterator_1400f95e0 it = begin();
    uint16_t result = 0;
    Iterator_1400f95e0 last = end();
    for (; it != last; ++it) {
        if ((*it).key == key) {
            return (*it).value;
        }
    }
    return result;
}
}   // namespace f4m_1400f95e0

// @f4 0x1400f9840
namespace f4m_1400f9840 {
extern "C" void FUN_142936d38(void* dst, int value, size_t count);
extern "C" void* FUN_1403b49a0(void* cell);
extern "C" void FUN_141d71ff0(void* world, const char* name);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);
extern "C" void* DAT_145aa4288;
extern "C" void* DAT_1458d0a90;

extern "C" void FUN_1400f9840(void* self, const char* name)
{
    if (name == nullptr) {
        return;
    }
    char buffer[0x104];
    buffer[0] = 0;
    FUN_142936d38(buffer + 1, 0, 0x103);
    void* world;
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_145aa4288) + 0x58);
    if (cell != nullptr) {
        world = FUN_1403b49a0(cell);
    } else {
        world = *reinterpret_cast<void**>(DAT_1458d0a90);
    }
    if (world != nullptr) {
        strcpy_s(buffer, 0x104, name);
        strcat_s(buffer, 0x104, ".hkx");
        FUN_141d71ff0(world, buffer);
    }
}
}   // namespace f4m_1400f9840

// @f4 0x1400f9900
namespace f4m_1400f9900 {
struct StatefulNode;
extern void* DAT_1458cf080;
extern void FUN_1401d3720(void* object);

// src: reasoned name; notifies the associated object when this node changes state.
void SetNodeStateAndNotify(StatefulNode* node, uint8_t state)
{
    uint8_t* fields = reinterpret_cast<uint8_t*>(node);
    if (fields[0xc1] != state) {
        fields[0xc1] = state;
        if (DAT_1458cf080 && !*reinterpret_cast<void**>(fields + 0x58))
            FUN_1401d3720(*reinterpret_cast<void**>(fields + 0x18));
    }
}
}   // namespace f4m_1400f9900

// @f4 0x1400f9930
namespace f4m_1400f9930 {
struct FixedString { const char* data; };
struct NiNode;
struct NiDispatch {
    void* methods[45];
    void (*setAppCulled)(NiNode*, bool);
};
struct ChildArray {
    NiNode** data;
    unsigned short capacity, size, growBy;
};
struct NiNode {
    NiDispatch* methods;
    char pad0[0x8];
    const char* name;
    char pad1[0x110];
    ChildArray children;
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }
};

class TESObjectLAND;
class TESObjectCELL {
public:
    char pad0[0x40];
    unsigned short cellFlags;
    bool testFlag() const { return ((cellFlags >> 1) & 1) != 0; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {};
class TESWaterSystem;
class TESWorldSpace;

extern NiNode* FUN_1407df720(TESWaterSystem* self);
extern TESObjectCELL* FUN_1404968a0(TESWorldSpace* self);
extern NiNode* FUN_1403b30f0(TESObjectCELL const* self);
extern void FUN_1403c2730(TESObjectCELL* self, bool abCull, int aeAsProxyForNode);
extern TESObjectLAND* FUN_1403b1530(TESObjectCELL* self);
extern void FUN_1403a22c0(TESObjectLAND* self);
extern GridCell* FUN_1401d2d00(GridCellArray const* self, unsigned int aiX, unsigned int aiY);
extern FixedString* FUN_141b41d40(FixedString*, const char*);
extern void FUN_141b41e60(FixedString*);

class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    void *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    char pad0[0x38];
    char pad1[0x30];
    TESWorldSpace* pWorldSpace;
    void ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly);
};

extern TES* DAT_145aa4288;
extern TESWaterSystem* DAT_1458d0ab0;
extern unsigned DAT_1459d6be0;
extern int DAT_1436d4870, DAT_1436d4888;
extern unsigned DAT_1436d9b50;

static __forceinline void ShowNode(TESObjectCELL* cell, int aiNode, bool abShow)
{
    switch (aiNode) {
    case 2:
        if (FUN_1403b1530(cell))
            FUN_1403a22c0(FUN_1403b1530(cell));
        break;
    case 0: case 1: case 3: case 4: case 5: case 7: case 8: {
        NiNode* root = FUN_1403b30f0(cell);
        if (root && (unsigned)aiNode < root->children.size) {
            NiNode* node = root->children.data[(unsigned)aiNode];
            if (node)
                node->SetAppCulled(!abShow);
        }
        FUN_1403c2730(cell, !abShow, aiNode);
        break;
    }
    case 6: {
        NiNode* root = FUN_1403b30f0(cell);
        if (root && 6 < root->children.size) {
            NiNode* multi = root->children.data[6];
            if (multi) {
                multi->SetAppCulled(false);
                for (unsigned i = 0; i < multi->children.size; ++i) {
                    NiNode* child = multi->children.data[i];
                    if (child) {
                        FixedString name;
                        bool other = child->name != FUN_141b41d40(&name, "Shared Portal Geometry")->data;
                        FUN_141b41e60(&name);
                        if (other)
                            child->SetAppCulled(!abShow);
                    }
                }
            }
        }
        break;
    }
    }
}

// src: PC_PDB_2019 0x1400f9930
void TES::ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly)
{
    if (!abShow)
        DAT_1459d6be0 |= 1u << aiNode;
    else
        DAT_1459d6be0 &= ~(1u << aiNode);

    if (aiNode == 11) {
        TESObjectCELL* interior = DAT_145aa4288->pInteriorCell;
        if (interior && interior->testFlag())
            return;
        FUN_1407df720(DAT_1458d0ab0)->SetAppCulled(!abShow);
        return;
    }

    if (pWorldSpace) {
        TESObjectCELL* sky = FUN_1404968a0(pWorldSpace);
        if (sky) {
            NiNode* root = FUN_1403b30f0(sky);
            if (root && (unsigned)aiNode < root->children.size) {
                NiNode* node = root->children.data[(unsigned)aiNode];
                if (node)
                    node->SetAppCulled(!abShow);
            }
            FUN_1403c2730(sky, !abShow, aiNode);
        }
    }

    int count = abActiveCellsOnly ? 0 : DAT_1436d4870;
    for (int i = -1; i < count; ++i) {
        TESObjectCELL* cell = (i == -1) ? pInteriorCell : pInteriorBuffer[i];
        if (cell)
            ShowNode(cell, aiNode, abShow);
    }

    if (!abActiveCellsOnly) {
        for (int i = 0; i < DAT_1436d4888; ++i) {
            TESObjectCELL* cell = pExteriorBuffer[i];
            if (cell)
                ShowNode(cell, aiNode, abShow);
        }
    } else {
        for (unsigned x = 0; x < DAT_1436d9b50; ++x) {
            for (unsigned y = 0; y < DAT_1436d9b50; ++y) {
                TESObjectCELL* cell = FUN_1401d2d00(DAT_145aa4288->pGridCellA, x, y)->pCell;
                if (cell)
                    ShowNode(cell, aiNode, abShow);
            }
        }
    }
}
}   // namespace f4m_1400f9930

// @f4 0x1400f9fe0
namespace f4m_1400f9fe0 {
class TESObjectLAND;

class TESObjectCELL
{
public:
	TESObjectLAND* GetLand(void);

	unsigned int unk00;
	unsigned int unk04;
	unsigned int unk08;
	unsigned int unk0C;
	unsigned int unk10;
	unsigned int unk14;
	unsigned int unk18;
	unsigned int unk1C;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2C;
	unsigned int unk30;
	unsigned int unk34;
	unsigned int unk38;
	unsigned int unk3C;
	unsigned int unk40;
	unsigned char cellState;
};

class TES
{
public:
	TESObjectCELL* GetGridCellCell(int iX, int iY);
	bool GetLandHeight(const NiPoint3& acoord, float& afHeight);
};

class TESObjectLAND
{
public:
	bool GetLandHeight(const NiPoint3& acoord, float& afHeight);
};

// src: PC_PDB_2019 0x1400f9fe0
bool TES::GetLandHeight(const NiPoint3& acoord, float& afHeight)
{
	float fX = (float)(int)acoord.x;
	float fFracX = acoord.x - fX;
	fX = (fFracX >= 0.0f) ? fX : fX - 1.0f;
	int iX = (int)fX >> 12;

	float fY = (float)(int)acoord.y;
	float fFracY = acoord.y - fY;
	fY = (fFracY >= 0.0f) ? fY : fY - 1.0f;
	int iY = (int)fY >> 12;

	afHeight = -2048.0f;

	TESObjectCELL* pCell = GetGridCellCell(iX, iY);
	if (pCell)
	{
		unsigned int state = pCell->cellState;
		if (state >= 3 && state <= 8)
			return pCell->GetLand()->GetLandHeight(acoord, afHeight);
	}
	return false;
}
}   // namespace f4m_1400f9fe0
