// src/f4staging/f4blk_1422e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ef040
namespace f4m_1422ef040 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54c78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422ef040(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422ef040

// @f4 0x1422ef070
namespace f4m_1422ef070 {
extern uint64_t FUN_1422efac0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1422eff30(uint64_t, uint64_t);

int64_t FUN_1422ef070(int64_t argument1,int64_t argument2,uint64_t argument3)
{
  char value1;
  int64_t value2;
  uint64_t value3;

  if (argument3 < *(uint64_t *)(argument1 + 0x10)) {
    argument3 = *(uint64_t *)(argument1 + 0x10);
  }
  value3 = argument2 + -1 + argument3 & ~(argument3 - 1);
  value2 = FUN_1422efac0((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(argument3));
  if (value2 == 0) {
    value1 = (char)FUN_1422eff30((uint64_t)(argument1), (uint64_t)(value3));
    if (value1 == '\0') {
      return 0;
    }
    value2 = FUN_1422efac0((uint64_t)(argument1), (uint64_t)(value3), (uint64_t)(argument3));
  }
  return value2;
}
}   // namespace f4m_1422ef070

// @f4 0x1422ef100
namespace f4m_1422ef100 {
// FUN_1422ef100: 316 bytes.
// Real name (PC_PDB_2019): Scaleform::HeapPT::BitSet1::FindFreeSize
// Declaration: static unsigned __int64 Scaleform::HeapPT::BitSet1::FindFreeSize(unsigned long const* buf, unsigned __int64 start)
// Decorated: ?FindFreeSize@BitSet1@HeapPT@Scaleform@@SA_KPEBK_K@Z
// Original source file: Scaleform/Kernel/HeapPT/HeapPT_SysAllocMapper.cpp
// Tag it: // src: PC_PDB_2019 0x1422ef100   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1422ef100` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

namespace Scaleform {
typedef unsigned long UInt32;
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace HeapPT {
extern const UInt32 DAT_142f1a390[32];
extern const UByte DAT_142f1a490[256];

class BitSet1 {
public:
    static UPInt FindLastFreeInWord(UInt32 bits)
    {
        if (bits & 0xFFFF)
            return (bits & 0xFF)
                ? DAT_142f1a490[bits & 0xFF] + 0
                : DAT_142f1a490[(bits >> 8) & 0xFF] + 8;
        return (bits & 0xFF0000)
            ? DAT_142f1a490[(bits >> 16) & 0xFF] + 16
            : DAT_142f1a490[(bits >> 24) & 0xFF] + 24;
    }

    static UPInt FindFreeSize(const UInt32* buf, UPInt start);

private:
    static const UInt32 HeadUsedTable[32];
    static const UInt32 TailUsedTable[32];
    static const UInt32 HeadFreeTable[32];
    static const UInt32 TailFreeTable[32];
    static const UByte LastFreeBlock[256];
    static const UByte LastUsedBlock[256];
};

// src: PC_PDB_2019 0x1422ef100
UPInt BitSet1::FindFreeSize(const UInt32* buf, UPInt start)
{
    UPInt startWord = start >> 5;
    UPInt size = 0;
    UInt32 mask = DAT_142f1a390[start & 31];
    UInt32 bits = buf[startWord] | mask;
    if (bits != mask)
        return FindLastFreeInWord(bits >> (start & 31));
    size += 32 - (start & 31);
    while (buf[++startWord] == 0)
        size += 32;
    return size + FindLastFreeInWord(buf[startWord]);
}

}
}
}   // namespace f4m_1422ef100

// @f4 0x1422ef240
namespace f4m_1422ef240 {
extern const unsigned char DAT_142f1a490[256];

namespace Scaleform { namespace HeapPT {

class BitSet1
{
public:
    static unsigned __int64 FindLastFreeInWord(unsigned long bits);
};

// src: PC_PDB_2019 0x1422ef240
unsigned __int64 BitSet1::FindLastFreeInWord(unsigned long bits)
{
    if ((bits & 0xffff) != 0)
    {
        return ((bits & 0xff) != 0) ?
            DAT_142f1a490[bits & 0xff] :
            DAT_142f1a490[(bits >> 8) & 0xff] + 8;
    }
    return ((bits & 0xff0000) != 0) ?
        DAT_142f1a490[(bits >> 16) & 0xff] + 16 :
        DAT_142f1a490[bits >> 24] + 24;
}

} }
}   // namespace f4m_1422ef240

// @f4 0x1422ef2a0
namespace f4m_1422ef2a0 {
extern const unsigned char DAT_142f1a590[256];

namespace Scaleform { namespace HeapPT {

class BitSet1
{
public:
    static unsigned __int64 FindLastUsedInWord(unsigned long bits);
};

// src: PC_PDB_2019 0x1422ef2a0
unsigned __int64 BitSet1::FindLastUsedInWord(unsigned long bits)
{
    if ((bits & 0xffff) != 0xffff)
    {
        return ((bits & 0xff) == 0xff) ?
            DAT_142f1a590[(bits >> 8) & 0xff] + 8 :
            DAT_142f1a590[bits & 0xff];
    }
    return ((bits & 0xffffff) == 0xffffff) ?
        DAT_142f1a590[bits >> 24] + 24 :
        DAT_142f1a590[(bits >> 16) & 0xff] + 16;
}

} }
}   // namespace f4m_1422ef2a0

// @f4 0x1422ef310
namespace f4m_1422ef310 {
extern const unsigned long DAT_142f1a290[];

namespace Scaleform {
namespace HeapPT {

class BitSet1 {
public:
    static unsigned __int64 FindLastUsedInWord(unsigned long v);
    static unsigned __int64 FindUsedSize(unsigned long const* buf, unsigned __int64 start, unsigned __int64 limit);
};

// src: PC_PDB_2019 0x1422ef310
unsigned __int64 BitSet1::FindUsedSize(unsigned long const* buf, unsigned __int64 start, unsigned __int64 limit) {
    unsigned __int64 idx = start >> 5;
    start &= 31;
    unsigned long mask = DAT_142f1a290[start];
    unsigned long bits = buf[idx] & mask;
    if (bits != mask) {
        return FindLastUsedInWord(bits >> start);
    }

    unsigned __int64 total = 32 - start;
    unsigned __int64 pos = (idx + 1) << 5;
    while (pos < limit) {
        ++idx;
        pos += 32;
        if (buf[idx] != 0xFFFFFFFFUL) {
            break;
        }
        total += 32;
    }
    return total + FindLastUsedInWord(buf[idx]);
}

}
}
}   // namespace f4m_1422ef310

// @f4 0x1422ef390
namespace f4m_1422ef390 {
struct Object_1422ef390
{
    void* unk00;                     
    uint64_t unk08;                  
    uint64_t unk10;                  
};

struct Table_1422ef390
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t minAlignment;           
    uint8_t unk18[0x30];             
    Object_1422ef390 entries[1];      
};

uint64_t FUN_1422efc80(Table_1422ef390* table, void* arg, uint64_t size, uint64_t alignment);
void FUN_1422efe30(Table_1422ef390* table, uint64_t index);

bool FUN_1422ef390(Table_1422ef390* table, void* arg, uint64_t size, uint64_t alignment)
{
    if (alignment < table->minAlignment)
        alignment = table->minAlignment;

    uint64_t rounded = (size - 1 + alignment) & ~(alignment - 1);
    uint64_t index = FUN_1422efc80(table, arg, rounded, alignment);

    if (table->entries[index].unk00 == 0)
        FUN_1422efe30(table, index);

    return true;
}
}   // namespace f4m_1422ef390

// @f4 0x1422ef3e0
namespace f4m_1422ef3e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
    uint8_t pad40[0x2f8];
    void* m338; // +0x338
};


