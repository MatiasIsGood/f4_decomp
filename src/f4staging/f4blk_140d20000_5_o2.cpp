// src/f4staging/f4blk_140d20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140d25030
namespace f4m_140d25030 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d25030(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d25030

// @f4 0x140d250c0
namespace f4m_140d250c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d250c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d250c0

// @f4 0x140d25110
namespace f4m_140d25110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d25110(ManagedObject* const& object)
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
}   // namespace f4m_140d25110

// @f4 0x140d25190
namespace f4m_140d25190 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d25190(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d25190

// @f4 0x140d251b0
namespace f4m_140d251b0 {
struct Registry;
struct EntryHandle;

extern Registry* DAT_1438ccfd8;

bool FUN_140004050(Registry* registry, EntryHandle* entry);

// Passes the entry to the global registry and always reports success.
bool FUN_140d251b0(EntryHandle* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140d251b0

// @f4 0x140d25240
namespace f4m_140d25240 {
void FUN_140d2d2d0(char*, char*);
void FUN_140d338a0(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d25240(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x56;
        FUN_140d338a0((arg2 + 0x80), arg1);
        DAT_146a8c9c0 = value3;
        return;
    }
    FUN_140d2d2d0(arg2, arg1);
}
}   // namespace f4m_140d25240

// @f4 0x140d252d0
namespace f4m_140d252d0 {
void FUN_140d2d4b0(char*, char*);
void FUN_140d33950(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d252d0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x56;
        FUN_140d33950((arg2 + 0x80), arg1);
        DAT_146a8c9c0 = value3;
        return;
    }
    FUN_140d2d4b0(arg2, arg1);
}
}   // namespace f4m_140d252d0

// @f4 0x140d25360
namespace f4m_140d25360 {
void FUN_140d2d430(char*, char*);
void FUN_140d33a00(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d25360(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x46;
        FUN_140d33a00((arg2 + 0x80), arg1);
        DAT_146a8c9c0 = value3;
        return;
    }
    FUN_140d2d430(arg2, arg1);
}
}   // namespace f4m_140d25360

// @f4 0x140d253f0
namespace f4m_140d253f0 {
void FUN_140d2d5a0(char*, char*);
void FUN_140d33b70(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d253f0(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x56;
        FUN_140d33b70((arg2 + 0xF00), arg1);
        DAT_146a8c9c0 = value3;
        return;
    }
    FUN_140d2d5a0(arg2, arg1);
}
}   // namespace f4m_140d253f0

// @f4 0x140d25520
namespace f4m_140d25520 {
void FUN_140d2d340(char*, char*);
void FUN_140d33cb0(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d25520(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg0))[0](arg0);
    if (result2 != 0) {
        uint32_t value3 = DAT_146a8c9c0;
        DAT_146a8c9c0 = 0x56;
        FUN_140d33cb0((arg2 + 0x80), arg1);
        DAT_146a8c9c0 = value3;
        return;
    }
    FUN_140d2d340(arg2, arg1);
}
}   // namespace f4m_140d25520

// @f4 0x140d25650
namespace f4m_140d25650 {
// The per-thread flag this routine briefly raises (TLS offset 0x9C0).  src: reasoned name
extern "C" __declspec(thread) uint32_t g_146a8c9c0;

extern "C" void FUN_140d33ec0(void* pSlot, void* pValue);
extern "C" void FUN_140d2d630(void* pTarget, void* pValue);

// The object whose virtual check gates the dispatch.  src: reasoned name
class CheckedObject
{
public:
    virtual bool Check();  // 0x00
};

// The dispatch target: the payload slot sits at +0x880.  src: reasoned name
struct DispatchTarget
{
    uint8_t m_uiUnk000[0x880];
    uint8_t m_uiSlot880[0x10];
};

// Checks the object; when it passes, hands the value to the target's slot with the
// per-thread flag raised, otherwise hands it over through the fallback routine.
// src: reasoned name
void DispatchValue(CheckedObject* pChecked, void* pValue, DispatchTarget* pTarget)
{
    if (pChecked->Check())
    {
        uint32_t uiSaved = g_146a8c9c0;
        g_146a8c9c0 = 0x56;
        FUN_140d33ec0(&pTarget->m_uiSlot880, pValue);
        g_146a8c9c0 = uiSaved;
        return;
    }

    FUN_140d2d630(pTarget, pValue);
}
}   // namespace f4m_140d25650

// @f4 0x140d25850
namespace f4m_140d25850 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140d25850(char* arg0, char* arg1)
{
    for (;;) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[1](arg1);
        if (result2 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace f4m_140d25850

// @f4 0x140d25880
namespace f4m_140d25880 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140d25880(void* const& item, uint32_t start) const;
};

// Returns the index of the first slot at or after start that holds item, or -1.
uint32_t PointerArray::FUN_140d25880(void* const& item, uint32_t start) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = start; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void* const*>(data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140d25880

// @f4 0x140d258d0
namespace f4m_140d258d0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140d258d0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140d258d0

// @f4 0x140d25920
namespace f4m_140d25920 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTEventSink<DeferredDeleter::QueueStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkDeferredDeleter_QueueStatusEvent* a, const BSTEventSinkDeferredDeleter_QueueStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key, BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d25920

// @f4 0x140d25980
namespace f4m_140d25980 {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& array, BSTEventSinkDeferredDeleter_QueueStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140d25980

// @f4 0x140d259e0
namespace f4m_140d259e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d259e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d259e0

// @f4 0x140d25a00
namespace f4m_140d25a00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140d25a00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140d25a00

// @f4 0x140d25a60
namespace f4m_140d25a60 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140D25A60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D25A60();
};

// Starts unlocked with empty lists.
LockedLists140D25A60::LockedLists140D25A60() : flag(false)
{
}
}   // namespace f4m_140d25a60
