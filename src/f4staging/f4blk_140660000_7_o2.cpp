// src/f4staging/f4blk_140660000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>

// @f4 0x140667000
namespace f4m_140667000 {
struct Object;

struct Member18_Object
{
	char data[0xa];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	Member18_Object k18;
	unsigned short u22;
};

extern void* DAT_142ce9a68[];
void FUN_141b41ca0(void*);

Object* FUN_140667000(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142ce9a68;
	FUN_141b41ca0(&apThis->k18);
	apThis->u22 = 6;
	return apThis;
}
}   // namespace f4m_140667000

// @f4 0x1406670f0
namespace f4m_1406670f0 {
struct Entry_1406670f0 {
    void* unk00;
    void* unk08;
    void* unk10;
};

void FUN_140667820(void* self, void** slot);
void FUN_141b41e60(void* self);

class Container_1406670f0 {
public:
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x308];
    Entry_1406670f0* entries;
};

void FUN_1406670f0(Container_1406670f0* self)
{
    Entry_1406670f0* e = self->entries;
    if (e) {
        uint32_t n = self->count;
        while (n != 0) {
            --n;
            if (e->unk10 != 0) {
                FUN_140667820(e, &e->unk08);
                e->unk10 = 0;
                FUN_141b41e60(e);
            }
            ++e;
        }
        self->count = 0;
        self->unk08 = 0;
        self->entries = 0;
        self->unk0c = 0;
    } else {
        self->count = 0;
        self->unk08 = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_1406670f0

// @f4 0x140667200
namespace f4m_140667200 {
uint64_t FUN_141b41e60(uint64_t);
class DispatchInterface140667200_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142ce9a18[];

void FUN_140667200(uint64_t arg1)
{
    FUN_141b41e60((arg1 + 0x18));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ce9a18);
    if (value2 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140667200_33*>(value2)->Invoke();
    return;
}
}   // namespace f4m_140667200

// @f4 0x1406672a0
namespace f4m_1406672a0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1406672a0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1406672a0

// @f4 0x1406672f0
namespace f4m_1406672f0 {
class BShkNonTransformController;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BShkNonTransformController>* AutoRegisterCreator_BGShkPhonemeController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1406672f0

// @f4 0x140667340
namespace f4m_140667340 {
class BShkNonTransformController;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BShkNonTransformController>* AutoRegisterFactory_BSTDerivedCreator_BGShkPhonemeController_BShkNonTransformController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* object, uint32_t flags)
{
    object->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140667340

// @f4 0x140667390
namespace f4m_140667390 {
class BShkNonTransformController;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BShkNonTransformController>* BSTDerivedCreator_BGShkPhonemeController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140667390

// @f4 0x1406673e0
namespace f4m_1406673e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1406673e0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1406673e0

// @f4 0x140667440
namespace f4m_140667440 {
class BShkNonTransformController;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BShkNonTransformController> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BShkNonTransformController>* IBSTCreator_BShkNonTransformController_ScalarDeletingDestructor(IBSTCreator<BShkNonTransformController>* creator, uint32_t flags)
{
    creator->IBSTCreator<BShkNonTransformController>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140667440

// @f4 0x140667490
namespace f4m_140667490 {
extern "C" MemoryManager DAT_1438cc980;
extern "C" int DAT_1438cce00;
extern "C" void FUN_141b0f450(void* manager, void* state);

// Destroys the interned string at +0x18.  src: reasoned name
extern "C" void FUN_141b41e60(void* string);

// The base class's vtable, restored by the destructor.  src: RTTI
extern "C" char DAT_142ce9a18[];  // ??_7BShkNonTransformController@@6B@

// One reference-counted object held by the controller.  src: reasoned name
class RefCounted {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_count;  // +0x08
};

// The controller: a reference-counted object and an interned name.  src: RTTI
struct BGShkPhonemeController {
    void** m_vtable;    // +0x00
    uint8_t m_pad08[8];
    RefCounted* m_ref;  // +0x10
    void* m_name;       // +0x18
};

// Destroys the controller and frees its storage when the deleting flag is set.
// src: RTTI (BGShkPhonemeController scalar deleting destructor)
void* DestroyPhonemeController(BGShkPhonemeController* self, unsigned int flags)
{
    FUN_141b41e60(&self->m_name);
    self->m_vtable = reinterpret_cast<void**>(DAT_142ce9a18);

    RefCounted* ref = self->m_ref;
    if (ref != NULL && _InterlockedDecrement(&ref->m_count) == 0)
        ref->Release();

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }

    return self;
}
}   // namespace f4m_140667490

// @f4 0x140667510
namespace f4m_140667510 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* FUN_140667510(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140667510

// @f4 0x140667580
namespace f4m_140667580 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	NiRefObject* p10;
};
extern void* DAT_142ce9a18[];

Object* FUN_140667580(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142ce9a18;
	if (NiRefObject* p10 = apThis->p10)
	{
		if (_InterlockedDecrement(&p10->m_uiRefCount) == 0)
			p10->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140667580

// @f4 0x140667600
namespace f4m_140667600 {
struct Owner;
struct Target;

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

void FUN_141b41d70(FixedString* string, const char* text);

// Named link: a name, its target and the owner.
struct NamedLink
{
    FixedString name;
    Target* target;  // 0x08
    Owner* owner;    // 0x10
};

// Builds a link in the given storage, if any.
void FUN_140667600(NamedLink* link, Owner* owner, const char* name, Target* const* target)
{
    if (link)
    {
        FUN_141b41d70(&link->name, name);
        link->target = *target;
        link->owner = owner;
    }
}
}   // namespace f4m_140667600

// @f4 0x140667650
namespace f4m_140667650 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b41ca0(void* self) throw();

// src: RTTI (BShkNonTransformController base of BGShkPhonemeController)
class BShkNonTransformController
{
public:
    BShkNonTransformController() throw() : field08(0), field10(0) {}
    virtual ~BShkNonTransformController();
    uint32_t field08;
    uint64_t field10;
};

// src: RTTI
class BGShkPhonemeController : public BShkNonTransformController
{
public:
    BGShkPhonemeController() throw()
    {
        FUN_141b41ca0(&sub);
        flags = 6;
    }
    virtual ~BGShkPhonemeController();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    uint8_t sub[0x8];       // 0x18
    uint8_t pad20[2];
    uint16_t flags;         // 0x22
    uint8_t pad24[4];
};

BShkNonTransformController* FUN_140667650()
{
    return new BGShkPhonemeController;
}
}   // namespace f4m_140667650

// @f4 0x1406676e0
#pragma push_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")
namespace f4m_1406676e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BShkNonTransformController_DESTRUCTOR_DECLARED
#define BShkNonTransformController_DESTRUCTOR_DECLARED
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
};
#endif

void FUN_1406676e0(void*, BShkNonTransformController* product)
{
    delete product;
}
}   // namespace f4m_1406676e0
#pragma pop_macro("BShkNonTransformController_DESTRUCTOR_DECLARED")

// @f4 0x140667700
namespace f4m_140667700 {
void FUN_141b41e60(void*);

class TESObjectREFR {
public:
    void FUN_140667700();
};

void TESObjectREFR::FUN_140667700()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    FUN_141b41e60(this);
}
}   // namespace f4m_140667700

// @f4 0x140667710
namespace f4m_140667710 {
struct Arg1;
class Object;

struct Member54_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x44];
	Member54_Arg1 k54;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(void*, unsigned __int64);
};



void FUN_140667710(Object* apThis, Arg1* apArg1)
{
	apThis->V3(&apArg1->k54, apArg1->u8);
}
}   // namespace f4m_140667710

// @f4 0x140667720
namespace f4m_140667720 {
extern "C" {
    extern float DAT_142c4b1f0;
}

struct TargetStruct
{
    uint8_t unk00[0x18];
    float data[54];
};

extern "C" float FUN_140667720(TargetStruct* self, uint32_t index)
{
    if (index < 0x36)
    {
        return self->data[index];
    }

    return DAT_142c4b1f0;
}
}   // namespace f4m_140667720

// @f4 0x140667740
namespace f4m_140667740 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140667740(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140667740

// @f4 0x1406677d0
namespace f4m_1406677d0 {
class DispatchSlots1406677d0 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};

uint8_t FUN_1406677d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    reinterpret_cast<DispatchSlots1406677d0*>(arg1)->Invoke((arg2 + 0x54), value3, arg4);
    return 1;
}
}   // namespace f4m_1406677d0

// @f4 0x140667820
namespace f4m_140667820 {
// Does nothing (an empty override or callback).
void FUN_140667820()
{
}
}   // namespace f4m_140667820

// @f4 0x140667830
namespace f4m_140667830 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140667830(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140667830

// @f4 0x140667840
namespace f4m_140667840 {
// src: PC_PDB_2019 0x140667840
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BShkNonTransformController>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BShkNonTransformController;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143732d38;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143732d38), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BShkNonTransformController>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1459de450;
extern uint32_t DAT_1459de788;
extern FactoryInstance DAT_1459de460;
void FUN_142bb6190();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1459de450;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1459de450, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1459de450;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1459de788 & 1))
    {
        DAT_1459de788 |= 1;
        new (&DAT_1459de460) FactoryInstance;
        atexit(FUN_142bb6190);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1459de450 = 2;
    }
    return DAT_1459de460;
}
}   // namespace f4m_140667840

