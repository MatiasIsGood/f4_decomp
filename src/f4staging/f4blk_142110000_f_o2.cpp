// src/f4staging/f4blk_142110000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14211f020
namespace f4m_14211f020 {
namespace Scaleform {
namespace HeapMH {

struct PageMH { char pad[0x20]; };

struct MagicHeader
{
    uint16_t Magic;
    uint16_t UseCount;
};

struct MagicHeadersInfo
{
    MagicHeader* pHeader1;
    MagicHeader* pHeader2;
    char pad[0x20];
    PageMH* pPage;
};

class AllocBitSet2MH
{
public:
    void Free(PageMH* page, void* ptr, MagicHeadersInfo* headers, uint64_t* oldSize);
    char pad[0x208];
};

class AllocEngineMH
{
public:
    void Free(PageMH* page, void* ptr, bool globalLocked);
private:
    void freePage(PageMH* page, bool globalLocked);

    void* pSysAlloc;
    void* pHeap;
    uint64_t MinAlignSize;
    AllocBitSet2MH Allocator;
    char Pages[16];
    uint64_t Footprint;
    uint64_t UsedSpace;
    uint64_t Limit;
    void* pLimHandler;
    uint64_t UseCount;
};

// src: PC_PDB_2019 0x14211f020
void AllocEngineMH::Free(PageMH* page, void* ptr, bool globalLocked)
{
    MagicHeadersInfo headers;
    uint64_t oldSize;
    Allocator.Free(page, ptr, &headers, &oldSize);
    UsedSpace -= oldSize;
    unsigned int useCount = 0;
    MagicHeader* h1 = headers.pHeader1;
    if (h1)
    {
        h1->UseCount--;
        useCount = h1->UseCount;
    }
    MagicHeader* h2 = headers.pHeader2;
    if (h2)
    {
        h2->UseCount--;
        useCount = h2->UseCount;
    }
    if (useCount == 0)
        freePage(page, globalLocked);
    UseCount--;
}
}
}
}   // namespace f4m_14211f020

// @f4 0x14211f0c0
namespace f4m_14211f0c0 {
extern "C" void* FUN_14211e9c0(void* self);
extern "C" void FUN_14211f020(void* self, void* a, void* b, uint8_t c);
extern "C" void FUN_14211ef80(void* self, void* a, void* b, uint8_t c);
extern "C" void* FUN_1420399c0(void* self, void* key);
extern "C" void* DAT_14657c2a0;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

extern "C" void FUN_14211f0c0(void* self, void* a, uint8_t b)
{
    void* found = FUN_14211e9c0(DAT_14657c2a0);
    if (found != nullptr) {
        FUN_14211f020(self, found, a, b);
        return;
    }
    if (b != 0) {
        void* global = DAT_14657c2a0;
        EnterCriticalSection(reinterpret_cast<uint8_t*>(global) + 8);
        void* v = FUN_1420399c0(reinterpret_cast<uint8_t*>(DAT_14657c2a0) + 0x48, a);
        FUN_14211ef80(self, v, a, 1);
        LeaveCriticalSection(reinterpret_cast<uint8_t*>(global) + 8);
        return;
    }
    void* v = FUN_1420399c0(reinterpret_cast<uint8_t*>(DAT_14657c2a0) + 0x48, a);
    FUN_14211ef80(self, v, a, 0);
}
}   // namespace f4m_14211f0c0

// @f4 0x14211f1a0
namespace f4m_14211f1a0 {
// Does nothing (an empty override or callback).
void FUN_14211f1a0()
{
}
}   // namespace f4m_14211f1a0

// @f4 0x14211f1b0
namespace f4m_14211f1b0 {
struct Tagged_14211f1b0 {
    uint64_t kind : 2;
    uint64_t rest : 62;
};

struct Obj_14211f1b0 {
    char pad[0x18];
    Tagged_14211f1b0 tag;
    uint64_t size;

    uint64_t FUN_14211f1b0();
};

uint64_t Obj_14211f1b0::FUN_14211f1b0()
{
    if (tag.kind < 3)
        return 1ull << (tag.kind + 2);
    return size;
}
}   // namespace f4m_14211f1b0

// @f4 0x14211f1e0
namespace f4m_14211f1e0 {
unsigned __int64 FUN_14211f1e0(const unsigned __int64* values, unsigned __int64 index)
{
    return values[index + 1];
}
}   // namespace f4m_14211f1e0

// @f4 0x14211f1f0
namespace f4m_14211f1f0 {
struct Object_14211f1f0
{
    uint64_t* FUN_14211f1f0(uint64_t index);

