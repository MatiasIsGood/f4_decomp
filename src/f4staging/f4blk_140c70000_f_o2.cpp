// src/f4staging/f4blk_140c70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c7f010
namespace f4m_140c7f010 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7f010(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f010

// @f4 0x140c7f090
namespace f4m_140c7f090 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7f090(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f090

// @f4 0x140c7f110
namespace f4m_140c7f110 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7f110(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f110

// @f4 0x140c7f1a0
namespace f4m_140c7f1a0 {
struct ResourceEntry
{
    const void* operations;
    uint32_t references;
    volatile uint32_t flags;
};
struct ResourceRegistry { void* entries; };
struct ResourceSystem
{
    uint8_t managerState[0x100];
    ResourceRegistry registry;
};
struct ResourceVisitor;
extern ResourceSystem* DAT_1438ccfd0;
void FUN_1400041b0(ResourceRegistry* registry, ResourceEntry* entry);

bool FUN_140c7f1a0(ResourceVisitor*, ResourceEntry* const* resource)
{
    ResourceEntry* entry = *resource;
    ResourceSystem* system = DAT_1438ccfd0;
    const uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(&system->registry, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace f4m_140c7f1a0

// @f4 0x140c7f1f0
namespace f4m_140c7f1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7f1f0(ManagedObject* const& object)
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
}   // namespace f4m_140c7f1f0

// @f4 0x140c7f270
namespace f4m_140c7f270 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c7f270(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7f270

// @f4 0x140c7f290
namespace f4m_140c7f290 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c7f290(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7f290

// @f4 0x140c7f2c0
namespace f4m_140c7f2c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7f2c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7f2c0

// @f4 0x140c7f310
namespace f4m_140c7f310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c7f310(ManagedObject* const& object)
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
}   // namespace f4m_140c7f310

// @f4 0x140c7f370
namespace f4m_140c7f370 {
class Visitor
{
public:
    uint32_t FUN_140c7f760(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t FUN_140c7f370(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::FUN_140c7f370(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FUN_140c7f760(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7f370

// @f4 0x140c7f3f0
namespace f4m_140c7f3f0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArray<BSPointerHandle<Explosion>,BSTArrayHeapAllocator>::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
extern void FUN_140c7f370(void* listData, void* functor);

// Explosion::Manager  // src: PDB 1.10.155
struct ExplosionManager {
    uint32_t field_0;
    BSSpinLock ManagerLock;   // src: PDB 1.10.155
    uint8_t pad[4];
    uint8_t listData[1];      // src: PDB 1.10.155
};

// Holds the manager's spin lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(ExplosionManager* manager) : lock(&manager->ManagerLock) {}
};

// Explosion::Manager::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
void FUN_140c7f3f0(ExplosionManager* manager, void* functor)
{
    LockHolder holder(manager);
    FUN_1400244d0(holder.lock, nullptr);
    FUN_140c7f370(&manager->listData, functor);
    if (holder.lock != nullptr) {
        holder.lock->Unlock();
    }
}
}   // namespace f4m_140c7f3f0

// @f4 0x140c7f470
namespace f4m_140c7f470 {
extern "C" {
    void FUN_140c7fbc0(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_140c7f470(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    FUN_140c7fbc0(unk_arg1, self);
    return self;
}
}   // namespace f4m_140c7f470

// @f4 0x140c7f4f0
namespace f4m_140c7f4f0 {
void FUN_140c4e360();
char* FUN_14006d350(char*);
extern char DAT_142d31bd8[];
extern char DAT_142d31cb8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c7f4f0(char* arg0, char* arg1, char* arg2, char* arg3)
{
    FUN_140c4e360();
    *reinterpret_cast<char**>(arg0) = DAT_142d31bd8;
    char* result2 = FUN_14006d350(arg3);
    *reinterpret_cast<char**>((arg0 + 0x98)) = result2;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = 0;
    *reinterpret_cast<char**>(arg0) = DAT_142d31cb8;
    return arg0;
}
}   // namespace f4m_140c7f4f0

// @f4 0x140c7f5d0
namespace f4m_140c7f5d0 {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Object
{
    uint8_t unknown000[8];
    CountedHolder* second;
    CountedHolder* first;
};

static inline void DecRefCount(Counted* counted)
{
    if ((_InterlockedDecrement(&counted->refCount) & 0x3ff) == 0)
        counted->unknown008();
}

void FUN_140c7f5d0(Object* object)
{
    CountedHolder* first = object->first;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->second;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace f4m_140c7f5d0

// @f4 0x140c7f630
namespace f4m_140c7f630 {
extern void* DAT_142d31bd8[];
void FUN_140c50020(void* apThis);
void FUN_140c4e550(void* apThis);

void FUN_140c7f630(void** apThis)
{
	*apThis = DAT_142d31bd8;
	FUN_140c50020(apThis);
	FUN_140c4e550(apThis);
}
}   // namespace f4m_140c7f630

// @f4 0x140c7f660
namespace f4m_140c7f660 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& FUN_140c7f660(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140c7f660

// @f4 0x140c7f6b0
namespace f4m_140c7f6b0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* FUN_140c7f6b0(RefObject* rhs);
};

PtrHolder* PtrHolder::FUN_140c7f6b0(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c7f6b0

// @f4 0x140c7f890
namespace f4m_140c7f890 {
void FUN_140c50020(void* object);
extern const void* const DAT_142d31bd8[];
void FUN_140c4e550(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d31bd8;
    FUN_140c50020(object);
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c7f890

// @f4 0x140c7f900
namespace f4m_140c7f900 {
void FUN_140c50020(void* object);
extern const void* const DAT_142d31bd8[];
void FUN_140c4e550(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptedRefEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptedRefEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d31bd8;
    FUN_140c50020(object);
    FUN_140c4e550(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c7f900

// @f4 0x140c7fbc0
namespace f4m_140c7fbc0 {
// src: PC_PDB_2019 0x140c7fbc0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry DAT_1438cd030[];

// Owns the slot table DAT_1438cd030; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c7fbc0(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c7fbc0(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c7fbc0

// @f4 0x140c7ff10
namespace f4m_140c7ff10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c7ff10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7ff10

// @f4 0x140c7ff60
namespace f4m_140c7ff60 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c7ff60 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c7ff60 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c7ff60* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c7ff60* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c7ff60(void* context, Entry140c7ff60** item)
{
    EntryManager140c7ff60* manager = DAT_1458cd0a0;
    Entry140c7ff60* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c7ff60
