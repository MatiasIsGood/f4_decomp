// src/f4staging/f4blk_142390000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstddef>
#include <cstdint>

// @f4 0x142390010
namespace f4m_142390010 {
void** FUN_142390010(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142390010

// @f4 0x142390030
namespace f4m_142390030 {
struct FUN_142390030_Item
{
    uint8_t data[0x18];
};

// Reasoned: a paged array (16 items per page, page table at 0x20); item i.
struct FUN_142390030_Array
{
    FUN_142390030_Item* FUN_142390030(uint64_t index);

    uint8_t               unk00[0x20];
    FUN_142390030_Item** pages; // 0x20
};

FUN_142390030_Item* FUN_142390030_Array::FUN_142390030(uint64_t index)
{
    return &pages[index >> 4][index & 0xf];
}
}   // namespace f4m_142390030

// @f4 0x142390050
namespace f4m_142390050 {
void** FUN_142390050(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142390050

// @f4 0x142390070
namespace f4m_142390070 {
void** FUN_142390070(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<void****>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142390070

// @f4 0x142390090
namespace f4m_142390090 {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* FUN_142390090(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142390090

// @f4 0x1423900b0
namespace f4m_1423900b0 {
namespace Scaleform { namespace Render {

template <class T, unsigned PageShift, unsigned PageSize>
struct ArrayPaged {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    T** pages;

    const T& operator[](size_t index) const {
        return pages[index >> PageShift][index & (PageSize - 1)];
    }
};

class Hairliner {
public:
    struct SrcVertexType {
        float x;
        float y;
    };

    struct CmpScanbeams {
        const ArrayPaged<SrcVertexType, 4, 16>& Ver;
        bool operator()(unsigned int left, unsigned int right) const;
    };
};

// src: PC_PDB_2019 0x1423900b0
bool Hairliner::CmpScanbeams::operator()(unsigned int left, unsigned int right) const
{
    return Ver[left].y < Ver[right].y;
}

}}
}   // namespace f4m_1423900b0

// @f4 0x1423900f0
namespace f4m_1423900f0 {
void FUN_140003110(void *object);

extern void *DAT_142eeade0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1423900f0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeade0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1423900f0

// @f4 0x142390120
namespace f4m_142390120 {
extern "C" void FUN_1423922f0(void* self, uint64_t count);

struct Cls_142390120 {
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void** unk60;
};

extern "C" void FUN_142390120(Cls_142390120* self, float a, float b)
{
    uint64_t rdi = self->unk50 >> 4;
    Cls_142390120* rbx = reinterpret_cast<Cls_142390120*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    float pair[2];
    pair[0] = a;
    pair[1] = b;
    if (rdi >= *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x10)) {
        FUN_1423922f0(rbx, rdi);
    }
    uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
    void** rcx = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
    uint64_t rax = *reinterpret_cast<uint64_t*>(pair);
    void* slot = rcx[rdi];
    edx &= 0xf;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(slot) + static_cast<uint64_t>(edx) * 8) = rax;
    ++*reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8);
}
}   // namespace f4m_142390120

// @f4 0x142390220
namespace f4m_142390220 {
extern void FUN_14213f3f0(void* owner);

struct BoundsTableEntry142390220 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void Reset()
    {
        unk18 = 0;
        unk10 = 0;
        unk08 = 0;
        unk20 = 0;
    }
};

struct BoundsTable142390220 {
    void* vtable;
    void* owner;
    char pad10[0x10];
    BoundsTableEntry142390220 entriesA[4];
    int unkC0;
    BoundsTableEntry142390220 entriesB[5];
    void* unk190;
    char pad198[0x8];
    float minX;
    float minY;
    float maxX;
    float maxY;
    BoundsTableEntry142390220 entriesC[6];
};

// src: no supportable name found (no RTTI, strings or named callers); clears every entry and the bounds, then hands off to the owner
void FUN_142390220(BoundsTable142390220* set)
{
    for (int i = 0; i < 4; ++i) {
        set->entriesA[i].Reset();
    }
    set->unkC0 = 0;
    for (int i = 0; i < 5; ++i) {
        set->entriesB[i].Reset();
    }
    set->unk190 = 0;
    for (int i = 0; i < 6; ++i) {
        set->entriesC[i].Reset();
    }
    set->minX = 1e30f;
    set->minY = 1e30f;
    set->maxX = -1e30f;
    set->maxY = -1e30f;
    FUN_14213f3f0(set->owner);
}
}   // namespace f4m_142390220

// @f4 0x1423903f0
namespace f4m_1423903f0 {
class StandInClass {
public:
    void FUN_1423903f0();
};

void StandInClass::FUN_1423903f0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423903f0

// @f4 0x142390410
namespace f4m_142390410 {
class StandInClass {
public:
    void FUN_142390410();
};

void StandInClass::FUN_142390410()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390410

// @f4 0x142390430
namespace f4m_142390430 {
class StandInClass {
public:
    void FUN_142390430();
};

void StandInClass::FUN_142390430()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390430

// @f4 0x142390450
namespace f4m_142390450 {
class StandInClass {
public:
    void FUN_142390450();
};

void StandInClass::FUN_142390450()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390450

// @f4 0x142390470
namespace f4m_142390470 {
class StandInClass {
public:
    void FUN_142390470();
};

void StandInClass::FUN_142390470()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390470

// @f4 0x142390490
namespace f4m_142390490 {
class StandInClass {
public:
    void FUN_142390490();
};

void StandInClass::FUN_142390490()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390490

// @f4 0x1423904b0
namespace f4m_1423904b0 {
class StandInClass {
public:
    void FUN_1423904b0();
};

void StandInClass::FUN_1423904b0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423904b0

// @f4 0x1423904d0
namespace f4m_1423904d0 {
class StandInClass {
public:
    void FUN_1423904d0();
};

void StandInClass::FUN_1423904d0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423904d0

// @f4 0x1423904f0
namespace f4m_1423904f0 {
class StandInClass {
public:
    void FUN_1423904f0();
};

void StandInClass::FUN_1423904f0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423904f0

// @f4 0x142390510
namespace f4m_142390510 {
class StandInClass {
public:
    void FUN_142390510();
};

void StandInClass::FUN_142390510()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142390510

// @f4 0x142390530
namespace f4m_142390530 {
struct RingDeque_142390530;
void FUN_1423922f0(RingDeque_142390530* self, uint64_t block);

struct RingDeque_142390530
{
    const uint64_t& At(uint64_t index) const
    {
        return map[index >> 4][index & 0xf];
    }

    void PushBack(const uint64_t& value)
    {
        uint64_t block = size >> 4;
        if (block >= blockCount)
            FUN_1423922f0(this, block);
        map[block][size & 0xf] = value;
        ++size;
    }

    void* pad00;
    uint64_t size;              // 0x08
    uint64_t blockCount;        // 0x10
    void* pad18;
    uint64_t** map;             // 0x20
};

struct Queue_142390530
{
    char pad00[0x48];
    RingDeque_142390530 entries;    // 0x48
    char pad70[0xc0 - 0x70];
    uint32_t readIndex;             // 0xc0

    void FUN_142390530();
};

void Queue_142390530::FUN_142390530()
{
    entries.PushBack(entries.At(readIndex));
}
}   // namespace f4m_142390530

// @f4 0x1423905e0
namespace f4m_1423905e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423905e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void CutAt(UPInt size)
    {
        if(size < Size) Size = size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class Hairliner : public TessBase
{
public:
    struct SrcVertexType
    {
    };
    struct OutVertexType
    {
    };
    struct TriangleType
    {
    };
private:
    struct PathType
    {
        unsigned    start;
        unsigned    end;
    };
public:
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    LinearHeap*                             pHeap;
    CoordType                               Epsilon;
    CoordType                               IntersectionEpsilon;
    CoordType                               Width;
    ArrayPaged<PathType, 4, 4>              Paths;
    SrcVertexArray                          SrcVertices;
    ArrayPaged<OutVertexType, 4, 16>        OutVertices;
    ArrayPaged<TriangleType, 4, 16>         Triangles;
    unsigned                                LastVertex;
};
}}
namespace Scaleform { namespace Render {
void Hairliner::FinalizePath(unsigned, unsigned, bool, bool)
{
    if((unsigned)SrcVertices.GetSize() < LastVertex + 2)
    {
        SrcVertices.CutAt(LastVertex);
        return;
    }
    PathType path;
    path.start = LastVertex;
    path.end   = (unsigned)SrcVertices.GetSize() - 1;
    Paths.PushBack(path);
    LastVertex = (unsigned)SrcVertices.GetSize();
}
}}
}   // namespace f4m_1423905e0

// @f4 0x142390670
namespace f4m_142390670 {
struct FUN_142390670_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142390670_Deque
{
    float FUN_142390670() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    FUN_142390670_Entry**   map;   // 0x68
};

float FUN_142390670_Deque::FUN_142390670() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142390670

// @f4 0x1423906a0
namespace f4m_1423906a0 {
struct FUN_1423906a0_Entry
{
    float    first;
    float    value;
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_1423906a0_Deque
{
    float FUN_1423906a0() const;

    uint8_t          unk00[0x50];
    uint64_t         count; // 0x50
    uint8_t          unkPad[0x10];
    FUN_1423906a0_Entry**   map;   // 0x68
};

float FUN_1423906a0_Deque::FUN_1423906a0() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423906a0

// @f4 0x1423906d0
namespace f4m_1423906d0 {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x78];
	unsigned int u78;
};



void FUN_1423906d0(Object* apThis, void*, Arg2* apArg2)
{
	apArg2->u4 = 1;
	apArg2->u0 = 0;
	apArg2->uc = 0;
	apArg2->u14 = 0;
	unsigned int v0 = apThis->u78;
	apArg2->u18 = v0;
}
}   // namespace f4m_1423906d0

// @f4 0x1423906f0
namespace f4m_1423906f0 {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

bool FUN_1423906f0(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1423906f0

// @f4 0x142390700
namespace f4m_142390700 {
struct Obj {
    char m_pad[0xa0];
    int m_value;
};

int FUN_142390700(Obj* self) { return self->m_value; }
}   // namespace f4m_142390700

// @f4 0x142390710
namespace f4m_142390710 {
struct Record_142390710
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
};
int FUN_142390710(const Record_142390710* record)
{
    return record->unk78;
}
}   // namespace f4m_142390710

// @f4 0x142390720
namespace f4m_142390720 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390720(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390720

// @f4 0x142390730
namespace f4m_142390730 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390730(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390730

// @f4 0x142390740
namespace f4m_142390740 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390740(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390740

// @f4 0x142390750
namespace f4m_142390750 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390750(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390750

// @f4 0x142390760
namespace f4m_142390760 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390760(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390760

// @f4 0x142390770
namespace f4m_142390770 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390770(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390770

// @f4 0x142390780
namespace f4m_142390780 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390780(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390780

// @f4 0x142390790
namespace f4m_142390790 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_142390790(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_142390790

// @f4 0x1423907a0
namespace f4m_1423907a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423907a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423907a0

// @f4 0x1423907b0
namespace f4m_1423907b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423907b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423907b0

// @f4 0x1423907c0
namespace f4m_1423907c0 {
struct Object2_1423907c0 {
    uint16_t unk00;  
    uint16_t unk02;  
    uint16_t unk04;  
    uint16_t unk06;  
    uint16_t unk08;  
    uint16_t unk0a;  
};

struct Object_1423907c0 {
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
    Object2_1423907c0** blocks;  
};

void FUN_1423907c0(Object_1423907c0* object, void* unused, uint16_t* out, uint32_t base, uint32_t count)
{
    uint32_t i = 0;
    if (count != 0) {
        do {
            uint32_t index = i + base;
            ++i;
            Object2_1423907c0* entry = &object->blocks[index >> 4][index & 0xf];
            *out++ = entry->unk00;
            *out++ = entry->unk04;
            *out++ = entry->unk08;
        } while (i < count);
    }
}
}   // namespace f4m_1423907c0

// @f4 0x142390840
namespace f4m_142390840 {
struct Object_142390840
{
    uint8_t unk00[0x78];
    uint32_t value; // 0x78
};

// Returns the 32-bit field at offset 0x78.
uint32_t FUN_142390840(const Object_142390840* object)
{
    return object->value;
}
}   // namespace f4m_142390840

// @f4 0x142390850
namespace f4m_142390850 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class Hairliner : public TessBase {
public:
    struct OutVertexType {
        float x;
        float y;
        uint32_t alpha;
    };

    LinearHeap* pHeap;
    float Epsilon;
    float IntersectionEpsilon;
    float Width;
    uint8_t unk20[0x50];
    ArrayPaged<OutVertexType, 4, 16> OutVertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x142390850
uint32_t Hairliner::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= OutVertices.GetSize()) {
            break;
        }
        const OutVertexType& v = OutVertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = 1;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142390850

// @f4 0x142390ab0
namespace f4m_142390ab0 {
// A segmented array of pointers: 16 items per block.
struct BlockList142390ab0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142390ab0(void* const& item);
};
// Make room for block `block`.
void FUN_142391df0(BlockList142390ab0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142390ab0::FUN_142390ab0(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_142391df0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142390ab0

// @f4 0x142390b10
namespace f4m_142390b10 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142391e90(Container* container, uint64_t index);

void FUN_142390b10(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_142391e90(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142390b10

// @f4 0x142390b80
namespace f4m_142390b80 {
struct Elem20_142390b80 {
    uint32_t d[5];
};

extern "C" void FUN_142391f30(uint64_t* p, uint64_t blockIdx);

struct Table_142390b80 {
    uint64_t unk00;
    uint64_t count;
    uint64_t blockCap;
    uint64_t unk18;
    Elem20_142390b80** pages;
};

void target_142390b80(Table_142390b80* self, const Elem20_142390b80& item) {
    uint64_t block = self->count >> 2;
    if (block >= self->blockCap) {
        FUN_142391f30(&self->unk00, block);
    }
    self->pages[block][self->count & 3] = item;
    ++self->count;
}
}   // namespace f4m_142390b80

// @f4 0x142390c00
namespace f4m_142390c00 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142391fd0(Container* container, uint64_t blockIndex);

void FUN_142390c00(Container* container, Element* source)
{
    uint64_t blockIndex = container->count >> 4;
    if (blockIndex >= container->capacity)
        FUN_142391fd0(container, blockIndex);
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[blockIndex];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown008 = source->unknown008;
    dest->unknown010 = source->unknown010;
    ++container->count;
}
}   // namespace f4m_142390c00

// @f4 0x142390c70
namespace f4m_142390c70 {
// Scaleform's paged array: appends one element of the hairliner's monotone chains, allocating the page the new
// element falls into first when that page does not exist yet (pages of 16 elements).
// Names from the PDB (src: PDB 1.10.155): ArrayPaged with PushBack, allocPage (in a comment) and its members,
// Hairliner::MonoChainType and its members, SrcEdgeType, LinearHeap. Compared with the Scaleform GFx 4.4 source as a
// private reference; no text from it. The types are private stand-ins.

namespace Scaleform { namespace Render {

class LinearHeap;   // src: PDB 1.10.155

class Hairliner
{
public:
    struct SrcEdgeType;   // src: PDB 1.10.155

    // src: PDB 1.10.155 (members)
    struct MonoChainType
    {
        SrcEdgeType* edge;
        float        ySort;
        float        xb;
        float        xt;
        unsigned     flags;
        unsigned     prevVertex;
    };
};

// src: PDB 1.10.155 (class, members and functions)
template <class T, int ShiftBits, int PointerGrowth>
class ArrayPaged
{
public:
    enum
    {
        PageShiftCount  = ShiftBits,
        ElementsPerPage = 1 << ShiftBits,
        IndexInPageMask = ElementsPerPage - 1
    };

    void PushBack(const T& val);
    void FUN_142392070(size_t pageIndex);   // allocPage (src: PDB 1.10.155)

    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

template <>
void ArrayPaged<Hairliner::MonoChainType, 4, 8>::PushBack(const Hairliner::MonoChainType& val)
{
    size_t pageIndex = Size >> PageShiftCount;
    if (pageIndex >= NumPages)
        FUN_142392070(pageIndex);
    Pages[pageIndex][Size & IndexInPageMask] = val;
    ++Size;
}

}}
}   // namespace f4m_142390c70

// @f4 0x142390cf0
namespace f4m_142390cf0 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142392110(Container* container, uint64_t index);

void FUN_142390cf0(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_142392110(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142390cf0

// @f4 0x142390d60
namespace f4m_142390d60 {
// A segmented array of pointers: 16 items per block.
struct BlockList142390d60 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142390d60(void* const& item);
};
// Make room for block `block`.
void FUN_1423921b0(BlockList142390d60* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142390d60::FUN_142390d60(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_1423921b0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142390d60

// @f4 0x142390dc0
namespace f4m_142390dc0 {
struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142392250(Container* container, uint64_t blockIndex);

void FUN_142390dc0(Container* container, Element* source)
{
    uint64_t blockIndex = container->count >> 4;
    if (blockIndex >= container->capacity)
        FUN_142392250(container, blockIndex);
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[blockIndex];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown008 = source->unknown008;
    dest->unknown010 = source->unknown010;
    ++container->count;
}
}   // namespace f4m_142390dc0

// @f4 0x142390e30
namespace f4m_142390e30 {
// A segmented array of pointers: 16 items per block.
struct BlockList142390e30 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142390e30(void* const& item);
};
// Make room for block `block`.
void FUN_1423922f0(BlockList142390e30* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142390e30::FUN_142390e30(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_1423922f0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142390e30

// @f4 0x142390e90
namespace f4m_142390e90 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142392390(Container* container, uint64_t index);

void FUN_142390e90(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_142392390(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142390e90

// @f4 0x142390f00
namespace f4m_142390f00 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x8];
	unsigned int uc;
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};



void FUN_142390f00(Object* apThis, Arg1* apArg1)
{
	apThis->u10 = apArg1->u0;
	unsigned int v0 = apArg1->uc;
	apThis->u14 = v0;
}
}   // namespace f4m_142390f00

// @f4 0x142390f10
namespace f4m_142390f10 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Hairliner.cpp, Hairliner::StretchTo
// src: PC_PDB_2019 0x142390f10

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                  M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    inline Matrix2x4(const Matrix2x4& m);

    void SetInverse(const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);

    inline Matrix2x4& SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                                    T dstX1, T dstY1, T dstX2, T dstY2)
    {
        T src[6];
        T dst[6];
        src[0] = srcX1; src[1] = srcY1;
        src[2] = srcX2; src[3] = srcY1;
        src[4] = srcX2; src[5] = srcY2;
        dst[0] = dstX1; dst[1] = dstY1;
        dst[2] = dstX2; dst[3] = dstY1;
        dst[4] = dstX2; dst[5] = dstY2;
        return SetParlToParl(src, dst);
    }
    inline Matrix2x4& Invert()
    {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

template<class T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4& m)
{
    M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
}

typedef Matrix2x4<float> Matrix2F;

class LinearHeap;

template<class T, int SHIFT, int PTRS>
class ArrayPaged
{
public:
    enum { PageSize = 1 << SHIFT, Mask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i)
    {
        return Pages[i >> SHIFT][i & Mask];
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void Dummy1() {}
    virtual void Dummy2() {}
    virtual void Dummy3() {}
    virtual void Dummy4() {}
    virtual void Dummy5() {}
    virtual void Dummy6() {}
    virtual void Dummy7() {}
    virtual void Dummy8() {}
    virtual void Dummy9() {}
    virtual void Dummy10() {}
    virtual void Dummy11() {}
    virtual void Dummy12() {}
    virtual void Dummy13() {}
    virtual void Dummy14() {}
    virtual void Dummy15() {}
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2) = 0;
};

class Hairliner : public TessBase
{
public:
    struct OutVertexType
    {
        CoordType x, y;
        unsigned  alpha;
    };
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);

    char pad0[8 + 0x70 - 8 - 8];
    ArrayPaged<OutVertexType, 4, 16> OutVertices;
    char pad1[0x1a0 - 0x70 - 40];
    CoordType MinX, MinY, MaxX, MaxY;
};

static const CoordType MinCoord = -1e30f;
static const CoordType MaxCoord =  1e30f;

Matrix2F Hairliner::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2F m;
    UPInt i;
    if (MinX >= MaxX || MinY >= MaxY)
    {
        MinX = MaxCoord;
        MinY = MaxCoord;
        MaxX = MinCoord;
        MaxY = MinCoord;
        for (i = 0; i < OutVertices.GetSize(); ++i)
        {
            OutVertexType v = OutVertices[i];
            if (v.x < MinX) MinX = v.x;
            if (v.y < MinY) MinY = v.y;
            if (v.x > MaxX) MaxX = v.x;
            if (v.y > MaxY) MaxY = v.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY)
    {
        m.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (i = 0; i < OutVertices.GetSize(); ++i)
        {
            OutVertexType& v = OutVertices[i];
            m.Transform(&v.x, &v.y);
        }
        m.Invert();
    }
    return m;
}

}}
}   // namespace f4m_142390f10
