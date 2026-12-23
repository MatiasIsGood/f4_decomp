// src/f4staging/f4blk_1422f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f5010
namespace f4m_1422f5010 {
struct Param_1422f5010 {
    uint8_t unk00[0x18];
    uint32_t kind;      
    uint8_t unk1c[0x30 - 0x1c];
    uint64_t value;     
};

struct Context_1422f5010 {
    uint8_t unk00[0x18];
    uint64_t shift;     
    uint8_t unk20[0x28 - 0x20];
    uint8_t tail28;     
};

extern uint64_t FUN_14241f190(void* arg);

uint64_t FUN_1422f5010(Context_1422f5010* ctx, Param_1422f5010* param)
{
    uint32_t kind = param->kind;
    if (kind <= 7)
        return (uint64_t)(kind + 1) << ctx->shift;

    if (kind == 0xa)
        return FUN_14241f190(&ctx->tail28);

    return param->value;
}
}   // namespace f4m_1422f5010

// @f4 0x1422f5040
namespace f4m_1422f5040 {
extern void* DAT_1465819f0;
extern "C" unsigned long long FUN_14241f190(void*, const void*, const void*);
struct Holder { char pad[0x18]; unsigned long long shift; };
unsigned long long Measure(Holder* self, unsigned long long key) {

    void** root = (void**)DAT_1465819f0;
    unsigned long long a = (key >> 0x34) * 2;
    void* p = root[a + 1];
    unsigned long long b = ((key >> 0x28) & 0xfff) * 2;
    p = *(void**)((char*)p + b * 8);
    unsigned long long c = ((key >> 0x1c) & 0xfff) * 2;
    p = *(void**)((char*)p + c * 8);
    unsigned long long d = ((key >> 0x14) & 0xff) * 2;
    p = *(void**)((char*)p + d * 8);
    unsigned long long e = ((key >> 0xc) & 0xff);
    p = *(void**)((char*)p + e * 8);
    unsigned int v = *(unsigned int*)((char*)p + 0x18);
    if (v <= 7) return ((unsigned long long)(unsigned int)(v + 1)) << self->shift;
    if (v == 0xa) return FUN_14241f190((char*)self + 0x28, p, (const void*)key);
    return *(unsigned long long*)((char*)p + 0x30);
}
}   // namespace f4m_1422f5040

// @f4 0x1422f50d0
namespace f4m_1422f50d0 {
struct Layout_1422f50d0
{
    uint8_t unk00[0x28];       
    uint64_t shift;            
    uint8_t unk30[0x650 - 0x30]; 
    uint64_t base;             
    uint8_t unk658[0x718 - 0x658]; 
    uint64_t total;            
    uint64_t reserved;         
};

uint64_t FUN_1422f50d0(Layout_1422f50d0* self)
{
    return self->total - (self->base << self->shift) - self->reserved;
}
}   // namespace f4m_1422f50d0

// @f4 0x1422f5100
namespace f4m_1422f5100 {
// src: PC_PDB_2019 0x1422f5100
//
// Scaleform::List::IsNull: a node pointer names the list's root when it points
// at the list header itself, which is where the root node sits.

namespace Scaleform
{
// One link of a list: the node before it and the node after it.
template <class T>
class ListNode
{
public:
	ListNode<T>* pNext;   // +0
	ListNode<T>* pPrev;   // +8
};

namespace Heap
{
class HeapSegment;
}

namespace HeapPT
{
namespace AllocEngine
{
// One of the allocator's small blocks; it is a list node itself.
struct TinyBlock : ListNode<TinyBlock>
{
	Heap::HeapSegment* pSegment;   // +16
};
}
}

// The intrusive list: the root node comes first.
template <class T, class U>
class List
{
public:
	bool IsNull(const T* p) const
	{
		return p == (const T*)&Root;
	}

	ListNode<U> Root;   // +0
};

// The unit instantiates the list for the allocator's small blocks.
template class List<HeapPT::AllocEngine::TinyBlock, HeapPT::AllocEngine::TinyBlock>;
}
}   // namespace f4m_1422f5100

// @f4 0x1422f5110
namespace f4m_1422f5110 {
// src: PC_PDB_2019 0x1422f5110

namespace Scaleform
{
    namespace HeapPT
    {
        class AllocEngine
        {
        public:
            // One tiny heap block. Only its address is compared here.
            struct TinyBlock
            {
                uint8_t m_data[0x18];
            };
        };
    }