void* FUN_1422ef3e0(Object* apArg1)
{
    if (apArg1->m338 != 0)
    {
        return apArg1->m38;
    }
    return 0;
}
}   // namespace f4m_1422ef3e0

// @f4 0x1422ef400
namespace f4m_1422ef400 {
namespace Scaleform {

class SysAllocMapper {
public:
    void* pMapper;                 // 8
    unsigned __int64 PageSize;     // 16
    unsigned __int64 PageShift;    // 24
    unsigned __int64 SegmSize;     // 32
    unsigned __int64 Granularity;  // 40
    unsigned __int64 Footprint;    // 48
    virtual unsigned __int64 GetUsedSpace() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1422ef400
unsigned __int64 Scaleform::SysAllocMapper::GetUsedSpace() const {
    return Footprint;
}
}   // namespace f4m_1422ef400

// @f4 0x1422ef410
namespace f4m_1422ef410 {
struct Source_1422ef410
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t value10;   
    uint64_t unk18;
    uint64_t unk20;
    uint64_t value28;   
};

struct Dest_1422ef410
{
    uint64_t value00;   
    uint64_t zero08;    
    uint64_t value10;   
    uint64_t unk18;
    uint64_t unk20;
    uint8_t flag28;     
};

void FUN_1422ef410(Source_1422ef410* source, Dest_1422ef410* dest)
{
    dest->value00 = source->value10;
    dest->zero08 = 0;
    uint64_t value = source->value28;
    if (value <= 0x1000)
        value = 0;
    dest->flag28 = 1;
    dest->value10 = value;
}
}   // namespace f4m_1422ef410

// @f4 0x1422ef440
namespace f4m_1422ef440 {
struct Obj_1422ef440
{
    char pad[48];
    __int64 f;
    __int64 FUN_1422ef440();
};

__int64 Obj_1422ef440::FUN_1422ef440()
{
    return f;
}
}   // namespace f4m_1422ef440

// @f4 0x1422ef450
namespace f4m_1422ef450 {
namespace Scaleform
{
namespace HeapPT
{

class BitSet1
{
public:
    static unsigned int GetValue(const unsigned long* buf, unsigned __int64 num);
};

// src: PC_PDB_2019 0x1422ef450
unsigned int BitSet1::GetValue(const unsigned long* buf, unsigned __int64 num)
{
    return (buf[num >> 5] >> (num & 0x1f)) & 1;
}

}
}
}   // namespace f4m_1422ef450

// @f4 0x1422ef470
namespace f4m_1422ef470 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_SysAllocMapper.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ef470
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
class SysAllocBase
{
protected:
    virtual ~SysAllocBase() ;
    virtual bool initHeapEngine(const void* heapDesc) ;
    virtual bool shutdownHeapEngine() ;
};
class SysAllocPaged : public SysAllocBase
{
public:
    struct Info
    {
    };
    virtual void    GetInfo(Info* i) const = 0;
    virtual void*   Alloc(UPInt size, UPInt align) = 0;
    virtual bool    Free(void* ptr, UPInt size, UPInt align) = 0;
};
class SysMemMapper
{
public:
    virtual UPInt   GetPageSize() const = 0;
    virtual void*   ReserveAddrSpace(UPInt size) = 0;
    virtual bool    ReleaseAddrSpace(void* ptr, UPInt size) = 0;
    virtual void*   MapPages(void* ptr, UPInt size) = 0;
};
}
namespace Scaleform {
class SysAllocMapper : public SysAllocPaged
{
    struct Segment
    {
        UByte*  Memory;
        UPInt   Size;
        UPInt   PageCount;
    };
    enum { MaxSegments = 32 };
public:
    virtual bool    ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt align);
private:
    UPInt       getBitSize(UPInt size) const;
    UInt32*     getBitSet(const UByte* start, UPInt size) const;
    bool        inRange(const UByte* ptr, const Segment* seg) const;
    UPInt       binarySearch(const UByte* ptr) const;
    UPInt       findSegment(const UByte* ptr) const;
    SysMemMapper*   pMapper;
    UPInt           PageSize;
    UPInt           PageShift;
    UPInt           SegmSize;
    UPInt           Granularity;
    UPInt           Footprint;
    Segment         Segments[MaxSegments];
    UPInt           NumSegments;
};
}
namespace Scaleform { namespace HeapPT {
class BitSet1
{
public:
    static void SetUsed(UInt32* buf, UPInt start, UPInt num);
    static UPInt FindLastFreeInWord(UInt32 bits)
    {
        if (bits & 0xFFFF)
        {
            return (bits & 0xFF) ?
                LastFreeBlock[ bits        & 0xFF] + 0:
                LastFreeBlock[(bits >> 8 ) & 0xFF] + 8;
        }
        return (bits & 0xFF0000) ?
            LastFreeBlock[(bits >> 16) & 0xFF] + 16:
            LastFreeBlock[(bits >> 24) & 0xFF] + 24;
    }
    static UPInt FindFreeSize(const UInt32* buf, UPInt start)
    {
        UPInt  startWord = start >> 5;
        UPInt  size = 0;
        UInt32 mask = HeadFreeTable[start & 31];
        UInt32 bits = buf[startWord] | mask;
        if (bits != mask)
        {
            return FindLastFreeInWord(bits >> (start & 31));
        }
        size += 32 - (start & 31);
        while (buf[++startWord] == 0)
        {
            size += 32;
        }
        return size + FindLastFreeInWord(buf[startWord]);
    }
private:
    static const UInt32 HeadFreeTable[32];
    static const UByte  LastFreeBlock[256];
};
}}
namespace Scaleform {
UPInt SysAllocMapper::getBitSize(UPInt size) const
{
    return (((size + 8*PageSize-1) >> (PageShift + 3)) + PageSize-1) & ~(PageSize-1);
}
UInt32* SysAllocMapper::getBitSet(const UByte* start, UPInt size) const
{
    return (UInt32*)(start + size - getBitSize(size));
}
inline bool
SysAllocMapper::inRange(const UByte* ptr, const Segment* seg) const
{
    return ptr >= seg->Memory && ptr < seg->Memory + SegmSize;
}
// @f4-second-body 0x1422efb70
UPInt SysAllocMapper::binarySearch(const UByte* ptr) const
{
    UPInt found = 0;
    SPInt len   = NumSegments;
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = found + half;
        if (Segments[middle].Memory < (UByte*)ptr)
        {
            found = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return found;
}
// @f4-second-body 0x1422efbd0
UPInt SysAllocMapper::findSegment(const UByte* ptr) const
{
    UPInt found = binarySearch(ptr);
    if (found && inRange(ptr, &Segments[found-1]))
    {
        return found - 1;
    }
    if (found < NumSegments && inRange(ptr, &Segments[found]))
    {
        return found;
    }
    return NumSegments;
}
bool SysAllocMapper::ReallocInPlace(void* oldPtr, UPInt oldSize,
                                       UPInt newSize, UPInt alignment)
{
    if (alignment < PageSize)
        alignment = PageSize;
    oldSize = (oldSize + alignment-1) & ~(alignment-1);
    newSize = (newSize + alignment-1) & ~(alignment-1);
    if (newSize == oldSize)
    {
        return true;
    }
    if (newSize > oldSize)
    {
        UPInt pos = findSegment((UByte*)oldPtr);
        Segment* seg      = &Segments[pos];
        UPInt    start    = ((UByte*)oldPtr + oldSize - seg->Memory) >> PageShift;
        UInt32*  bitSet   = getBitSet(seg->Memory, seg->Size);
        UPInt    addPages = (newSize - oldSize) >> PageShift;
        UPInt    freeSize = HeapPT::BitSet1::FindFreeSize(bitSet, start);
        if (freeSize >= addPages)
        {
            if (pMapper->MapPages(seg->Memory + start*PageSize, newSize - oldSize))
            {
                HeapPT::BitSet1::SetUsed(bitSet, start, addPages);
                seg->PageCount += addPages;
                Footprint      += addPages << PageShift;
                return true;
            }
        }
    }
    else
    {
        return Free((UByte*)oldPtr + newSize, oldSize - newSize, alignment);
    }
    return false;
}
}
}   // namespace f4m_1422ef470

