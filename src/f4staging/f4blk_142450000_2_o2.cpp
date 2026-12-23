// src/f4staging/f4blk_142450000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x142452170
namespace f4m_142452170 {
extern "C" void FUN_14213f3f0(void* self);
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_142eeade0;

struct Cls_142452170 {
    void* vtable;
    uint64_t unk08;
};

extern "C" Cls_142452170* FUN_142452170(Cls_142452170* self, uint32_t flags)
{
    FUN_14213f3f0(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &DAT_142eeade0;
    if (flags & 1) {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142452170

// @f4 0x1424521b0
namespace f4m_1424521b0 {
void FUN_1424523e0();

void FUN_1424521b0(void)
{
    FUN_1424523e0();
    return;
}
}   // namespace f4m_1424521b0

// @f4 0x1424521c0
namespace f4m_1424521c0 {
struct Object;

struct Member8_Object
{
	char data[0x240];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u248;
	unsigned __int64 u250;
	unsigned __int64 u258;
	unsigned __int64 u260;
	char pad268[0x8];
	unsigned __int64 u270;
	unsigned __int64 u278;
	char pad280[0x8];
	unsigned __int64 u288;
	unsigned __int64 u290;
	unsigned int u298;
	unsigned __int64 u29c;
	unsigned int u2a4;
	unsigned int u2a8;
	unsigned int u2ac;
	unsigned int u2b0;
	unsigned int u2b4;
	unsigned __int64 u2b8;
	unsigned __int64 u2c0;
	unsigned __int64 u2c8;
};
#pragma pack(pop)

unsigned __int64 FUN_14213f3f0(void*);

void FUN_1424521c0(Object* apThis)
{
	apThis->u258 = 0;
	apThis->u250 = 0;
	apThis->u248 = 0;
	apThis->u260 = 0;
	apThis->u270 = 0;
	apThis->u278 = 0;
	apThis->u288 = 0;
	apThis->u290 = 0;
	unsigned __int64 r0 = FUN_14213f3f0(&apThis->k8);
	unsigned __int64 v0 = r0;
	apThis->u298 = 0x7fffffff;
	apThis->u29c = 0x7fffffff;
	apThis->u2a4 = 0;
	apThis->u2a8 = 0x7fffffff;
	apThis->u2ac = 0x7fffffff;
	apThis->u2b0 = 0x80000001;
	apThis->u2b4 = 0x80000001;
	apThis->u2b8 = 0;
	apThis->u2c0 = 0;
	apThis->u2c8 = 0;
}
}   // namespace f4m_1424521c0

// @f4 0x1424522c0
namespace f4m_1424522c0 {
extern "C" void FUN_1424530b0(void* self, uint32_t a, uint32_t b, uint32_t c, uint32_t d);

struct Cls_1424522c0 {
    uint8_t unk00[0x2b8];
    uint32_t f2b8;
    uint32_t f2bc;
    uint32_t f2c0;
    uint32_t f2c4;
};

extern "C" void FUN_1424522c0(Cls_1424522c0* self)
{
    uint32_t edx = self->f2c0;
    uint32_t r9d = self->f2b8;
    if (edx != r9d || self->f2c4 != self->f2bc) {
        uint32_t eax = self->f2bc;
        uint32_t r8d = self->f2c4;
        FUN_1424530b0(self, edx, r8d, r9d, eax);
        self->f2c0 = self->f2b8;
        self->f2c4 = self->f2bc;
    }
}
}   // namespace f4m_1424522c0

// @f4 0x142452320
namespace f4m_142452320 {
// Does nothing (an empty override or callback).
void FUN_142452320()
{
}
}   // namespace f4m_142452320

// @f4 0x142452330
namespace f4m_142452330 {
// Returns the float at +0x2C8.

struct Object142452330
{
	float FUN_142452330() const;

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	float unk2C8;  // 2C8
};

float Object142452330::FUN_142452330() const
{
	return unk2C8;
}
}   // namespace f4m_142452330

// @f4 0x142452340
namespace f4m_142452340 {
float FUN_142452340(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x2cc);
}
}   // namespace f4m_142452340

// @f4 0x142452350
namespace f4m_142452350 {
// Does nothing (an empty override or callback).
void FUN_142452350()
{
}
}   // namespace f4m_142452350

// @f4 0x142452360
namespace f4m_142452360 {
// Returns a null value for this interface slot.
int FUN_142452360()
{
    return 0;
}
}   // namespace f4m_142452360

// @f4 0x142452370
namespace f4m_142452370 {
// Returns a null value for this interface slot.
int FUN_142452370()
{
    return 0;
}
}   // namespace f4m_142452370

// @f4 0x142452380
namespace f4m_142452380 {
// Returns a null value for this interface slot.
int FUN_142452380()
{
    return 0;
}
}   // namespace f4m_142452380

// @f4 0x142452390
namespace f4m_142452390 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142452390(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142452390

// @f4 0x1424523a0
namespace f4m_1424523a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1424523a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1424523a0

// @f4 0x1424523b0
namespace f4m_1424523b0 {
// Does nothing (an empty override or callback).
void FUN_1424523b0()
{
}
}   // namespace f4m_1424523b0

// @f4 0x1424523c0
namespace f4m_1424523c0 {
// Returns a null value for this interface slot.
int FUN_1424523c0()
{
    return 0;
}
}   // namespace f4m_1424523c0

// @f4 0x1424523d0
namespace f4m_1424523d0 {
// Stub that always returns zero.
int FUN_1424523d0()
{
    return 0;
}
}   // namespace f4m_1424523d0

// @f4 0x1424523e0
namespace f4m_1424523e0 {
// The position block of the owning object: fixed-point (1/256 units) and floating-point copies.
struct FixedPosition
{
    int32_t fixedX;
    int32_t fixedY;
    float x;
    float y;
};

class PositionedObject;
void FUN_1424530b0(PositionedObject* object, int32_t oldX, int32_t oldY, int32_t newX, int32_t newY);

class PositionedObject
{
public:
    void FUN_1424523e0(float x, float y);
};

// Sets the position, converts it to 1/256 fixed point and moves the object from the old fixed position to the new one.
void PositionedObject::FUN_1424523e0(float x, float y)
{
    FixedPosition* position = (FixedPosition*)((char*)this + 0x2c0);
    position->x = x;
    position->y = y;
    int32_t newX = (int32_t)(x * 256.0f);
    int32_t newY = (int32_t)(y * 256.0f);
    FUN_1424530b0(this, position->fixedX, position->fixedY, newX, newY);
    position->fixedY = newY;
    position->fixedX = newX;
}
}   // namespace f4m_1424523e0

// @f4 0x142452450
namespace f4m_142452450 {
extern "C" float DAT_142c4b1d0;

struct FUN_142452450_Struct
{
    uint8_t unk000[0x2b8];
    int32_t unk2b8;
    int32_t unk2bc;
    int32_t unk2c0;
    int32_t unk2c4;
    float unk2c8;
    float unk2cc;
};

extern "C" void FUN_142452450(FUN_142452450_Struct* self, float x, float y)
{
    self->unk2c8 = x;
    x *= DAT_142c4b1d0;
    self->unk2cc = y;
    y *= DAT_142c4b1d0;
    int32_t ix = static_cast<int32_t>(x);
    self->unk2c0 = ix;
    self->unk2b8 = ix;
    int32_t iy = static_cast<int32_t>(y);
    self->unk2c4 = iy;
    self->unk2bc = iy;
}
}   // namespace f4m_142452450

// @f4 0x1424524a0
namespace f4m_1424524a0 {
struct Element
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142452c60(Object* object, uint64_t blockIndex);

void FUN_1424524a0(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142452c60(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_1424524a0

// @f4 0x142452510
namespace f4m_142452510 {
struct Arena;
struct Entry;

void* FUN_14207ffe0(Arena* arena, size_t bytes);
void* FUN_142936d38(void* destination, int value, size_t bytes);
void* FUN_142936d44(void* destination, const void* source, size_t bytes);

struct ArenaArray
{
    Arena* arena;
    size_t size;
    Entry** entries;

    void FUN_142452510(size_t newSize);
};

void ArenaArray::FUN_142452510(size_t newSize)
{
    if (newSize > size)
    {
        const size_t bytes = newSize * sizeof(*entries);
        Entry** resized = static_cast<Entry**>(FUN_14207ffe0(arena, bytes));
        FUN_142936d38(resized, 0, bytes);
        if (entries && size)
            FUN_142936d44(resized, entries, size * sizeof(*entries));
        entries = resized;
        size = newSize;
        return;
    }
    size = newSize;
}
}   // namespace f4m_142452510

// @f4 0x1424525b0
namespace f4m_1424525b0 {
// FUN_1424525b0: sets the length of an array of pointers. Growing takes a new block from the array's heap
// (FUN_14207ffe0), clears it, copies the old pointers into it and keeps it (the old block is left as it is); shrinking
// only changes the length. The array and its heap are private stand-ins in own words.

class ArrayHeap
{
public:
    void* FUN_14207ffe0(size_t size);
};

class PointerArray
{
public:
    void FUN_1424525b0(size_t length);

    ArrayHeap* heap;
    size_t count;
    void** items;
};

void PointerArray::FUN_1424525b0(size_t length)
{
    if (length > count)
    {
        size_t size = length * sizeof(void*);
        void** grown = static_cast<void**>(heap->FUN_14207ffe0(size));
        memset(grown, 0, size);
        if (items && count)
            memcpy(grown, items, count * sizeof(void*));
        items = grown;
    }
    count = length;
}
}   // namespace f4m_1424525b0

// @f4 0x142452650
namespace f4m_142452650 {
struct Object;

struct Object
{
	char pad00[0x34];
	float f34;
};

unsigned __int64 FUN_142453600(Object*, unsigned int, float);

void FUN_142452650(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_142453600(apThis, 0, afArg1);
	unsigned __int64 v0 = r0;
	apThis->f34 = afArg1;
}
}   // namespace f4m_142452650

// @f4 0x142452680
namespace f4m_142452680 {
struct Object;

struct Object
{
	char pad00[0x38];
	float f38;
};

unsigned __int64 FUN_142453600(Object*, unsigned int, float);

void FUN_142452680(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_142453600(apThis, 1, afArg1);
	unsigned __int64 v0 = r0;
	apThis->f38 = afArg1;
}
}   // namespace f4m_142452680

// @f4 0x1424526b0
namespace f4m_1424526b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Rasterizer.cpp, Rasterizer::SortCells
// src: Scaleform GFx 4.3.28, Src/Render/Render_Containers.h (ArrayPaged, ArrayUnsafe), Src/Kernel/SF_Alg.h (ArrayAdaptor)
// src: PC_PDB_2019 0x1424526b0

extern "C" void* memset(void*, int, size_t);

namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    void PushBack(const T& val);

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }

private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

template<class T> class ArrayUnsafe
{
public:
    typedef T ValueType;

    void Resize(UPInt size);

    void Zero()
    {
        memset(Array, 0, sizeof(T) * Size);
    }

    UPInt GetSize() const
    {
        return Size;
    }

    const T& operator [] (UPInt i) const { return Array[i]; }
          T& operator [] (UPInt i)       { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};

class Rasterizer;

} // Render

namespace Alg {

template<class T> class ArrayAdaptor
{
public:
    typedef T ValueType;
    ArrayAdaptor() : Data(0), Size(0) {}
    ArrayAdaptor(T* ptr, UPInt size) : Data(ptr), Size(size) {}
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    T*    Data;
    UPInt Size;
};

template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);

template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}

} // Alg

namespace Render {

class Rasterizer
{
public:
    struct Cell
    {
        int x, y, Cover, Area;
    };

    struct SortedY
    {
        unsigned Start, Count;
    };

    bool SortCells();

    static bool FUN_142452d90(const Cell* a, const Cell* b);

    char    pad0[576];
    ArrayPaged<Cell, 4, 16>  Cells;
    ArrayUnsafe<Cell*>       SortedCells;
    ArrayUnsafe<SortedY>     SortedYs;
    Cell    CurrCell;
    int     MinX;
    int     MinY;
    int     MaxX;
    int     MaxY;
};

bool Rasterizer::SortCells()
{
    if(CurrCell.Area | CurrCell.Cover)
    {
        Cells.PushBack(CurrCell);
    }
    CurrCell.x     = 0x7FFFFFFF;
    CurrCell.y     = 0x7FFFFFFF;
    CurrCell.Cover = 0;
    CurrCell.Area  = 0;

    if(Cells.GetSize() == 0)
        return false;
    if(SortedYs.GetSize())
        return true;

    SortedCells.Resize(Cells.GetSize());

    SortedYs.Resize(MaxY - MinY + 1);
    SortedYs.Zero();

    unsigned i;

    for(i = 0; i < Cells.GetSize(); i++)
    {
        SortedYs[Cells[i].y - MinY].Start++;
    }

    unsigned start = 0;
    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        unsigned v = SortedYs[i].Start;
        SortedYs[i].Start = start;
        start += v;
    }

    for(i = 0; i < Cells.GetSize(); i++)
    {
        Cell*       pcell = &Cells[i];
        SortedY&    currY = SortedYs[pcell->y - MinY];
        SortedCells[currY.Start + currY.Count] = pcell;
        ++currY.Count;
    }

    for(i = 0; i < SortedYs.GetSize(); i++)
    {
        const SortedY& currY = SortedYs[i];
        if(currY.Count)
        {
            Alg::ArrayAdaptor<Cell*> sortedCells(&SortedCells[currY.Start], currY.Count);
            Alg::QuickSort(sortedCells, FUN_142452d90);
        }
    }
    return true;
}

}}
}   // namespace f4m_1424526b0

// @f4 0x1424528c0
namespace f4m_1424528c0 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_1424528c0(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_1424528c0

// @f4 0x1424528e0
namespace f4m_1424528e0 {
// src: PC_PDB_2019 0x1424528e0

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const;

	unsigned int CalcAlpha(int area, int gammaIdx) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		if (cover > 255)
			cover = 255;
		return GammaLut[gammaIdx][cover];
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[2][256];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanline(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, int gammaIdx) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			unsigned int a = CalcAlpha((cover << 9) - area, gammaIdx);
			unsigned char* p = pRaster + (x - MinX) * numChannels;
			for (unsigned int i = 0; i < numChannels; ++i)
				p[i] = a;
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				unsigned int a = CalcAlpha(cover << 9, gammaIdx);
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace f4m_1424528e0

// @f4 0x142452a90
namespace f4m_142452a90 {
// src: PC_PDB_2019 0x142452a90

namespace Scaleform {

class MemoryHeap;

namespace Render {

struct LinearHeap {
	MemoryHeap* pHeap;
	unsigned __int64 Granularity;
	void* pPagePool;
	void* pLastPage;
	unsigned __int64 MaxPages;
};

struct TessBase {
	void* unk00;
};

template<class T>
struct ArrayUnsafe {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	T* Array;
};

template<class T>
struct ArrayPaged {
	LinearHeap* pHeap;
	unsigned __int64 Size;
	unsigned __int64 NumPages;
	unsigned __int64 MaxPages;
	T** Pages;
};

class Rasterizer : public TessBase {
public:
	struct Cell {
		int x;
		int y;
		int Cover;
		int Area;
	};

	struct SortedY {
		unsigned int Start;
		unsigned int Count;
	};

	enum FillRuleType {
		FillNonZero,
		FillEvenOdd
	};

	void SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const;

	int CalcAlpha(int area) const
	{
		int cover = area >> 9;
		if (cover < 0)
			cover = -cover;
		if (FillRule == FillEvenOdd) {
			cover &= 0x1ff;
			if (cover > 0x100)
				cover = 0x200 - cover;
		}
		return cover;
	}

	LinearHeap LHeap;
	FillRuleType FillRule;
	float Gamma1;
	float Gamma2;
	unsigned char GammaLut[512];
	ArrayPaged<Cell> Cells;
	ArrayUnsafe<Cell*> SortedCells;
	ArrayUnsafe<SortedY> SortedYs;
	Cell CurrCell;
	int MinX;
	int MinY;
	int MaxX;
	int MaxY;
	int StartX;
	int StartY;
	int LastX;
	int LastY;
	float LastXf;
	float LastYf;
};

void Rasterizer::SweepScanlineThreshold(unsigned int scanline, unsigned char* pRaster, unsigned int numChannels, unsigned int threshold) const
{
	if (scanline >= SortedYs.Size)
		return;

	unsigned int numCells = SortedYs.Array[scanline].Count;
	Cell* const* cells = &SortedCells.Array[SortedYs.Array[scanline].Start];
	int cover = 0;

	while (numCells) {
		const Cell* cell = *cells;
		int x = cell->x;
		int area = cell->Area;
		cover += cell->Cover;

		while (--numCells) {
			cell = *++cells;
			if (cell->x != x)
				break;
			area += cell->Area;
			cover += cell->Cover;
		}

		if (area) {
			int alpha = CalcAlpha((cover << 9) - area);
			int a = alpha <= (int)threshold ? 0 : 255;
			if (a) {
				unsigned char* p = pRaster + (x - MinX) * numChannels;
				for (unsigned int i = 0; i < numChannels; ++i)
					p[i] = (unsigned char)a;
			}
			++x;
		}

		if (numCells) {
			if (cell->x > x) {
				int alpha = CalcAlpha(cover << 9);
				int a = alpha <= (int)threshold ? 0 : 255;
				if (a)
					memset(pRaster + (x - MinX) * numChannels, a, (cell->x - x) * numChannels);
			}
		}
	}
}

}
}
}   // namespace f4m_142452a90

// @f4 0x142452c30
namespace f4m_142452c30 {
// Does nothing (an empty override or callback).
void FUN_142452c30()
{
}
}   // namespace f4m_142452c30

// @f4 0x142452c40
namespace f4m_142452c40 {
extern "C" {
    struct TargetObject {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    };

    extern void FUN_142936d38(void* dest, void* src, size_t count);
}

void FUN_142452c40(TargetObject* rcx) {
    void* r8 = (void*)rcx->unk08;
    void* rcx_val = (void*)rcx->unk10;
    size_t edx = 0;
    size_t count = (size_t)r8 << 3;

    FUN_142936d38(rcx_val, (void*)edx, count);
}
}   // namespace f4m_142452c40

// @f4 0x142452c60
namespace f4m_142452c60 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSize100_142452c60(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x100);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142452c60

// @f4 0x142452d90
namespace f4m_142452d90 {
bool FUN_142452d90(const int* left, const int* right)
{
    return *left < *right;
}
}   // namespace f4m_142452d90

// @f4 0x142452da0
namespace f4m_142452da0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142452c60(Object* object, uint64_t blockIndex);

Element* FUN_142452da0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        FUN_142452c60(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142452da0

// @f4 0x142452de0
namespace f4m_142452de0 {
struct RasterizerCell
{
    int x;
    int y;
    int Cover;
    int Area;
};

void FUN_1424524a0(void* cells, RasterizerCell* cell);

struct Rasterizer
{
    char pad0[0x240];
    char Cells[0x58];
    RasterizerCell CurrCell;

    __forceinline void setCurrCell(int cellX, int cellY)
    {
        if ((CurrCell.x - cellX) | (CurrCell.y - cellY))
        {
            if (CurrCell.Area | CurrCell.Cover)
            {
                FUN_1424524a0(Cells, &CurrCell);
            }
            CurrCell.x = cellX;
            CurrCell.y = cellY;
            CurrCell.Cover = 0;
            CurrCell.Area = 0;
        }
    }
};

// Scaleform::Render::Rasterizer::horLine  // src: PDB 1.10.155
void FUN_142452de0(Rasterizer* self, int ey, int x1, int y1, int x2, int y2)
{
    int ex1 = x1 >> 8;
    int ex2 = x2 >> 8;
    int fx1 = x1 & 0xff;
    int fx2 = x2 & 0xff;

    int delta, p, first, dx;
    int incr, lift, mod, rem;

    // Trivial case. Happens often.
    if (y1 == y2)
    {
        self->setCurrCell(ex2, ey);
        return;
    }

    // Everything is located in a single cell.
    if (ex1 == ex2)
    {
        delta = y2 - y1;
        self->CurrCell.Cover += delta;
        self->CurrCell.Area += (fx1 + fx2) * delta;
        return;
    }

    // A run of adjacent cells on the same horizontal line.
    p = (256 - fx1) * (y2 - y1);
    first = 256;
    incr = 1;
    dx = x2 - x1;
    if (dx < 0)
    {
        p = fx1 * (y2 - y1);
        first = 0;
        incr = -1;
        dx = -dx;
    }

    delta = p / dx;
    mod = p % dx;
    if (mod < 0)
    {
        delta--;
        mod += dx;
    }

    self->CurrCell.Cover += delta;
    self->CurrCell.Area += (fx1 + first) * delta;

    ex1 += incr;
    self->setCurrCell(ex1, ey);
    y1 += delta;

    if (ex1 != ex2)
    {
        p = 256 * (y2 - y1 + delta);
        lift = p / dx;
        rem = p % dx;
        if (rem < 0)
        {
            lift--;
            rem += dx;
        }
        mod -= dx;

        while (ex1 != ex2)
        {
            delta = lift;
            mod += rem;
            if (mod >= 0)
            {
                mod -= dx;
                delta++;
            }
            self->CurrCell.Cover += delta;
            self->CurrCell.Area += 256 * delta;
            y1 += delta;
            ex1 += incr;
            self->setCurrCell(ex1, ey);
        }
    }

    delta = y2 - y1;
    self->CurrCell.Cover += delta;
    self->CurrCell.Area += (fx2 - first + 256) * delta;
}
}   // namespace f4m_142452de0
