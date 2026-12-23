// src/f4staging/f4blk_1401d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

// @f4 0x1401d20a0
namespace f4m_1401d20a0 {
struct String {
    uint8_t* data;
    uint8_t pad8[0x8];
    uint64_t size;
    uint64_t capacity;

    void FUN_1401d20a0(bool _Built, uint64_t _Newsize);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_142936d44(void*, void*, uint64_t);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void String::FUN_1401d20a0(bool _Built, uint64_t _Newsize)
{
    if (_Built && 0x10 <= capacity)
    {
        uint8_t* ptr = data;
        if (1 <= _Newsize)
            FUN_142936d44(this, ptr, _Newsize);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
    }
    capacity = 0xf;
    size = _Newsize;
    ((uint8_t*)_Newsize)[(uintptr_t)this] = 0;
}
}   // namespace f4m_1401d20a0

// @f4 0x1401d2200
namespace f4m_1401d2200 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

static inline void Free_1401d2200(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct String_1401d2200
{
    union
    {
        char buf[16];
        char* ptr;
    };
    uint64_t size;
    uint64_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* p = ptr;
            Free_1401d2200(p);
        }
        capacity = 15;
        size = 0;
        buf[0] = 0;
    }
};

struct Entry_1401d2200
{
    char pad00[0x18];
    String_1401d2200 name;      // 0x18
};

struct EntryDeque_1401d2200
{
    void* proxy;                // 0x00
    Entry_1401d2200** map;      // 0x08
    uint64_t mapSize;           // 0x10
    uint64_t offset;            // 0x18
    uint64_t size;              // 0x20

    enum { BlockSize = 1 };

    bool empty() const { return size == 0; }
    uint64_t GetBlock(uint64_t off) const { return (off / BlockSize) & (mapSize - 1); }
    void pop_back()
    {
        if (!empty())
        {
            uint64_t newOffset = size + offset - 1;
            uint64_t block = GetBlock(newOffset);
            (map[block] + newOffset % BlockSize)->name.Tidy();
            if (--size == 0)
                offset = 0;
        }
    }

    void FUN_1401d2200();
};

void EntryDeque_1401d2200::FUN_1401d2200()
{
    while (!empty())
        pop_back();
    for (uint64_t count = mapSize; count > 0;)
    {
        --count;
        if (map[count])
            Free_1401d2200(map[count]);
    }
    if (map)
        Free_1401d2200(map);
    mapSize = 0;
    map = 0;
}
}   // namespace f4m_1401d2200

// @f4 0x1401d2360
namespace f4m_1401d2360 {
uint64_t FUN_142936d44();

uint64_t FUN_1401d2360(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return arg1;
    }
    FUN_142936d44();
    return arg1;
}
}   // namespace f4m_1401d2360

