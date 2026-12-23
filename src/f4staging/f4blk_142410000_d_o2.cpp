// src/f4staging/f4blk_142410000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x14241d010
namespace f4m_14241d010 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d010
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct PageMH : public ListNode<PageMH>
{
    enum
    {
        PageSize    = 4096,
        PageMask    = PageSize-1,
        UnitShift   = 4,
        UnitSize    = 1 << UnitShift,
        UnitMask    = UnitSize - 1,
        BitSetBytes = PageSize/UnitSize/4,
        MaxBytes    = 512
    };
};
}}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    UPInt GetBytes() const
    {
        return GetBlocks() << PageMH::UnitShift;
    }
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks, UPInt alignMask);
    static UByte* GetAlignedPtr(UByte* start, UPInt alignMask);
    static bool   AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    BinNodeMH*  findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
// @f4-second-body 0x14241ccf0
UByte* ListBinMH::GetAlignedPtr(UByte* start, UPInt alignMask)
{
    UPInt aligned = (UPInt(start) + alignMask) & ~alignMask;
    return (UByte*)aligned;
}
bool ListBinMH::AlignmentIsOK(const BinNodeMH* node, UPInt blocks, UPInt alignMask)
{
    UPInt  bytes   = blocks << PageMH::UnitShift;
    UPInt  aligned = UPInt(GetAlignedPtr((UByte*)node, alignMask));
    return aligned + bytes <= UPInt(node) + node->GetBytes();
}
// @f4-second-body 0x14241d390
BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, UPInt blocks, UPInt alignMask)
{
    BinNodeMH* node = root;
    if (node) do
    {
        if (AlignmentIsOK(node, blocks, alignMask))
        {
            return node;
        }
        node = node->GetNext();
    }
    while(node != root);
    return 0;
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks, UPInt alignMask)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        do
        {
            best = findAligned(Roots[i], blocks, alignMask);
            if (best)
            {
                pullNode(i, best);
                break;
            }
        }
        while(++i < BinSize);
    }
    return best;
}
}}
}   // namespace f4m_14241d010

// @f4 0x14241d180
namespace f4m_14241d180 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on pullNode (kernel/heapmh/heapmh_freebin.cpp:58).
// src: PC_PDB_2019 0x14241d180
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    BinNodeMH*  GetPrev() const { return (BinNodeMH*)(Prev & ~UPInt(0xF)); }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    BinNodeMH*  PullBest(UPInt blocks);
private:
    void        pullNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
inline UByte LowerBit(UPInt val);
}}
namespace Scaleform { namespace HeapMH {
__forceinline void ListBinMH::pullNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (node != root)
    {
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    if (root != root->GetNext())
    {
        Roots[idx] = root->GetNext();
        node->GetPrev()->SetNext(node->GetNext());
        node->GetNext()->SetPrev(node->GetPrev());
        return;
    }
    Roots[idx] = 0;
    Mask &= ~(UPInt(1) << idx);
}
BinNodeMH* ListBinMH::PullBest(UPInt blocks)
{
    UPInt idx = Alg::Min<UPInt>(blocks-1, BinSize-1);
    BinNodeMH* best = 0;
    UPInt bits = Mask >> idx;
    if (bits)
    {
        UPInt i = idx + Alg::LowerBit(bits);
        best = Roots[i];
        pullNode(i, best);
    }
    return best;
}
}}
}   // namespace f4m_14241d180

