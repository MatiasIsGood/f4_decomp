// src/f4staging/f4blk_141c80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>
#include "BSTArray.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141c87010
namespace f4m_141c87010 {
struct Object2
{
    uint8_t pad0[0xffc];
    int mffc;
};

struct Lock
{
    void* volatile m0; // +0x0
};

struct Object
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
    uint64_t m10; // +0x10
    uint32_t m18; // +0x18
    uint32_t m1c; // +0x1c
    Lock m20; // +0x20
};

bool FUN_141b59db0(void*, void*&, uint64_t&, uint32_t&);
Lock* FUN_141b10910(void*);

void* FUN_141c87010(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    (&apArg1->m8)[0] = 0;
    *(uint64_t*)&apArg1->m18 = 0;
    apArg1->m10 = 0;
    void* tmp = 0;
    uint32_t tmp2 = 0;
    bool result = FUN_141b59db0(apArg1->m0, tmp, apArg1->m10, tmp2);
    apArg1->m8 = tmp;
    if (tmp2 != 0)
    {
        ((Object2*)tmp)->mffc = 0x80000000;
    }
    apArg1->m1c += result;
    *FUN_141b10910(&apArg1->m20);
    return apArg1;
}
}   // namespace f4m_141c87010

// @f4 0x141c870b0
namespace f4m_141c870b0 {
extern unsigned char DAT_142c57290[];
extern unsigned char DAT_142e2dca0[];
extern unsigned char DAT_145c0c418[];
extern "C" void FUN_141b10d00(__int64);
extern "C" void FUN_141b10fd0(__int64);
extern "C" void FUN_141b59d90(__int64, int, int);
extern "C" void FUN_141c87010(__int64, __int64);

struct SpinLockStandIn
{
    union {
        struct {
            volatile uint32_t owningThread; // +0x38
            volatile uint32_t lockCount; // +0x3c
        };
        volatile __int64 whole; // +0x38
    };
};

__int64 FUN_141c870b0(__int64 a0)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    unsigned int v1010;
    __int64 v1024;
    __int64 v1025;
    __int64 v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    __int64 v1096;
    __int64 v1110;
    __int64 v1125;
    v1003 = (__int64)((__int64)DAT_142c57290);
    v1004 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1003);
    v1005 = (__int64)((__int64)(a0) + (__int64)8);
    if (v1005 != (__int64)0) {
        v1006 = (__int64)(v1005 + (__int64)(-8));
        *(__int64*)DAT_145c0c418 = (__int64)(v1006);
    } else {
        *(__int64*)DAT_145c0c418 = (__int64)((__int64)0);
    }
    v1007 = (__int64)((__int64)DAT_142e2dca0);
    v1008 = (__int64)((__int64)(a0) + (__int64)12);
    v1009 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)(v1008) - 12) = (__int64)(v1007);
    v1010 = (unsigned int)((int)4096);
    FUN_141b59d90((__int64)(v1008), (int)((int)(v1009)), (int)((int)(v1010)));
    v1024 = (__int64)(v1004 + (__int64)16);
    v1025 = (__int64)(v1004 + (__int64)12);
    FUN_141c87010((__int64)(v1024), (__int64)(v1025));
    SpinLockStandIn* lock = (SpinLockStandIn*)((char*)v1004 + 56);
    lock->owningThread = 0;
    lock->lockCount = 0;
    lock->whole;
    v1040 = (__int64)(v1004 + (__int64)64);
    FUN_141b10fd0((__int64)(v1040));
    v1054 = (__int64)(v1004 + (__int64)80);
    FUN_141b10d00((__int64)(v1054));
    v1068 = (__int64)(v1004 + (__int64)88);
    FUN_141b10fd0((__int64)(v1068));
    v1082 = (__int64)(v1004 + (__int64)104);
    FUN_141b10d00((__int64)(v1082));
    v1096 = (__int64)(v1004 + (__int64)112);
    FUN_141b10fd0((__int64)(v1096));
    v1110 = (__int64)(v1004 + (__int64)128);
    FUN_141b10d00((__int64)(v1110));
    *(unsigned char*)((char*)(v1004) + 136) = (unsigned char)((unsigned char)0);
    v1125 = (__int64)(v1004);
    return (__int64)(v1125);
}
}   // namespace f4m_141c870b0

