// src/f4staging/f4blk_140fb0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x140fb50a0
namespace f4m_140fb50a0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140fb50a0 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140fb50a0() throw() {}
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};
class TESObjectREFR;

class Explosion
{
public:
    struct ExplodedLimb { char pad[0x10]; };
    class ExplosionTarget
    {
    public:
        ExplosionTarget();

        BSPointerHandle<TESObjectREFR> hRef;                    // 0x00
        uint32_t uiFlags;                                       // 0x04
        float fHitFromExplosionSqrLen;                          // 0x08
        BSTArray_140fb50a0<ExplodedLimb> LimbArray;             // 0x10
    };
};

// src: PC_PDB_2019 0x140fb50a0
Explosion::ExplosionTarget::ExplosionTarget()
: uiFlags(0), fHitFromExplosionSqrLen(FLT_MAX)
{
}
}   // namespace f4m_140fb50a0

// @f4 0x140fb5110
namespace f4m_140fb5110 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140fb5110(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140fb5110(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140fb5110

// @f4 0x140fb51b0
namespace f4m_140fb51b0 {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140fb51b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Explosion_ExplodedLimbArray::FUN_140fb51b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140fb51b0

// @f4 0x140fb51f0
namespace f4m_140fb51f0 {
// FUN_140fb51f0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb51f0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140fb51f0 {
    void FUN_140fb51f0();

    SmallArrayAllocator_140fb51f0 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb51f0::FUN_140fb51f0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140fb51f0

// @f4 0x140fb5240
namespace f4m_140fb5240 {
struct Node_140fb5240 {
    uint8_t unk00[0x20];
    union {
        void* children[9];
        Node_140fb5240* next;
    };
    uint32_t count;
};

struct Tree_140fb5240;
extern "C" void FUN_140fb3c00(Tree_140fb5240* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140fb5240* self, void* node);
extern "C" void FUN_141b13890(Tree_140fb5240* self);

struct Tree_140fb5240 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140fb5240* root;
    Node_140fb5240* freeList;

    void FUN_140fb5240();
};

void Tree_140fb5240::FUN_140fb5240() {
    Node_140fb5240* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140fb3c00(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140fb3c00(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 8;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140fb5240* cur = freeList; cur != nullptr; ) {
        Node_140fb5240* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140fb5240

// @f4 0x140fb5320
namespace f4m_140fb5320 {
// FUN_140fb5320: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb5320 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140fb5320 {
    void FUN_140fb5320();

    SmallArrayAllocator_140fb5320 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb5320::FUN_140fb5320()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140fb5320

// @f4 0x140fb53e0
namespace f4m_140fb53e0 {
struct Array_1427d2e90 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
struct Object_1427d2e90 {
    char pad00[0x10];
    Array_1427d2e90 array;  // 10
};
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Frees the array's block, then runs the base and allocator destructors.
inline void DestroyArray_1427d2e90(Array_1427d2e90* array)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

// Destroys the array at +0x10.
void FUN_140fb53e0(Object_1427d2e90* object)
{
    DestroyArray_1427d2e90(&object->array);
}
}   // namespace f4m_140fb53e0

// @f4 0x140fb5430
namespace f4m_140fb5430 {
// A reference-counted object with its count at +0x14; FUN_140699cc0 drops one reference to it.
struct CountedObject_140fb5430
{
	void*         m_unk00;     // 00
	unsigned int  m_unk08;     // 08
	unsigned int  m_unk0C;     // 0C
	unsigned int  m_unk10;     // 10
	volatile long m_refCount;  // 14
};

void FUN_140699cc0(CountedObject_140fb5430* a_object);

// A counted pointer to such an object.
struct CountedPointer_140fb5430
{
	CountedObject_140fb5430* m_object;  // 00

	CountedPointer_140fb5430& FUN_140fb5430(CountedObject_140fb5430* a_object);
};

// Assigns a new object: takes a reference to it, stores it and drops the reference to the old one.
CountedPointer_140fb5430& CountedPointer_140fb5430::FUN_140fb5430(CountedObject_140fb5430* a_object)
{
	CountedObject_140fb5430* old = m_object;
	if (a_object != old) {
		if (a_object) {
			_InterlockedIncrement(&a_object->m_refCount);
		}
		m_object = a_object;
		if (old) {
			FUN_140699cc0(old);
		}
	}
	return *this;
}
}   // namespace f4m_140fb5430

// @f4 0x140fb5550
namespace f4m_140fb5550 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t DAT_1438cce04;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void FUN_140fb5cb0(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
// ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,Explosion * __ptr64>::operator() in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): ArrayEqualFunctor<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >)
bool FUN_140fb5550(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = DAT_1438cce04;
        else
            FUN_140fb5cb0(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == DAT_1438cce04) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace f4m_140fb5550

// @f4 0x140fb55c4
namespace f4m_140fb55c4 {
struct ExplosionPrimaryBase_140fb55c4 {
    virtual ~ExplosionPrimaryBase_140fb55c4();
    char pad[0x18];
};

struct ExplosionSecondaryBase_140fb55c4 {
    virtual ~ExplosionSecondaryBase_140fb55c4();
};

class Explosion : public ExplosionPrimaryBase_140fb55c4, public ExplosionSecondaryBase_140fb55c4 {
public:
    // src: RTTI 0x140fb55c4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb55c4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb55c4<Explosion>();
}   // namespace f4m_140fb55c4

// @f4 0x140fb55d0
namespace f4m_140fb55d0 {
struct ExplosionPrimaryBase_140fb55d0 {
    virtual ~ExplosionPrimaryBase_140fb55d0();
    char pad[0x28];
};

struct ExplosionSecondaryBase_140fb55d0 {
    virtual ~ExplosionSecondaryBase_140fb55d0();
};

class Explosion : public ExplosionPrimaryBase_140fb55d0, public ExplosionSecondaryBase_140fb55d0 {
public:
    // src: RTTI 0x140fb55d0
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb55d0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb55d0<Explosion>();
}   // namespace f4m_140fb55d0

// @f4 0x140fb55dc
namespace f4m_140fb55dc {
struct ExplosionPrimaryBase_140fb55dc {
    virtual ~ExplosionPrimaryBase_140fb55dc();
    char pad[0x30];
};

struct ExplosionSecondaryBase_140fb55dc {
    virtual ~ExplosionSecondaryBase_140fb55dc();
};

class Explosion : public ExplosionPrimaryBase_140fb55dc, public ExplosionSecondaryBase_140fb55dc {
public:
    // src: RTTI 0x140fb55dc
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb55dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb55dc<Explosion>();
}   // namespace f4m_140fb55dc

// @f4 0x140fb55e8
namespace f4m_140fb55e8 {
struct ExplosionPrimaryBase_140fb55e8 {
    virtual ~ExplosionPrimaryBase_140fb55e8();
    char pad[0x38];
};

struct ExplosionSecondaryBase_140fb55e8 {
    virtual ~ExplosionSecondaryBase_140fb55e8();
};

class Explosion : public ExplosionPrimaryBase_140fb55e8, public ExplosionSecondaryBase_140fb55e8 {
public:
    // src: RTTI 0x140fb55e8
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb55e8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb55e8<Explosion>();
}   // namespace f4m_140fb55e8

// @f4 0x140fb55f4
namespace f4m_140fb55f4 {
struct ExplosionPrimaryBase_140fb55f4 {
    virtual ~ExplosionPrimaryBase_140fb55f4();
    char pad[0x40];
};

struct ExplosionSecondaryBase_140fb55f4 {
    virtual ~ExplosionSecondaryBase_140fb55f4();
};

class Explosion : public ExplosionPrimaryBase_140fb55f4, public ExplosionSecondaryBase_140fb55f4 {
public:
    // src: RTTI 0x140fb55f4
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb55f4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb55f4<Explosion>();
}   // namespace f4m_140fb55f4

// @f4 0x140fb5600
namespace f4m_140fb5600 {
struct ExplosionPrimaryBase_140fb5600 {
    virtual ~ExplosionPrimaryBase_140fb5600();
    char pad[0x48];
};

struct ExplosionSecondaryBase_140fb5600 {
    virtual ~ExplosionSecondaryBase_140fb5600();
};

class Explosion : public ExplosionPrimaryBase_140fb5600, public ExplosionSecondaryBase_140fb5600 {
public:
    // src: RTTI 0x140fb5600
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb5600() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb5600<Explosion>();
}   // namespace f4m_140fb5600

// @f4 0x140fb560c
namespace f4m_140fb560c {
struct ExplosionPrimaryBase_140fb560c {
    virtual ~ExplosionPrimaryBase_140fb560c();
    char pad[0x50];
};

struct ExplosionSecondaryBase_140fb560c {
    virtual ~ExplosionSecondaryBase_140fb560c();
};

class Explosion : public ExplosionPrimaryBase_140fb560c, public ExplosionSecondaryBase_140fb560c {
public:
    // src: RTTI 0x140fb560c
    virtual ~Explosion();
};


template <class T>
void InstantiateVtable_140fb560c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140fb560c<Explosion>();
}   // namespace f4m_140fb560c

// @f4 0x140fb5620
namespace f4m_140fb5620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140fb65c0(void*, int, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140fb5620(void* apArg1, int apArg2)
{
    FUN_140fb65c0(apArg1, 0, 0);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140fb5620

// @f4 0x140fb5680
namespace f4m_140fb5680 {
// src: PC_PDB_2019 0x140fb5680
// Game/AI/Combat/Explosion.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class Explosion;
class IExplosionFactory;

// In Explosion.cpp these two are file statics; they are declared here by their placeholders so the
// relocations resolve. A file static cannot be aliased by a store through the object pointer, which
// the __restrict on the destructor's object pointer below stands in for.
extern bool DAT_145ad6c90;                   // bExplosionFactoriesInitialized
extern IExplosionFactory* DAT_145ad6d00[2];  // pExplosionFactoriesA (0 Explosion, 1 ChainExplosion)

class IExplosionFactory
{
public:
    virtual ~IExplosionFactory() {}

    static void InitFactories()
    {
        if (!DAT_145ad6c90)
        {
            DAT_145ad6c90 = true;
            memset(DAT_145ad6d00, 0, sizeof(DAT_145ad6d00));
        }
    }

    static void UnregisterFactory(unsigned char cType)
    {
        InitFactories();
        DAT_145ad6d00[cType] = 0;
    }
};

template <class T, unsigned char TYPE>
class ConcreteExplosionFactory : public IExplosionFactory
{
public:
    virtual ~ConcreteExplosionFactory() { UnregisterFactory(TYPE); }
};

// ConcreteExplosionFactory<Explosion,0>::`scalar deleting destructor'
void* FUN_140fb5680(ConcreteExplosionFactory<Explosion, 0>* __restrict p, unsigned int uiFlags)
{
    p->ConcreteExplosionFactory<Explosion, 0>::~ConcreteExplosionFactory();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_140fb5680

// @f4 0x140fb5710
namespace f4m_140fb5710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140fb5710(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140fb5710

// @f4 0x140fb5760
namespace f4m_140fb5760 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class Explosion;

void FUN_140fab6c0(Explosion* object);  // Explosion's destructor

// src: RTTI (slot 0 of Explosion's vtable, .?AVExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Explosion* object, unsigned int flags)
{
    FUN_140fab6c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, true);
    }
    return object;
}
}   // namespace f4m_140fb5760

// @f4 0x140fb57c0
namespace f4m_140fb57c0 {
// Target: the hkBaseObject constructor at 0x140fb57c0 (ExplosionClosestHitCollector's
// base subobject).  src: RTTI (??_7hkBaseObject@@6B@) and the Havok hkBaseObject
// construction pattern.  The constructor installs its vtable, then registers this
// object with the thread-local memory tracker when the finish-loaded flag is set.

extern "C" {
extern int DAT_145b02960;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// Thread-local memory tracker reached through TlsGetValue's slot.
struct HavokMemoryTracker {
    virtual void trackerSlot0();
    virtual void trackerSlot1();
    virtual void registerObject(void* object, unsigned long long size);
};

struct HavokThreadMemory {
    unsigned char gap00[0x58];
    HavokMemoryTracker* tracker;
};

// src: RTTI
struct hkBaseObject {
    virtual void hkBaseVirtual();

    hkBaseObject(bool registerWithTracker);
};

hkBaseObject::hkBaseObject(bool registerWithTracker)
{
    if (registerWithTracker & 1) {
        HavokThreadMemory* threadMemory = (HavokThreadMemory*)TlsGetValue(DAT_145b02960);
        threadMemory->tracker->registerObject(this, 0x90);
    }
}
}   // namespace f4m_140fb57c0

// @f4 0x140fb5800
namespace f4m_140fb5800 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

struct ItemArray_140fb5800 : BSTArrayHeapAllocator {
    BSTArrayBase items;           

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        FUN_141b10fc0(&items);
        FUN_141b11250(this);
    }
};

struct Object_140fb5800 {
    uint64_t unk00;               
    uint64_t unk08;               
    ItemArray_140fb5800 items;    
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* manager, int* state);

Object_140fb5800* FUN_140fb5800(Object_140fb5800* object, int flags)
{
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_140fb5800

// @f4 0x140fb58a0
namespace f4m_140fb58a0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_140fb58a0(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_140fb58a0

// @f4 0x140fb5900
namespace f4m_140fb5900 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage_140fb5900;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_140fb5900> SmallPointerAllocator_140fb5900;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray_140fb5900 : public SmallPointerStorage_140fb5900
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140fb5900(SmallPointerArray_140fb5900* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_140fb5900 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_140fb5900

// @f4 0x140fb5990
namespace f4m_140fb5990 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140fb5990(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140fb5990

// @f4 0x140fb5a30
namespace f4m_140fb5a30 {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Explosion_Manager_TransientRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace f4m_140fb5a30

// @f4 0x140fb5a70
namespace f4m_140fb5a70 {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleExplosionBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace f4m_140fb5a70

// @f4 0x140fb5ab0
namespace f4m_140fb5ab0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t FUN_140fb5ab0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140fb5ab0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_140fb5ab0

// @f4 0x140fb5af0
namespace f4m_140fb5af0 {
struct StateResource;

struct IndexedState
{
    uint32_t values[8];
    StateResource* resources[9];
};

struct SelectedState
{
    uint32_t value;
    StateResource* resource;
};

void FUN_140fb5af0(SelectedState* destination, const IndexedState* source, uint32_t index)
{
    memcpy_s(&destination->value, sizeof(destination->value),
             &source->values[index], sizeof(source->values[index]));
    destination->resource = source->resources[index + 1];
}
}   // namespace f4m_140fb5af0

// @f4 0x140fb5b50
namespace f4m_140fb5b50 {
struct Explosion_ExplodedLimb;  // Explosion::ExplodedLimb

// BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>
struct Explosion_ExplodedLimbArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Explosion_ExplodedLimbArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140fb5b50

// @f4 0x140fb5b80
namespace f4m_140fb5b80 {
// FUN_140fb5b80: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140fb5b80 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_140fb5b80 {
    void FUN_140fb5b80(bool a_freeMemory);

    SmallArrayAllocator_140fb5b80 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140fb5b80::FUN_140fb5b80(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140fb5b80

// @f4 0x140fb5bc0
namespace f4m_140fb5bc0 {
extern void FUN_140fb3c00(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140fb5bc0(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_140fb3c00(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140fb5bc0

// @f4 0x140fb5c20
namespace f4m_140fb5c20 {
class TESObjectREFR;
extern const uint32_t DAT_1438cce04;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class Explosion {
public:
    class Manager {
    public:
        struct TransientRefData {
            TransientRefData() : remainingTime(0.0f) {}

            BSPointerHandle<TESObjectREFR> reference;
            float remainingTime;
        };
    };
};

static_assert(sizeof(Explosion::Manager::TransientRefData) == 8, "transient reference stride");

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t first, uint32_t count);
};

// src: PC_PDB_2019 0x140fb5c20
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConstructDefaultItems(uint32_t first, uint32_t count)
{
    T* item = static_cast<T*>(this->data) + first;
    for (uint32_t i = 0; i < count; ++i, ++item)
        ::new (item) T;
}

template void BSTArray<Explosion::Manager::TransientRefData>::ConstructDefaultItems(uint32_t, uint32_t);
}   // namespace f4m_140fb5c20

// @f4 0x140fb5c50
namespace f4m_140fb5c50 {
extern uint8_t DAT_1438cc980[]; // memory manager
extern int DAT_1438cce00;       // its initialization state
void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_140faa9c0(void* object, void* source);

// Factory method (the creator itself is unused): allocates a 0x600-byte, 16-aligned object from the memory manager
// and constructs it from source.
void* FUN_140fb5c50(void* creator, void* source)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(DAT_1438cc980, 0x600, 0x10, true);
    if (memory)
        return FUN_140faa9c0(memory, source);
    return 0;
}
}   // namespace f4m_140fb5c50

// @f4 0x140fb5cb0
namespace f4m_140fb5cb0 {
struct VolU32_140fb5cb0 {
    volatile uint32_t v;
};

struct HandleEntry_140fb5cb0 {
    union {
        uint32_t uiEntryBits;
        struct {
            uint32_t uiNextFree : 21;
            uint32_t uiAge : 5;
            uint32_t bInUse : 1;
        };
    };
    uint32_t pad04;
    void* pObject;

    uint32_t GetAge() const { return uiAge << 21; }
    uint32_t GetNextFree() const { return uiEntryBits & 0x1FFFFFu; }
    void SetInUse() {
        uiEntryBits = (((uiEntryBits + 0x200000u) & 0x3E00000u) | (uiEntryBits & 0xFC1FFFFFu)) | 0x04000000u;
    }
};

struct BSHandleRefObject_140fb5cb0 {
    uint8_t pad00[0x08];
    uint32_t uiRefCount;

    bool IsHandleValid() const { return ((uiRefCount >> 10) & 1) != 0; }
    uint32_t GetHandleEntryIndex() const { return uiRefCount >> 11; }
    void SetHandleEntryIndex(uint32_t idx) {
        uiRefCount &= 0x3FFu;
        uiRefCount |= (idx << 11) | 0x400u;
    }
};

struct Object_140fb5cb0 {
    uint8_t pad00[0x20];
    BSHandleRefObject_140fb5cb0 kRefObj;
};

struct BSPointerHandle_140fb5cb0 {
    uint32_t uiHandle;
    BSPointerHandle_140fb5cb0() : uiHandle(0) {}
    BSPointerHandle_140fb5cb0(uint32_t idx, uint32_t age) : uiHandle(idx | age) {}
    bool operator==(const BSPointerHandle_140fb5cb0& rhs) const { return uiHandle == rhs.uiHandle; }
    bool operator!=(const BSPointerHandle_140fb5cb0& rhs) const { return uiHandle != rhs.uiHandle; }
};

extern "C" {
extern VolU32_140fb5cb0 FUN_1438cd020;
extern uint32_t FUN_1438cd024;
extern uint8_t FUN_1438cd028[];
extern HandleEntry_140fb5cb0 FUN_1438cd030[];
extern BSPointerHandle_140fb5cb0 FUN_1438cce04;
void __fastcall FUN_141b109b0(void* lock);
void __fastcall FUN_141b10c00(void* lock);
void __fastcall FUN_14000a360(void** dst, BSHandleRefObject_140fb5cb0* obj);
}

__forceinline BSPointerHandle_140fb5cb0 GetHandle_140fb5cb0(Object_140fb5cb0* apObject) {
    BSPointerHandle_140fb5cb0 h;
    if (apObject->kRefObj.IsHandleValid()) {
        uint32_t idx = apObject->kRefObj.GetHandleEntryIndex();
        h.uiHandle = FUN_1438cd030[idx].GetAge() | idx;
    }
    return h;
}

// Acquires or allocates a managed pointer handle for the target handle-ref object.
// src: PC_PDB_2019 0x140fb5cb0
BSPointerHandle_140fb5cb0 __fastcall CreateHandle_140fb5cb0(Object_140fb5cb0* apObject) {
    BSPointerHandle_140fb5cb0 outHandle;
    if (apObject) {
        outHandle = GetHandle_140fb5cb0(apObject);
        if (outHandle == FUN_1438cce04) {
            FUN_141b109b0(FUN_1438cd028);

            outHandle = GetHandle_140fb5cb0(apObject);
            if (outHandle == FUN_1438cce04) {
                if (FUN_1438cd020.v == 0xFFFFFFFFu) {
                    outHandle.uiHandle = 0;
                } else {
                    HandleEntry_140fb5cb0& entry = FUN_1438cd030[FUN_1438cd020.v];
                    entry.SetInUse();
                    uint32_t age = entry.GetAge();
                    outHandle.uiHandle = FUN_1438cd020.v | age;
                    FUN_14000a360(&entry.pObject, &apObject->kRefObj);
                    apObject->kRefObj.SetHandleEntryIndex(FUN_1438cd020.v);
                    uint32_t nextFree = FUN_1438cd030[FUN_1438cd020.v].GetNextFree();
                    if (nextFree == FUN_1438cd020.v) {
                        FUN_1438cd020.v = 0xFFFFFFFFu;
                        FUN_1438cd024 = 0xFFFFFFFFu;
                    } else {
                        FUN_1438cd020.v = nextFree;
                    }
                }
            }

            FUN_141b10c00(FUN_1438cd028);
        }
    }
    return outHandle;
}
}   // namespace f4m_140fb5cb0

// @f4 0x140fb5e30
namespace f4m_140fb5e30 {
extern "C" void FUN_141b138c0(void* self);

struct Node_14018ed90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct List_14018ed90 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    Node_14018ed90* head;
};

extern "C" void FUN_140fb5e30(List_14018ed90* self, Node_14018ed90* node, uint8_t flag)
{
    if (flag) {
        FUN_141b138c0(self);
        self->unk0c += 0xFFFFFFF8;
        return;
    }
    Node_14018ed90* head = self->head;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 0x68) = 0;
    *reinterpret_cast<Node_14018ed90**>(reinterpret_cast<uint8_t*>(node) + 0x20) = head;
    self->head = node;
}
}   // namespace f4m_140fb5e30

// @f4 0x140fb5e70
namespace f4m_140fb5e70 {
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);

struct RefObj_140fb5e70 {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj_140fb5e70();
    virtual void Destroy();
};

struct PoolEntry_140fb5e70 {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj_140fb5e70* obj;
};

struct Handle_140fb5e70 {
    uint32_t value;
    void Release();
};

extern "C" uint32_t DAT_1438cd020;
extern "C" volatile uint32_t DAT_1438cd024;
extern "C" uint64_t DAT_1438cd028;
extern "C" PoolEntry_140fb5e70 DAT_1438cd030[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle_140fb5e70::Release() {
    if (value != 0) {
        FUN_141b109b0(&DAT_1438cd028);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry_140fb5e70* entry = &DAT_1438cd030[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj_140fb5e70* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (DAT_1438cd024 == 0xffffffffu) {
                DAT_1438cd020 = idx;
            } else {
                DAT_1438cd030[DAT_1438cd024].next = idx;
            }
            entry->next = idx;
            DAT_1438cd024 = idx;
        }
        value = 0;
        FUN_141b10c00(&DAT_1438cd028);
    }
}
}   // namespace f4m_140fb5e70

// @f4 0x140fb5fd0
namespace f4m_140fb5fd0 {
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern uint64_t DAT_1459d6708;
extern unsigned char DAT_1436cfb18[];
extern unsigned char DAT_1436cb140[];

uint64_t FUN_140fb5fd0()
{
    const uint64_t value1 = DAT_1459d6708;
    if (value1 != 0) {
        return value1;
    }
    const uint64_t callResult1 = FUN_140152c90(0x166);
    const uint64_t callResult2 = FUN_142936c62(callResult1, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cfb18), 0);
    DAT_1459d6708 = callResult2;
    return callResult2;
}
}   // namespace f4m_140fb5fd0