// @f4 0x14241d280
namespace f4m_14241d280 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_FreeBin.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14241d280
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform { namespace HeapMH {
struct BinNodeMH
{
    UPInt   Prev;
    UPInt   Next;
    UPInt GetBlocks() const
    {
        return (Prev & 0xF) | ((Next & 0xF) << 4);
    }
    BinNodeMH*  GetNext() const { return (BinNodeMH*)(Next & ~UPInt(0xF)); }
    void        SetPrev(BinNodeMH* prev) { Prev = UPInt(prev) | (Prev & 0xF); }
    void        SetNext(BinNodeMH* next) { Next = UPInt(next) | (Next & 0xF); }
};
struct ListBinMH
{
    enum { BinSize = 8*sizeof(UPInt) };
    void        Push(UByte* node);
private:
    void        pushNode(UPInt idx, BinNodeMH* node);
    UPInt       Mask;
    BinNodeMH*  Roots[BinSize];
};
}}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace HeapMH {
inline void ListBinMH::pushNode(UPInt idx, BinNodeMH* node)
{
    BinNodeMH* root = Roots[idx];
    if (root)
    {
        node->SetPrev(root);
        node->SetNext(root->GetNext());
        root->GetNext()->SetPrev(node);
        root->SetNext(node);
    }
    else
    {
        node->SetPrev(node);
        node->SetNext(node);
    }
    Roots[idx] = node;
    Mask |= UPInt(1) << idx;
}
void ListBinMH::Push(UByte* node)
{
    BinNodeMH* tn = (BinNodeMH*)node;
    UPInt blocks = tn->GetBlocks();
    pushNode(Alg::Min<UPInt>(blocks-1, BinSize-1), tn);
}
}}
}   // namespace f4m_14241d280

// @f4 0x14241d310
namespace f4m_14241d310 {
struct Table_14241d310
{
    void FUN_14241d310();

    uint64_t header;            // 0x00
    char data[0x200];           // 0x08
};

void Table_14241d310::FUN_14241d310()
{
    header = 0;
    memset(data, 0, sizeof(data));
}
}   // namespace f4m_14241d310

// @f4 0x14241d330
namespace f4m_14241d330 {
// src: PC_PDB_2019 0x14241d330 void Scaleform::HeapMH::BinNodeMH::SetBlocks(unsigned __int64 blocks)
// (Scaleform/Kernel/HeapMH/HeapMH_FreeBin.cpp). Layout from the PDB.

namespace Scaleform {
namespace HeapMH {

class PageMH;

// src: PC_PDB_2019 Scaleform::HeapMH::BinNodeMH (24 bytes). The low 4 bits of Prev and Next hold the block count;
// the game loads Prev and then updates it in memory, which a volatile Prev reproduces.
struct BinNodeMH
{
    void SetBlocks(unsigned __int64 blocks);

    volatile unsigned __int64 Prev;
    unsigned __int64 Next;
    PageMH* Page;
};

void BinNodeMH::SetBlocks(unsigned __int64 blocks)
{
    uint8_t* self = (uint8_t*)this;
    Prev ^= (Prev ^ blocks) & 0xf;
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x10) = Prev;
    unsigned __int64 next = Next;
    Next = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
    *(unsigned __int64*)((self + ((0xfffffffffffffffull & blocks) + (0xfffffffffffffffull & blocks)) * 8) - 0x8) = (next & 0xfffffffffffffff0ull) | (blocks >> 4);
}

} // namespace HeapMH
} // namespace Scaleform
}   // namespace f4m_14241d330

// @f4 0x14241d370
namespace f4m_14241d370 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};



void FUN_14241d370(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = apThis->u8 & 0xf;
	apThis->u8 = apThis->u8 | auiArg1;
}
}   // namespace f4m_14241d370

// @f4 0x14241d380
namespace f4m_14241d380 {
// Keep the low four bits of the word and merge in the supplied bits.
void FUN_14241d380(uint64_t* word, uint64_t bits)
{
    *word = (*word & 0xF) | bits;
}
}   // namespace f4m_14241d380