// @f4 0x1422ef5e0
namespace f4m_1422ef5e0 {
// src: PC_PDB_2019 0x1422ef5e0 (function name, parameter names)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)
namespace Scaleform
{
    extern const unsigned long DAT_142f1a390[32];   // BitSet1::HeadFreeTable (placeholder)
    extern const unsigned long DAT_142f1a410[32];   // BitSet1::TailFreeTable

    namespace HeapPT
    {
        // src: PDB 1.10.155 (class, the static tables and SetFree)
        class BitSet1
        {
        public:
            static void SetFree(unsigned long* buf, size_t start, size_t num);
        };

        void BitSet1::SetFree(unsigned long* buf, size_t start, size_t num)
        {
            size_t i;
            size_t startWord = start >> 5;
            size_t endWord = (start + num - 1) >> 5;
            size_t tail = (start + num - 1) & 31;
            if (endWord > startWord)
            {
                buf[start >> 5] &= DAT_142f1a390[start & 31];
                for (i = startWord + 1; i < endWord; ++i)
                {
                    buf[i] = 0;
                }
                buf[endWord] &= DAT_142f1a410[tail];
            }
            else
            {
                buf[startWord] &= DAT_142f1a390[start & 31] | DAT_142f1a410[tail];
            }
        }
    }
}
}   // namespace f4m_1422ef5e0

