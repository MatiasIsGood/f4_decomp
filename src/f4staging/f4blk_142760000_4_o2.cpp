// src/f4staging/f4blk_142760000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include "BSSpinLock.h"

// @f4 0x142764080
namespace f4m_142764080 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);

namespace BSScript { class Stack; }
extern void FUN_142703a20(BSScript::Stack*);

namespace BSScript {
    class Stack {
    public:
        long refCount;

    };
    namespace Internal {
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();
            long refCount;
        };
        struct SuspendedStack {
            Stack* pStack;
            IFuncCallQuery* pFuncCallQuery;
            ~SuspendedStack() {
                IFuncCallQuery* query = pFuncCallQuery;
                if (query && !_InterlockedDecrement(&query->refCount))
                    delete query;
                Stack* stack = pStack;
                if (stack && !_InterlockedDecrement(&stack->refCount))
                {
                    FUN_142703a20(stack);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(stack, false);
                }
            }
        };
    }
}
template<class T, class Allocator> class BSTArray;
template<> class BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x142764080
void BSTArray<BSScript::Internal::SuspendedStack, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSScript::Internal::SuspendedStack* item = static_cast<BSScript::Internal::SuspendedStack*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SuspendedStack();
}
}   // namespace f4m_142764080

// @f4 0x142764120
namespace f4m_142764120 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object_142764120 {
    long refCount;
};

void FUN_142718050(Unknown1401e7e60Object_142764120* object);

// A buffer of references to Unknown1401e7e60Object_142764120.
struct Unknown1401ed170Buffer_142764120 {
    Unknown1401e7e60Object_142764120** entries;
};

void FUN_142764120(Unknown1401ed170Buffer_142764120* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object_142764120** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object_142764120* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_142718050(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_142764120

// @f4 0x1427641a0
namespace f4m_1427641a0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_1427641a0
{
    NiRefObject** data;  // 00
};

void FUN_1427641a0(RefObjectPtrArray_1427641a0* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1427641a0

// @f4 0x1427641f0
namespace f4m_1427641f0 {
void FUN_1427696e0(void* object);

struct PointerArrayOwner_1427641f0
{
    void** items;
};

void FUN_1427641f0(PointerArrayOwner_1427641f0* owner, uint32_t index, uint32_t count)
{
    void** item = &owner->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1427696e0(*item);
        ++item;
    }
}
}   // namespace f4m_1427641f0

// @f4 0x142764230
namespace f4m_142764230 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// A reference-counted object whose class is not identified yet; the count is its first field.
struct Unknown1401e7e60Object_142764230 {
    long refCount;
};

void FUN_14271b7e0(Unknown1401e7e60Object_142764230* object);

// A buffer of references to Unknown1401e7e60Object_142764230.
struct Unknown1401ed170Buffer_142764230 {
    Unknown1401e7e60Object_142764230** entries;
};

void FUN_142764230(Unknown1401ed170Buffer_142764230* buffer, uint32_t index, uint32_t count)
{
    Unknown1401e7e60Object_142764230** entry = buffer->entries + index;
    for (uint32_t i = 0; i < count; ++i, ++entry) {
        Unknown1401e7e60Object_142764230* object = *entry;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            FUN_14271b7e0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }
}
}   // namespace f4m_142764230

// @f4 0x1427642b0
namespace f4m_1427642b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();

namespace BSScript {
class Variable;
}
extern void FUN_1426f0960(BSScript::Variable*) throw();

namespace BSScript {
class Variable {
    size_t type;
    size_t value;
public:
    ~Variable() throw() { FUN_1426f0960(this); }
};
namespace Internal {
class VirtualMachine {
public:
    struct PendingLatentReturn {
        unsigned stackID;
        Variable returnValue;

        static void operator delete(void* ptr) throw() {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    };
};
}
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned, unsigned);
};
typedef std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn> ReturnPtr;
template<>
// src: PC_PDB_2019 0x1427642b0
void BSTArray<ReturnPtr,BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    ReturnPtr* next = static_cast<ReturnPtr*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~ReturnPtr();
}
}   // namespace f4m_1427642b0