// @f4 0x14241d390
namespace f4m_14241d390 {
// src: PC_PDB_2019 0x14241d390
namespace Scaleform { namespace HeapMH {

struct BinNodeMH
{
    unsigned __int64 GetBlocks() const { return (Prev & 0xF) | ((Next & 0xF) << 4); }
    unsigned __int64 GetBytes() const { return GetBlocks() << 4; }
    BinNodeMH* GetNext() const { return (BinNodeMH*)(Next & ~(unsigned __int64)0xF); }
    unsigned __int64 Prev;
    unsigned __int64 Next;
    unsigned __int64 Unused;
};

struct ListBinMH
{
private:
    BinNodeMH* findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask);
    char data[0x208];
};

BinNodeMH* ListBinMH::findAligned(BinNodeMH* root, unsigned __int64 blocks, unsigned __int64 alignMask)
{
    BinNodeMH* node = root;
    if (node)
    {
        do
        {
            unsigned char* end = (unsigned char*)node + node->GetBytes();
            unsigned char* aligned = (unsigned char*)(((unsigned __int64)node + alignMask) & ~alignMask);
            if (aligned + (blocks << 4) <= end)
                return node;
            node = node->GetNext();
        } while (node != root);
    }
    return 0;
}

} }
}   // namespace f4m_14241d390

// @f4 0x14241d520
namespace f4m_14241d520 {
void FUN_14241d5c0(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_14241d520(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_14241d5c0(auiArg0, auiArg1, 0x100, auiArg2, auiArg3);
	return auiArg0;
}
}   // namespace f4m_14241d520

// @f4 0x14241d550
namespace f4m_14241d550 {
void FUN_14241d6e0();

void FUN_14241d550(void)
{
    FUN_14241d6e0();
    return;
}
}   // namespace f4m_14241d550

// @f4 0x14241d560
namespace f4m_14241d560 {
void FUN_14241d890();

void FUN_14241d560(void)
{
    FUN_14241d890();
    return;
}
}   // namespace f4m_14241d560

// @f4 0x14241d570
namespace f4m_14241d570 {
uint64_t FUN_14241dee0(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t FUN_14241d570(uint64_t arg1, uint64_t arg2)
{
    return FUN_14241dee0(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(3) - 0x1), 3);
}
}   // namespace f4m_14241d570

// @f4 0x14241d580
namespace f4m_14241d580 {
void* FUN_14241def0(void* a, void* b, uint32_t c, uint32_t d);

// Reasoned: FUN_14241def0 with its fixed arguments (2, 0x82).
void* FUN_14241d580(void* a, void* b)
{
    return FUN_14241def0(a, b, 2, 0x82);
}
}   // namespace f4m_14241d580

// @f4 0x14241d590
namespace f4m_14241d590 {
struct Object;

struct Object
{
	char pad00[0x8];
	Object* p8;
	Object* p10;
};



Object* FUN_14241d590(Object* apThis)
{
	apThis->p8 = apThis;
	apThis->p10 = apThis;
	return apThis;
}
}   // namespace f4m_14241d590

// @f4 0x14241d5a0
namespace f4m_14241d5a0 {
// Stand-in (Q5 flagged until include/ has the class).
struct Cls14241d5a0 {
    void* f00;              // +0x00
    void* f08;              // +0x08

    Cls14241d5a0* FUN_14241d5a0();
};

Cls14241d5a0* Cls14241d5a0::FUN_14241d5a0()
{
    f00 = this;
    f08 = this;
    return this;
}
}   // namespace f4m_14241d5a0

// @f4 0x14241d5b0
namespace f4m_14241d5b0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_14241d5b0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_14241d5b0

// @f4 0x14241d6e0
namespace f4m_14241d6e0 {
struct Counted_14241d6e0
{
    char pad00[0x30];
    int64_t count;      // 0x30
};

struct Table_14241d6e0;

void* FUN_142121550(Table_14241d6e0* table, void* a, void* b, Counted_14241d6e0** out);

struct Owner_14241d6e0
{
    char pad00[0x98];
    char table[8];      // 0x98

