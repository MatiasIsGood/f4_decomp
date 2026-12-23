// src/f4staging/f4blk_140c50000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x140c57080
namespace f4m_140c57080 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c57080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57080

// @f4 0x140c570d0
namespace f4m_140c570d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c570d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c570d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c570d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c570d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c570d0(void* context, Entry140c570d0** item)
{
    EntryManager140c570d0* manager = DAT_1458cd0a0;
    Entry140c570d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c570d0

// @f4 0x140c57120
namespace f4m_140c57120 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	unsigned __int64 uiValue;
};
extern void* DAT_142d2daf8[];
void FUN_140c4e360(Object* apThis);

Object* FUN_140c57120(Object* apThis)
{
	FUN_140c4e360(apThis);
	apThis->pVtable = DAT_142d2daf8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c57120

// @f4 0x140c57160
namespace f4m_140c57160 {
struct MemoryManager {
    void* Allocate(size_t size, uint32_t align, bool aligned) throw();
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_142d2daf8[];
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_140c4e360(void*, void*, void*, void*) throw();
void FUN_141b0f450(void*, void*) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

void* FUN_140c57160(void* actor, void* magicItem, void* effectItem)
{
    ContextGuard guard(0x5c);
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* obj = DAT_1438cc980.Allocate(0xa0, 0, false);
    if (obj)
    {
        FUN_140c4e360(obj, actor, magicItem, effectItem);
        *(void**)((uint8_t*)obj + 0x98) = 0;
        ((void**)obj)[0] = (void*)DAT_142d2daf8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_140c57160

// @f4 0x140c57230
namespace f4m_140c57230 {
class CloakEffect;

// src: RTTI (slot 22 of CloakEffect's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140c57230(CloakEffect* object)
{
}
}   // namespace f4m_140c57230

// @f4 0x140c57240
namespace f4m_140c57240 {
// Updates the cloak: once the tick count reaches the next check time at +0x98, it looks for targets.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActiveEffect; BSIntrusiveRefCounted at +8)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    unsigned char unknown008[0x8];
};

// src: RTTI (CloakEffect); the check time is named in our own words
class CloakEffect : public ActiveEffect
{
public:
    void FUN_140c57240(float elapsed);   // the cloak's Update
    void FUN_140c57280(float elapsed);   // looks for targets

    unsigned char unknown010[0x88];
    ULONGLONG nextCheckTick;   // 098
};

void CloakEffect::FUN_140c57240(float elapsed)
{
    if (GetTickCount64() >= nextCheckTick)
        FUN_140c57280(elapsed);
}
}   // namespace f4m_140c57240

// @f4 0x140c57690
namespace f4m_140c57690 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c57690(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57690

// @f4 0x140c57710
namespace f4m_140c57710 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c57710(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57710

// @f4 0x140c57790
namespace f4m_140c57790 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c57790(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57790

// @f4 0x140c57820
namespace f4m_140c57820 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c57820(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c57820

// @f4 0x140c57840
namespace f4m_140c57840 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140c57840(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c57840

// @f4 0x140c57890
namespace f4m_140c57890 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c57890 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c57890 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c57890* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c57890* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c57890(void* context, Entry140c57890** item)
{
    EntryManager140c57890* manager = DAT_1438ccfd0;
    Entry140c57890* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c57890

// @f4 0x140c578e0
namespace f4m_140c578e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c578e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c578e0

// @f4 0x140c57940
namespace f4m_140c57940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c57940(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c57940

// @f4 0x140c57990
namespace f4m_140c57990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c57990(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c57990

// @f4 0x140c579f0
namespace f4m_140c579f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<NiPointer<Actor>>: a BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>.
class NiPointerActorScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapArray* NiPointerActorScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace f4m_140c579f0

// @f4 0x140c57a60
namespace f4m_140c57a60 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>
class NiPointerActorScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    NiPointerActorScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
NiPointerActorScrapBSTArray* NiPointerActorScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(NiPointer<Actor>) */);
    return this;
}
}   // namespace f4m_140c57a60

// @f4 0x140c57b80
namespace f4m_140c57b80 {
// src: PC_PDB_2019 0x140c57b80
// BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::~BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>()
// Original source file: Game/Magic/CloakEffect.cpp

class BSReferredObject
{
public:
	virtual ~BSReferredObject();
	virtual void Destroy();

	unsigned int uiReferenceCount;
};

class Actor
{
public:
	virtual void Function0();

	void* pPad[3];

	BSReferredObject referred;
};

class BSTArrayScrapBase
{
public:
	unsigned int uiSize;
};

class BSScrapArrayAllocator
{
public:
	void* pPad0;
	void* pData;
	void* pPad1;

	void Deallocate();
};

extern "C" void FUN_141b10fc0(void* pBase);

class BSTArray : public BSScrapArrayAllocator, public BSTArrayScrapBase
{
public:
	~BSTArray();
};

BSTArray::~BSTArray()
{
	if (pData) {
		
		if (uiSize) {
			Actor** iter = (Actor**)pData;
			for (size_t i = uiSize; i > 0; --i) {
				Actor* pObj = *iter;
				if (pObj) {
					BSReferredObject* pRef = &pObj->referred;
					if ((_InterlockedDecrement((long*)&pRef->uiReferenceCount) & 0x3ff) == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		Deallocate();
		uiSize = 0;
	}
	FUN_141b10fc0(&uiSize);
}
}   // namespace f4m_140c57b80

// @f4 0x140c57c30
namespace f4m_140c57c30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CloakEffect;

void FUN_140c4e550(CloakEffect* object);  // CloakEffect's destructor

// src: RTTI (slot 0 of CloakEffect's vtable, .?AVCloakEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffect* object, unsigned int flags)
{
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c57c30

// @f4 0x140c57c90
namespace f4m_140c57c90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct CloakEffectCallbackFunctor;

void FUN_140c6c310(CloakEffectCallbackFunctor* object);  // CloakEffectCallbackFunctor's destructor

// src: RTTI (slot 0 of CloakEffectCallbackFunctor's vtable, .?AUCloakEffectCallbackFunctor@?A0x917278aa@@ (in an anonymous namespace in the original): its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CloakEffectCallbackFunctor* object, unsigned int flags)
{
    FUN_140c6c310(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c57c90

// @f4 0x140c57cf0
namespace f4m_140c57cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c6c310(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c57cf0(void* apArg1, int apArg2)
{
    FUN_140c6c310(apArg1, apArg2);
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
}   // namespace f4m_140c57cf0

// @f4 0x140c57d50
namespace f4m_140c57d50 {
struct RefCountedObject {
    virtual void vslot_0();
    virtual void vslot_1();
    uint32_t refCount;
};

struct ContainedItem {
    uint8_t field_000[0x20];
    RefCountedObject ref;
};

struct ItemContainer {
    uint8_t field_000[8];
    ContainedItem** items;
    uint8_t field_010[8];
    uint32_t count;
};

void FUN_141b114b0(ItemContainer* container);

void FUN_140c57d50(ItemContainer* container, bool releaseContainer) {
    if (container->items != nullptr) {
        if (container->count != 0) {
            ContainedItem** item = container->items;
            for (uint64_t remaining = container->count; remaining != 0; --remaining, ++item) {
                ContainedItem* contained = *item;
                if (contained != nullptr) {
                    RefCountedObject* ref = &contained->ref;
                    uint32_t remainingReferences = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&ref->refCount), -1)) - 1;
                    if ((remainingReferences & 0x3ff) == 0) {
                        ref->vslot_1();
                    }
                }
            }
        }
        if (releaseContainer) {
            FUN_141b114b0(container);
        }
        container->count = 0;
    }
}
}   // namespace f4m_140c57d50

// @f4 0x140c57de0
namespace f4m_140c57de0 {
// src: PC_PDB_2019 0x140c57de0
// void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
// (Game/Magic/CloakEffect.cpp): releases aiCount actor references starting at aiStartIndex.

class Actor : public TESObjectREFR
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSScrapArrayAllocator, reduced)
class BSScrapArrayAllocator
{
public:
    void* pAllocator;        // 00
    void* pBuffer;           // 08
    unsigned int uiBufferSize;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItems = (T*)this->pBuffer + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }
};

template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
}   // namespace f4m_140c57de0

// @f4 0x140c57e40
namespace f4m_140c57e40 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140c57e40 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140c57e40(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140c57e40::FUN_140c57e40(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140c57e40

// @f4 0x140c57e80
namespace f4m_140c57e80 {
void FUN_140c4f340(char*, uint32_t);
void FUN_140c4e780(char*, float, uint32_t);
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c57e80(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
        if (value2 != value1) {
            FUN_140c4f340(arg1, 0);
        }
        float value5 = DAT_142c48d60;
        FUN_140c4e780(arg1, value5, 0);
    }
}
}   // namespace f4m_140c57e80

// @f4 0x140c57f40
namespace f4m_140c57f40 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c57f40(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c57f40

// @f4 0x140c57f90
namespace f4m_140c57f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c57f90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c57f90

// @f4 0x140c57fe0
namespace f4m_140c57fe0 {
struct Object
{
	void** pVtable;
	char pad08[0x90];
	volatile unsigned int uiValue;
};
extern void* DAT_142d2dd58[];
void FUN_140c4e360(Object* apThis);

Object* FUN_140c57fe0(Object* apThis)
{
	FUN_140c4e360(apThis);
	apThis->pVtable = DAT_142d2dd58;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_140c57fe0