    // An intrusive list: its root node sits at offset 0 and doubles as the end sentinel.
    template <class T, class S>
    class List
    {
    public:
        // src: PC_PDB_2019 0x1422f5110
        bool FUN_1422f5110(T const* p) const
        {
            return p == reinterpret_cast<T const*>(&m_root);
        }

    private:
        uint8_t m_root[16];
    };

    template bool List<HeapPT::AllocEngine::TinyBlock, HeapPT::AllocEngine::TinyBlock>::FUN_1422f5110(
        HeapPT::AllocEngine::TinyBlock const* p) const;
}
}   // namespace f4m_1422f5110

// @f4 0x1422f5120
namespace f4m_1422f5120 {
struct ListNode_1422f5120 {
    ListNode_1422f5120* next;
    ListNode_1422f5120* prev;
};

void FUN_1422f5120(ListNode_1422f5120* node, ListNode_1422f5120* other)
{
    ListNode_1422f5120* next = node->next;

    other->prev = node;
    other->next = next;

    next = node->next;
    next->prev = other;
    node->next = other;
}
}   // namespace f4m_1422f5120

// @f4 0x1422f5140
namespace f4m_1422f5140 {
void FUN_1422f5140(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  *argument2 = argument1;
  argument2[1] = value1;
  **(uint64_t **)(argument1 + 8) = (uint64_t)argument2;
  *(int64_t **)(argument1 + 8) = argument2;
  return;
}
}   // namespace f4m_1422f5140

// @f4 0x1422f5160
namespace f4m_1422f5160 {
void FUN_1422f5160(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  *argument2 = argument1;
  argument2[1] = value1;
  **(uint64_t **)(argument1 + 8) = (uint64_t)argument2;
  *(int64_t **)(argument1 + 8) = argument2;
  return;
}
}   // namespace f4m_1422f5160

// @f4 0x1422f5180
namespace f4m_1422f5180 {
namespace Scaleform {
namespace Heap {

struct HeapSegment
{
    void* pNext;
    void* pPrev;
    unsigned __int64 SelfSize;
    unsigned long SegType;
    unsigned long Alignment;
    unsigned __int64 UseCount;
    void* pHeap;
    unsigned __int64 DataSize;
    unsigned char* pData;
};

} // namespace Heap

namespace HeapPT {

struct AllocBitSet2
{
    void* ReallocInPlace(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize, unsigned __int64* oldSize);
    unsigned __int64 GetAlignShift(const Heap::HeapSegment* seg, const void* ptr, unsigned __int64 size) const;
};

class AllocEngine
{
public:
    void* Realloc(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);

    void* pHeap;
    void* pSysAlloc;
    void* pBookkeeper;
    unsigned __int64 MinAlignShift;
    unsigned __int64 MinAlignMask;
    AllocBitSet2 Allocator;

private:
    void* reallocGeneral(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize,
                         unsigned __int64 allocType);
    void* reallocSysDirect(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);
};

} // namespace HeapPT
} // namespace Scaleform

extern unsigned int DAT_142ee8d28[];

// src: PC_PDB_2019 0x1422f5180
void* Scaleform::HeapPT::AllocEngine::Realloc(Scaleform::Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = 0;
    if (newSize < 0x20)
        newSize = 0x20;
    const unsigned __int64 mask = MinAlignMask;
    const unsigned __int64 alignedSize = (newSize + mask) & ~mask;
    const unsigned long segType = seg->SegType;

    if (segType <= 7)
    {
        oldSize = (unsigned __int64)((segType + 1) << MinAlignShift);
        if (alignedSize <= oldSize)
            return oldPtr;
        const unsigned __int64 allocType = DAT_142ee8d28[segType] + MinAlignShift;
        return reallocGeneral(seg, oldPtr, oldSize, alignedSize, allocType);
    }

    if (segType == 10)
    {
        void* const inPlace = Allocator.ReallocInPlace(seg, oldPtr, alignedSize, &oldSize);
        if (inPlace)
            return inPlace;
        const unsigned __int64 alignShift = Allocator.GetAlignShift(seg, oldPtr, oldSize);
        return reallocGeneral(seg, oldPtr, oldSize, alignedSize, alignShift);
    }

    return reallocSysDirect(seg, oldPtr, alignedSize);
}
}   // namespace f4m_1422f5180

