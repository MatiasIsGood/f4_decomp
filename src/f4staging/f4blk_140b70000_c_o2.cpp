// src/f4staging/f4blk_140b70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140b7c060
namespace f4m_140b7c060 {
extern "C" char DAT_142c4bb83;
extern "C" int (*DAT_142c18038)(const char*, const char*);

struct ButtonInfo_140b7c060
{
    const char* name;                      
    uint64_t unk08;                        
    uint64_t unk10;                        
    uint32_t unk18;                        
    uint8_t unk1c;                         
};

struct ButtonArray_140b7c060
{
    uint32_t flags;                        
    uint32_t unk04;                        
    union
    {
        ButtonInfo_140b7c060* heapItems;            
        ButtonInfo_140b7c060 inlineItems[4];        
    };                                     
    uint32_t count;                        

    __forceinline const ButtonInfo_140b7c060* data_140b7c060() const
    {
        if (flags & 0x80000000u)
            return inlineItems;
        return heapItems;
    }
};

bool FUN_140b7c060(const ButtonArray_140b7c060* lhs, const ButtonArray_140b7c060* rhs)
{
    uint32_t rightCount = rhs->count;
    bool equal = lhs->count == rightCount;
    uint32_t index = 0;

    while (equal && index < lhs->count)
    {
        const ButtonInfo_140b7c060* rhsData = rhs->data_140b7c060();
        const ButtonInfo_140b7c060* lhsData = lhs->data_140b7c060();
        const ButtonInfo_140b7c060* rhsItem = rhsData + index;
        const ButtonInfo_140b7c060* lhsItem = lhsData + index;

        if (lhsItem->unk18 == rhsItem->unk18)
        {
            const char* rhsText = rhsItem->name ? rhsItem->name : "";
            const char* lhsText = lhsItem->name ? lhsItem->name : "";

            if (rhsText)
            {
                if ((*DAT_142c18038)(lhsText, rhsText) != 0)
                    goto mismatch_140b7c060;
            }
            else
            {
                if (lhsItem->name != 0)
                    goto mismatch_140b7c060;
            }

            if (lhsItem->unk1c == rhsItem->unk1c && lhsItem->unk10 == rhsItem->unk10)
            {
                equal = true;
                goto next_140b7c060;
            }
        }

    mismatch_140b7c060:
        equal = false;

    next_140b7c060:
        ++index;
    }

    return equal;
}
}   // namespace f4m_140b7c060

// @f4 0x140b7c270
namespace f4m_140b7c270 {
// src: PC_PDB_2019 0x140b7c270

// A reference-counted object; the last release deletes it.
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

class DynamicMemoryManagementPol {
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    bool Set(const CharT* apString, unsigned __int64 auiLength);
    const CharT* c_str() const { return pString ? pString : ""; }
    BSStringT& operator=(const BSStringT& arString) {
        Set(arString.c_str(), 0);
        return *this;
    }

    CharT* pString;
    unsigned short usLength;
    unsigned short usMaxLength;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arPointer) {
        if (arPointer.pObject != pObject) {
            T* pOld = pObject;
            T* pNew = arPointer.pObject;
            if (pNew) _InterlockedIncrement((long*)&pNew->m_uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement((long*)&pOld->m_uiRefCount)) delete pOld;
        }
        return *this;
    }

    T* pObject;
};

namespace MultiActivateManager {
    struct ButtonInfo {
        BSStringT<char, -1, DynamicMemoryManagementPol> sText;
        NiPointer<NiRefObject> spObject;
        unsigned int uiIndex;
        bool bEnabled;
    };
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? (void*)LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? (const void*)LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

template <class T, class Allocator>
template <class T2, class A2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, A2>& arDestArray) const {
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (const T& arItem : *this)
            arDestArray[i++] = arItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<A2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T& arItem : *this) {
                if (i < uiDestSize)
                    arDestArray[i++] = arItem;
                else
                    arDestArray.Add(arItem);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >::CopyTo<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >(BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >& arDestArray) const;
}   // namespace f4m_140b7c270