    void* Acquire(void* a, void* b)
    {
        Counted_14241d6e0* found;
        void* result = FUN_142121550((Table_14241d6e0*)table, a, b, &found);
        if (result)
            ++found->count;
        return result;
    }
    bool FUN_14241df40(void* a, void* b);
    void* FUN_14241d6e0(void* a, void* b);
};

void* Owner_14241d6e0::FUN_14241d6e0(void* a, void* b)
{
    void* result = Acquire(a, b);
    if (result)
        return result;
    if (!FUN_14241df40(a, b))
        return 0;
    result = Acquire(a, b);
    if (result)
        return result;
    if (!FUN_14241df40(a, b))
        return 0;
    return Acquire(a, b);
}
}   // namespace f4m_14241d6e0

// @f4 0x14241d7e0
namespace f4m_14241d7e0 {
namespace Scaleform
{
    typedef size_t UPInt;

    namespace HeapPT
    {
        struct HdrPage;

        struct TreeSeg
        {
            TreeSeg*       AddrParent;
            TreeSeg*       AddrChild[2];
            HdrPage*       Headers;
            unsigned char* Buffer;
            UPInt          Size;
            UPInt          UseCount;
            unsigned long  AlignShift;
            unsigned long  HeadBytes;
        };

        class Granulator
        {
        public:
            // Orders the segment tree by buffer address.
            struct SegTreeAccessor
            {
                static UPInt GetKey(const TreeSeg* n) { return UPInt(n->Buffer); }
                static const TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
            };
        };
    }

    template<class T, class Accessor>
    class RadixTree
    {
    public:
        // The node with the smallest key >= key, or null.
        const T* FindGrEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* rst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* rt = Accessor::GetChild(node, 1);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (rt && rt != node)
                    {
                        rst = rt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = rst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 0) == 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = nodeKey - key;
                    if (nodeKey >= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        // The node with the largest key <= key, or null.
        // src: PC_PDB_2019 0x14241d7e0
        const T* FindLeEq(UPInt key) const
        {
            const T* node = Root;
            const T* best = 0;
            UPInt bestDist = ~UPInt(0);
            if (node)
            {
                const T* lst = 0;
                UPInt bits = key;
                for (;;)
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        best = node;
                        bestDist = dist;
                        if (dist == 0)
                        {
                            return node;
                        }
                    }
                    const T* lt = Accessor::GetChild(node, 0);
                    node = Accessor::GetChild(node, bits >> (8 * sizeof(UPInt) - 1));
                    if (lt && lt != node)
                    {
                        lst = lt;
                    }
                    if (node == 0)
                    {
                        break;
                    }
                    bits <<= 1;
                }
                for (node = lst; node; node = Accessor::GetChild(node, Accessor::GetChild(node, 1) != 0))
                {
                    UPInt nodeKey = Accessor::GetKey(node);
                    UPInt dist = key - nodeKey;
                    if (nodeKey <= key && dist < bestDist)
                    {
                        bestDist = dist;
                        best = node;
                    }
                }
            }
            return best;
        }


        T* Root;
    };

    template const HeapPT::TreeSeg* RadixTree<HeapPT::TreeSeg, HeapPT::Granulator::SegTreeAccessor>::FindLeEq(UPInt key) const;
}
}   // namespace f4m_14241d7e0

// @f4 0x14241d890
namespace f4m_14241d890 {
struct Node_14241d890 {
    char pad00[0x30];
    int64_t refCount;       // 0x30
};

struct Owner_14241d890 {
    char pad00[0x88];
    char first[0x10];       // 0x88
    char second[0x10];      // 0x98

    bool FUN_14241d890(void* a, void* b, void* c);
};

Node_14241d890* FUN_14241d7e0(void* self);
void FUN_142121910(void* self, Node_14241d890* node, void* a, void* b, void* c);
bool FUN_14241e180(Owner_14241d890* self, Node_14241d890* node);

bool Owner_14241d890::FUN_14241d890(void* a, void* b, void* c)
{
    Node_14241d890* node = FUN_14241d7e0(first);
    FUN_142121910(second, node, a, b, c);
    if (--node->refCount == 0)
        return FUN_14241e180(this, node);
    return true;
}
}   // namespace f4m_14241d890