// @f4 0x1422f52a0
namespace f4m_1422f52a0 {
namespace Scaleform {

namespace Heap {
struct HeapSegment;
}

namespace HeapPT {

struct PageLevel5 { Heap::HeapSegment* seg[256]; };
struct PageLevel4 { struct { PageLevel5* next; void* aux; } e[256]; };
struct PageLevel3 { struct { PageLevel4* next; void* aux; } e[4096]; };
struct PageLevel2 { struct { PageLevel3* next; void* aux; } e[4096]; };
struct PageLevel1 { struct { void* aux; PageLevel2* next; } e[4096]; };

}
}

extern Scaleform::HeapPT::PageLevel1* DAT_1465819f0;

namespace Scaleform { namespace HeapPT {

class AllocEngine
{
public:
    void* Realloc(void* oldPtr, unsigned __int64 newSize);
    void* Realloc(Heap::HeapSegment* seg, void* oldPtr, unsigned __int64 newSize);
};

// src: PC_PDB_2019 0x1422f52a0
void* AllocEngine::Realloc(void* oldPtr, unsigned __int64 newSize)
{
    unsigned __int64 a = (unsigned __int64)oldPtr;
    Heap::HeapSegment* seg = DAT_1465819f0->e[a >> 52].next->e[(a >> 40) & 0xfff].next->e[(a >> 28) & 0xfff].next->e[(a >> 20) & 0xff].next->seg[(a >> 12) & 0xff];
    return Realloc(seg, oldPtr, newSize);
}

} }
}   // namespace f4m_1422f52a0

// @f4 0x1422f5320
namespace f4m_1422f5320 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x707];
    Object2* m730; // +0x730
    Object3* m738; // +0x738
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_1422f61d0(Object*, void*);
void FUN_1422f6410(Object*, void*);
void FUN_14241fac0(void*, void*);

int FUN_1422f5320(Object* apArg1)
{
    if (apArg1->m730 != 0)
    {
        if (apArg1->m730->m20 == 0)
        {
            FUN_14241fac0(&apArg1->m28, apArg1->m730);
            FUN_1422f61d0(apArg1, apArg1->m730);
        }
    }
    if (apArg1->m738 != 0)
    {
        if (apArg1->m738->m20 == 0)
        {
            FUN_1422f6410(apArg1, apArg1->m738);
        }
    }
    apArg1->m730 = 0;
    apArg1->m738 = 0;
    return 0;
}
}   // namespace f4m_1422f5320

// @f4 0x1422f53e0
namespace f4m_1422f53e0 {
extern uint64_t FUN_1422f6120(void);

void FUN_1422f53e0(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = FUN_1422f6120();
  *(uint64_t *)(argument1 + 0x740) = ((argument2 + -1 + value1) / value1) * value1;
  return;
}
}   // namespace f4m_1422f53e0

// @f4 0x1422f5430
namespace f4m_1422f5430 {
// src: PC_PDB_2019 0x1422f5430 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    class MemoryHeapPT;

    // src: PDB 1.10.155 (members; the PDB's two-member unions as the used member plus a gap)
    template <class T>
    struct ListNode
    {
        uint8_t unknown000[0x8];
        union
        {
            T* pNext;
            uint8_t unknown008[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetFirst, IsNull)
    template <class T, class B>
    class List
    {
    public:
        const T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* node) const { return node == static_cast<const T*>(&Root); }

        ListNode<B> Root;
    };

    namespace Heap
    {
        // src: PDB 1.10.155 (base, members)
        struct HeapSegment : public ListNode<HeapSegment>
        {
            unsigned __int64 SelfSize;
            unsigned long SegType;
            unsigned long Alignment;
            unsigned __int64 UseCount;
            MemoryHeapPT* pHeap;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (slots, Category, VisitingFlags)
        class MemVisitor
        {
        public:
            enum Category
            {
                Cat_SystemDirect = 6,
                Cat_AllocBitSet = 7,
                Cat_AllocBitSetFree = 8,
                Cat_AllocTiny = 9,
                Cat_AllocTinyFree = 10
            };

            enum VisitingFlags
            {
                VF_SysAlloc = 1,
                VF_Starter = 2,
                VF_Bookkeeper = 4,
                VF_Heap = 0x10,
                VF_HeapFree = 0x20
            };

            virtual ~MemVisitor();
            virtual void Visit(const HeapSegment* segment, unsigned __int64 start, unsigned __int64 size, Category kind) = 0;
        };
    }

