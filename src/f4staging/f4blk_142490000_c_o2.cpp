// src/f4staging/f4blk_142490000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <climits>

// @f4 0x14249c050
namespace f4m_14249c050 {
extern "C" {
bool __fastcall FUN_141b112d0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140516ae0(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                delete p;
            }
        }
    }
};

struct SmartPtrScrapAlloc {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public SmartPtrScrapAlloc {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: PC_PDB_2019 0x14249c050
    bool FUN_14249c050(uint32_t newSize);
};

bool SmartPtrArray::FUN_14249c050(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b112d0(this, newSize, sizeof(SmartPtr));
        } else {
            ok = FUN_141b11360(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140516ae0(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14249c050

// @f4 0x14249c410
namespace f4m_14249c410 {
extern "C" void FUN_141b10d00(BSTArrayBase* pThis);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* pThis);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

struct BSTSmallArrayStub {
    unsigned int uiCapacity;
    unsigned int pad0;
    void* data[14];
    BSTArrayBase base;
    BSTSmallArrayStub() : uiCapacity(0x80000000) {
        FUN_141b10d00(&base);
    }
};

struct BSTArrayStub {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    BSTArrayStub() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSTSmallArrayStub VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArrayStub CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;

    BSPathingSolution();
};

// src: PC_PDB_2019 0x14249c410
BSPathingSolution::BSPathingSolution()
    : iFirstLoadedVirtualNodeIndex(-1)
    , iLastLoadedVirtualNodeIndex(-1)
    , fGoalRadius(-1.0f)
    , bIncompletePath(false)
    , bRequestGoalUnused(false)
{
}
}   // namespace f4m_14249c410

// @f4 0x14249c480
namespace f4m_14249c480 {
void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : capacity(0x80000000) {}

    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() { FUN_141b10d00(this); }
};

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BSVirtualPathingNode {
public:
    uint64_t unk00[7];
};

class BSPathingNode {
public:
    uint64_t unk00[9];
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    BSPathingSolution(const BSPathingSolution& arPath);

    void CopyTo(BSPathingSolution* apPath) const;

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// src: PC_PDB_2019 0x14249c480
BSPathingSolution::BSPathingSolution(const BSPathingSolution& arPath)
{
    arPath.CopyTo(this);
}
}   // namespace f4m_14249c480

// @f4 0x14249c4f0
namespace f4m_14249c4f0 {
// Destructor of a container record (name unknown): shuts it down (FUN_14249c8e0), destroys its array of 0x48-byte
// entries (+0x90; each by FUN_1424cae30), then its member at +8 (FUN_1424a2f80).

void FUN_141b10fc0(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

struct Entry14249c4f0
{
    ~Entry14249c4f0() throw() { FUN_1424cae30(); }
    void FUN_1424cae30() throw();

    char unk00[0x48];
};

struct EntryArray14249c4f0
{
    ~EntryArray14249c4f0() throw()
    {
        Entry14249c4f0* item = (Entry14249c4f0*)allocator.data;
        if (item) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~Entry14249c4f0();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Member14249c4f0
{
    ~Member14249c4f0() throw() { FUN_1424a2f80(); }
    void FUN_1424a2f80() throw();

    char unk00[0x88];
};

struct Container14249c4f0
{
    ~Container14249c4f0();
    void FUN_14249c8e0() throw();

    void* unk00;                   // 00
    Member14249c4f0 member;        // 08
    EntryArray14249c4f0 entries;   // 90
};

Container14249c4f0::~Container14249c4f0()
{
    FUN_14249c8e0();
}
}   // namespace f4m_14249c4f0

// @f4 0x14249c6f0
namespace f4m_14249c6f0 {
struct SaveWriter_14249c6f0
{
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteCount(uint32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void WriteBool(bool value);
};

struct Entry_14249c6f0
{
    uint64_t unk00[9];
};

void FUN_1424caee0(Entry_14249c6f0* entry, SaveWriter_14249c6f0* writer) throw();
void FUN_1424cae30(Entry_14249c6f0* entry) throw();
void FUN_1424a4230(SaveWriter_14249c6f0* writer, void* header) throw();
void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();

struct BSScrapArrayAllocator
{
    void Deallocate() throw();
    void* heap;
    Entry_14249c6f0* data;
    uint32_t capacity;
};

struct EntryArray_14249c6f0
{
    Entry_14249c6f0* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

struct ScrapEntryArray_14249c6f0 : BSScrapArrayAllocator
{
    BSTArrayBase base;
};

struct Owner_14249c6f0
{
    void* vtable;
    uint64_t header;
    uint64_t pad10[15];
    uint32_t value88;
    uint32_t value8c;
    EntryArray_14249c6f0 entries;
    float valueA8;
    bool flagAC;
    bool flagAD;

    void FUN_14249c6f0(SaveWriter_14249c6f0* writer);
};

void Owner_14249c6f0::FUN_14249c6f0(SaveWriter_14249c6f0* writer)
{
    FUN_1424a4230(writer, &header);
    writer->WriteUInt(value88);
    writer->WriteUInt(value8c);
    uint32_t count = entries.size;
    writer->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_1424caee0(&entries.data[i], writer);
    writer->WriteFloat(valueA8);
    writer->WriteBool(flagAC);
    writer->WriteBool(flagAD);

    ScrapEntryArray_14249c6f0 extra;
    extra.heap = 0;
    extra.data = 0;
    extra.capacity = 0;
    FUN_141b10d00(&extra.base);
    uint32_t extraCount = extra.base.size;
    writer->WriteCount(extraCount);
    for (uint32_t i = 0; i < extraCount; ++i)
        FUN_1424caee0(&extra.data[i], writer);
    if (extra.data)
    {
        Entry_14249c6f0* e = extra.data;
        uint32_t n = extra.base.size;
        if (n)
        {
            uint64_t i = n;
            do
            {
                FUN_1424cae30(e);
                ++e;
            } while (--i);
        }
        extra.Deallocate();
        extra.base.size = 0;
    }
    FUN_141b10fc0(&extra.base);
}
}   // namespace f4m_14249c6f0

// @f4 0x14249c860
namespace f4m_14249c860 {
extern int DAT_146593da0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14249c860()
{
    if (DAT_146593da0 == 0)
    {
        FUN_141b10470(&DAT_146593da0, "BSPathingSolution", 0, 0);
    }
    return DAT_146593da0;
}
}   // namespace f4m_14249c860

// @f4 0x14249c8a0
namespace f4m_14249c8a0 {
extern int DAT_146593da0;
void FUN_141b10470(void*, const char*, int, int);

int FUN_14249c8a0()
{
    if (DAT_146593da0 == 0)
    {
        FUN_141b10470(&DAT_146593da0, "BSPathingSolution", 0, 0);
    }
    return DAT_146593da0;
}
}   // namespace f4m_14249c8a0

// @f4 0x14249ca00
namespace f4m_14249ca00 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& cell) const = 0;
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;

private:
    unsigned char locationData[0x38];
};

class BSVirtualPathingNode : public BSPathingLocation {
public:
    bool IsVirtualTeleportDoorNode() const;
};

class BSPathingSolution {
public:
    bool IsValid() const;

private:
    uintptr_t pathingBase;
    unsigned virtualNodeCapacity;
    union {
        BSVirtualPathingNode* allocatedNodes;
        BSVirtualPathingNode localNodes[2];
    };
    unsigned virtualNodeCount;
    unsigned pathState;
    unsigned detailStart;
    unsigned detailEnd;
    BSTArrayHeapAllocator detailedNodesStorage;
    BSTArrayBase detailedNodes;

    const BSVirtualPathingNode& VirtualNode(unsigned i) const
    {
        return (virtualNodeCapacity & 0x80000000 ? localNodes : allocatedNodes)[i];
    }
};

// src: PC_PDB_2019 0x14249ca00
bool BSPathingSolution::IsValid() const
{
    bool valid = virtualNodeCount > 1;
    if (valid) {
        if (detailStart != UINT_MAX && detailEnd != UINT_MAX)
            valid = detailedNodes.size > 1;
        for (unsigned i = 0; i < virtualNodeCount - 1; ++i) {
            if (!valid)
                break;
            if (!VirtualNode(i).IsVirtualTeleportDoorNode()) {
                valid = VirtualNode(i).GetCell() && VirtualNode(i + 1).GetCell() &&
                        VirtualNode(i).GetCell()->IsInSameSpace(VirtualNode(i + 1).GetCell());
            }
        }
    }
    return valid;
}
}   // namespace f4m_14249ca00

// @f4 0x14249cb80
namespace f4m_14249cb80 {
// src: reasoned - stores two dwords at +0x88/+0x8c
void FUN_14249cb80(void* self, unsigned int a, unsigned int b)
{
    *(unsigned int*)((char*)self + 0x88) = a;
    *(unsigned int*)((char*)self + 0x8c) = b;
}
}   // namespace f4m_14249cb80

// @f4 0x14249cba0
namespace f4m_14249cba0 {
// Reasoned: FUN_14249cbd0 over all but the last point (count at 0x80), or 0 with fewer than two.
struct FUN_14249cba0_Path
{
    float FUN_14249cbd0(uint32_t first, uint32_t last);
    float FUN_14249cba0();

    uint8_t  unk00[0x80];
    uint32_t count; // 0x80
};

float FUN_14249cba0_Path::FUN_14249cba0()
{
    uint32_t n = count;
    if (n > 1)
        return FUN_14249cbd0(0, n - 1);
    return 0.0f;
}
}   // namespace f4m_14249cba0