// @f4 0x14241dac0
namespace f4m_14241dac0 {
// Resizing a granulator block in place: the lite allocator tries first; when the
// segment itself has to shrink or grow the system allocator reallocates it and
// the footprint and segment bounds follow.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef unsigned short   UPIntHalf;
typedef unsigned char    UByte;

class SysAllocPaged
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual bool ReallocSegment(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);
};

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(UPInt key) const;

    void* Root;
};

namespace HeapPT {

struct HdrPage;

struct TreeSeg
{
    void* unk00;
    void* unk08;
    void* unk10;
    HdrPage* Headers;
    UByte* Buffer;
    UPInt Size;
    void* unk30;
    unsigned AlignShift;
    unsigned HeadBytes;
};

class AllocLite
{
public:
    enum ReallocResult
    {
        ReallocSucceeded,
        ReallocShrinkedAtTail,
        ReallocFailed,
        ReallocFailedAtTail
    };

    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);
    bool TrimAt(TreeSeg* seg, UByte* ptr);
    void Extend(TreeSeg* seg, UPInt incSize);
    UPInt GetMinSize() const { return MinSize; }

    void* unk00;
    UPInt MinSize;
};

class Granulator
{
public:
    struct SegTreeAccessor
    {
    };

    bool ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize);

private:
    bool hasHeaders(const TreeSeg* seg) const
    {
        return (UByte*)seg->Headers + HdrPageSize == seg->Buffer;
    }

    UByte* getSegBase(TreeSeg* seg)
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        return seg->Buffer - hdrSize - seg->HeadBytes;
    }

    UPInt getSegSize(const TreeSeg* seg) const
    {
        UPInt  hdrSize = hasHeaders(seg) ? HdrPageSize : 0;
        UPInt  tailBytes = seg->HeadBytes ? Allocator.GetMinSize() - seg->HeadBytes : 0;
        return seg->Size + hdrSize + seg->HeadBytes + tailBytes;
    }

public:
    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    unsigned char unk31[0x07];
    void* unk38[8];
    unsigned char unk78[0x10];
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;
};