// @f4 0x1422ef660
namespace f4m_1422ef660 {
// src: PC_PDB_2019 0x1422ef660 (function name, parameter names)
// src: PDB 1.10.155 (class, member and layout of the stand-in types)
namespace Scaleform
{
    extern const unsigned long DAT_142f1a290[32];   // BitSet1::HeadUsedTable (placeholder)
    extern const unsigned long DAT_142f1a310[32];   // BitSet1::TailUsedTable

    namespace HeapPT
    {
        // src: PDB 1.10.155 (class, the static tables and SetUsed)
        class BitSet1
        {
        public:
            static void SetUsed(unsigned long* buf, size_t start, size_t num);
        };

        void BitSet1::SetUsed(unsigned long* buf, size_t start, size_t num)
        {
            size_t i;
            size_t startWord = start >> 5;
            size_t endWord = (start + num - 1) >> 5;
            size_t tail = (start + num - 1) & 31;
            if (endWord > startWord)
            {
                buf[start >> 5] |= DAT_142f1a290[start & 31];
                for (i = startWord + 1; i < endWord; ++i)
                {
                    buf[i] = ~0UL;
                }
                buf[endWord] |= DAT_142f1a310[tail];
            }
            else
            {
                buf[startWord] |= DAT_142f1a290[start & 31] & DAT_142f1a310[tail];
            }
        }
    }
}
}   // namespace f4m_1422ef660