    // src: PDB 1.10.155 (slots)
    class SysAllocPaged
    {
    public:
        virtual ~SysAllocPaged();
        virtual bool initHeapEngine(const void*);
        virtual bool shutdownHeapEngine();
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void VisitMem(Heap::MemVisitor* visitor) const;
    };

    namespace HeapPT
    {
        // src: PDB 1.10.155 (VisitMem)
        class Starter
        {
        public:
            void FUN_14241d570(Heap::MemVisitor* visitor) const;   // Starter::VisitMem (src: PDB 1.10.155)
        };

        // src: PDB 1.10.155 (member, VisitMem)
        class PageTable
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor) { pStarter->FUN_14241d570(visitor); }

            Starter* pStarter;
        };

        extern PageTable* DAT_1465819f0;   // the global page table (no map name)

        // src: PDB 1.10.155 (VisitMem)
        class Bookkeeper
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const;
        };

        // src: PDB 1.10.155 (VisitMem)
        class FreeBin
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category kind) const;

            uint8_t unknown000[0x620];
        };

        // src: PDB 1.10.155 (members, VisitMem)
        class AllocBitSet2
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category kind) const
            {
                Bin.VisitMem(visitor, MinAlignShift, kind);
            }

            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            FreeBin Bin;
        };

        // src: PDB 1.10.155 (members, TinyBlock, VisitMem)
        class AllocEngine
        {
        public:
            struct TinyBlock : public ListNode<TinyBlock>
            {
                Heap::HeapSegment* pSegment;
            };

            void VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const;

            MemoryHeapPT* pHeap;
            SysAllocPaged* pSysAlloc;
            Bookkeeper* pBookkeeper;
            unsigned __int64 MinAlignShift;
            unsigned __int64 MinAlignMask;
            AllocBitSet2 Allocator;
            List<Heap::HeapSegment, Heap::HeapSegment> SegmentList;
            List<TinyBlock, TinyBlock> TinyBlocks[8];
        };

        void AllocEngine::VisitMem(Heap::MemVisitor* visitor, unsigned int flags) const
        {
            if (flags & Heap::MemVisitor::VF_SysAlloc)
            {
                pSysAlloc->VisitMem(visitor);
            }
            if (flags & Heap::MemVisitor::VF_Starter)
            {
                DAT_1465819f0->VisitMem(visitor);
            }
            if (flags & Heap::MemVisitor::VF_Bookkeeper)
            {
                pBookkeeper->VisitMem(visitor, flags);
            }
            if (!(flags & Heap::MemVisitor::VF_Heap))
            {
                return;
            }

            for (const Heap::HeapSegment* segment = SegmentList.GetFirst(); !SegmentList.IsNull(segment); segment = segment->pNext)
            {
                // segment types 0-7 hold tiny blocks of (type + 1) alignment units, 9 is a direct system block,
                // 10 a bit-set block (8, the bookkeeper's, never shows up here)
                switch (segment->SegType)
                {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                {
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_AllocTiny);
                    unsigned __int64 blockSize = (segment->SegType + 1) << MinAlignShift;
                    unsigned __int64 rest = segment->DataSize % blockSize;
                    if (rest)
                    {
                        // the end of the segment too small for one more block stays free
                        unsigned __int64 start = (unsigned __int64)segment->pData + segment->DataSize / blockSize * blockSize;
                        visitor->Visit(segment, start, rest, Heap::MemVisitor::Cat_AllocTinyFree);
                    }
                    break;
                }
                case 9:
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_SystemDirect);
                    break;
                case 10:
                    visitor->Visit(segment, (unsigned __int64)segment->pData, segment->DataSize, Heap::MemVisitor::Cat_AllocBitSet);
                    break;
                }
            }

            if (flags & Heap::MemVisitor::VF_HeapFree)
            {
                Allocator.VisitMem(visitor, Heap::MemVisitor::Cat_AllocBitSetFree);
                for (unsigned __int64 bin = 0; bin < 8; ++bin)
                {
                    const List<TinyBlock, TinyBlock>& blocks = TinyBlocks[bin];
                    for (const TinyBlock* tiny = blocks.GetFirst(); !blocks.IsNull(tiny); tiny = tiny->pNext)
                    {
                        visitor->Visit(tiny->pSegment, (unsigned __int64)tiny, (bin + 1) << MinAlignShift,
                                       Heap::MemVisitor::Cat_AllocTinyFree);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422f5430

// @f4 0x1422f55f0
namespace f4m_1422f55f0 {
typedef void (*Callback5V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1422f32f0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1422f55f0(int64_t argument1,int64_t *argument2)
{
  int64_t value1;

  for (value1 = *(int64_t *)(argument1 + 0x660); value1 != argument1 + 0x658;
      value1 = *(int64_t *)(value1 + 8)) {
    ((Callback5V)(*(uint64_t *)(*argument2 + 8)))((uint64_t)(argument2), (uint64_t)(5), (uint64_t)(*(uint64_t *)(value1 + 0x28)), (uint64_t)(*(uint64_t *)(value1 + 0x38)), (uint64_t)(*(int64_t *)(value1 + 0x30) + 0xfffU & 0xfffffffffffff000));
  }
  FUN_1422f32f0((uint64_t)(argument1 + 0x38), (uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(0x85));
  return;
}
}   // namespace f4m_1422f55f0

// @f4 0x1422f5690
namespace f4m_1422f5690 {
namespace Scaleform {

namespace Heap {
struct HeapSegment
{
    char pad[0x20];
    unsigned __int64 UseCount;
};
}

namespace HeapPT {

struct AllocBitSet2
{
    void* Alloc(unsigned __int64 size, unsigned __int64 alignSize, Heap::HeapSegment** pseg);
    char pad[1584];
};

class AllocEngine
{
public:
    void* allocBitSet(unsigned __int64 size, unsigned __int64 alignSize);

private:
    Heap::HeapSegment* allocSegmentBitSet(unsigned __int64 size, unsigned __int64 alignSize,
                                          unsigned __int64 dynaSize, bool* limHandlerOK);
    unsigned __int64 calcDynaSize() const;
public:

    char pad0[0x28];
    AllocBitSet2 Allocator;                 // 0x28
    char pad1[0x6f8 - 0x28 - 1584];
    unsigned __int64 Granularity;           // 0x6f8
};

// src: PC_PDB_2019 0x1422f5690
void* AllocEngine::allocBitSet(unsigned __int64 size, unsigned __int64 alignSize)
{
    bool limHandlerOK = false;
    do
    {
        Heap::HeapSegment* seg;
        void* ptr = Allocator.Alloc(size, alignSize, &seg);
        if (ptr)
        {
            ++seg->UseCount;
            return ptr;
        }
        if (!allocSegmentBitSet(size, alignSize, calcDynaSize(), &limHandlerOK))
        {
            if (!limHandlerOK)
                return 0;
            allocSegmentBitSet(size, alignSize, Granularity, &limHandlerOK);
        }
    } while (limHandlerOK);
    return 0;
}

}
}
}   // namespace f4m_1422f5690

// @f4 0x1422f5750
namespace f4m_1422f5750 {
int64_t FUN_14241edd0(uint64_t *a1, uint64_t a2, int64_t *a3);
uint64_t FUN_1422f6120(int64_t a1);
int64_t FUN_1422f59e0(int64_t a1, int64_t a2, uint64_t a3, uint64_t a4, char *a5);

int64_t FUN_1422f5750(int64_t a1, uint64_t a2)
{
  int64_t seg;
  char ok[8];
  ok[0] = '\0';
  do {
    int64_t l1 = FUN_14241edd0((uint64_t *)(a1 + 0x28), a2, &seg);
    if (l1 != 0) {
      *(int64_t *)(seg + 0x20) = *(int64_t *)(seg + 0x20) + 1;
      return l1;
    }
    uint64_t mask = *(uint64_t *)(a1 + 0x20);
    int64_t l3 = FUN_1422f59e0(a1, a2, mask + 1, FUN_1422f6120(a1), ok);
    if (l3 == 0) {
      if (ok[0] == '\0') {
        return 0;
      }
      FUN_1422f59e0(a1, a2, mask + 1, *(uint64_t *)(a1 + 0x6f8), ok);
    }
  } while (ok[0] != '\0');
  return 0;
}
}   // namespace f4m_1422f5750

// @f4 0x1422f59e0
namespace f4m_1422f59e0 {
// src: PC_PDB_2019 0x1422f59e0
// Scaleform::HeapPT::AllocEngine::allocSegmentBitSet (Scaleform/Kernel/HeapPT/HeapPT_AllocEngine.cpp):
// under the global heap lock, rounds the request up to the alignment and granularity, then allocates a
// bit-set segment with room for its 2-bits-per-unit bit set and initialises it for the bit-set allocator.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned int UInt32;

    // src: Scaleform (LockSafe: a critical section with a scoped locker)
    class LockSafe
    {
    public:
        class Locker
        {
        public:
            Locker(LockSafe* lock) : pLock(lock) { EnterCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }
            ~Locker() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&pLock->cs); }

            LockSafe* pLock;
        };

        char cs[0x28];   // 00 CRITICAL_SECTION
    };

    enum HeapSegType
    {
        Heap_SegmentBitSet = 10,
    };

    enum
    {
        Heap_PageSize = 0x1000,
    };

    namespace Heap
    {
        struct HeapSegment;
    }

    namespace HeapPT
    {
        // src: PC_PDB_2019 (HeapRoot, reduced)
        class HeapRoot
        {
        public:
            LockSafe* GetLock() { return &RootLock; }

            char unk000[0x888];
            LockSafe RootLock;   // 888
        };

        // src: PC_PDB_2019 (AllocBitSet2)
        class AllocBitSet2
        {
        public:
            void InitSegment(Heap::HeapSegment* seg);

            UPInt GetBitSetBytes(UPInt dataSize) const
            {
                UPInt units = (((UPInt)1 << MinAlignShift) - 1 + dataSize) >> MinAlignShift;
                return ((units + 15) >> 4) * sizeof(UInt32);
            }

            UPInt MinAlignShift;   // 00
        };

        // src: PC_PDB_2019 (AllocEngine, reduced)
        class AllocEngine
        {
        public:
            Heap::HeapSegment* allocSegmentBitSet(UPInt size, UPInt alignSize, UPInt granularity, bool* limHandlerOK) throw();

        private:
            Heap::HeapSegment* allocSegment(unsigned int segType, UPInt dataSize, UPInt alignSize, UPInt bitSetBytes, bool* limHandlerOK);

            void* pHeap;               // 00
            void* pSysAlloc;           // 08
            void* pBookkeeper;         // 10
            UPInt MinAlignShift;       // 18
            UPInt MinAlignMask;        // 20
            AllocBitSet2 Allocator;    // 28
        };
    }
}

extern Scaleform::HeapPT::HeapRoot* DAT_146591a08;   // Scaleform::HeapPT::GlobalRoot

namespace Scaleform { namespace HeapPT {

Heap::HeapSegment* AllocEngine::allocSegmentBitSet(UPInt size, UPInt alignSize, UPInt granularity, bool* limHandlerOK) throw()
{
    LockSafe::Locker lock(DAT_146591a08->GetLock());

    UPInt minAlign = MinAlignMask + 1;
    UPInt align = (alignSize > minAlign) ? alignSize : minAlign;
    UPInt extraSize = (align > Heap_PageSize) ? align : 0;
    size = (size - 1 + align + extraSize) & ~(align - 1);
    size = (size + granularity - 1) / granularity * granularity;

    Heap::HeapSegment* seg = allocSegment(Heap_SegmentBitSet, size, Heap_PageSize,
                                          Allocator.GetBitSetBytes(size), limHandlerOK);
    if (seg)
        Allocator.InitSegment(seg);
    return seg;
}

}}
}   // namespace f4m_1422f59e0

// @f4 0x1422f5ae0
namespace f4m_1422f5ae0 {
struct Object_1422f5ae0 {
    uint8_t unk000[0x6f8];
    void* unk6f8;
};

void* FUN_1422f6120(void* self);
void* FUN_1422f59e0(void* self, void* arg2, void* arg3, void* arg4, uint8_t* flag);

void* FUN_1422f5ae0(Object_1422f5ae0* self, void* arg2, void* arg3, uint8_t* flag)
{
    void* result = FUN_1422f6120(self);
    void* found = FUN_1422f59e0(self, arg2, arg3, result, flag);
    if (found != 0)
        return found;
    if (*flag != 0)
        return FUN_1422f59e0(self, arg2, arg3, self->unk6f8, flag);
    return 0;
}
}   // namespace f4m_1422f5ae0

// @f4 0x1422f5b60
namespace f4m_1422f5b60 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* cs);

namespace Scaleform
{
	class Lock
	{
	public:
		class Locker
		{
		public:
			Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pLock->cs)); }
			~Locker() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&pLock->cs)); }
			Lock* pLock;
		};
		uint8_t cs[0x28];
	};

	namespace HeapPT
	{
		struct HeapRoot
		{
			uint8_t unk000[0x888];
			Lock RootLock;  // 888
		};
	}
}