// src: PC_PDB_2019 0x14241dac0
bool Granulator::ReallocInPlace(void* oldPtr, UPInt oldSize, UPInt newSize, UPInt alignSize)
{
    if (alignSize < Allocator.GetMinSize())
        alignSize = Allocator.GetMinSize();

    bool ret = false;
    TreeSeg* seg = (TreeSeg*)UsedSeg.FindLeEq(UPInt(oldPtr));

    AllocLite::ReallocResult res =
        Allocator.ReallocInPlace(seg, oldPtr, oldSize, newSize, alignSize);

    if (!HasRealloc)
    {
        return res < AllocLite::ReallocFailed;
    }

    if (res == AllocLite::ReallocSucceeded)
    {
        return true;
    }

    UByte* segBase    = getSegBase(seg);
    UPInt  oldSegSize = getSegSize(seg);
    UPInt  newSegSize;

    UPInt buffer = UPInt(segBase);
    UPInt oldEnd = UPInt(oldPtr) - buffer + oldSize;
    UPInt newEnd = UPInt(oldPtr) - buffer + newSize;
    oldEnd = (oldEnd + alignSize-1) & ~(alignSize-1);
    newEnd = (newEnd + alignSize-1) & ~(alignSize-1);
    oldEnd = (oldEnd + Granularity-1) / Granularity * Granularity;
    newEnd = (newEnd + Granularity-1) / Granularity * Granularity;

    if (res == AllocLite::ReallocShrinkedAtTail)
    {
        if (newEnd < oldEnd)
        {
            newSegSize = buffer + newEnd - UPInt(segBase);
            Allocator.TrimAt(seg, (UByte*)(buffer + newEnd));
            if (pSysAlloc->ReallocSegment(segBase, oldSegSize, newSegSize,
                                          UPInt(1) << seg->AlignShift))
            {
                Footprint -= oldSegSize - newSegSize;
            }
            else
            {
                Allocator.Extend(seg, oldSegSize - newSegSize);
            }
        }
        return true;
    }

    if (res == AllocLite::ReallocFailedAtTail)
    {
        while (newEnd <= oldEnd)
        {
            newEnd += Granularity;
        }
        newSegSize = buffer + newEnd - UPInt(segBase);
        if (pSysAlloc->ReallocSegment(segBase, oldSegSize, newSegSize,
                                      UPInt(1) << seg->AlignShift))
        {
            Footprint += newSegSize - oldSegSize;
            Allocator.Extend(seg, newSegSize - oldSegSize);
            Allocator.ReallocInPlace(seg, oldPtr, oldSize, newSize, alignSize);
            return true;
        }
    }

    return ret;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_14241dac0

// @f4 0x14241ddd0
namespace f4m_14241ddd0 {
struct TreeNode
{
    TreeNode* parent;
    TreeNode* child[2];
};

struct Tree
{
    TreeNode* root;

    void FUN_14241ddd0(TreeNode* node);
};

void Tree::FUN_14241ddd0(TreeNode* node)
{
    TreeNode** link = &node->child[1];
    TreeNode* leaf = *link;
    if (!leaf)
    {
        link = &node->child[0];
        leaf = *link;
    }
    if (leaf)
    {
        while (true)
        {
            TreeNode** next = &leaf->child[1];
            TreeNode* n = *next;
            if (!n)
            {
                next = &leaf->child[0];
                n = *next;
                if (!n)
                {
                    break;
                }
            }
            link = next;
            leaf = n;
        }
        *link = nullptr;
    }
    TreeNode* parent = node->parent;
    if (parent)
    {
        if (node == root)
        {
            root = leaf;
        }
        else
        {
            parent->child[parent->child[0] != node] = leaf;
        }
        if (leaf)
        {
            leaf->parent = parent;
            TreeNode* left = node->child[0];
            if (left)
            {
                leaf->child[0] = left;
                left->parent = leaf;
            }
            TreeNode* right = node->child[1];
            if (right)
            {
                leaf->child[1] = right;
                right->parent = leaf;
            }
        }
    }
    node->child[1] = nullptr;
    node->child[0] = nullptr;
    node->parent = nullptr;
}
}   // namespace f4m_14241ddd0

// @f4 0x14241dee0
namespace f4m_14241dee0 {
void FUN_142122230(unsigned __int64, unsigned __int64, unsigned int);

void FUN_14241dee0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, void*, unsigned int auiArg3)
{
	FUN_142122230(auiArg0 + 0x98, auiArg1, (unsigned int)auiArg3);
}
}   // namespace f4m_14241dee0

// @f4 0x14241def0
namespace f4m_14241def0 {
// Stand-in owner for the target (Q5 flagged until include/ has the class): an unknown
// body, the heap block whose data pointer is passed along, and the spin lock subobject.
class FUN_14241def0_class {
public:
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
    BSTArrayHeapAllocator m_heap;   // +0x88 (data at +0x88, capacity at +0x90)
    BSSpinLock m_lock;              // +0x98

    void FUN_14241def0(void* arg2, uint32_t arg3, uint32_t arg4);
};

void FUN_14241e460(FUN_14241def0_class* self, void* data, void* arg2, uint32_t arg3);
void FUN_142122270(BSSpinLock* lock, void* arg2, uint32_t arg4);

// Hands the heap block's data to the first routine with the owner as context, then runs
// the second routine on the lock member, forwarding the saved arguments.
void FUN_14241def0_class::FUN_14241def0(void* arg2, uint32_t arg3, uint32_t arg4)
{
    FUN_14241e460(this, m_heap.data, arg2, arg3);
    return FUN_142122270(&m_lock, arg2, arg4);
}
}   // namespace f4m_14241def0