// @f4 0x1422ef710
namespace f4m_1422ef710 {
// Scaleform::SysAllocMapper::allocMem(UPInt pos, UPInt size, UPInt alignment)
// src: PC_PDB_2019 0x1422ef710
// src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:248 (function body)

// Q14: BitSet1::HeadUsedTable and BitSet1::LastUsedBlock (HeapPT_Bitset1.cpp) are not bound in the kit symbol map,
//      so the two header bodies that read them use the game's addresses instead of the private static members.
extern const unsigned long DAT_142f1a290[32];  // Scaleform::HeapPT::BitSet1::HeadUsedTable
extern const unsigned char DAT_142f1a590[256]; // Scaleform::HeapPT::BitSet1::LastUsedBlock

namespace Scaleform {

typedef unsigned __int64    UPInt;
typedef unsigned char       UByte;
typedef unsigned long       UInt32;

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_SysAlloc.h:123 (SysAllocPaged; only the vtable pointer matters here)
class SysAllocPaged
{
public:
    virtual bool    Free(void* ptr, UPInt size, UPInt align) = 0;
};

// src: Scaleform GFx 4.3.28 Src\Kernel\SF_SysAlloc.h:318 (MapPages is slot 3, +0x18)
class SysMemMapper
{
public:
    virtual UPInt   GetPageSize() const = 0;
    virtual void*   ReserveAddrSpace(UPInt size) = 0;
    virtual bool    ReleaseAddrSpace(void* ptr, UPInt size) = 0;
    virtual void*   MapPages(void* ptr, UPInt size) = 0;
    virtual bool    UnmapPages(void* ptr, UPInt size) = 0;
};

namespace HeapPT {

// src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_Bitset1.h:29 (header inline bodies)
class BitSet1
{
public:
    static unsigned GetValue(const UInt32* buf, UPInt num)
    {
        return (buf[num >> 5] >> (num & 31)) & 1;
    }

    static void SetUsed(UInt32* buf, UPInt start, UPInt num);

    static UPInt FindLastUsedInWord(UInt32 bits)
    {
        if ((bits & 0xFFFF) != 0xFFFF)
        {
            return ((bits & 0xFF) == 0xFF) ?
                DAT_142f1a590[(bits >> 8 ) & 0xFF] + 8:
                DAT_142f1a590[ bits        & 0xFF] + 0;
        }
        return ((bits & 0xFFFFFF) == 0xFFFFFF) ?
            DAT_142f1a590[(bits >> 24) & 0xFF] + 24:
            DAT_142f1a590[(bits >> 16) & 0xFF] + 16;
    }

    static UPInt FindLastFreeInWord(UInt32 bits)
    {
        if (bits & 0xFFFF)
        {
            return (bits & 0xFF) ?
                LastFreeBlock[ bits        & 0xFF] + 0:
                LastFreeBlock[(bits >> 8 ) & 0xFF] + 8;
        }
        return (bits & 0xFF0000) ?
            LastFreeBlock[(bits >> 16) & 0xFF] + 16:
            LastFreeBlock[(bits >> 24) & 0xFF] + 24;
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_Bitset1.h:127
    static UPInt FindUsedSize(const UInt32* buf, UPInt start, UPInt limit)
    {
        UPInt  startWord = start >> 5;
        UPInt  size = 0;
        UInt32 mask = DAT_142f1a290[start & 31];
        UInt32 bits = buf[startWord] & mask;
        if (bits != mask)
        {
            return FindLastUsedInWord(bits >> (start & 31));
        }
        size += 32 - (start & 31);
        while ((startWord+1)*32 < limit && buf[++startWord] == ~UInt32(0))
        {
            size += 32;
        }
        return size + FindLastUsedInWord(buf[startWord]);
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_Bitset1.h:146
    static UPInt FindFreeSize(const UInt32* buf, UPInt start)
    {
        UPInt  startWord = start >> 5;
        UPInt  size = 0;
        UInt32 mask = HeadFreeTable[start & 31];
        UInt32 bits = buf[startWord] | mask;
        if (bits != mask)
        {
            return FindLastFreeInWord(bits >> (start & 31));
        }
        size += 32 - (start & 31);
        while (buf[++startWord] == 0)
        {
            size += 32;
        }
        return size + FindLastFreeInWord(buf[startWord]);
    }

private:
    static const UInt32 HeadFreeTable[32];
    static const UByte  LastFreeBlock[256];
};

} // namespace HeapPT

// src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.h:50 (size 856 per PC_PDB_2019)
class SysAllocMapper : public SysAllocPaged
{
    struct Segment
    {
        UByte*  Memory;
        UPInt   Size;
        UPInt   PageCount;
    };

    enum { MaxSegments = 32 };