// @f4 0x1401d2380
namespace f4m_1401d2380 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2380(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2380

// @f4 0x1401d23c0
namespace f4m_1401d23c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d23c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d23c0

// @f4 0x1401d2400
namespace f4m_1401d2400 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2400(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2400

// @f4 0x1401d2440
namespace f4m_1401d2440 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2440(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2440

// @f4 0x1401d2480
namespace f4m_1401d2480 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2480(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2480

// @f4 0x1401d24c0
namespace f4m_1401d24c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d24c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d24c0

// @f4 0x1401d2500
namespace f4m_1401d2500 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2500(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2500

// @f4 0x1401d2540
namespace f4m_1401d2540 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2540(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2540

// @f4 0x1401d2580
namespace f4m_1401d2580 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2580(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2580

// @f4 0x1401d25c0
namespace f4m_1401d25c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d25c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d25c0

// @f4 0x1401d2600
namespace f4m_1401d2600 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2600(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2600

// @f4 0x1401d2640
namespace f4m_1401d2640 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401d2640(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401d2640

// @f4 0x1401d2710
namespace f4m_1401d2710 {
struct DispatchObject1401d2710 { const void* dispatch; };
extern const char DAT_142c5efb8[];

DispatchObject1401d2710* FUN_1401d2710(DispatchObject1401d2710* self)
{
    self->dispatch = DAT_142c5efb8;
    return self;
}
}   // namespace f4m_1401d2710

// @f4 0x1401d2730
namespace f4m_1401d2730 {
// Object whose vtable is installed here (src: RTTI GridArray).
struct GridArray {
    const void* const* vtable;
};

// vtable of GridArray (src: RTTI .?AVGridArray@@)
extern const void* const DAT_142c5efb8[];

// src: RTTI (constructor of GridArray with nothing to do but install its vtable)
void ConstructGridArray(GridArray* object)
{
    object->vtable = DAT_142c5efb8;
}
}   // namespace f4m_1401d2730

// @f4 0x1401d2750
namespace f4m_1401d2750 {
struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};


void FUN_1401d2750(Object* apThis)
{
	apThis->uc = 0xffffd8f0;
	apThis->u8 = 0xffffd8f0;
}
}   // namespace f4m_1401d2750

// @f4 0x1401d2770
namespace f4m_1401d2770 {
// Detaches every cell of the grid, row by row.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; virtual slots named by their offsets.
// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint32_t x, uint32_t y);   // detaches one cell

    void FUN_1401d2770();

    unsigned char unknown008[0x8];
    uint32_t sideLength;                 // cells along each side of the square grid
};

void GridArray::FUN_1401d2770()
{
    for (uint32_t x = 0; x < sideLength; ++x)
    {
        for (uint32_t y = 0; y < sideLength; ++y)
            unknown028(x, y);
    }
}
}   // namespace f4m_1401d2770

// @f4 0x1401d27e0
namespace f4m_1401d27e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_1401d27e0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1401d27e0

// @f4 0x1401d27f0
namespace f4m_1401d27f0 {
// Moves the grid to new coordinates: shifts it by the difference from the coordinates at +8 and +0xC (virtual at +0x20); whether it moved.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (GridArray); virtual slots and fields are named by their offset
class GridArray
{
public:
    virtual ~GridArray();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(int32_t dx, int32_t dy);

    bool FUN_1401d27f0(int32_t x, int32_t y);

    int32_t unknown008;   // 008
    int32_t unknown00C;   // 00C
};

bool GridArray::FUN_1401d27f0(int32_t x, int32_t y)
{
    int32_t dx = x - unknown008;
    int32_t dy = y - unknown00C;
    unknown020(dx, dy);
    return dx || dy;
}
}   // namespace f4m_1401d27f0

// @f4 0x1401d2840
namespace f4m_1401d2840 {
// Source: FNV fallout_shared/gridarray.cpp; target virtual layout verified.
class GridArray
{
  public:
    GridArray();
    virtual ~GridArray();
    int GetCenterX() const;
    int m_fCenterY() const;
    unsigned int GetGridDimension() const;
    void SetDimension(unsigned int dimension);
    virtual void DetachAllCells();
    virtual void AttachAllCells();
    virtual bool SetGridPosition(int x, int y);
    virtual void Shift(int x, int y);
    void FUN_1401d2840(int,int);
    virtual void Detach(unsigned int, unsigned int) = 0;
    virtual void ClearTileExtraPair(unsigned int, unsigned int) = 0;
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int) = 0;
    virtual void SwapTileExtraPair(unsigned int, unsigned int, unsigned int, unsigned int) = 0;

  protected:
    int iHorizontalPixelCenterObj;
    int iCenterPixelY;
    unsigned int uiDimension;
};

void GridArray::FUN_1401d2840(int aiShiftX, int aiShiftY)

{

    unsigned int j = 0;

    unsigned int i = 0;

    iHorizontalPixelCenterObj += aiShiftX;

    iCenterPixelY += aiShiftY;

    if ((unsigned int)abs(aiShiftX) >= uiDimension || (unsigned int)abs(aiShiftY) >= uiDimension)

    {

        DetachAllCells();

        return;

    }

    while (aiShiftX != 0)

    {

        if (aiShiftX < 0)

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = uiDimension - 1;

                Detach(j, i);

                for (; j > 0; --j)

                    MoveItem(j - 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiShiftX;

        }

        else

        {

            for (i = 0; i < uiDimension; ++i)

            {

                j = 0;

                Detach(j, i);

                for (; j < uiDimension - 1; ++j)

                    MoveItem(j + 1, i, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiShiftX;

        }

    }

    while (aiShiftY != 0)

    {

        if (aiShiftY < 0)

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = uiDimension - 1;

                Detach(j, i);

                for (; i > 0; --i)

                    MoveItem(j, i - 1, j, i);

                ClearTileExtraPair(j, i);

            }

            ++aiShiftY;

        }

        else

        {

            for (j = 0; j < uiDimension; ++j)

            {

                i = 0;

                Detach(j, i);

                for (; i < uiDimension - 1; ++i)

                    MoveItem(j, i + 1, j, i);

                ClearTileExtraPair(j, i);

            }

            --aiShiftY;

        }

    }

}
}   // namespace f4m_1401d2840

// @f4 0x1401d2a70
namespace f4m_1401d2a70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c5efb8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401d2a70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c5efb8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1401d2a70

// @f4 0x1401d2c30
namespace f4m_1401d2c30 {
struct MemoryManager;
struct GridCell;
struct GridCellArray;

struct GridSettings
{
    uint8_t settingsHeader[0x100d];
    bool releaseSharedCells;
};

struct ArraySize
{
    uint32_t count;
};

struct GridEntries
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    ArraySize size;
};

struct GridCellArray
{
    const void* dispatch;
    uint32_t width;
    uint32_t height;
    uint64_t gridOrigin;
    GridCell** cells;
    void* cellState;
    GridEntries activeEntries;
    GridEntries pendingEntries;
};

extern const void* DAT_142c5f118[];
extern GridSettings* DAT_1458cf080;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1401d2730(GridCellArray* grid);
void FUN_1401d27e0(GridCellArray* grid);
void FUN_1403c51b0();
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void FUN_141b111f0(GridEntries* entries);
void FUN_141b10fc0(ArraySize* size);
void FUN_141b11250(GridEntries* entries);

inline void DestroyEntries(GridEntries& entries)
{
    if (entries.entries)
    {
        FUN_141b111f0(&entries);
        entries.size.count = 0;
    }
    FUN_141b10fc0(&entries.size);
    FUN_141b11250(&entries);
}

void FUN_1401d2c30(GridCellArray* grid)
{
    grid->dispatch = DAT_142c5f118;
    FUN_1401d27e0(grid);
    if (DAT_1458cf080->releaseSharedCells)
        FUN_1403c51b0();

    GridCell** cells = grid->cells;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, cells, false);

    DestroyEntries(grid->pendingEntries);
    DestroyEntries(grid->activeEntries);
    return FUN_1401d2730(grid);
}
}   // namespace f4m_1401d2c30

// @f4 0x1401d2d00
namespace f4m_1401d2d00 {
class TESObjectCELL;

struct GridCellArray
{
    virtual ~GridCellArray();
    int32_t centerX;
    int32_t centerY;
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** FUN_1401d2d00(uint32_t x, uint32_t y) const;
};

TESObjectCELL** GridCellArray::FUN_1401d2d00(uint32_t x, uint32_t y) const
{
    if (x < length && y < length)
        return &cells[x * length + y];
    return nullptr;
}
}   // namespace f4m_1401d2d00

// @f4 0x1401d2d30
namespace f4m_1401d2d30 {
class DispatchInterface1401d2d30_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1401d2d30(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        if (!(static_cast<uint32_t>(arg3) >= value1)) {
            if (!(arg4 == 0)) {
                const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
                *reinterpret_cast<uint64_t*>(value2 + (static_cast<uint64_t>(((static_cast<uint32_t>(arg2) * value1) + static_cast<uint32_t>(arg3))) * 8)) = value3;
                return;
            }
            const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1401d2d30_26*>(arg1)->Invoke();
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_1401d2d30

// @f4 0x1401d2d70
namespace f4m_1401d2d70 {
struct Self
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();

    uint8_t  m_auGap08[8];
    uint32_t m_uWidth10;
    uint8_t  m_auGap14[4];
    void**   m_pData18;
};

void FUN_1401d2d70(Self* self, uint32_t x, uint32_t y, void* value)
{
    if (value)
    {
        void** p = (x < self->m_uWidth10 && y < self->m_uWidth10)
                 ? &self->m_pData18[x * self->m_uWidth10 + y]
                 : NULL;
        *p = value;
    }
    else
    {
        self->V6();
    }
}
}   // namespace f4m_1401d2d70

// @f4 0x1401d2db0
namespace f4m_1401d2db0 {
struct TESObjectCELL {
    uint8_t pad00[0x44];
    uint8_t cellState;
};

struct CellGrid {
    uint32_t length;
    TESObjectCELL** cells;

    TESObjectCELL** GetSlot(uint32_t x, uint32_t y)
    {
        if (x < length && y < length) {
            return &cells[y + length * x];
        }
        return 0;
    }
};

struct GridCellArray {
    uint8_t pad00[0x10];
    CellGrid grid;
};

bool FUN_1401d2db0(GridCellArray* self, uint32_t x, uint32_t y)
{
    TESObjectCELL* cell = *self->grid.GetSlot(x, y);
    if (cell != 0) {
        return cell->cellState == 8;
    }
    return false;
}
}   // namespace f4m_1401d2db0

// @f4 0x1401d2df0
namespace f4m_1401d2df0 {
struct Cell_1401d2df0
{
    char pad00[0x44];
    uint8_t state;              // 0x44
};

struct Grid_1401d2df0
{
    char pad00[0x10];
    uint32_t dimension;         // 0x10
    char pad14[4];
    Cell_1401d2df0** cells;     // 0x18

    bool FUN_1401d2df0();
};

bool Grid_1401d2df0::FUN_1401d2df0()
{
    uint32_t count = dimension * dimension;
    bool ready = true;
    for (uint32_t i = 0; i < count && ready; ++i)
    {
        Cell_1401d2df0* cell = cells[i];
        if (!cell || cell->state != 4)
            ready = false;
    }
    return ready;
}
}   // namespace f4m_1401d2df0

// @f4 0x1401d2e40
namespace f4m_1401d2e40 {
struct Object
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
    uint8_t unknown03c[0x14];
    uint32_t unknown050;
};

bool FUN_1401d2e40(Object* object)
{
    if (object->unknown050 == 0 && object->unknown038 == 0)
        return false;
    return true;
}
}   // namespace f4m_1401d2e40

// @f4 0x1401d2e60
namespace f4m_1401d2e60 {
void FUN_1401d2750();
void FUN_1403c5080();

void FUN_1401d2e60(void*, uint8_t value2)
{
    FUN_1401d2750();
    if (value2 != 0) {
        FUN_1403c5080();
    }
}
}   // namespace f4m_1401d2e60

// @f4 0x1401d2e90
namespace f4m_1401d2e90 {
// Kills every cell of the grid as any grid array does, then the cells' statics while the data handler is clearing its data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESDataHandler); clearingData after CommonLibF4 TESDataHandler.h
class TESDataHandler
{
public:
    unsigned char unknown000[0x100D];
    bool clearingData;   // 100D
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h id 711558; F4SE GameData.cpp)

void FUN_1403c51b0();   // kills the cells' statics

// src: RTTI (GridArray)
class GridArray
{
public:
    virtual ~GridArray();
    void FUN_1401d27e0();   // the grid array's own KillAll
};

// src: RTTI (GridCellArray)
class GridCellArray : public GridArray
{
public:
    void FUN_1401d2e90();
};

void GridCellArray::FUN_1401d2e90()
{
    GridArray::FUN_1401d27e0();
    if (DAT_1458cf080->clearingData)
        FUN_1403c51b0();
}
}   // namespace f4m_1401d2e90

// @f4 0x1401d2ec0
namespace f4m_1401d2ec0 {
struct GridPosition {
    float x;
    float y;
    float z;
};

struct GridMover {
    uint8_t unk00[0x58];
    GridPosition position;
    bool moving;
};

bool FUN_1401d27f0(GridMover* mover, int32_t cellX, int32_t cellY);
void FUN_1403c55d0(GridPosition* position);

// Moves to the given cell (4096 units per cell); false when the cell did not change.
bool FUN_1401d2ec0(GridMover* mover, int32_t cellX, int32_t cellY) {
    if (FUN_1401d27f0(mover, cellX, cellY)) {
        mover->position.x = static_cast<float>(cellX << 12);
        mover->position.y = static_cast<float>(cellY << 12);
        mover->position.z = 0.0f;
        FUN_1403c55d0(&mover->position);
        mover->moving = false;
        return true;
    }
    return false;
}
}   // namespace f4m_1401d2ec0