    uint8_t unk00[0x8];
    uint64_t items[1]; // 0x08
};

// The address of the item at the index.
uint64_t* Object_14211f1f0::FUN_14211f1f0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_14211f1f0

// @f4 0x14211f200
namespace f4m_14211f200 {
extern "C" uint32_t FUN_14211f200(uint64_t unk_rcx)
{
    uint32_t result = 0x28;
    if (unk_rcx <= 0x10U)
    {
        result = 0x20;
    }
    return result;
}
}   // namespace f4m_14211f200

// @f4 0x14211f220
namespace f4m_14211f220 {
// The cell this writes: three adjacent fields, each as wide as a pointer. Both ends are cleared and
// the middle one takes the pointer that is handed in.
struct Cell {
    void* field_00;  // +0x00: cleared
    void* field_08;  // +0x08: takes the pointer handed in
    void* field_10;  // +0x10: cleared
};

// Clears both ends of the cell and puts the given pointer in its middle slot. The cell is the last
// argument; the first argument is not looked at here.
void FUN_14211f220(void* context, void* value, Cell* cell)
{
    cell->field_00 = 0;
    cell->field_10 = 0;

    void*& slot = cell->field_08;
    slot = value;
}
}   // namespace f4m_14211f220

// @f4 0x14211f230
namespace f4m_14211f230 {
struct FUN_14211f230_Record
{
    void* value;  // 0x00
    void* second; // 0x08
    void* third;  // 0x10
};

// Reasoned: fills a record with the value in its first slot (the owner is not used).
struct FUN_14211f230_Owner
{
    void FUN_14211f230(void* value, FUN_14211f230_Record* record) const;
};

void FUN_14211f230_Owner::FUN_14211f230(void* value, FUN_14211f230_Record* record) const
{
    record->second = NULL;
    record->third = NULL;
    new (&record->value) void*(value);
}
}   // namespace f4m_14211f230

// @f4 0x14211f240
namespace f4m_14211f240 {
struct Range {
    void*    unk00;
    uint8_t* end;
    uint64_t length;
};

struct Owner {
    void FUN_14211f240(uint8_t* end, uint8_t* begin, Range* range) const;
};

void Owner::FUN_14211f240(uint8_t* end, uint8_t* begin, Range* range) const
{
    memset(&range->unk00, 0, 8);
    range->length = end - begin;
    range->end = end;
}
}   // namespace f4m_14211f240

// @f4 0x14211f260
namespace f4m_14211f260 {
struct Object;
struct Arg3;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Arg3
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned __int64 FUN_1422f0a30(void*);

void FUN_14211f260(Object* apThis, unsigned __int64 auiArg1, void*, Arg3* apArg3)
{
	apArg3->u0 = 0;
	apArg3->u8 = 0;
	apArg3->u10 = 0;
	unsigned __int64 r0 = FUN_1422f0a30(&apThis->k18);
	unsigned __int64 v0 = r0;
	apArg3->u0 = auiArg1;
	apArg3->u10 = v0;
}
}   // namespace f4m_14211f260

// @f4 0x14211f510
namespace f4m_14211f510 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Entry
{
    uint8_t unknown000[0x18];
    uint8_t unknown018[0x8];
};

void* FUN_14211ee60(Entry*, uint64_t, Object*, bool);  // Scaleform::HeapMH::AllocEngineMH::Alloc (src: PDB 1.10.155)
void FUN_14211f020(Entry*, void*, void*, bool);  // Scaleform::HeapMH::AllocEngineMH::Free (src: PDB 1.10.155)
uint64_t FUN_1422f0a30(uint8_t*, void*, void*);  // Scaleform::HeapMH::AllocBitSet2MH::GetUsableSize (src: PDB 1.10.155)
void FUN_142936d44(void*, void*, uint64_t);

void* FUN_14211f510(Entry* entry, void* object, void* node, uint64_t value, Object* object2, bool flag)
{
    void* item;
    uint64_t count;
    uint64_t index;

    item = FUN_14211ee60(entry, value, object2, flag);
    if (item != NULL)
    {
        count = FUN_1422f0a30(entry->unknown018, object, node);
        index = object2->unknown010;
        if (count < object2->unknown010)
        {
            index = count;
        }
        FUN_142936d44(item, node, index);
        FUN_14211f020(entry, object, node, flag);
    }
    return item;
}
}   // namespace f4m_14211f510