    // Q14: these five helpers are defined in HeapPT_SysAllocMapper.cpp:73-246; the game inlined them into
    //      allocMem (no calls in the listing), so they are written here as inline members with the same bodies.
    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:73
    UPInt getBitSize(UPInt size) const
    {
        return (((size + 8*PageSize-1) >> (PageShift + 3)) + PageSize-1) & ~(PageSize-1);
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:79
    UInt32* getBitSet(const UByte* start, UPInt size) const
    {
        return (UInt32*)(start + size - getBitSize(size));
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:85
    UPInt getEndBit(UPInt size) const
    {
        return (size - getBitSize(size)) >> PageShift;
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:232
    UByte* getAlignedPtr(const UByte* ptr, UPInt alignment) const
    {
        return (UByte*)((UPInt(ptr) + alignment-1) & ~(alignment-1));
    }

    // src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:238
    bool alignmentIsOK(const UByte* ptr, UPInt size, UPInt alignment, UPInt limit) const
    {
        const UByte* aligned = getAlignedPtr(ptr, alignment);
        return aligned + size <= ptr + limit;
    }

    void* allocMem(UPInt pos, UPInt size, UPInt alignment);

    SysMemMapper*   pMapper;        // +0x08
    UPInt           PageSize;       // +0x10
    UPInt           PageShift;      // +0x18
    UPInt           SegmSize;       // +0x20
    UPInt           Granularity;    // +0x28
    UPInt           Footprint;      // +0x30
    Segment         Segments[MaxSegments]; // +0x38
    UPInt           NumSegments;    // +0x338
    UPInt           LastSegment;    // +0x340
    bool            BestFit;        // +0x348
    UByte*          LastUsed;       // +0x350
};

// src: Scaleform GFx 4.3.28 Src\Kernel\HeapPT\HeapPT_SysAllocMapper.cpp:248
void* SysAllocMapper::allocMem(UPInt pos, UPInt size, UPInt alignment)
{
    UByte* ptr = 0;
    Segment* seg = &Segments[pos];
    UInt32*  bitSet = getBitSet(seg->Memory, seg->Size);
    UPInt pages = size >> PageShift;
    UPInt limit = getEndBit(seg->Size);
    UPInt start = 0;
    UPInt rest  = ~UPInt(0);
    UPInt found = ~UPInt(0);

    while(start < limit)
    {
        if (HeapPT::BitSet1::GetValue(bitSet, start))
        {
            start += HeapPT::BitSet1::FindUsedSize(bitSet, start, limit);
        }
        else
        {
            UPInt freeSize = HeapPT::BitSet1::FindFreeSize(bitSet, start);
            if (alignmentIsOK(seg->Memory + start*PageSize, size, alignment, freeSize*PageSize) &&
                freeSize - pages < rest)
            {
                found = start;
                rest  = freeSize - pages;
                if (!BestFit)
                {
                    break;
                }
            }
            start += freeSize;
        }
    }

    if (found != ~UInt32(0))
    {
        ptr = getAlignedPtr(seg->Memory + found*PageSize, alignment);
        UPInt head = (ptr - (seg->Memory + found*PageSize)) >> PageShift;
        ptr = (UByte*)pMapper->MapPages(seg->Memory + (found + head)*PageSize, size);
        if (ptr)
        {
            HeapPT::BitSet1::SetUsed(bitSet, found + head, pages);
            seg->PageCount += pages;
            Footprint      += pages << PageShift;
        }
    }
    LastSegment = ptr ? pos : ~UPInt(0);
    LastUsed = (UByte*)ptr + size;
    return ptr;
}

} // namespace Scaleform
}   // namespace f4m_1422ef710

// @f4 0x1422efac0
namespace f4m_1422efac0 {
struct Container_1422efac0 {
    uint8_t unk00[0x338];
    uint64_t count;        
    uint64_t skipIndex;    
    uint8_t unk348[0x8];
    uint64_t unk350;       
};

void* FUN_1422ef710(Container_1422efac0* container, uint64_t index, void* arg1, void* arg2);

void* FUN_1422efac0(Container_1422efac0* container, void* arg1, void* arg2)
{
    uint64_t skip = container->skipIndex;
    if (skip != (uint64_t)-1)
    {
        void* result = FUN_1422ef710(container, skip, arg1, arg2);
        if (result != 0)
            return result;
        container->unk350 = 0;
    }

    for (uint64_t i = 0; i < container->count; ++i)
    {
        if (i == container->skipIndex)
            continue;
        void* result = FUN_1422ef710(container, i, arg1, arg2);
        if (result != 0)
            return result;
        container->unk350 = 0;
    }

    return 0;
}
}   // namespace f4m_1422efac0

// @f4 0x1422efb70
namespace f4m_1422efb70 {
struct SearchTable_1422efb70
{
    char unk00[0x38];
    uint64_t keys[1];  
};

int64_t FUN_1422efb70(SearchTable_1422efb70* table, uint64_t key)
{
    int64_t count = *(int64_t*)((char*)table + 0x338);
    int64_t low = 0;

    while (count > 0)
    {
        int64_t half = count >> 1;
        int64_t mid = half + low;
        if (table->keys[mid * 3] < key)
        {
            low = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }

    return low;
}
}   // namespace f4m_1422efb70

// @f4 0x1422efbd0
namespace f4m_1422efbd0 {
namespace Scaleform
{
class SysMemMapper;

class SysAllocPaged
{
public:
    virtual void Slot0();
};

class SysAllocMapper : public SysAllocPaged
{
public:
    struct Segment
    {
        uint64_t Start;
        uint64_t Size;
        uint64_t Extra;
    };

    uint64_t findSegment(const unsigned char* ptr) const;