// @f4 0x140667980
namespace f4m_140667980 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_140667980(Arg* first, Arg* second);
};

void FUN_140667bb0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_140667980(Arg* first, Arg* second)
{
    FUN_140667bb0(&member, first, &second);
    return true;
}
}   // namespace f4m_140667980

// @f4 0x1406679a0
namespace f4m_1406679a0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_140667a60(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1406679a0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x318);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x20;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x318) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_140667a60(self, *reinterpret_cast<void**>(base + 0x318), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1406679a0

// @f4 0x140667a60
namespace f4m_140667a60 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140667740(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140667a60(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140667740(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140667a60

// @f4 0x140667bb0
namespace f4m_140667bb0 {
// Engine helpers, bound by address.
extern void FUN_141b10830(void* result, void* key, bool flag);
extern bool FUN_140666ba0(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void FUN_1406679a0(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void FUN_140667bb0(Object* self, void** arg2, void* arg3)
{
    uint32_t scratch;
    FUN_141b10830(&scratch, *arg2, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!FUN_140666ba0(self, self->list, value, arg2, arg3, &out))
        FUN_1406679a0(self);
}
}   // namespace f4m_140667bb0

// @f4 0x140667cf0
namespace f4m_140667cf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140667cf0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140667cf0

// @f4 0x140667d40
namespace f4m_140667d40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140667d40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140667d40

// @f4 0x140667db0
namespace f4m_140667db0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140667db0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140667db0

// @f4 0x140667e10
namespace f4m_140667e10 {
// FUN_140667e10: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140667e10;

class Checker_140667e10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140667e10* a_item);  // 20
};

struct Callback_140667e10 {
    bool*              result;   // 00
    Checker_140667e10* checker;  // 08

    uint32_t FUN_140667e10(void* a_key, Item_140667e10* a_item);
};

uint32_t Callback_140667e10::FUN_140667e10(void* a_key, Item_140667e10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140667e10