extern Scaleform::HeapPT::HeapRoot* DAT_146591a08;  // HeapPT::GlobalRoot

namespace Scaleform
{
	namespace Heap { struct HeapSegment; }

	namespace HeapPT
	{
		class AllocEngine
		{
		public:
			Heap::HeapSegment* allocSegmentLocked(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK);

		private:
			Heap::HeapSegment* allocSegment(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK) throw();
		};

		// src: PC_PDB_2019 0x1422f5b60
		Heap::HeapSegment* AllocEngine::allocSegmentLocked(unsigned segType, size_t dataSize, size_t alignSize, size_t bookkeepingSize, bool* limHandlerOK)
		{
			Lock::Locker locker(&DAT_146591a08->RootLock);
			return allocSegment(segType, dataSize, alignSize, bookkeepingSize, limHandlerOK);
		}
	}
}
}   // namespace f4m_1422f5b60

// @f4 0x1422f5e40
namespace f4m_1422f5e40 {
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* pLock);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* pLock);
}

struct LockBlock_1422f5e40 {
    unsigned __int64 unk0, unk8, unk10, unk18, unk20, unk28, unk30, unk38;
    unsigned __int64 unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    unsigned __int64 unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    unsigned __int64 unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    unsigned __int64 unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    unsigned __int64 unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    unsigned __int64 unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    unsigned __int64 unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    unsigned __int64 unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    unsigned __int64 unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    unsigned __int64 unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    unsigned __int64 unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    unsigned __int64 unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    unsigned __int64 unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    unsigned __int64 unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    unsigned __int64 unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    unsigned __int64 unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    unsigned __int64 unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    unsigned __int64 unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    unsigned __int64 unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    unsigned __int64 unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    unsigned __int64 unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    unsigned __int64 unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    unsigned __int64 unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    unsigned __int64 unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    unsigned __int64 unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    unsigned __int64 unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    unsigned __int64 unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    unsigned __int64 unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    unsigned __int64 unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    unsigned __int64 unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    unsigned __int64 unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    unsigned __int64 unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    unsigned __int64 unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    unsigned __int64 unk880;
    unsigned char section;
};