// @f4 0x1427643e0
namespace f4m_1427643e0 {
namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage;
        struct IFuncCallQuery;
    }
    struct Stack;
}

struct RefCountedObject
{
    virtual void Destroy(int);
    int refCount;
};

struct BSTSmartPointerStack
{
    BSScript::Stack* ptr;
};

struct BSTSmartPointerFuncQuery
{
    BSScript::Internal::IFuncCallQuery* ptr;
};

namespace BSScript
{
    namespace Internal
    {
        struct FunctionMessage
        {
            int eType;
            uint8_t pad04[4];
            BSTSmartPointerStack pStack;
            BSTSmartPointerFuncQuery pFuncQuery;
        };
    }
}

struct BSTFreeListElemFunctionMessage
{
    BSScript::Internal::FunctionMessage value;
    BSTFreeListElemFunctionMessage* next;
};

struct BSTCommonLLMessageQueueFunctionMessage
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool DoTryPop(BSScript::Internal::FunctionMessage& aMessage);
    uint8_t pad08[8];
    void* pFreeList;
    BSTFreeListElemFunctionMessage* pHead;
    BSTFreeListElemFunctionMessage** ppTail;
};

void FUN_14275c820(BSScript::Internal::FunctionMessage* message);
void FUN_14275d2c0(BSTSmartPointerStack* dst, BSTSmartPointerStack* src);

// src: PC_PDB_2019 0x1427643e0
bool BSTCommonLLMessageQueueFunctionMessage::DoTryPop(BSScript::Internal::FunctionMessage& aMessage)
{
    BSTFreeListElemFunctionMessage* elem = this->pHead;
    if (elem != 0)
    {
        int result = 1;
        aMessage.eType = elem->value.eType;
        FUN_14275d2c0((BSTSmartPointerStack*)((uint8_t*)&aMessage + 8), (BSTSmartPointerStack*)((uint8_t*)&elem->value + 8));

        RefCountedObject* newRef = (RefCountedObject*)elem->value.pFuncQuery.ptr;
        RefCountedObject* oldRef = (RefCountedObject*)aMessage.pFuncQuery.ptr;
        if (newRef != oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->refCount);
            }
            aMessage.pFuncQuery.ptr = (BSScript::Internal::IFuncCallQuery*)newRef;
            if (oldRef != 0)
            {
                if (_InterlockedDecrement((long*)&oldRef->refCount) == 0)
                {
                    oldRef->Destroy(result);
                }
            }
        }

        RefCountedObject* freeList = (RefCountedObject*)this->pFreeList;
        this->pHead = elem->next;
        FUN_14275c820(&elem->value);

        long expected = 0;
        while (_InterlockedCompareExchange((long*)&freeList->refCount, result, expected) != expected)
        {
        }
        _mm_mfence();

        elem->next = *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10);
        *(BSTFreeListElemFunctionMessage**)((uint8_t*)freeList + 0x10) = elem;
        _mm_mfence();

        long zero = 0;
        _InterlockedCompareExchange((long*)&freeList->refCount, zero, result);
        return (result & 0xff) != 0;
    }
    return false;
}
}   // namespace f4m_1427643e0

// @f4 0x1427644b0
namespace f4m_1427644b0 {
// Always false (a trivial override).
bool FUN_1427644b0()
{
    return false;
}
}   // namespace f4m_1427644b0

// @f4 0x1427644c0
namespace f4m_1427644c0 {
struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
    // src: RTTI (intrusive count at +0x00, no vtable)
    class Stack {
    public:
        long uiRefCount;
    };

    namespace Internal {
        // src: PC_PDB_2019 (class name; intrusive count at +0x08)
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();