// @f4 0x140b7c480
namespace f4m_140b7c480 {
struct Manager140b7c480 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140b7c480 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140b7c480* DAT_145a66100;
extern Source140b7c480* DAT_1458cec18;
extern char DAT_145a661f0[];
Manager140b7c480* FUN_140ab3440(void* storage, void* source);
void FUN_140b7d740(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140b7c480(void* item)
{
    Manager140b7c480* manager = DAT_145a66100;
    if (manager == NULL)
    {
        manager = FUN_140ab3440(DAT_145a661f0, DAT_1458cec18->data);
        DAT_145a66100 = manager;
    }
    FUN_140b7d740(manager->items, item);
}
}   // namespace f4m_140b7c480

// @f4 0x140b7c5b0
namespace f4m_140b7c5b0 {
void FUN_141b10d00(void*);

void* FUN_140b7c5b0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140b7c5b0

// @f4 0x140b7c5e0
namespace f4m_140b7c5e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b7c5e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b7c5e0

// @f4 0x140b7c710
namespace f4m_140b7c710 {
void FUN_141b10d00(void*);

void* FUN_140b7c710(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140b7c710

// @f4 0x140b7c780
namespace f4m_140b7c780 {
// The event type the source holds.  src: RTTI
class CompanionMenuEnabled {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* DAT_145a66378;
extern char DAT_145a666c0;
extern HubKey* DAT_1458cec18;
EventHub* FUN_140ac30c0(void* storage, void* key);
void FUN_140b7dbc0(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void FUN_140a00c10(BSTValueEventSource<CompanionMenuEnabled>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CompanionMenuEnabled>::BSTValueEventSource(const CompanionMenuEnabled& initial)
    : current(initial)
{
    if (!DAT_145a66378)
        DAT_145a66378 = FUN_140ac30c0(&DAT_145a666c0, DAT_1458cec18->key);
    FUN_140b7dbc0(DAT_145a66378->dispatcher, this);
    FUN_140a00c10(this);
}
}   // namespace f4m_140b7c780

// @f4 0x140b7c800
namespace f4m_140b7c800 {
// src: PC_PDB_2019 0x140b7c800
// BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource (Game/Interface/Menus/MultiActivateMenu.cpp):
// starts with no value, listens for value requests on the global event source of
// BSTValueRequestEvent<MultiActivateUseRolloverEvent> (created on first use) and broadcasts its (empty) value.

enum MultiActivateRolloverMode
{
};

// src: PC_PDB_2019 (MultiActivateUseRolloverEvent)
class MultiActivateUseRolloverEvent
{
};

// src: PC_PDB_2019 (BSTValueRequestEvent<T>)
template <class T>
class BSTValueRequestEvent
{
};

// src: PC_PDB_2019 (BSTEventSink<T>, reduced)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink) throw();
};

// src: PC_PDB_2019 (BSTOptional<T>)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}

    T Value;          // 00
    bool bHasValue;   // 04
};

// src: PC_PDB_2019 (BSTGlobalEvent, reduced)
class BSTGlobalEvent
{
public:
    struct EventSourceList
    {
        void* pData;
    };

    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSources) throw();

        static EventSource* GetSingleton();

        char unk00[0x10];
        BSTEventSource<T> Source;   // 10
    };

    char unk00[0x10];
    EventSourceList EventSources;   // 10
};

extern BSTGlobalEvent* DAT_1458cec18;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* DAT_145a66108;   // its pinstanceS
extern char DAT_145a66260[];   // its cBuffer (the singleton lives in this static buffer)

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >*
BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::GetSingleton()
{
    if (!DAT_145a66108) {
        DAT_145a66108 = new (DAT_145a66260) EventSource(&DAT_1458cec18->EventSources);
    }
    return DAT_145a66108;
}

// BSSpinLock as the game constructs it (its inline constructor clears both fields; include/BSSpinLock.h has no
// constructor, so it is supplied here by a derived type with the same layout).
struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    BSTValueEventSource();

    void BroadcastEvent() throw();

    BSTOptional<MultiActivateRolloverMode> OptionalValue;   // 08
    ConstructedSpinLock DataLock;                           // 10
};

template <class T>
BSTValueEventSource<T>::BSTValueEventSource()
{
    BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >::GetSingleton()->Source.RegisterSink(this);
    BroadcastEvent();
}

template BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource();
}   // namespace f4m_140b7c800

// @f4 0x140b7c870
namespace f4m_140b7c870 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b7d670(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MultiActivateMenu creator with the UI, creating the UI on first use.  src: STRING "MultiActivateMenu"
Registration* FUN_140b7c870(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "MultiActivateMenu", FUN_140b7d670, argument);
    return registration;
}
}   // namespace f4m_140b7c870

// @f4 0x140b7c8d0
namespace f4m_140b7c8d0 {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x24];
	Member38 k38;
	volatile unsigned int u40;
};
extern void* DAT_142d21120[];
void FUN_141b10d00(void* apThis);

