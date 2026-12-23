// src/f4staging/f4blk_140170000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>

// @f4 0x140173200
namespace f4m_140173200 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140171b80(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140173200(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140171b80(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140173200(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140173200

// @f4 0x1401732d0
namespace f4m_1401732d0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140173f40(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401732d0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140173f40(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401732d0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401732d0

// @f4 0x1401733a0
namespace f4m_1401733a0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140174080(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401733a0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140174080(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401733a0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401733a0

// @f4 0x140173470
namespace f4m_140173470 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140173470(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140173470

// @f4 0x140173490
namespace f4m_140173490 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140173490(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140173490

// @f4 0x140173760
namespace f4m_140173760 {
void FUN_140176110(void* apThis);

void* FUN_140173760(void* apThis)
{
	FUN_140176110(apThis);
	return apThis;
}
}   // namespace f4m_140173760

// @f4 0x140173810
namespace f4m_140173810 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSParticleArrayAttach {
// Collects the particle emitters of an attached array.  src: RTTI (vtable name); layout src: reasoned
class CollectEmitterPolicy {
public:
    CollectEmitterPolicy();
    virtual ~CollectEmitterPolicy();

    BSTArray emitters;
};

// src: RTTI (vtable name)
CollectEmitterPolicy::CollectEmitterPolicy()
{
}
}
}   // namespace f4m_140173810

// @f4 0x1401738c0
namespace f4m_1401738c0 {
struct BSPSysArrayEmitter;  // BSPSysArrayEmitter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator>
struct BSPSysArrayEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401738c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPSysArrayEmitterPtrArray::FUN_1401738c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401738c0

// @f4 0x140173900
namespace f4m_140173900 {
struct RefBase_140173900 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140173900 { RefBase_140173900* obj; };

struct ScrapArr_140173900 {
    Elem_140173900* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140173900();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140173900::FUN_140173900() {
    Elem_140173900* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140173900

// @f4 0x140173a10
namespace f4m_140173a10 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted_140173a10 {
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;
};

struct Entry_140173a10 {
    RefCounted_140173a10* owner;    // 0x00
    uint64_t data;                  // 0x08
    void* handle;                   // 0x10
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();
void FUN_140175300(Entry_140173a10*, uint64_t*) throw();

class Table_140173a10 {
public:
    uint32_t pad0;
    uint32_t count;     // 0x04
    uint32_t field8;    // 0x08
    uint32_t field0c;   // 0x0c
    unsigned char pad10[0x10];
    Entry_140173a10* entries;   // 0x20

    void FUN_140173a10();
};

void Table_140173a10::FUN_140173a10()
{
    Entry_140173a10* e = entries;
    if (e) {
        uint32_t n = count;
        while (n) {
            --n;
            if (e->handle) {
                FUN_140175300(e, &e->data);
                RefCounted_140173a10* owner = e->owner;
                e->handle = 0;
                if (owner && AtomicDecrement(&owner->count) == 0)
                    owner->DeleteThis();
            }
            ++e;
        }
        Entry_140173a10* block = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(block, false);
        count = 0;
        field8 = 0;
        entries = 0;
        field0c = 0;
    } else {
        count = 0;
        field8 = 0;
        field0c = 0;
    }
}
}   // namespace f4m_140173a10

// @f4 0x140173ae0
namespace f4m_140173ae0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b41e60(const char** text);

struct NameEntry;
struct NameValue;
void FUN_140175310(NameEntry* entry, NameValue** value);

struct NameEntry
{
    const char* name;
    NameValue* value;
    NameEntry* next;

    void Clear()
    {
        if (next)
        {
            FUN_140175310(this, &value);
            next = 0;
            FUN_141b41e60(&name);
        }
    }
};

struct NameTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    NameEntry* sentinel;
    void* allocator;
    NameEntry* entries;

    void FUN_140173ae0();
};

void NameTable::FUN_140173ae0()
{
    NameEntry* entry = entries;
    if (entry)
    {
        uint32_t count = capacity;
        while (count)
        {
            --count;
            entry->Clear();
            ++entry;
        }

        NameEntry* allocation = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
        capacity = freeCount = 0;
        entries = 0;
        freeSearchIndex = 0;
    }
    else
    {
        capacity = freeCount = 0;
        freeSearchIndex = 0;
    }
}
}   // namespace f4m_140173ae0

// @f4 0x140173d00
namespace f4m_140173d00 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_140173d00();
};

void FUN_140173a10(Member* member);
void FUN_141cc0af0(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_140173d00()
{
    FUN_140173a10(&member);
    FUN_141cc0af0(this);
}
}   // namespace f4m_140173d00

// @f4 0x140173f40
namespace f4m_140173f40 {
namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1
};
}

class NiAVObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint64_t name;
};

class BSPSysArrayEmitter;
void* FUN_141cc1d40(BSPSysArrayEmitter* emitter, NiAVObject* obj);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& item) const {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == item) {
                found = i;
            }
        }
        return found;
    }

    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

extern BSTArray<uint64_t, BSTArrayHeapAllocator> DAT_1458d44b0;

class BGSParticleArrayAttach {
public:
    struct CollectEmitterPolicy {
        uint64_t unk00;
        BSTArray<BSPSysArrayEmitter*, BSTArrayHeapAllocator> emitters;
    };

    class AttachNodeVisitor {
    public:
        CollectEmitterPolicy* pPolicy;

        BSVisit::BSVisitControl operator()(NiAVObject* apObject);
    };
};

// src: PC_PDB_2019 0x140173f40
BSVisit::BSVisitControl BGSParticleArrayAttach::AttachNodeVisitor::operator()(NiAVObject* apObject) {
    if (apObject) {
        uint32_t index = DAT_1458d44b0.Find(apObject->name);
        if (index >= DAT_1458d44b0.size) {
            for (uint32_t i = 0; i < pPolicy->emitters.size; ++i) {
                FUN_141cc1d40(pPolicy->emitters[i], apObject);
            }
        }
    }
    return BSVisit::BSVisitControl_Continue;
}
}   // namespace f4m_140173f40

// @f4 0x140173fe0
namespace f4m_140173fe0 {
typedef uint64_t (*MemberCallback140173fe0_13)(uint64_t);

uint32_t FUN_140173fe0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult191 = (*reinterpret_cast<const MemberCallback140173fe0_13*>(value101 + 0x1d0))(arg2);
    if (!(callResult191 == 0)) {
        const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arg1 + 0x108);
        const uint32_t callResult461 = static_cast<uint32_t>(strncmp(reinterpret_cast<const char*>(callResult191), reinterpret_cast<const char*>(arg1), static_cast<size_t>(value331)));
        if (!(callResult461 != 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = callResult191;
            return callResult461;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140173fe0