extern "C" LockBlock_1422f5e40* DAT_146591a08;

// The heap lock, by address.
struct LockRef_1422f5e40 {
    void* pLock;
};

namespace Scaleform {
namespace Heap {
struct HeapSegment {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
    unsigned __int64 Size;
    void* pFirst;
};
}

namespace HeapPT {

struct TinyBlock {
    TinyBlock* pNext;
    TinyBlock* pPrev;
    Heap::HeapSegment* pSegment;
};

struct TinyList {
    TinyBlock* pFirst;
    unsigned __int64 reserved;
};

class AllocEngine {
    unsigned __int64 unk00, unk08, unk10;
    unsigned __int64 MinAlignShift;
    unsigned __int64 unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    unsigned __int64 unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    unsigned __int64 unka0, unka8, unkb0, unkb8, unkc0, unkc8, unkd0, unkd8;
    unsigned __int64 unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    unsigned __int64 unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    unsigned __int64 unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198;
    unsigned __int64 unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    unsigned __int64 unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218;
    unsigned __int64 unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258;
    unsigned __int64 unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    unsigned __int64 unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8;
    unsigned __int64 unk2e0, unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318;
    unsigned __int64 unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned __int64 unk360, unk368, unk370, unk378, unk380, unk388, unk390, unk398;
    unsigned __int64 unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8;
    unsigned __int64 unk3e0, unk3e8, unk3f0, unk3f8, unk400, unk408, unk410, unk418;
    unsigned __int64 unk420, unk428, unk430, unk438, unk440, unk448, unk450, unk458;
    unsigned __int64 unk460, unk468, unk470, unk478, unk480, unk488, unk490, unk498;
    unsigned __int64 unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8;
    unsigned __int64 unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508, unk510, unk518;
    unsigned __int64 unk520, unk528, unk530, unk538, unk540, unk548, unk550, unk558;
    unsigned __int64 unk560, unk568, unk570, unk578, unk580, unk588, unk590, unk598;
    unsigned __int64 unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8;
    unsigned __int64 unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608, unk610, unk618;
    unsigned __int64 unk620, unk628, unk630, unk638, unk640, unk648, unk650, unk658;
    unsigned __int64 unk660;
    TinyList TinyBlocks[8];
    unsigned __int64 unk6e8, unk6f0, unk6f8, unk700, unk708, unk710, unk718;
    unsigned __int64 TinyFreeSpace;
    unsigned __int64 unk728, unk730, unk738, unk740, unk748;