Object* FUN_140b7c8d0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d21120;
	apThis->u10 = 0x80000000;
	FUN_141b10d00(&apThis->k38);
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_140b7c8d0

// @f4 0x140b7c9e0
namespace f4m_140b7c9e0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140b7c9e0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140b7c9e0

// @f4 0x140b7ca20
namespace f4m_140b7ca20 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefCountedItem_140b7ca20 {
    virtual ~RefCountedItem_140b7ca20();

    long refCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray_140b7ca20 {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_140b7ca20(RefCountedItemArray_140b7ca20* array)
{
    RefCountedItem_140b7ca20** items = static_cast<RefCountedItem_140b7ca20**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefCountedItem_140b7ca20* item = *items;
                if (item && _InterlockedDecrement(&item->refCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_140b7ca20

// @f4 0x140b7cb60
namespace f4m_140b7cb60 {
// FUN_140b7cb60: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140b7cb60 {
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

struct SmallArray_140b7cb60 {
    void FUN_140b7cb60();

    SmallArrayAllocator_140b7cb60 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_140b7cb60::FUN_140b7cb60()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140b7cb60

// @f4 0x140b7cbb0
namespace f4m_140b7cbb0 {
extern "C" void* DAT_142d210e0[];
extern "C" void* DAT_142d210c8[];
extern "C" uint8_t* DAT_145a66378;
extern "C" void FUN_140b7e0d0(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140a00c10(void* self);

struct AutoSpinLock_140b7cbb0 {
    BSSpinLock* lock;
    AutoSpinLock_140b7cbb0(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140b7cbb0() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140b7cbb0 {
    uint8_t val;
    ~FlagWrap_140b7cbb0() {
        if (val) val = 0;
    }
};

struct EventSink_140b7cbb0 {
    void* vtbl;
    ~EventSink_140b7cbb0() {
        vtbl = DAT_142d210c8;
    }
};

struct EventSource_140b7cbb0 : EventSink_140b7cbb0 {
    uint8_t pad08[0x1];
    FlagWrap_140b7cbb0 flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource_140b7cbb0();
};

// Unregisters and clears the VCompanionMenuEnabled value event source under spin-lock.
// src: reasoned name
EventSource_140b7cbb0::~EventSource_140b7cbb0()
{
    vtbl = DAT_142d210e0;
    if (DAT_145a66378) {
        FUN_140b7e0d0(DAT_145a66378 + 0x10, this);
    }
    {
        AutoSpinLock_140b7cbb0 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140a00c10(this);
    }
}
}   // namespace f4m_140b7cbb0

// @f4 0x140b7cc40
namespace f4m_140b7cc40 {
extern "C" void* DAT_142d20f58[];
extern "C" void* DAT_142d20f40[];
extern "C" uint8_t* DAT_145a66108;
extern "C" void FUN_140b7e270(void* mgr, void* sink);
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
extern "C" void FUN_140b7d3e0(void* self);

struct AutoSpinLock_140b7cc40 {
    BSSpinLock* lock;
    AutoSpinLock_140b7cc40(BSSpinLock* l) : lock(l) {
        FUN_1400244d0(l, 0);
    }
    ~AutoSpinLock_140b7cc40() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap_140b7cc40 {
    uint8_t val;
    ~FlagWrap_140b7cc40() {
        if (val) val = 0;
    }
};

struct EventSink_140b7cc40 {
    void* vtbl;
    ~EventSink_140b7cc40() {
        vtbl = DAT_142d20f40;
    }
};

struct EventSource_140b7cc40 : EventSink_140b7cc40 {
    uint8_t pad08[0x4];
    FlagWrap_140b7cc40 flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource_140b7cc40();
};

// Unregisters and clears the VMultiActivateUseRolloverEvent value event source under spin-lock.
// src: reasoned name
EventSource_140b7cc40::~EventSource_140b7cc40()
{
    vtbl = DAT_142d20f58;
    if (DAT_145a66108) {
        FUN_140b7e270(DAT_145a66108 + 0x10, this);
    }
    {
        AutoSpinLock_140b7cc40 guard(&lock);
        if (flag28.val) flag28.val = 0;
        FUN_140b7d3e0(this);
    }
}
}   // namespace f4m_140b7cc40

// @f4 0x140b7cd30
namespace f4m_140b7cd30 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142d210f8[];
void FUN_140b7cbb0(void* apThis);
extern void* DAT_142d20fa0[];

void FUN_140b7cd30(Object* apThis)
{
	apThis->pVtable = DAT_142d210f8;
	FUN_140b7cbb0(&apThis->k18);
	apThis->pVtable = DAT_142d20fa0;
}
}   // namespace f4m_140b7cd30

// @f4 0x140b7cea0
namespace f4m_140b7cea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct PickRefUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPickRefUpdateEvent@@@@)
template <>
class BSTEventSink<PickRefUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PickRefUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PickRefUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PickRefUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cea0

// @f4 0x140b7cef0
namespace f4m_140b7cef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CompanionMenuEnabled;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VCompanionMenuEnabled@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cef0

// @f4 0x140b7cf40
namespace f4m_140b7cf40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MultiActivateUseRolloverEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VMultiActivateUseRolloverEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b7cf40

// @f4 0x140b7cf90
namespace f4m_140b7cf90 {
// IMultiActivateUser: vtable at offset 0, refCount at offset 8 // src: PDB 1.10.155
struct IMultiActivateUser {
    volatile long refCount; // BSIntrusiveRefCounted::refCount at offset 8 // src: PDB 1.10.155

    virtual void dtr_IMultiActivateUser(int a1) {} // scalar deleting destructor at vtable slot 0 // src: PDB 1.10.155
};

struct BSTSmartPointer_IntrusiveRefCount { // src: PDB 1.10.155
    IMultiActivateUser* pPtr;
};

void __fastcall FUN_141b0f450(char* a1, unsigned int* a2); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(void* a1, void* a2, int a3); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int DAT_1438cce00; // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

// BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor' // src: PDB 1.10.155
BSTSmartPointer_IntrusiveRefCount* __fastcall FUN_140b7cf90(
    BSTSmartPointer_IntrusiveRefCount* thisPtr, int a2)
{
    IMultiActivateUser* pPtr = thisPtr->pPtr;
    if (pPtr != nullptr) {
        long remaining = _InterlockedDecrement(&pPtr->refCount);
        if (remaining == 0) {
            pPtr->dtr_IMultiActivateUser(1);
        }
    }
    if (a2 & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450((char*)DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_140b7cf90