            long uiRefCount;
        };
    }

}

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr) {
            _InterlockedIncrement(&pPtr->uiRefCount);
        }
    }
    ~BSTSmartPointer();

    T* pPtr;
};

namespace BSScript {
    namespace Internal {
        // src: PC_PDB_2019 (class name; members reasoned from the copy)
        struct FunctionMessage {
            unsigned int eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };
    }
}

// src: PC_PDB_2019 (class names)
template <class T>
struct BSTFreeListElem {
    T elem;
    BSTFreeListElem* next;
};

template <class T>
class BSTFreeList {
public:
    template <class U>
    bool Allocate(BSTFreeListElem<T>*& arElement, U aValue);
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue {
public:
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage);
    virtual bool DoTryPop(T& aMessage);

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual bool DoTryPush(const T& aMessage);

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

typedef BSScript::Internal::FunctionMessage FunctionMessage;

// src: PC_PDB_2019 0x1427644c0
template <>
bool BSTCommonLLMessageQueue<FunctionMessage>::DoTryPush(const FunctionMessage& aMessage)
{
    BSTFreeListElem<FunctionMessage>* element = nullptr;
    bool pushed = false;
    if (pFreeList && pFreeList->Allocate(element, aMessage)) {
        if (!pHead) {
            ppTail = &pHead;
        }
        BSTFreeListElem<FunctionMessage>* added = element;
        *ppTail = added;
        pushed = true;
        BSTFreeListElem<FunctionMessage>** next = &added->next;
        *next = nullptr;
        ppTail = next;
    }
    return pushed;
}
}   // namespace f4m_1427644c0

// @f4 0x142764560
namespace f4m_142764560 {
// Always false (a trivial override).
bool FUN_142764560()
{
    return false;
}
}   // namespace f4m_142764560

// @f4 0x142764570
namespace f4m_142764570 {
struct Holder
{
    void* unk00;
};

Holder* FUN_142764570(Holder* self)
{
    return self;
}
}   // namespace f4m_142764570