    Heap::HeapSegment* allocSegment(unsigned int sizeIdx, unsigned __int64 bytes,
                                    unsigned __int64 alignment, unsigned __int64 flags,
                                    bool* pLimHandlerOK);
    void* allocSegmentTiny(unsigned int sizeIdx);
};

// src: PC_PDB_2019 0x1422f5e40
void* AllocEngine::allocSegmentTiny(unsigned int sizeIdx)
{
    bool limHandlerOK;
    LockRef_1422f5e40 lock = { &DAT_146591a08->section };
    EnterCriticalSection(lock.pLock);

    unsigned int blockSize = (sizeIdx + 1) << MinAlignShift;
    unsigned __int64 bytes = (unsigned __int64)blockSize * 4;
    unsigned __int64 allocSize = bytes > 0x1000 ? bytes : 0x1000;
    allocSize = (allocSize + 0xFFF) & ~0xFFFull;

    Heap::HeapSegment* pSeg = allocSegment(sizeIdx, allocSize, 0x1000, 0, &limHandlerOK);
    void* pResult;
    if (pSeg) {
        unsigned __int64 count = pSeg->Size / blockSize;
        TinyBlock* pBlock = (TinyBlock*)pSeg->pFirst;
        TinyList* pList = &TinyBlocks[sizeIdx];
        if (count) {
            do {
                pBlock->pSegment = pSeg;
                pBlock->pNext = pList->pFirst;
                pBlock->pPrev = (TinyBlock*)pList;
                pList->pFirst->pPrev = pBlock;
                pList->pFirst = pBlock;
                pBlock = (TinyBlock*)((unsigned char*)pBlock + blockSize);
            } while (--count);
        }
        TinyFreeSpace += pSeg->Size;
        pResult = pSeg->pFirst;
    } else pResult = 0;
    LeaveCriticalSection(lock.pLock);
    return pResult;
}

} }
}   // namespace f4m_1422f5e40