    SysMemMapper* pMapper;      // 0x08
    uint64_t PageSize;          // 0x10
    uint64_t PageShift;         // 0x18
    uint64_t SegmSize;          // 0x20
    uint64_t Granularity;       // 0x28
    uint64_t Footprint;         // 0x30
    Segment Segments[32];       // 0x38
    uint64_t NumSegments;       // 0x338
    uint64_t LastSegment;       // 0x340
    bool BestFit;               // 0x348
    unsigned char* LastUsed;    // 0x350
};

// src: PC_PDB_2019 0x1422efbd0
uint64_t SysAllocMapper::findSegment(const unsigned char* ptr) const
{
    uint64_t addr = (uint64_t)ptr;
    uint64_t start = 0;
    int64_t len = (int64_t)NumSegments;
    while (len > 0)
    {
        int64_t half = len >> 1;
        uint64_t mid = start + half;
        if (Segments[mid].Start < addr)
        {
            start = mid + 1;
            len = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    if (start != 0)
    {
        const Segment& previous = Segments[start - 1];
        if (addr >= previous.Start && addr < previous.Start + SegmSize)
            return start - 1;
    }
    if (start < NumSegments)
    {
        const Segment& next = Segments[start];
        if (addr >= next.Start && addr < next.Start + SegmSize)
            return start;
    }
    return NumSegments;
}
}
}   // namespace f4m_1422efbd0

// @f4 0x1422efc80
namespace f4m_1422efc80 {
namespace Scaleform
{
namespace HeapPT
{
struct BitSet1
{
    static void SetFree(unsigned long* bits, unsigned __int64 index, unsigned __int64 count);
};
}

struct SysMemMapper
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void UnmapPages(unsigned char* ptr, unsigned __int64 size);
};

struct SysAllocMapper
{
    unsigned char basePad[8];
    SysMemMapper* pMapper;
    unsigned __int64 PageSize;
    unsigned __int64 PageShift;
    unsigned __int64 SegmSize;
    unsigned __int64 Granularity;
    unsigned __int64 Footprint;

    struct Segment
    {
        unsigned char* base;
        unsigned __int64 bits;
        unsigned __int64 used;
    } Segments[32];

    unsigned __int64 NumSegments;
    unsigned __int64 LastSegment;
    bool BestFit;
    unsigned char* LastUsed;

private:
    unsigned __int64 findSegment(const unsigned char* ptr) const;

public:
    // src: PC_PDB_2019 0x1422efc80
    unsigned __int64 freeMem(void* ptr, unsigned __int64 size);
};
}

// src: PC_PDB_2019 0x1422efc80
unsigned __int64 Scaleform::SysAllocMapper::freeMem(void* ptr, unsigned __int64 size)
{
    unsigned __int64 segment = findSegment((const unsigned char*)ptr);
    Segment* seg = &Segments[segment];
    pMapper->UnmapPages((unsigned char*)ptr, size);

    unsigned __int64 pageSize = PageSize;
    unsigned __int64 base = (unsigned __int64)seg->base;
    unsigned __int64 bits = seg->bits;
    unsigned __int64 count = size >> PageShift;
    unsigned __int64 index = ((const unsigned char*)ptr - seg->base) >> PageShift;

    unsigned __int64 mask = (((bits + pageSize * 8 - 1) >> (PageShift + 3)) + pageSize - 1) & ~(pageSize - 1);

    Scaleform::HeapPT::BitSet1::SetFree((unsigned long*)(bits + base - mask), index, count);
    seg->used -= count;
    Footprint -= count << PageShift;
    return segment;
}
}   // namespace f4m_1422efc80

// @f4 0x1422efe30
namespace f4m_1422efe30 {
extern "C" void FUN_142936d6e(void* dst, const void* src, unsigned __int64 n);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class SysMemMapper {
public:
    void** vtbl;
};

class SysAllocMapper {
    struct Segment {
        UByte* Memory;
        UPInt Size;
        UPInt PageCount;
    };
    enum { MaxSegments = 32 };

    UPInt getBitSize(UPInt size) const {
        return (((size + 8 * PageSize - 1) >> (PageShift + 3)) + PageSize - 1) & ~(PageSize - 1);
    }
    void releaseSegment(UPInt pos);
    UByte* getBitSet(const UByte* start, UPInt size) const {
        return (UByte*)(start + size - getBitSize(size));
    }
    UPInt getEndBit(UPInt size) const {
        return (size - getBitSize(size)) >> PageShift;
    }