// @f4 0x14241df40
namespace f4m_14241df40 {
extern const unsigned char DAT_142eb9b60[256];

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Alg {
    inline UByte UpperBit(UPInt val) {
        if (val & 0xFFFFFFFF00000000ULL) {
            if (val & 0xFFFF000000000000ULL) {
                if (val & 0xFF00000000000000ULL) {
                    return (UByte)(DAT_142eb9b60[val >> 56] + 56);
                }
                return (UByte)(DAT_142eb9b60[(val >> 48) & 0xFF] + 48);
            }
            if (val & 0x0000FF0000000000ULL) {
                return (UByte)(DAT_142eb9b60[(val >> 40) & 0xFF] + 40);
            }
            return (UByte)(DAT_142eb9b60[(val >> 32) & 0xFF] + 32);
        }
        if (val & 0x00000000FFFF0000ULL) {
            if (val & 0x00000000FF000000ULL) {
                return (UByte)(DAT_142eb9b60[(val >> 24) & 0xFF] + 24);
            }
            return (UByte)(DAT_142eb9b60[(val >> 16) & 0xFF] + 16);
        }
        if (val & 0x000000000000FF00ULL) {
            return (UByte)(DAT_142eb9b60[(val >> 8) & 0xFF] + 8);
        }
        return DAT_142eb9b60[val & 0xFF];
    }
}

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
    virtual bool InitHeapEngine(const void* params) = 0;
    virtual bool ShutdownHeapEngine() = 0;
    virtual void GetInfo(void* info) const = 0;
    virtual void* Alloc(UPInt size, UPInt align) = 0;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List {
public:
    ListNode<T> Root;

    void PushBack(T* elem) {
        elem->pPrev = Root.pPrev;
        elem->pNext = (T*)&Root;
        Root.pPrev->pNext = elem;
        Root.pPrev = elem;
    }
};

template <class T, class Accessor>
class List2 {
public:
    T Root;

    bool IsEmpty() const {
        return Accessor::GetNext(&Root) == &Root;
    }

    T* GetFirst() {
        return Accessor::GetNext(&Root);
    }

    void PushBack(T* elem) {
        Accessor::SetPrev(elem, Accessor::GetPrev(&Root));
        Accessor::SetNext(elem, &Root);
        Accessor::SetNext(Accessor::GetPrev(&Root), elem);
        Accessor::SetPrev(&Root, elem);
    }

    static void Remove(T* elem) {
        Accessor::SetNext(Accessor::GetPrev(elem), Accessor::GetNext(elem));
        Accessor::SetPrev(Accessor::GetNext(elem), Accessor::GetPrev(elem));
    }
};

template <class T, class Accessor>
class RadixTree {
public:
    T* Root;

    T* Insert(T* n) {
        Accessor::SetChild(n, 1, 0);
        Accessor::SetChild(n, 0, 0);
        Accessor::SetParent(n, 0);
        T* p = (T*)&Root;
        if (Root == 0) {
            Root = n;
        } else {
            p = *(T**)p;
            UPInt key = Accessor::GetKey(n);
            UPInt bits = key;
            for (;;) {
                if (Accessor::GetKey(p) == key) {
                    return p;
                }
                UPInt side = bits >> (sizeof(UPInt) * 8 - 1);
                bits <<= 1;
                T** c = &p->AddrChild[side];
                if (*c == 0) {
                    *c = n;
                    break;
                }
                p = *c;
            }
        }
        Accessor::SetParent(n, p);
        return 0;
    }
};

namespace HeapPT {

struct HdrPage : ListNode<HdrPage> {
    UPInt UseCount;
};

struct TreeSeg {
    TreeSeg* AddrParent;
    TreeSeg* AddrChild[2];
    HdrPage* Headers;
    UByte* Buffer;
    UPInt Size;
    UPInt UseCount;
    UInt32 AlignShift;
    UInt32 HeadBytes;
};

class AllocLite {
public:
    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
    void* SizeTree;
    void* AddrTree;
    UPInt FreeBlocks;

    UPInt GetMinSize() const { return MinSize; }
    void InitSegment(TreeSeg* seg);
};

class Granulator {
public:
    struct SegListAccessor {
        static void SetPrev(TreeSeg* self, TreeSeg* what) { self->AddrChild[0] = what; }
        static void SetNext(TreeSeg* self, TreeSeg* what) { self->AddrChild[1] = what; }
        static TreeSeg* GetPrev(const TreeSeg* self) { return self->AddrChild[0]; }
        static TreeSeg* GetNext(const TreeSeg* self) { return self->AddrChild[1]; }
    };

