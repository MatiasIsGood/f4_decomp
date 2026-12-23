// src/f4staging/f4blk_140c40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x140c46060
namespace f4m_140c46060 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c46060(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c46060

// @f4 0x140c460e0
namespace f4m_140c460e0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c460e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c460e0

// @f4 0x140c46160
namespace f4m_140c46160 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c46160(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c46160

// @f4 0x140c461e0
namespace f4m_140c461e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c461e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c461e0

// @f4 0x140c46260
namespace f4m_140c46260 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c46260(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c46260

// @f4 0x140c462d0
namespace f4m_140c462d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c462d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c462d0

// @f4 0x140c46320
namespace f4m_140c46320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c46320(ManagedObject* const& object)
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
}   // namespace f4m_140c46320

// @f4 0x140c46380
namespace f4m_140c46380 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140c46380(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140c46380

// @f4 0x140c463a0
namespace f4m_140c463a0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c463a0(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140c463a0

// @f4 0x140c463d0
namespace f4m_140c463d0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140c463d0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140c463d0

// @f4 0x140c463f0
namespace f4m_140c463f0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c463f0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140c463f0

// @f4 0x140c46440
namespace f4m_140c46440 {
extern unsigned __int64 DAT_1438ccfd0;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void FUN_1400041b0(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_e10f84fe9d4a90297b44bf737a28d2ec>::operator()
char FUN_140c46440(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = DAT_1438ccfd0;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        FUN_1400041b0((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace f4m_140c46440

// @f4 0x140c46490
namespace f4m_140c46490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c46490(ManagedObject* const& object)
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
}   // namespace f4m_140c46490

// @f4 0x140c46510
namespace f4m_140c46510 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c46510(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c46510

// @f4 0x140c46530
namespace f4m_140c46530 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c46530(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c46530

// @f4 0x140c46580
namespace f4m_140c46580 {
// Interface embedded in the form at +0x1E0; slot 7 tests a count against it.
struct CountTester
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual bool AcceptsCount(uint32_t a_count);
};

struct Form
{
	uint8_t  unk000[0x14];
	uint32_t formID;    // 014
	uint8_t  unk018[0x2];
	uint8_t  formType;  // 01A
	uint8_t  unk01B[0x1E0 - 0x1B];
	CountTester tester; // 1E0
};

extern Form* DAT_1459dccc8;

struct CountExtra
{
	uint8_t  unk00[0x20];
	uint32_t count;  // 20
};

struct InventoryEntry
{
	uint32_t count;  // 00
	Form*    object; // 08
};

struct CurrentItem
{
	void Set(uint32_t a_count, Form* a_object)
	{
		object = a_object;
		if (extra)
			extra->count = a_count < 1 ? 1 : a_count;
	}

	Form*       object;  // 00
	CountExtra* extra;   // 08
};

struct SearchState
{
	void*     unk00;          // 00
	uint32_t* requiredCount;  // 08
	bool*     found;          // 10
};

struct FindItemFunctor
{
	uint32_t operator()(InventoryEntry* a_entry);

	CurrentItem* current;  // 00
	SearchState* state;    // 08
};

uint32_t FindItemFunctor::operator()(InventoryEntry* a_entry)
{
	uint32_t result = 1;
	if (a_entry) {
		current->Set(a_entry->count, a_entry->object);

		Form* form = current->object;
		SearchState* search = state;
		uint32_t required = *search->requiredCount;
		if (form->formType == 0x1D && form->tester.AcceptsCount(required) &&
			form->formID != DAT_1459dccc8->formID) {
			*search->found = true;
			result = 0;
		}
	}
	return result;
}
}   // namespace f4m_140c46580

// @f4 0x140c46630
namespace f4m_140c46630 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	float f18;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d2a6c0[];
void FUN_141b0f450(void*, void*);
void FUN_140c47ac0(Result1*, unsigned __int64);
void FUN_140c045c0(unsigned __int64, Result1*);

Result1* FUN_140c46630(unsigned __int64 auiArg0, float afArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x20, 0, false));
	Result1* v0;
	if (r1)
	{
	FUN_140c47ac0(r1, auiArg0);
	r1->pVtable = DAT_142d2a6c0;
	r1->f18 = afArg1;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	FUN_140c045c0(auiArg0, v0);
	return v0;
}
}   // namespace f4m_140c46630

// @f4 0x140c466c0
namespace f4m_140c466c0 {
// addr: 0x140c466c0
// src: Fallout4 PC_PDB_2019 0x140c466c0 BSTArray ForEach over inventory items

struct ActorValueOwner_140c466c0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06();
    virtual bool Check(unsigned int id);
};

struct Form_140c466c0
{
    char pad00[0x14];
    uint32_t formID;            // 0x14
    char pad18[2];
    uint8_t formType;           // 0x1a
    char pad1b[0x1e0 - 0x1b];
    ActorValueOwner_140c466c0 owner;    // 0x1e0
};

struct Item_140c466c0
{
    Form_140c466c0* object;
    void* stack;
};

struct Singleton_140c466c0 { char pad[0x14]; uint32_t formID; };
extern Singleton_140c466c0* DAT_1459dccc8;

struct Functor_140c466c0
{
    void* pad0;
    const uint32_t* pID;        // 0x08
    bool* pFound;               // 0x10
    bool operator()(Item_140c466c0& item) const
    {
        Form_140c466c0* form = item.object;
        uint32_t id = *pID;
        if (form->formType == 0x1d && form->owner.Check(id) && form->formID != DAT_1459dccc8->formID)
        {
            *pFound = true;
            return false;
        }
        return true;
    }
};

struct ItemArray_140c466c0
{
    Item_140c466c0* data;       // 0x00
    char pad08[8];
    uint32_t count;             // 0x10

    Item_140c466c0* begin() const { return count ? data : 0; }
    Item_140c466c0* end() const { return count ? data + count : 0; }
    int FUN_140c466c0(const Functor_140c466c0& functor) const;
};

int ItemArray_140c466c0::FUN_140c466c0(const Functor_140c466c0& functor) const
{
    Item_140c466c0* it = count == 0 ? 0 : data;
    Item_140c466c0* last = count == 0 ? 0 : data + count;
    int r = 1;
    for (; it != last; ++it)
    {
        if (!functor(*it))
        {
            r = 0;
            break;
        }
    }
    return r;
}
}   // namespace f4m_140c466c0

// @f4 0x140c46780
namespace f4m_140c46780 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c46780 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c46780* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c46780* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c46780 {
    explicit ReadLockGuard140c46780(ReadWriteLock140c46780* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c46780() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c46780* lock;
};

struct Collection140c46780 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c46780 lock;  // 78

    void FUN_140c46780(void* argument);
};
// Work on the items with `argument`.
void FUN_140c466c0(void* items, void* argument) throw();

// Run FUN_140c466c0 on the items under the read lock.
void Collection140c46780::FUN_140c46780(void* argument)
{
    ReadLockGuard140c46780 guard(&lock);
    FUN_140c466c0(items, argument);
}
}   // namespace f4m_140c46780

// @f4 0x140c467d0
namespace f4m_140c467d0 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The part of a holotape/terminal-like object that says whether it is available at a given rank.
class AvailabilityComponent
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool IsAvailable(uint32_t auiValue);
};

class TESBoundObject
{
public:
    uint8_t GetFormType() const { return cFormType; }
    uint32_t GetFormID() const { return iFormID; }

    uint8_t formHeader[0x14];
    uint32_t iFormID;
    uint8_t formFlags[2];
    uint8_t cFormType;
    uint8_t objectData[0x1c5];
    AvailabilityComponent kAvailability;
};

extern TESBoundObject* DAT_1459dccc8;

struct ContainerObject
{
    uint32_t i;
    TESBoundObject* pObj;
};

// One stack of an inventory item.
struct InventoryStack
{
    void SetCount(uint32_t auiCount) { uiCount = auiCount; }

    uint8_t stackHeader[0x20];
    uint32_t uiCount;
};

struct InventoryItem
{
    void Set(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->SetCount(auiCount < 1 ? 1 : auiCount);
    }

    TESBoundObject* pObject;
    InventoryStack* pStackData;
};

inline bool IsOtherAvailableObject(const TESBoundObject* apObject, uint32_t auiValue)
{
    return apObject->GetFormType() == 0x1d && const_cast<TESBoundObject*>(apObject)->kAvailability.IsAvailable(auiValue) &&
           apObject->GetFormID() != DAT_1459dccc8->GetFormID();
}

// Stops at the first item that is available at the captured value and is not the excluded object.
struct FindAvailableItemFunctor
{
    BSContainer::ForEachResult operator()(InventoryItem& arItem) const
    {
        const TESBoundObject* pObject = arItem.pObject;
        if (IsOtherAvailableObject(pObject, *pValue))
        {
            *pFound = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    void* pOwner;
    uint32_t* pValue;
    bool* pFound;
};

// Turns each container entry into a temporary inventory item and hands it to the item functor.
struct ContainerObjectFunctor
{
    BSContainer::ForEachResult operator()(ContainerObject& arObject) const
    {
        pItem->Set(arObject.pObj, arObject.i);
        return (*pItemFunctor)(*pItem);
    }

    InventoryItem* pItem;
    const FindAvailableItemFunctor* pItemFunctor;
};

class TESContainer
{
public:
    BSContainer::ForEachResult FUN_140c467d0(const ContainerObjectFunctor& arFunc);

    void* pComponentVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// TESContainer::ForEachContainerObject for the functor above.
BSContainer::ForEachResult TESContainer::FUN_140c467d0(const ContainerObjectFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pObject)
            eObjectResult = arFunc(*pObject);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace f4m_140c467d0

// @f4 0x140c46998
namespace f4m_140c46998 {
struct PipboyStatusDataPrimaryBase_140c46998 {
    virtual ~PipboyStatusDataPrimaryBase_140c46998();
    char pad[0x90];
};

struct PipboyStatusDataSecondaryBase_140c46998 {
    virtual ~PipboyStatusDataSecondaryBase_140c46998();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c46998, public PipboyStatusDataSecondaryBase_140c46998 {
public:
    // src: RTTI 0x140c46998
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c46998() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c46998<PipboyStatusData>();
}   // namespace f4m_140c46998

// @f4 0x140c469a4
namespace f4m_140c469a4 {
struct PipboyStatusDataPrimaryBase_140c469a4 {
    virtual ~PipboyStatusDataPrimaryBase_140c469a4();
    char pad[0x98];
};

struct PipboyStatusDataSecondaryBase_140c469a4 {
    virtual ~PipboyStatusDataSecondaryBase_140c469a4();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469a4, public PipboyStatusDataSecondaryBase_140c469a4 {
public:
    // src: RTTI 0x140c469a4
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469a4<PipboyStatusData>();
}   // namespace f4m_140c469a4

// @f4 0x140c469b0
namespace f4m_140c469b0 {
struct PipboyStatusDataPrimaryBase_140c469b0 {
    virtual ~PipboyStatusDataPrimaryBase_140c469b0();
    char pad[0xa0];
};

struct PipboyStatusDataSecondaryBase_140c469b0 {
    virtual ~PipboyStatusDataSecondaryBase_140c469b0();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469b0, public PipboyStatusDataSecondaryBase_140c469b0 {
public:
    // src: RTTI 0x140c469b0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469b0<PipboyStatusData>();
}   // namespace f4m_140c469b0

// @f4 0x140c469bc
namespace f4m_140c469bc {
struct PipboyStatusDataPrimaryBase_140c469bc {
    virtual ~PipboyStatusDataPrimaryBase_140c469bc();
    char pad[0xa8];
};

struct PipboyStatusDataSecondaryBase_140c469bc {
    virtual ~PipboyStatusDataSecondaryBase_140c469bc();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469bc, public PipboyStatusDataSecondaryBase_140c469bc {
public:
    // src: RTTI 0x140c469bc
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469bc<PipboyStatusData>();
}   // namespace f4m_140c469bc

// @f4 0x140c469c8
namespace f4m_140c469c8 {
// src: RTTI and constructor signature for PipboyDataGroup
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;
namespace LoadingStatusChanged { struct Event; }

// src: reasoned partial layout of the primary group and preceding event sinks.
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    struct CriticalSection
    {
        void* debugInfo;
        long lockCount;
        long recursionCount;
        void* owningThread;
        void* lockSemaphore;
        uintptr_t spinCount;
    };

    CriticalSection lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> changes;
    const void* playerLifeStateChangedVtable;
    const void* playerInDialogueChangedVtable;
    const void* menuOpenCloseVtable;
    const void* inventoryListVtable;
};

// src: RTTI PipboyStatusData. Only the sink whose destructor is being
// adjusted needs a virtual destructor in this view of the base classes.
class PipboyStatusData : public PipboyDataGroup, public BSTEventSink<LoadingStatusChanged::Event>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace f4m_140c469c8

// @f4 0x140c469d4
namespace f4m_140c469d4 {
// src: RTTI PipboyStatusData, secondary event sink
namespace VATSEvents {
    struct ModeChange;
}

// src: reasoned from the position of the secondary base.
// Only the extent of the preceding subobjects is known here.
class PipboyStatusPrimary
{
public:
    virtual ~PipboyStatusPrimary();

private:
    std::aligned_storage<0xC0 - sizeof(void*), 8>::type state;
};

class PipboyStatusData :
    public PipboyStatusPrimary,
    public BSTEventSink<VATSEvents::ModeChange>
{
public:
    virtual ~PipboyStatusData();
};

// src: RTTI PipboyStatusData, deleting destructor for the event sink
PipboyStatusData::~PipboyStatusData()
{
}
}   // namespace f4m_140c469d4

// @f4 0x140c469e0
namespace f4m_140c469e0 {
struct PipboyStatusDataPrimaryBase_140c469e0 {
    virtual ~PipboyStatusDataPrimaryBase_140c469e0();
    char pad[0xc0];
};

struct PipboyStatusDataSecondaryBase_140c469e0 {
    virtual ~PipboyStatusDataSecondaryBase_140c469e0();
};

class PipboyStatusData : public PipboyStatusDataPrimaryBase_140c469e0, public PipboyStatusDataSecondaryBase_140c469e0 {
public:
    // src: RTTI 0x140c469e0
    virtual ~PipboyStatusData();
};


template <class T>
void InstantiateVtable_140c469e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c469e0<PipboyStatusData>();
}   // namespace f4m_140c469e0

// @f4 0x140c469f0
namespace f4m_140c469f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyStatusData;

void FUN_140c08ce0(PipboyStatusData* object);  // PipboyStatusData's destructor

// src: RTTI (slot 0 of PipboyStatusData's vtable, .?AVPipboyStatusData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatusData* object, unsigned int flags)
{
    FUN_140c08ce0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c469f0

// @f4 0x140c46a80
namespace f4m_140c46a80 {
extern char DAT_143786158;

void* FUN_140c46a80(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_143786158;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_140c46a80

// @f4 0x140c46ab0
namespace f4m_140c46ab0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140c472a0(void*);

void FUN_140c46ab0(Object* apArg1)
{
    FUN_140c472a0(&apArg1->m8);
}
}   // namespace f4m_140c46ab0

// @f4 0x140c46ac0
namespace f4m_140c46ac0 {
unsigned char FUN_140c46f40(__int64, __int64, int, __int64, __int64, __int64);
void FUN_140c476a0(__int64);
void FUN_141b107a0(__int64, int, int);

void FUN_140c46ac0(__int64 a0, __int64 a1, int a2)
{
    __int64 v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1020;
    int v_lh3;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned char v1031;
    __int64 v1040;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1059;
    unsigned char v1064;
    char v_lh0;
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
    v1004 = (unsigned int)((unsigned int)(a2));
    v1005 = (__int64)((__int64)&v_lh3);
    v1006 = (unsigned int)((unsigned int)0);
    FUN_141b107a0((__int64)(v1005), (int)((int)(v1004)), (int)((int)(v1006)));
    v1020 = (unsigned int)(v_lh3);
    v1021 = (__int64)(*(__int64*)((char*)(v1003) + 32));
    v1022 = (__int64)((__int64)&v_lh0);
    v1023 = (__int64)((__int64)&a2);
    v1024 = (unsigned int)(v1020);
    v1025 = (__int64)((__int64)&a1);
    v1026 = (__int64)(v1003);
    v1031 = (unsigned char)FUN_140c46f40((__int64)(v1026), (__int64)(v1021), (int)((int)(v1024)), (__int64)(v1023), (__int64)(v1025), (__int64)(v1022));
    if (v1031 == (unsigned char)0) {
        do {
            v1040 = (__int64)(v1003);
            FUN_140c476a0((__int64)(v1040));
            v1054 = (__int64)(*(__int64*)((char*)(v1003) + 32));
            v1055 = (__int64)((__int64)&v_lh0);
            v1056 = (__int64)((__int64)&a1);
            v1057 = (__int64)((__int64)&a2);
            v1058 = (unsigned int)(v1020);
            v1059 = (__int64)(v1003);
            v1064 = (unsigned char)FUN_140c46f40((__int64)(v1059), (__int64)(v1054), (int)((int)(v1058)), (__int64)(v1057), (__int64)(v1056), (__int64)(v1055));
        } while (v1064 == (unsigned char)0);
    }
    return;
}
}   // namespace f4m_140c46ac0

// @f4 0x140c46b60
namespace f4m_140c46b60 {
// src: PC_PDB_2019 0x140c46b60 (declaration types; members are read and written at byte offsets)

extern uint8_t* DAT_142c18048;
void FUN_141b107a0(uint8_t*, uint32_t, uint32_t);

void FUN_140c46b60(uint8_t* self, uint8_t* a1, uint32_t a2)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    FUN_141b107a0((uint8_t*)&h8, a2, 0);
    if ((*(uint64_t*)(self + 0x28) != (uint64_t)0)) {
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x28) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (*(uint64_t*)(self + 0x28) + ((((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) + (((uint64_t)(*(uint32_t*)(self + 0xc) - 1) & (uint64_t)h8) * (uint64_t)2)) * (uint64_t)8));
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1) == a2)) {
                    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t1 == *(uint64_t*)(self + 0x18))) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = *(uint64_t*)(self + 0x18);
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))DAT_142c18048)(v1, 0x18, t1, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10) = (uint64_t)0;
                        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
                        return;
                    }
                }
                v0 = v1;
                v1 = t0;
            } while ((v1 != *(uint64_t*)(self + 0x18)));
            t2 = *(uint64_t*)(self + 0x18);
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140c46b60

// @f4 0x140c46c30
namespace f4m_140c46c30 {
// addr: 0x140c46c30
// src: reasoned from PC_PDB_2019 0x140c46c30

struct IPipboyThrottledValue  // src: PDB 1.10.155
{
    virtual void Update() = 0;
};

struct BSTScatterTableEntry  // src: PDB 1.10.155
{
    unsigned int Key;                  // 0x00
    IPipboyThrottledValue* Value;      // 0x08
    BSTScatterTableEntry* pNext;       // 0x10
};  // size 0x18

struct BSTHashMap  // src: PDB 1.10.155
{
    char pad0[0x0c];                   // 0x00
    unsigned int uiSize;               // 0x0c
    char pad1[0x18];                   // 0x10
    BSTScatterTableEntry* pTable;      // 0x28
};  // size 0x30

struct PipboyThrottleManager  // src: PC_PDB_2019 0x140c46c30
{
    BSTHashMap ValueMap;               // 0x00
    void Update();
};

static inline bool IsSlotUnused(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void PipboyThrottleManager::Update()  // src: PC_PDB_2019 0x140c46c30
{
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* bound = nullptr;
    if (ValueMap.pTable != nullptr)
    {
        bound = &ValueMap.pTable[ValueMap.uiSize];
        current = ValueMap.pTable;
        while (IsSlotUnused(current, bound))
            ++current;
    }
    if (ValueMap.pTable != nullptr)
        end = &ValueMap.pTable[ValueMap.uiSize];
    while (current != end)
    {
        current->Value->Update();
        do
            ++current;
        while (current < bound && current->pNext == nullptr);
    }
}
}   // namespace f4m_140c46c30

// @f4 0x140c46cc0
namespace f4m_140c46cc0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c46cc0(void* arg0, void* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    (*reinterpret_cast<void (***)(char*)>(arg2))[0](arg2);
    return 1;
}
}   // namespace f4m_140c46cc0

// @f4 0x140c46ce0
namespace f4m_140c46ce0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c46ce0(void* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    (*reinterpret_cast<void (***)(char*)>(arg1))[0](arg1);
    return 1;
}
}   // namespace f4m_140c46ce0

// @f4 0x140c46d10
namespace f4m_140c46d10 {
struct ScatterTableEntry140c46d10
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140c46d10* next;
};

struct ScatterTable140c46d10
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140c46d10* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140c46d10(ScatterTable140c46d10* table, ScatterTableEntry140c46d10* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140c46d10* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140c46d10* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140c46d10* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140c46d10

// @f4 0x140c46df0
namespace f4m_140c46df0 {
struct _140c46df0_Obj {
    void (**vtbl)(...);
    void Call0() {
        reinterpret_cast<void (*)(_140c46df0_Obj*)>(vtbl[0])(this);
    }
};
struct _140c46df0_Entry {
    uint64_t key;
    _140c46df0_Obj* val;
    _140c46df0_Entry* next;
};

struct _140c46df0_Iter {
    _140c46df0_Entry* cur;
    _140c46df0_Entry* end;

    _140c46df0_Iter(_140c46df0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140c46df0_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140c46df0_Entry* entries;

    _140c46df0_Iter Begin() const {
        return _140c46df0_Iter(entries, cap);
    }

    _140c46df0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x140c46df0
void _140c46df0_TraverseEntries(_140c46df0_Table* table) {
    _140c46df0_Iter it = table->Begin();
    _140c46df0_Entry* end = table->End();
    while (it.cur != end) {
        it.cur->val->Call0();
        it.Advance();
    }
}
}   // namespace f4m_140c46df0

// @f4 0x140c46e80
namespace f4m_140c46e80 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c46e80(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c46e80

// @f4 0x140c46f40
namespace f4m_140c46f40 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_140c47570(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140c46f40(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140c47570(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c46f40