// @f4 0x141c871f0
namespace f4m_141c871f0 {
void FUN_141b59d90(void*, void*, int);

void* FUN_141c871f0(void* apArg1, void* apArg2)
{
    FUN_141b59d90(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace f4m_141c871f0

// @f4 0x141c87210
namespace f4m_141c87210 {
// Constructs a reader of the static tri-shape database: its cursor and entry start empty, it points at the database
// manager's registry index, and it holds that index's read lock for its lifetime.
// Names from the PDB (src: PDB 1.10.155): BSStaticTriShapeDB::Reader with pIndex, Index with Tr and Lock,
// Index::CursorWithEntry with E, the B+ tree cursor with PageA, uiPosA and uiDepth, its PageEntry with pPage and
// uiPageIndex, PagePtr with pV, Index::Entry and its members, BSResource::ID and FileID with their members, Manager with
// Registry, the manager's instance pointer (in a comment; the global keeps its placeholder). The B+ tree types are
// written as plain classes for this one instance (the game's are templates). Private stand-ins until include/ has
// them; the lock callee after F4SE 0.6.23 GameTypes.h.

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)

namespace BSResource {

// src: PDB 1.10.155
struct FileID
{
    FileID() : uiFile(0), uiExt(0) {}

    uint32_t uiFile;
    uint32_t uiExt;
};

// src: PDB 1.10.155
struct ID : public FileID
{
    ID() : uiDir(0) {}

    uint32_t uiDir;
};

class Stream;   // src: PDB 1.10.155

}

// src: PDB 1.10.155 (member)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

namespace BSStaticTriShapeDB {

// src: PDB 1.10.155 (class names and members)
class Index
{
public:
    // The B+ tree's page pointer.
    struct PagePtr
    {
        PagePtr(void* page) : pV(page) {}

        void* pV;
    };

    // The B+ tree's cursor: a page and an index per level, and the depth reached.
    struct Cursor
    {
        struct PageEntry
        {
            PageEntry() : pPage(0), uiPageIndex(0) {}

            PagePtr  pPage;
            uint64_t uiPageIndex;
        };

        Cursor() : uiDepth(0)
        {
            memset(uiPosA, 0, sizeof(uiPosA));
        }

        PageEntry PageA[3];
        uint32_t  uiPosA[3];
        uint32_t  uiDepth;
    };

    struct Entry
    {
        BSResource::ID                      NameID;
        uint32_t                            BaseOffset;
        BSTSmartPointer<BSResource::Stream> Stream;
        uint64_t                            VertexDesc;
        uint32_t                            VertexCount;
        uint32_t                            IndexCount;
    };

    struct CursorWithEntry : public Cursor
    {
        Entry E;
    };

    uint8_t         Tr[0x20];
    BSReadWriteLock Lock;   // 20
};

// src: PDB 1.10.155 (member)
class Manager
{
public:
    uint8_t unknown000[0x10];
    Index   Registry;   // 10
};

extern Manager* DAT_145c0c418;   // the manager's instance pointer (src: PDB 1.10.155)

// src: PDB 1.10.155
class Reader : public Index::CursorWithEntry
{
public:
    Reader();

    Index* pIndex;
};

Reader::Reader() : pIndex(&DAT_145c0c418->Registry)
{
    FUN_141b10930(&pIndex->Lock);
}

}
}   // namespace f4m_141c87210

// @f4 0x141c87270
namespace f4m_141c87270 {
extern "C" {
    size_t __imp_memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
}

extern "C" {
    void* DAT_142c18048[];
}

void* FUN_141c87270(void* param_rcx, void* param_rdx) {
    void* dest = param_rcx;
    void* src = param_rdx;
    uint32_t count = 0x14;
    uint32_t destSize = 0x14;

    auto memcpy_s_ptr = reinterpret_cast<size_t (*)(void*, size_t, const void*, size_t)>(DAT_142c18048[0]);
    memcpy_s_ptr(dest, destSize, src, count);

    return param_rcx;
}
}   // namespace f4m_141c87270

// @f4 0x141c872b0
namespace f4m_141c872b0 {
struct ReadWriteLock;
struct SharedState
{
    uint8_t ownerState[0x10];
    struct ProtectedData
    {
        uint8_t state[0x20];
        ReadWriteLock* Lock();
    } protectedData;
};

void FUN_141b109b0(ReadWriteLock* lock);
extern SharedState* DAT_145c0c418;

struct WorkRange
{
    void* begin;
    void* end;
    void* capacity;
};

struct RecordCounts
{
    uint32_t read;
    uint32_t written;
};

struct LockedWork
{
    WorkRange pending;
    WorkRange completed;
    RecordCounts counts;
    void* scratch;
    void* result;
    uint32_t resultCount;
    void* context;
    void* iterator;
    void* handler;
    SharedState::ProtectedData* protectedData;

    LockedWork* FUN_141c872b0();
};

ReadWriteLock* SharedState::ProtectedData::Lock()
{
    return reinterpret_cast<ReadWriteLock*>(this + 1);
}

LockedWork* LockedWork::FUN_141c872b0()
{
    pending.begin = 0;
    pending.end = 0;
    pending.capacity = 0;
    completed.begin = 0;
    completed.end = 0;
    completed.capacity = 0;
    scratch = 0;
    memset(&counts, 0, sizeof(counts));
    result = 0;
    resultCount = 0;
    context = 0;

    protectedData = &DAT_145c0c418->protectedData;
    FUN_141b109b0(protectedData->Lock());
    return this;
}
}   // namespace f4m_141c872b0

// @f4 0x141c87320
namespace f4m_141c87320 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void FUN_141c89220(Member88* member, bool freeBlock) throw();
void FUN_141b10fc0(ArrayCount* count) throw();
void FUN_141b6d090(Member60* member) throw();
void FUN_141ca7c70(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { FUN_141b6d090(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { FUN_141b10fc0(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { FUN_141c89220(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { FUN_141ca7c70(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner141c87320 : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner141c87320();
};

// The members and the base are torn down.
Owner141c87320::~Owner141c87320()
{
}
}   // namespace f4m_141c87320

// @f4 0x141c87370
namespace f4m_141c87370 {
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEvent;  // BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSStaticTriShapeDB::PSGRegisteredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141c87370();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSStaticTriShapeDB_PSGRegisteredEventPtrArray::FUN_141c87370()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141c87370

// @f4 0x141c873b0
namespace f4m_141c873b0 {
void FUN_141c89220(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c873b0(void* apArg1)
{
    FUN_141c89220(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c873b0

// @f4 0x141c87400
namespace f4m_141c87400 {
extern "C" void FUN_141b137e0(void*, void*);
extern "C" void FUN_141c84e90(void*, void**, void*, bool);

struct Node
{
    uint8_t pad0[0x320];
    void* child[21];
    uint32_t count;
};

struct Tree
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

void FUN_141c87400(Tree* thisPtr)
{
    Node* root = thisPtr->pRoot;
    if (root != 0)
    {
        uint32_t count = root->count;
        if (count != 0)
        {
            void** child = &root->child[0];
            uint32_t out;
            do
            {
                FUN_141c84e90(thisPtr, child, &out, true);
                child = (void**)((uint8_t*)child + 8);
                --count;
            } while (count != 0);
            FUN_141c84e90(thisPtr, child, &out, true);
        }
        FUN_141b137e0(thisPtr, root);
        thisPtr->uiAllocatedSize = thisPtr->uiAllocatedSize - 0x14;
    }
    (&thisPtr->pRoot)[0] = 0;
    Node* avail = thisPtr->pAvailNodes;
    while (avail != 0)
    {
        Node* current = avail;
        avail = (Node*)current->child[0];
        FUN_141b137e0(thisPtr, current);
    }
    thisPtr->uiActiveEntry = 0;
}
}   // namespace f4m_141c87400

// @f4 0x141c874b0
namespace f4m_141c874b0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141c874b0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141c874b0

// @f4 0x141c87560
namespace f4m_141c87560 {
struct Slot_141c87560 {
    uint64_t f0;
};

struct Block_141c87560 {
    Slot_141c87560 slots[1024];
    Block_141c87560* next;
};

struct BlockQueue_141c87560 {
    Block_141c87560* head;
    Block_141c87560** tailPtr;
    Block_141c87560* tail;
    Block_141c87560* freeList;
    Slot_141c87560* writeCur;
    Slot_141c87560* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_141c87560* blk);
    void FUN_141c87560();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_141c87560::FUN_141c87560() {
    while (count != 0) {
        ++readCur;
        Slot_141c87560* end = reinterpret_cast<Slot_141c87560*>(&head->next);
        if (readCur >= end) {
            Block_141c87560* next = *reinterpret_cast<Block_141c87560**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_141c87560* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_141c87560* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_141c87560

// @f4 0x141c87660
namespace f4m_141c87660 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_141c87660(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_141c87660

// @f4 0x141c877e0
namespace f4m_141c877e0 {
void FUN_141c89220(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141c877e0(void* apArg1)
{
    FUN_141c89220(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_141c877e0

// @f4 0x141c87810
namespace f4m_141c87810 {
// Family reference: matched local task-0993; all counts, sparse offsets, stride and bindings independently reviewed for this target.
// src: RTTI identifies BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8,field10,field18;};
struct Pool;
struct Drain {void FUN_141c85be0(Pool**);};
struct Embedded {void* field0;void FUN_141c895c0();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void FUN_141c8a7c0();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x240600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x240518);}
};
void FUN_141b7dbe0(void*);void FUN_141b6d1a0(void*);
extern void* DAT_1438ccfd8;
extern const unsigned char DAT_142e2da88[];
namespace BSStaticTriShapeDB {struct DBTraits;}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::~EntryDB(){vtable=DAT_142e2da88;{Pool* current=&pool;current->FUN_141c8a7c0();Pool* context=current;for(unsigned __int64 i=512;i;--i)current->Drains().FUN_141c85be0(&context);DAT_1438ccfd8=0;StringEntry* end=current->StringEnd();for(int i=16383;i>=0;--i)(--end)->name.~BSFixedString();current->field80.FUN_141c895c0();FUN_141b7dbe0(current->allocation);}FUN_141b6d1a0(this);}
}   // namespace f4m_141c87810

// @f4 0x141c878d0
namespace f4m_141c878d0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141c895c0(void* self);
extern "C" void FUN_141b7dbe0(void* self);

extern "C" void FUN_141c878d0(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self);
    int edi = 0x3FFF;
    uint8_t* rbx = p + 0x240518;
    do {
        rbx -= 0x20;
        FUN_141b41e60(rbx);
        --edi;
    } while (edi >= 0);
    FUN_141c895c0(p + 0x80);
    void* rcx = *reinterpret_cast<void**>(p + 0x88);
    FUN_141b7dbe0(rcx);
}
}   // namespace f4m_141c878d0

// @f4 0x141c87960
namespace f4m_141c87960 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_141c895c0(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_141c87960(NiAVObject* object)
{
    FUN_141c895c0(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_141c87960

// @f4 0x141c87980
namespace f4m_141c87980 {
void FUN_141b41e60(void* string);

struct Entry_141c87980 {
    char name[0x20];
};

struct Table_141c87980 {
    char unk00[0x1c0418];
    Entry_141c87980 entries[0x4000];  // 1c0418
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void FUN_141c87980(Table_141c87980* table)
{
    int i = 0x3fff;
    Entry_141c87980* entry = table->entries + 0x4000;
    for (; i >= 0; --i) {
        --entry;
        FUN_141b41e60(entry);
    }
}
}   // namespace f4m_141c87980

// @f4 0x141c879c0
namespace f4m_141c879c0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* section);

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool aligned);

extern const void* DAT_142e2dcb8[];  // BSStaticTriShapeDB::CsgStream vtable
extern const void* DAT_142e134d8[];  // BSResource::StreamBase vtable

namespace BSResource
{
    class StreamBase
    {
    public:
        virtual ~StreamBase();

        uint32_t totalSize;
        uint32_t flags;  // reference count in the bits above 0xFFF

        void DecRef()
        {
            long current = static_cast<long>(flags);
            long expected;
            long desired;
            do {
                expected = current;
                desired = current - 0x1000;
                current = _InterlockedCompareExchange(reinterpret_cast<long*>(&flags), desired, expected);
            } while (current != expected);
            if ((desired & 0xFFFFF000) == 0)
                delete this;
        }
    };
}

struct CriticalSectionStorage
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uint64_t spinCount;
};

struct StreamName
{
    void FUN_141b59630();
};

struct CsgStream
{
    const void* const* vtable;
    uint32_t totalSize;
    uint32_t flags;
    CriticalSectionStorage lock;
    uint64_t unk38;
    void* buffer;
    StreamName name;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    BSResource::StreamBase* source;
    void* data;

    void FUN_141c879c0();
};

static void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

void CsgStream::FUN_141c879c0()
{
    vtable = DAT_142e2dcb8;
    FreeMemory(data);
    FreeMemory(buffer);
    BSResource::StreamBase* stream = source;
    if (stream)
        stream->DecRef();
    name.FUN_141b59630();
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&lock));
    vtable = DAT_142e134d8;
}
}   // namespace f4m_141c879c0

// @f4 0x141c87bc0
namespace f4m_141c87bc0 {
struct ManagerDispatch;
struct RegistryIndex;
struct RegistryStorage;

struct StaticTriShapeManager {
    const ManagerDispatch* dispatch;
    uint32_t registrationState;
    unsigned char registryIndexState[0x2c];

    void FUN_141c87bc0();
};

extern StaticTriShapeManager* DAT_145c0c418;
extern const ManagerDispatch DAT_142e2dca0;
extern const ManagerDispatch DAT_142c57290;

void FUN_141b59da0(RegistryIndex* index);
void FUN_141c874b0(RegistryStorage* storage);

void StaticTriShapeManager::FUN_141c87bc0()
{
    dispatch = &DAT_142e2dca0;
    FUN_141c874b0(reinterpret_cast<RegistryStorage*>(this + 1));
    FUN_141b59da0(reinterpret_cast<RegistryIndex*>(registryIndexState));
    DAT_145c0c418 = 0;
    dispatch = &DAT_142c57290;
}
}   // namespace f4m_141c87bc0

// @f4 0x141c87c40
namespace f4m_141c87c40 {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct Sub68 {
    uint8_t unk00[0x20];
    BSReadWriteLock lock20;
};

struct RefObj {
    virtual void Release(int del);
    uint32_t unk08;
    int32_t refCount;
};

struct Entry10 {
    void* ptr00;
    void* ptr08;
};

struct Obj1c87c40 {
    uint8_t unk00[0x8];
    Entry10 entries[2];
    uint8_t unk28[8];
    uint32_t arr30[3];
    uint32_t count3c;
    uint8_t unk40[0x10];
    RefObj* ref50;
    uint8_t unk58[0x10];
    Sub68* sub68;
};

// src: PC_PDB_2019 0x141c87c40
void fn_141c87c40(Obj1c87c40* self) {
    uint32_t n = self->count3c;
    if (n != 0) {
        uint32_t i = n - 1;
        do {
            self->entries[i].ptr00 = nullptr;
            self->arr30[i] = 0;
        } while (i-- != 0);
        self->count3c = 0;
    }

    FUN_141b10bf0(&self->sub68->lock20);

    RefObj* ref = self->ref50;
    if (ref) {
        int32_t cur = ref->refCount;
        int32_t oldVal, newVal;
        do {
            oldVal = cur;
            newVal = oldVal - 0x1000;
            cur = _InterlockedCompareExchange((long*)&ref->refCount, newVal, oldVal);
        } while (cur != oldVal);
        if ((newVal & 0xfffff000) == 0) {
            ref->Release(1);
        }
    }
}
}   // namespace f4m_141c87c40

// @f4 0x141c87ce0
namespace f4m_141c87ce0 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

struct LockHolder_141c87ce0 {
    uint8_t unk00[0x20];
    BSReadWriteLock lock;
};

struct RefObj_141c87ce0 {
    virtual void DeleteThis(uint32_t freeMem);
    uint32_t unk08;
    volatile long refCount;

    void DecRef() {
        long cur = refCount;
        long prev;
        long next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = _InterlockedCompareExchange(&refCount, next, prev);
        } while (cur != prev);
        if ((next & 0xfffff000u) == 0) {
            DeleteThis(1);
        }
    }
};

struct Pair_141c87ce0 {
    uint64_t a;
    uint64_t b;
};

struct Target_141c87ce0 {
    uint8_t unk00[8];
    Pair_141c87ce0 arr[2];
    uint8_t unk28[8];
    uint32_t vals[3];
    uint32_t count;
    uint8_t unk40[0x10];
    RefObj_141c87ce0* refObj;
    uint8_t unk58[0x10];
    LockHolder_141c87ce0* holder;

    void Fn();
};

void Target_141c87ce0::Fn() {
    if (count != 0) {
        uint32_t i = count - 1;
        do {
            arr[i].a = 0;
            vals[i] = 0;
        } while (i-- != 0);
        count = 0;
    }
    holder->lock.UnlockWrite();
    if (refObj) {
        refObj->DecRef();
    }
}
}   // namespace f4m_141c87ce0

// @f4 0x141c87d90
namespace f4m_141c87d90 {
namespace BSStaticTriShapeDB {
    struct CpuBuffer;
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::CArgs> CpuBufferEntry;

namespace BSResource {
    template <> class EntryDB<BSStaticTriShapeDB::DBTraits> {
    public:
        uint8_t unk000[0x240700];
        EntryQueue<CpuBufferEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* DAT_1438ccfd8;

// src: PC_PDB_2019 0x141c87d90
template <>
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >&
BSResource::RHandleType<CpuBufferEntry, BSResource::EntryDB<BSStaticTriShapeDB::DBTraits> >::operator=(CpuBufferEntry* apRhs) {
    CpuBufferEntry* pOld = this->pEntry;
    if (apRhs != pOld) {
        this->pEntry = apRhs;
        if (pOld) {
            BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>* pDB = DAT_1438ccfd8;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace f4m_141c87d90

// @f4 0x141c87e10
namespace f4m_141c87e10 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct FUN_141c86ba0_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" FUN_141c86ba0_Struct* FUN_141c87e10(FUN_141c86ba0_Struct* self, FUN_141c86ba0_Struct* src)
{
    memcpy_s(self, 0x14, src, 0x14);
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    return self;
}
}   // namespace f4m_141c87e10

// @f4 0x141c87e60
namespace f4m_141c87e60 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};

void FUN_140125260(void*, void*, unsigned __int64);

Object* FUN_141c87e60(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	unsigned __int64 v0 = ((unsigned __int64)apArg1->u4 << 0x20) | (unsigned __int64)apArg1->u0;
	apThis->u0 = (unsigned int)(v0);
	apThis->u4 = (unsigned int)(v0 >> 0x20);
	FUN_140125260(&apThis->k10, &apArg1->k10, v0 >> 0x20);
	apThis->uc = apArg1->uc;
	apThis->u18 = apArg1->u18;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	return apThis;
}
}   // namespace f4m_141c87e60

// @f4 0x141c87ed0
namespace f4m_141c87ed0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct Copy_141c87ed0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};

extern "C" Copy_141c87ed0* FUN_141c87ed0(Copy_141c87ed0* self, Copy_141c87ed0* src)
{
    memcpy_s(self, 0x14, src, 0x14);
    self->unk18 = src->unk18;
    self->unk20 = src->unk20;
    self->unk28 = src->unk28;
    return self;
}
}   // namespace f4m_141c87ed0

// @f4 0x141c87f60
namespace f4m_141c87f60 {
extern "C" {
    size_t __imp_memcpy_s(void* dest, size_t destSize, const void* src, size_t count);
}

extern "C" {
    void* DAT_142c18048[];
}

void* FUN_141c87f60(void* param_rcx, void* param_rdx) {
    void* dest = param_rcx;
    void* src = param_rdx;
    uint32_t count = 0x14;
    uint32_t destSize = 0x14;

    auto memcpy_s_ptr = reinterpret_cast<size_t (*)(void*, size_t, const void*, size_t)>(DAT_142c18048[0]);
    memcpy_s_ptr(dest, destSize, src, count);

    return param_rcx;
}
}   // namespace f4m_141c87f60