// @f4 0x14211f650
namespace f4m_14211f650 {
namespace Scaleform {
namespace HeapMH {

struct NodeMH;

struct PageMH
{
    void* pPrev;
    void* pNext;
    void* pHeap;
    unsigned char* Start;
};

struct PageInfoMH_11f650
{
    PageMH* Page;
    NodeMH* Node;
    unsigned __int64 UsableSize;
};

struct MagicHeadersInfo_11f650
{
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 field10;
    unsigned __int64 field18;
    unsigned __int64 field20;
    unsigned __int64 field28;
    PageMH* Page;
};

extern "C" void* FUN_1422f1040(void* allocator, PageMH* page, void* oldPtr, unsigned __int64 newSize, unsigned __int64* oldSize, MagicHeadersInfo_11f650* headers);

class AllocEngineMH_11f650
{
public:
    void* ReallocInPage(PageMH* page, void* oldPtr, unsigned __int64 newSize, PageInfoMH_11f650* newInfo, bool formal);

    unsigned char pad00[0x18];
    void* Allocator;
    unsigned char pad220[0x218];
    unsigned __int64 UsedSpace;
};

// src: PC_PDB_2019 0x14211f650
void* AllocEngineMH_11f650::ReallocInPage(PageMH* page, void* oldPtr, unsigned __int64 newSize, PageInfoMH_11f650* newInfo, bool formal)
{
    void* result = 0;
    if (newSize < 0x800)
    {
        MagicHeadersInfo_11f650 headers;
        unsigned __int64 oldSize;
        unsigned __int64 alignedSize = (newSize + 0xF) & ~0xFui64;
        result = FUN_1422f1040(&Allocator, page, oldPtr, alignedSize, &oldSize, &headers);
        void* savedResult = result;
        if (result)
        {
            newInfo->UsableSize = alignedSize;
            unsigned __int64 delta = alignedSize - oldSize;
            newInfo->Page = headers.Page;
            newInfo->Node = 0;
            UsedSpace += delta;
            result = savedResult;
        }
    }
    return result;
}

}
}
}   // namespace f4m_14211f650

// @f4 0x14211f740
namespace f4m_14211f740 {
struct Node_14211f740 {
    Node_14211f740* parent;
    Node_14211f740* left;
    Node_14211f740* right;
};

struct Tree_14211f740 {
    Node_14211f740* root;
};

extern "C" void FUN_14211f740(Tree_14211f740* self, Node_14211f740* node)
{
    Node_14211f740* r8 = node->right;
    Node_14211f740** r9 = &node->right;
    if (r8 == nullptr) {
        r8 = node->left;
        r9 = &node->left;
        if (r8 == nullptr) {
            goto done;
        }
    }
    for (;;) {
        Node_14211f740** rax = &r8->right;
        Node_14211f740* rcx = r8->right;
        if (rcx == nullptr) {
            rax = &r8->left;
            rcx = r8->left;
            if (rcx == nullptr) {
                break;
            }
        }
        r9 = rax;
        r8 = rcx;
    }
    *r9 = nullptr;

done:
    Node_14211f740* rcx = node->parent;
    if (rcx != nullptr) {
        if (node == self->root) {
            self->root = r8;
        } else {
            uint64_t al = (rcx->left != node) ? 1 : 0;
            *reinterpret_cast<Node_14211f740**>(reinterpret_cast<uint8_t*>(rcx) + al * 8 + 8) = r8;
        }
        if (r8 != nullptr) {
            r8->parent = rcx;
            Node_14211f740* rax = node->left;
            if (rax != nullptr) {
                r8->left = rax;
                rax->parent = r8;
            }
            rax = node->right;
            if (rax != nullptr) {
                r8->right = rax;
                rax->parent = r8;
            }
        }
    }
    node->right = nullptr;
    node->left = nullptr;
    node->parent = nullptr;
}
}   // namespace f4m_14211f740

// @f4 0x14211f9a0
namespace f4m_14211f9a0 {
// The result of a table lookup: two counted handles and a payload.  src: reasoned name
struct Lookup {
    void* first;       // +0x00
    void* second;      // +0x08
    char pad10[0x20];  // +0x10
    void* payload;     // +0x30
};

// The record handed back to the caller.  src: reasoned name
struct Outcome {
    void* value0;      // +0x00
    void* value8;      // +0x08
    uintptr_t size10;  // +0x10
};

struct Object;

// Looks a size up in the object's table.  src: reasoned name
extern "C" void* FUN_1422f03c0(void* table, uintptr_t size, void* argument, Lookup* lookup);

// Grows the object's table and reports whether to retry.  src: reasoned name
extern "C" void FUN_14211fb50(Object* self, bool* retry);
extern "C" void FUN_14211fc60(Object* self, bool* retry);

// The allocator state that owns the block table.  src: reasoned name
struct Object {
    char pad00[0x18];     // +0x000
    char table[1];        // +0x018
    char pad19[0x21f];    // +0x019
    uintptr_t total238;   // +0x238
    char pad240[0x10];    // +0x240
    uint64_t count250;    // +0x250
};

// Adds one to the 16-bit reference count at +2 of a handle.  src: reasoned name
inline void AddHandleRef(void* handle)
{
    ++*(uint16_t*)((char*)handle + 2);
}

// Reserves a block of the given size, growing the table until it fits.
// src: reasoned name
void* ReserveBlock(Object* self, uintptr_t size, void* argument, Outcome* out, bool grow)
{
    Lookup lookup;
    bool retry = false;
    void* result;

    do {
        result = FUN_1422f03c0(&self->table, size, argument, &lookup);
        if (result != NULL)
            break;

        if (grow)
            FUN_14211fb50(self, &retry);
        else
            FUN_14211fc60(self, &retry);
    } while (retry);

    if (result == NULL)
        return NULL;

    if (lookup.first != NULL)
        AddHandleRef(lookup.first);
    if (lookup.second != NULL)
        AddHandleRef(lookup.second);

    out->size10 = size;
    out->value8 = NULL;
    out->value0 = lookup.payload;

    ++self->count250;
    self->total238 += size;
    return result;
}
}   // namespace f4m_14211f9a0