    struct SegTreeAccessor {
        static UPInt GetKey(const TreeSeg* n) { return (UPInt)n->Buffer; }
        static TreeSeg* GetChild(const TreeSeg* n, UPInt i) { return n->AddrChild[i]; }
        static void SetChild(TreeSeg* n, UPInt i, TreeSeg* c) { n->AddrChild[i] = c; }
        static void SetParent(TreeSeg* n, TreeSeg* p) { n->AddrParent = p; }
    };

    SysAllocPaged* pSysAlloc;
    UPInt Granularity;
    UPInt HdrPageSize;
    UPInt HdrCapacity;
    UPInt MinAlign;
    UPInt MaxAlign;
    bool HasRealloc;
    List<HdrPage, HdrPage> HdrList;
    List2<TreeSeg, SegListAccessor> FreeSeg;
    RadixTree<TreeSeg, SegTreeAccessor> UsedSeg;
    UPInt Footprint;
    AllocLite Allocator;

private:
    bool allocSegment(unsigned __int64 size, unsigned __int64 alignSize);
};

// src: PC_PDB_2019 0x14241df40
bool Granulator::allocSegment(unsigned __int64 size, unsigned __int64 alignSize) {
    if (alignSize < MinAlign) {
        alignSize = MinAlign;
    }

    UPInt hdrSize = FreeSeg.IsEmpty() ? HdrPageSize : 0;
    UPInt minSize = Allocator.GetMinSize();
    UPInt allocAlign = alignSize;
    if (allocAlign < minSize) {
        allocAlign = minSize;
    }
    if (allocAlign > MaxAlign) {
        allocAlign = MaxAlign;
    }

    UPInt extraAlign = (alignSize > MaxAlign) ? alignSize : 0;
    UPInt extraHead = (allocAlign < minSize) ? minSize : 0;
    if (extraAlign <= extraHead) {
        extraAlign = 0;
    }

    UPInt allocSize = size + hdrSize + extraAlign;
    allocSize = (allocSize + alignSize - 1) & ~(alignSize - 1);
    allocSize = ((allocSize + Granularity - 1) / Granularity) * Granularity;
    allocSize += extraHead;
    allocSize = (allocSize + minSize - 1) & ~(minSize - 1);

    UByte* ptr = (UByte*)pSysAlloc->Alloc(allocSize, allocAlign);
    if (!ptr) {
        return false;
    }

    UByte* start = (UByte*)(((UPInt)ptr + minSize - 1) & ~(minSize - 1));
    UByte* end = (UByte*)(((UPInt)(ptr + allocSize)) & ~(minSize - 1));

    if (hdrSize) {
        memset(start, 0, hdrSize);
        HdrPage* hdrPage = (HdrPage*)start;
        hdrPage->UseCount = 0;
        for (UPInt i = 0; i < HdrCapacity; ++i) {
            TreeSeg* seg = (TreeSeg*)(start + ((sizeof(HdrPage) + sizeof(TreeSeg) - 1) & ~(sizeof(TreeSeg) - 1)) + i * sizeof(TreeSeg));
            seg->Headers = hdrPage;
            FreeSeg.PushBack(seg);
        }
        HdrList.PushBack(hdrPage);
    }

    UByte* buf = start + hdrSize;
    TreeSeg* seg = FreeSeg.GetFirst();
    FreeSeg.Remove(seg);
    ++seg->Headers->UseCount;
    seg->Buffer = buf;
    seg->Size = (UPInt)(end - buf);
    seg->UseCount = 0;
    seg->AlignShift = Alg::UpperBit(allocAlign);
    seg->HeadBytes = (UInt32)(start - ptr);

    UsedSeg.Insert(seg);
    Allocator.InitSegment(seg);
    Footprint += allocSize;
    return true;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_14241df40
