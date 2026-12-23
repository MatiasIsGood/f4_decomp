// src/f4staging/f4blk_141770000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x141776bf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141776bf0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpGrid<hknpCsAtomJacRange>::addRange<hknpCsAtomJacWriter,hknpCsAtomJacRange> (0x141776bf0, 198 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??$addRange@VhknpCsAtomJacWriter@@VhknpCsAtomJacRange@@@?$hknpGrid@VhknpCsAtomJacRange@@@@QEAAXAEAVhknpCsAtomJacWriter@@HAEBVhknpCsAtomJacRange@@@Z
// signature:  public: void __cdecl hknpGrid<class hknpCsAtomJacRange>::addRange<class hknpCsAtomJacWriter,class hknpCsAtomJacRange>(class hknpCsAtomJacWriter &,int,class hknpCsAtomJacRange const &)
// params:     hknpCsAtomJacWriter & writer, int entryIndex, hknpCsAtomJacRange const & range
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// object:     hknpSingleThreadedSimulation.obj  (module hknpSingleThreadedSimulation.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Physics/Physics/Dynamics/Simulation/SingleThreaded/hknpSingleThreadedSimulation.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/dynamics/world/grid/hknpgrid.h:18
// types:      12 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hknpGrid;
template<class T0> class hkBlockStream;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class LinkedRange;
}
namespace hkBlockStreamBase {
    class Range;
}
namespace hkBlockStreamBase {
    class Stream;
}
namespace hkBlockStreamBase {
    class Writer;
}
class hkThreadLocalBlockStreamAllocator;
class hknpCsAtomJacRange;
class hknpCsAtomJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
// havok/source/physics/physics/dynamics/world/grid/hknpgrid.h:18  (size 0x10)
template<> class hknpGrid<hknpCsAtomJacRange>
{
public:
    // the target is a member template instance: void addRange<hknpCsAtomJacWriter,hknpCsAtomJacRange>(hknpCsAtomJacWriter & writer, int entryIndex, hknpCsAtomJacRange const & range)
    // declare the member template here (its generic parameter types are not in the facts)
    template<class WRITER, class RANGE> void addRange(WRITER& writer, int entryIndex, const RANGE& range);
    hkArray<hknpCsAtomJacRange,hkContainerHeapAllocator> m_entries;   // 0x0
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:23  (size 0x10)
    class __declspec(align(16)) Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaserange.h:80  (size 0x20)
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
// havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h:85  (size 0x30)
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;   // 0x20
    unsigned char pad_0021[0xf];
};
// havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h:96  (size 0x40)
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempsRange;   // 0x30
};
// havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h:184  (size 0x40)
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambasestream.h:28  (size 0x100)
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
namespace hkBlockStreamBase {
    // havok/source/common/base/container/blockstream/hkblockstreambaseiterators.h:128  (size 0x28)
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;   // 0x0
        hkBlockStreamBase::Block* m_currentBlock;   // 0x8
        int m_currentByteLocation;   // 0x10
        int m_currentBlockNumElems;   // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 0x18
        hkBool m_finalized;   // 0x20
        int m_accessSize;   // 0x24
    };
}
// havok/source/common/base/container/blockstream/hkblockstream.h:26  (size 0x100)
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    // havok/source/common/base/container/blockstream/hkblockstream.h:52  (size 0x28)
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
// havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h:79  (size 0x28)
class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
public:
};
// havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h:180  (size 0x28)
class hknpCsAtomJacWriter : public hknpCsUint8Writer
{
public:
};


extern "C" void* FUN_14175e7b0(hkBlockStreamBase::Writer* writer);   // hkBlockStreamBase::Writer::allocateAndAccessNewBlock

template<>
void hknpGrid<hknpCsAtomJacRange>::addRange<hknpCsAtomJacWriter, hknpCsAtomJacRange>(hknpCsAtomJacWriter& writer, int entryIndex, const hknpCsAtomJacRange& range)
{
    if (range.m_numElements != 0)
    {
        hknpCsAtomJacRange* __restrict entry = &m_entries[entryIndex];
        if (entry->m_numElements == 0)
        {
            *entry = range;
            return;
        }
        __int64 location = writer.m_currentByteLocation;
        hknpCsAtomJacRange* __restrict slot;
        if ((int)location + 64 <= 4064)
        {
            slot = (hknpCsAtomJacRange*)((char*)writer.m_currentBlock + 32 + location);
        }
        else
        {
            slot = (hknpCsAtomJacRange*)FUN_14175e7b0(&writer);
        }
        hkBlockStreamBase::LinkedRange* oldNext = entry->m_next;
        entry->m_next = slot;
        *slot = range;
        writer.m_currentByteLocation += 64;
        writer.m_currentBlockNumElems += 1;
        slot->m_next = oldNext;
    }
}
}   // namespace f4m_141776bf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141776e90
namespace f4m_141776e90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141776e90(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x1a0));
  return;
}
}   // namespace f4m_141776e90

// @f4 0x141776ec0
namespace f4m_141776ec0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141776ec0(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x160));
  return;
}
}   // namespace f4m_141776ec0

// @f4 0x141776ef0
namespace f4m_141776ef0 {
extern uint32_t DAT_145b02960;

struct Object_141776ef0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct ThreadState_141776ef0
{
    uint8_t unk00[0x58];
    Object_141776ef0* allocator;
};

void FUN_141776ef0(void* ptr)
{
    if (ptr == 0)
        return;

    void* tls = TlsGetValue(DAT_145b02960);
    ThreadState_141776ef0* state = (ThreadState_141776ef0*)tls;
    Object_141776ef0* allocator = state->allocator;
    allocator->unk10(ptr, 0x1a0);
}
}   // namespace f4m_141776ef0

// @f4 0x141776f60
namespace f4m_141776f60 {
extern uint32_t DAT_145b02960;

void FUN_1417577c0(void* object);

struct TaskQueue_141776f60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData_141776f60
{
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
    TaskQueue_141776f60* taskQueue;  
};

void* FUN_141776f60(void* object, uint32_t flags)
{
    FUN_1417577c0(object);

    if ((flags & 1) != 0 && object != 0)
    {
        ThreadData_141776f60* threadData = (ThreadData_141776f60*)TlsGetValue(DAT_145b02960);
        threadData->taskQueue->unk10(object, 0x1a0);
    }

    return object;
}
}   // namespace f4m_141776f60

// @f4 0x141776fc0
namespace f4m_141776fc0 {
void FUN_14175db30(void*, void*, void*);
void FUN_14175dba0(void*, void*, void*);

void FUN_141776fc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14175db30(apArg1, apArg2, apArg3);
    FUN_14175dba0(apArg1, apArg2, apArg3);
}
}   // namespace f4m_141776fc0