    char pad0[8];
    SysMemMapper* pMapper;
    UPInt PageSize;
    UPInt PageShift;
    UPInt SegmSize;
    UPInt Granularity;
    UPInt Footprint;
    Segment Segments[MaxSegments];
    UPInt NumSegments;
    UPInt LastSegment;
    bool BestFit;
    char padBest[7];
    UByte* LastUsed;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x1422efe30
void Scaleform::SysAllocMapper::releaseSegment(UPInt pos)
{
    bool t;
    Segment* seg = &Segments[pos];

    UPInt* bitSet = (UPInt*)getBitSet(seg->Memory, seg->Size);
    UPInt bitSize = getBitSize(seg->Size);

    t = ((bool (*)(SysMemMapper*, UPInt*, UPInt))pMapper->vtbl[4])(pMapper, bitSet, bitSize);

    t = ((bool (*)(SysMemMapper*, UByte*, UPInt))pMapper->vtbl[2])(pMapper, seg->Memory, seg->Size);

    if (pos + 1 < NumSegments) {
        FUN_142936d6e(Segments + pos, Segments + pos + 1, sizeof(Segment) * (NumSegments - pos - 1));
    }
    NumSegments--;
    LastSegment = ~UPInt(0);
}
}   // namespace f4m_1422efe30

// @f4 0x1422eff30
namespace f4m_1422eff30 {
namespace MemoryOps
{
extern "C" void* __cdecl memset(void*, int, size_t);
extern "C" void* __cdecl memmove(void*, const void*, size_t);
}  // namespace MemoryOps

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int       UInt32;
typedef unsigned char      UByte;

// System memory-mapping interface used for address-space reservation and
// page mapping; the mapper object is only ever called through its vtable.
class SysMemMapper
{
public:
    virtual UPInt GetPageSize() const = 0;
    virtual void* ReserveAddrSpace(UPInt size) = 0;
    virtual bool  ReleaseAddrSpace(void* ptr, UPInt size) = 0;
    virtual void* MapPages(void* ptr, UPInt size) = 0;
    virtual bool  UnmapPages(void* ptr, UPInt size) = 0;
    virtual ~SysMemMapper() {}
};

// Page-based system allocator interface; its vtable pointer occupies the
// first eight bytes of SysAllocMapper.
class SysAllocPaged
{
public:
    virtual ~SysAllocPaged() {}
};

namespace HeapPT {

// Bit-set maintenance for allocator segment page maps.
class BitSet1
{
public:
    static void Clear(UInt32* buf, UPInt numWords)
    {
        MemoryOps::memset(buf, 0, sizeof(UInt32) * numWords);
    }

    static unsigned SetBit(UInt32* buf, UPInt num)
    {
        return buf[num >> 5] |= UInt32(1) << (num & 31);
    }
};

}  // namespace HeapPT

class SysAllocMapper : public SysAllocPaged
{
    struct Segment
    {
        UByte*  Memory;
        UPInt   Size;
        UPInt   PageCount;
    };

    enum { MaxSegments = 32 };

public:
    bool reserveSegment(UPInt size);

private:
    UPInt   getBitSize(UPInt size) const
    {
        return (((size + 8*PageSize-1) >> (PageShift + 3)) + PageSize-1) & ~(PageSize-1);
    }

    UInt32* getBitSet(const UByte* start, UPInt size) const
    {
        return (UInt32*)(start + size - getBitSize(size));
    }

    UPInt getEndBit(UPInt size) const
    {
        return (size - getBitSize(size)) >> PageShift;
    }

    UPInt binarySearch(const UByte* ptr) const;

    SysMemMapper*   pMapper;
    UPInt           PageSize;
    UPInt           PageShift;
    UPInt           SegmSize;
    UPInt           Granularity;
    UPInt           Footprint;
    Segment         Segments[MaxSegments];
    UPInt           NumSegments;
    UPInt           LastSegment;
    bool            BestFit;
    UByte*          LastUsed;
};

// src: PC_PDB_2019 0x1422eff30
bool SysAllocMapper::reserveSegment(UPInt size)
{
    if (NumSegments < MaxSegments)
    {
        UPInt segSize = SegmSize;

        if ((segSize - getBitSize(segSize)) < size)
        {
            segSize = (size + getBitSize(size) + Granularity-1) / Granularity * Granularity;
        }

        while ((segSize - getBitSize(segSize)) < size)
        {
            segSize += Granularity;
        }

        UByte* ptr = 0;
        do
        {
            ptr = (UByte*)pMapper->ReserveAddrSpace(segSize);
            if (ptr)
            {
                break;
            }
            segSize = (segSize / 2 + Granularity-1) / Granularity * Granularity;
        }
        while (segSize >= 2*Granularity && (segSize - getBitSize(segSize)) >= size);

        if (ptr)
        {
            UInt32* bitSet  = getBitSet(ptr, segSize);
            UPInt   bitSize = getBitSize(segSize);

            bitSet = (UInt32*)pMapper->MapPages(bitSet, bitSize);

            if (bitSet == 0)
            {
                pMapper->ReleaseAddrSpace(ptr, segSize);
                return false;
            }
            HeapPT::BitSet1::Clear(bitSet, bitSize/4);
            HeapPT::BitSet1::SetBit(bitSet, getEndBit(segSize));

            UPInt pos = binarySearch(ptr);
            if (pos < NumSegments)
            {
                MemoryOps::memmove(Segments + pos + 1,
                                   Segments + pos,
                                   sizeof(Segment) * (NumSegments - pos));
            }
            NumSegments++;
            Segment* seg = &Segments[pos];
            seg->Memory    = ptr;
            seg->Size      = segSize;
            seg->PageCount = 0;
            return true;
        }
    }
    return false;
}

}  // namespace Scaleform
}   // namespace f4m_1422eff30