// @f4 0x1422f5f50
namespace f4m_1422f5f50 {
namespace Scaleform {
namespace HeapPT {
class AllocEngine;
}
}
namespace Scaleform {
namespace HeapPT {
class AllocEngine {
private:
    void * allocSysDirect(unsigned __int64 dataSize, unsigned __int64 alignSize);
};
}
}

extern int64_t DAT_146591a08;
uint8_t * FUN_1422f5810(uint8_t *, uint32_t, uint64_t, uint64_t, uint64_t, bool *);
uint8_t * FUN_1422f5bf0(uint8_t *, uint64_t, uint64_t, bool *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x1422f5f50
void * Scaleform::HeapPT::AllocEngine::allocSysDirect(unsigned __int64 dataSize, unsigned __int64 alignSize)
{
    uint8_t *self = (uint8_t *)this;
    uint64_t v1;
    int64_t v2;
    uint8_t *v3;
    bool home_8 [8];

    home_8[0] = false;
    if ((*(uint64_t *)(self + 0x710) != 0) && (dataSize >= *(uint64_t *)(self + 0x710))) {
        do {
            v3 = FUN_1422f5bf0(self,dataSize,alignSize,home_8);
            if (v3 != (uint8_t *)0x0) {
                *(int64_t *)(self + 0x728) = *(int64_t *)(self + 0x728) + *(int64_t *)(v3 + 0x30);
                return (void *)(*(uint8_t **)(v3 + 0x38));
            }
        } while (home_8[0] != false);
    }
    v1 = *(uint64_t *)(self + 0x6f0);
    home_8[0] = false;
    do {
        v2 = DAT_146591a08;
        EnterCriticalSection((uint8_t *)(DAT_146591a08 + 0x888));
        v3 = FUN_1422f5810(self,9,(((v1 - 1) + ((alignSize - 1) + dataSize & ~(alignSize - 1))) / v1) * v1,alignSize,0,home_8);
        LeaveCriticalSection((uint8_t *)(v2 + 0x888));
        if (v3 != (uint8_t *)0x0) {
            *(int64_t *)(self + 0x728) = *(int64_t *)(self + 0x728) + *(int64_t *)(v3 + 0x30);
            return (void *)(*(uint8_t **)(v3 + 0x38));
        }
    } while (home_8[0] != false);
    return (void *)((uint8_t *)0x0);
}
}   // namespace f4m_1422f5f50