// @f4 0x14211fa80
namespace f4m_14211fa80 {
namespace Scaleform {
namespace HeapMH {

struct PageMH;
struct NodeMH;

struct PageInfoMH
{
    PageMH* Page;
    NodeMH* Node;
    uint64_t UsableSize;
};

struct MagicHeader
{
    uint16_t Magic;
    uint16_t UseCount;
};

struct MagicHeadersInfo
{
    MagicHeader* pHeader1;
    MagicHeader* pHeader2;
    unsigned char pad10[0x20];
    PageMH* pPage;
};

class AllocBitSet2MH
{
public:
    void* Alloc(uint64_t size, MagicHeadersInfo* headers);
};

class AllocEngineMH
{
public:
    void* allocFromPage(uint64_t size, PageInfoMH* info, bool globalLocked);

private:
    PageMH* allocPageLocked(bool* limHandlerOK);
    PageMH* allocPageUnlocked(bool* limHandlerOK);

    void* pSysAlloc;
    void* pHeap;
    uint64_t MinAlignSize;
    AllocBitSet2MH Allocator;
    unsigned char pad220[0x230];
    uint64_t UseCount;
    unsigned char pad258[0x348];
};

// src: PC_PDB_2019 0x14211fa80
void* AllocEngineMH::allocFromPage(uint64_t size, PageInfoMH* info, bool globalLocked)
{
    bool limHandlerOK = false;
    MagicHeadersInfo headers;
    void* ptr;

    while (true)
    {
        ptr = Allocator.Alloc(size, &headers);
        if (ptr)
            break;

        if (globalLocked)
            allocPageLocked(&limHandlerOK);
        else
            allocPageUnlocked(&limHandlerOK);

        if (limHandlerOK)
            continue;
        return 0;
    }

    if (headers.pHeader1)
        ++headers.pHeader1->UseCount;
    if (headers.pHeader2)
        ++headers.pHeader2->UseCount;

    info->UsableSize = size;
    info->Node = 0;
    info->Page = headers.pPage;
    ++UseCount;
    *((uint64_t*)this + 0x47) += size;
    return ptr;
}

}
}
}   // namespace f4m_14211fa80

// @f4 0x14211fd80
namespace f4m_14211fd80 {
struct PageMH
{
    PageMH* pPrev;
    PageMH* pNext;
    uint8_t pad10[0x8];
    unsigned char* m18;
};

struct RootMH
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

extern RootMH* DAT_14657c2a0;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*) throw();
void FUN_14211e720(void*, void*) throw();
void FUN_1422f12d0(void*, void*) throw();

struct AllocEngineMH
{
    uint8_t pad0[0x18];
    unsigned char Allocator;
    uint8_t pad19[0x217];
    uint64_t Footprint;

    void FUN_14211fd80(PageMH* page, bool globalLocked);
};

struct LockGuard
{
    void* lock;
    LockGuard(void* l) throw() : lock(l) { EnterCriticalSection(lock); }
    ~LockGuard() throw() { LeaveCriticalSection(lock); }
};

void AllocEngineMH::FUN_14211fd80(PageMH* page, bool globalLocked)
{
    if (globalLocked)
    {
        FUN_1422f12d0(&Allocator, page->m18);
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        FUN_14211e720(DAT_14657c2a0, page);
    }
    else
    {
        LockGuard guard(&DAT_14657c2a0->m8);
        FUN_1422f12d0(&Allocator, page->m18);
        page->pPrev->pNext = page->pNext;
        page->pNext->pPrev = page->pPrev;
        FUN_14211e720(DAT_14657c2a0, page);
    }
    Footprint -= 0x1000;
}
}   // namespace f4m_14211fd80