// @f4 0x142764580
namespace f4m_142764580 {
void** FUN_142764580(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_142764580

// @f4 0x1427645b0
namespace f4m_1427645b0 {
void** FUN_1427645b0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_1427645b0

// @f4 0x1427645e0
namespace f4m_1427645e0 {
struct Entry_1427645e0 {
    char data[0x20];
};
struct Range_1427645e0 {
    Entry_1427645e0* first;
    Entry_1427645e0* last;
};
struct Object_1427645e0 {
    char pad00[0xc];
    uint32_t count;             // 0C
    char pad10[0x18];
    Entry_1427645e0* entries;   // 28
};

// The empty range at the end of the entries (both null when there are none).
Range_1427645e0* FUN_1427645e0(Object_1427645e0* object, Range_1427645e0* range)
{
    Entry_1427645e0* entries = object->entries;
    if (entries) {
        Entry_1427645e0* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace f4m_1427645e0

// @f4 0x142764610
namespace f4m_142764610 {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary300_142764610(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x300) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace f4m_142764610

// @f4 0x142764650
namespace f4m_142764650 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_142764650(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_142764650

// @f4 0x142764680
namespace f4m_142764680 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_142764680(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_142764680

// @f4 0x1427646b0
namespace f4m_1427646b0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_1427646b0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1427646b0

// @f4 0x1427646e0
namespace f4m_1427646e0 {
struct Iter_1427646e0 {
    void* cur;
    void* last;
    Iter_1427646e0(void* a, void* b) : cur(a), last(b) {}
    Iter_1427646e0(const Iter_1427646e0& o) : cur(o.cur), last(o.last) {}
};

struct Table_1427646e0 {
    uint32_t pad0;
    uint32_t count;
    char pad1[0x18];
    char* entries;

    Iter_1427646e0 FUN_1427646e0();
};

Iter_1427646e0 Table_1427646e0::FUN_1427646e0() {
        if (entries) {
            char* e = entries + ((uint64_t)count << 4);
            return Iter_1427646e0(e, e);
        }
        return Iter_1427646e0(0, 0);
    }
}   // namespace f4m_1427646e0

// @f4 0x142764710
namespace f4m_142764710 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_142764710(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_142764710

// @f4 0x142764740
namespace f4m_142764740 {
// One 0x18-byte entry.
struct Entry_142764740
{
    uint64_t unk00[3];
};

// An iterator: the current entry and the end.
struct Iterator_142764740
{
    Iterator_142764740(Entry_142764740* entry, Entry_142764740* last) : entry(entry), last(last) {}

    Entry_142764740* entry; // 0x00
    Entry_142764740* last;  // 0x08
};

// src: modding community (BSTScatterTable)
struct ScatterTable_142764740
{
    Iterator_142764740 FUN_142764740();

    uint32_t         unk00;
    uint32_t         capacity; // 0x04
    uint8_t          unk08[0x18];
    Entry_142764740* entries;  // 0x20
};

// end(): an iterator past the last entry.
Iterator_142764740 ScatterTable_142764740::FUN_142764740()
{
    if (entries)
    {
        Entry_142764740* last = entries + capacity;
        return Iterator_142764740(last, last);
    }
    return Iterator_142764740(NULL, NULL);
}
}   // namespace f4m_142764740

// @f4 0x142764770
namespace f4m_142764770 {
// A 32-byte element stored in the container's array.
struct RangeEntry {
    uint64_t slots[4];
};

// The two-pointer result written by FUN_142764770.
struct EntryPointerPair {
    RangeEntry* first;
    RangeEntry* second;
};

// The object whose array is inspected.  The element count and the element data
// pointer are at offsets 0x4 and 0x20 respectively.
struct EntryContainer {
    uint32_t reserved0;
    uint32_t count;
    uint8_t reserved1[0x18];
    RangeEntry* data;
};

// FUN_142764770: writes the one-past-the-end pointer of the container's array
// into both slots of the result, or a null pointer when the array is empty.
EntryPointerPair* FUN_142764770(EntryContainer* owner, EntryPointerPair* result) {
    RangeEntry* data = owner->data;
    RangeEntry* end = data ? data + owner->count : nullptr;
    result->first = end;
    result->second = end;
    return result;
}
}   // namespace f4m_142764770

// @f4 0x1427647a0
namespace f4m_1427647a0 {
struct Entry_1427647a0 {
    char data[0x20];
};
struct Range_1427647a0 {
    Entry_1427647a0* first;
    Entry_1427647a0* last;
};
struct Object_1427647a0 {
    char pad00[4];
    uint32_t count;             // 04
    char pad08[0x18];
    Entry_1427647a0* entries;   // 20
};

// The empty range at the end of the entries (both null when there are none).
Range_1427647a0* FUN_1427647a0(Object_1427647a0* object, Range_1427647a0* range)
{
    Entry_1427647a0* entries = object->entries;
    if (entries) {
        Entry_1427647a0* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace f4m_1427647a0

// @f4 0x1427647d0
namespace f4m_1427647d0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_1427647d0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_1427647d0

// @f4 0x142764800
namespace f4m_142764800 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_142764800(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_142764800

// @f4 0x142764830
namespace f4m_142764830 {
void FUN_142764850(void*, void*);

void* FUN_142764830(void* apArg1, void* apArg2)
{
    FUN_142764850(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_142764830

// @f4 0x142764850
namespace f4m_142764850 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10830(uint32_t* outHash, uint64_t data, uint32_t seed);

// Scatter-table entry: key, 16 bytes of payload, chain link. src: PDB 1.10.155
struct ScatterEntry
{
    uint64_t key;                // +0x00
    char value[0x10];            // +0x08
    ScatterEntry* pNext;         // +0x18, null when the slot is empty
};

struct ScatterIterator
{
    ScatterIterator() : pCurr(nullptr), pEnd(nullptr) {}
    ScatterIterator(ScatterEntry* curr, ScatterEntry* end) : pCurr(curr), pEnd(end) {}
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

// Scatter-table header/kernel layout. src: PDB 1.10.155
struct ScatterTable
{
    uint32_t pad00;              // +0x00
    uint32_t uiSize;             // +0x04
    char pad08[0x8];             // +0x08
    ScatterEntry* pTerminator;   // +0x10
    char pad18[0x8];             // +0x18
    ScatterEntry* pTable;        // +0x20

    ScatterEntry* FindEntry(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const;

    // BSTScatterTableBase<...>::FindImpl  // src: PC_PDB_2019 0x142764850
    ScatterIterator FUN_142764850(const uint64_t& aKey);
};

ScatterEntry* ScatterTable::FindEntry(ScatterEntry* entries, uint32_t hash, const uint64_t& key) const
{
    if (entries == nullptr)
        return nullptr;
    ScatterEntry* entry = &entries[hash & (uiSize - 1)];
    if (entry == nullptr || entry->pNext == nullptr)
        return nullptr;
    do
    {
        if (entry->key == key)
            return entry;
        entry = entry->pNext;
    } while (entry != nullptr && entry != pTerminator);
    return nullptr;
}

ScatterIterator ScatterTable::FUN_142764850(const uint64_t& aKey)
{
    ScatterIterator iter;
    if (pTable != nullptr)
    {
        iter.pEnd = pTable + uiSize;
        uint32_t hash;
        FUN_141b10830(&hash, aKey, 0);
        iter.pCurr = FindEntry(pTable, hash, aKey);
        if (iter.pCurr == nullptr)
            iter.pCurr = iter.pEnd;
    }
    return ScatterIterator(iter.pCurr, iter.pEnd);
}
}   // namespace f4m_142764850

// @f4 0x142764960
namespace f4m_142764960 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_142752690(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_142752690(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_142764960(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142764960

// @f4 0x1427649d0
namespace f4m_1427649d0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_142752880(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_142752880(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1427649d0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1427649d0

// @f4 0x142764a30
namespace f4m_142764a30 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_1426f0fb0(void* self, void* ptr);

extern "C" void FUN_142764a30(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_1426f0fb0(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_142764a30

// @f4 0x142764a70
namespace f4m_142764a70 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1427524b0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1427524b0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_142764a70(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_142764a70

// @f4 0x142764b40
namespace f4m_142764b40 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764b40(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764b40(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764b40

// @f4 0x142764ba0
namespace f4m_142764ba0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764ba0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764ba0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764ba0

// @f4 0x142764c00
namespace f4m_142764c00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764c00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764c00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764c00

// @f4 0x142764c60
namespace f4m_142764c60 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764c60(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764c60(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764c60

// @f4 0x142764db0
namespace f4m_142764db0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764db0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764db0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764db0

// @f4 0x142764e10
namespace f4m_142764e10 {
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

struct ScatterTable64 {
    uint32_t unknown00;
    uint32_t capacity;
    uint64_t unknown08;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name (scatter-table lookup of a 64-bit key in the given bucket array)
ScatterTableEntry64* FUN_142764e10(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t& key)
{
    ScatterTableEntry64* result = nullptr;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_142764e10

// @f4 0x142764e70
namespace f4m_142764e70 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764e70(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764e70(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764e70

// @f4 0x142764ed0
namespace f4m_142764ed0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142764ed0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142764ed0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142764ed0

// @f4 0x142764f30
namespace f4m_142764f30 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_14275d2c0(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_142764f30(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_14275d2c0(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_142764f30

// @f4 0x142764ff0
namespace f4m_142764ff0 {
// FUN_142764ff0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_142764ff0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_142752690(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_142764ff0(void* const& a_key, void* a_value);
};

void Table_142764ff0::FUN_142764ff0(void* const& a_key, void* a_value)
{
	Table_142764ff0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_142752690(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_142764ff0
