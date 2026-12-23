// src/f4staging/f4blk_1426e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1426e62a0
namespace f4m_1426e62a0 {
int32_t FUN_1426e62d0(int32_t* total);

// Adds what FUN_1426e62d0 returns to the total and answers 1.
uint32_t FUN_1426e62a0(int32_t* total)
{
    *total += FUN_1426e62d0(total);
    return 1;
}
}   // namespace f4m_1426e62a0

// @f4 0x1426e65f0
namespace f4m_1426e65f0 {
struct Context_1426e65f0 {
    int32_t* total;  // 00
    int32_t* item;   // 08
};
int32_t FUN_1426e62d0(int32_t* item);

// Adds what FUN_1426e62d0 returns for the item to the total and answers 1.
uint32_t FUN_1426e65f0(Context_1426e65f0* context)
{
    int32_t* total = context->total;
    *total += FUN_1426e62d0(context->item);
    return 1;
}
}   // namespace f4m_1426e65f0

// @f4 0x1426e6620
namespace f4m_1426e6620 {
// A counted reference the accumulator reads through.  src: reasoned name
struct RefHolder
{
    void* m_pValue;  // +0x00
};

// Adds the referenced value's contribution to the accumulator.  src: reasoned name
extern "C" int FUN_1426e4a30(void* aValue);

// Accumulates one term and keeps going.  src: reasoned name
int FUN_1426e6620(int* aAccumulator, RefHolder* aHolder)
{
    *aAccumulator += FUN_1426e4a30(aHolder->m_pValue);
    return 1;
}
}   // namespace f4m_1426e6620

// @f4 0x1426e6650
namespace f4m_1426e6650 {
bool FUN_1426e5b90(void* first, void* second, void* third, void* fourth);

struct CheckState
{
    void* first;   // 00
    void* second;  // 08
    uint8_t active;   // 10

    int FUN_1426e6650(void* third, void* fourth);
};

// Stays active only while every check passes.
int CheckState::FUN_1426e6650(void* third, void* fourth)
{
    active = static_cast<uint8_t>((active && FUN_1426e5b90(first, second, third, fourth)) ? 1 : 0);
    return active != 0;
}
}   // namespace f4m_1426e6650

// @f4 0x1426e66a0
namespace f4m_1426e66a0 {
struct Pair_1426e66a0 {
    void* first;
    void* second;
};
void FUN_1426e4e10(void* first, void* second, void* value);

// Calls FUN_1426e4e10 with the pair and the value the second argument points to; answers 1.
uint32_t FUN_1426e66a0(Pair_1426e66a0* pair, void** value)
{
    FUN_1426e4e10(pair->first, pair->second, *value);
    return 1;
}
}   // namespace f4m_1426e66a0

// @f4 0x1426e66f0
namespace f4m_1426e66f0 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BSStorage;
class BSFixedString;

namespace BSScript
{
	struct IHandleReaderWriter;

	namespace BoundScript
	{
		class SimpleValue;
	}

	struct WritePropertyClosure;

	class ObjectBindPolicy
	{
	private:
		static bool WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& arHandleReaderWriter, const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		friend struct WritePropertyClosure;
	};

	// The functor ObjectBindPolicy hands to the property visitor when it saves an object's properties.
	struct WritePropertyClosure
	{
		BSContainer::ForEachResult FUN_1426e66f0(const BSFixedString& arName, const BoundScript::SimpleValue& arValue);

		unsigned char* pSuccess;
		BSStorage* pStorage;
		const IHandleReaderWriter* pHandleReaderWriter;
	};

	BSContainer::ForEachResult WritePropertyClosure::FUN_1426e66f0(const BSFixedString& arName, const BoundScript::SimpleValue& arValue)
	{
		const int written = (*pSuccess && ObjectBindPolicy::WritePropertyValue(*pStorage, *pHandleReaderWriter, arName, arValue)) ? 1 : 0;
		*pSuccess = static_cast<unsigned char>(written);
		// Keep visiting only while every property has been written.
		return *pSuccess != 0 ? BSContainer::kContinue : BSContainer::kStop;
	}
}
}   // namespace f4m_1426e66f0

// @f4 0x1426e6760
namespace f4m_1426e6760 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct RefCounted_1426e6760
{
    volatile long refCount;
};

// Intrusive smart pointer (refcount at +0).
struct RefPtr_1426e6760
{
    RefPtr_1426e6760(const RefPtr_1426e6760& other) throw()
    {
        ptr = other.ptr;
        if (other.ptr)
            _InterlockedIncrement(&other.ptr->refCount);
    }

    RefCounted_1426e6760* ptr;
};
struct SmallRefArray_1426e6760
{
    uint32_t count;
    union
    {
        RefCounted_1426e6760* single;
        RefPtr_1426e6760* data;
    };
};

void FUN_1426e6760(SmallRefArray_1426e6760* array, const RefPtr_1426e6760& value)
{
    if (array->count == 0)
    {
        new (&array->single) RefPtr_1426e6760(value);
        array->count = 1;
        return;
    }
    uint32_t count = array->count;
    uint32_t newCount = count + 1;
    array->count = newCount;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    size_t size = newCount * sizeof(RefPtr_1426e6760);
    RefPtr_1426e6760* newData = (RefPtr_1426e6760*)((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    if (count == 1)
    {
        memcpy_s(newData, size, &array->single, count * sizeof(RefPtr_1426e6760));
    }
    else
    {
        memcpy_s(newData, size, array->data, count * sizeof(RefPtr_1426e6760));
        void* old = array->data;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
    }
    new (&newData[count]) RefPtr_1426e6760(value);
    array->data = newData;
}
}   // namespace f4m_1426e6760

// @f4 0x1426e68d0
namespace f4m_1426e68d0 {
extern void* FUN_1426e9520(void* dst, const void* src);
extern void FUN_141324470(void* elem, unsigned int flags);

struct SmallSharedArray_1426e68d0 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline SmallSharedArray_1426e68d0& operator=(const SmallSharedArray_1426e68d0& o) {
        FUN_1426e9520(this, &o);
        return *this;
    }
    __forceinline ~SmallSharedArray_1426e68d0() {
        if (size == 1) {
            FUN_141324470(&data, 0);
        }
    }
};

struct ScatterEntry_1426e68d0 {
    uint64_t key;
    SmallSharedArray_1426e68d0 value;
    ScatterEntry_1426e68d0* next;

    __forceinline ~ScatterEntry_1426e68d0() {
        next = 0;
    }
};

struct ExtractFunctor_1426e68d0 {
    SmallSharedArray_1426e68d0* outValue;
};

struct ScatterTable_1426e68d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e68d0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1426e68d0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1426e68d0* pred);
};

// src: PC_PDB_2019 0x1426e68d0
bool ScatterTable_1426e68d0::ConditionalRemoveAt(ScatterEntry_1426e68d0* entries, uint32_t hash, const uint64_t* key, ExtractFunctor_1426e68d0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1426e68d0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1426e68d0* prev = 0;
            do {
                if (cur->key == *key) {
                    *pred->outValue = cur->value;
                    ScatterEntry_1426e68d0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1426e68d0();
                    } else {
                        cur->~ScatterEntry_1426e68d0();
                        memcpy_s(cur, sizeof(ScatterEntry_1426e68d0), next, sizeof(ScatterEntry_1426e68d0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1426e68d0

// @f4 0x1426e69f0
namespace f4m_1426e69f0 {
extern void FUN_141324470(void* elem, unsigned int flags);

struct SmallSharedArray_1426e69f0 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArray_1426e69f0() {
        if (size == 1) {
            FUN_141324470(&data, 0);
        }
    }
};

struct ScatterEntry_1426e69f0 {
    uint64_t key;
    SmallSharedArray_1426e69f0 value;
    ScatterEntry_1426e69f0* next;

    __forceinline ~ScatterEntry_1426e69f0() {
        next = 0;
    }
};

struct AlwaysMatch_1426e69f0 {};

struct ScatterTable_1426e69f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e69f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1426e69f0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_1426e69f0* pred);
};

// src: PC_PDB_2019 0x1426e69f0
bool ScatterTable_1426e69f0::ConditionalRemoveAt(ScatterEntry_1426e69f0* entries, uint32_t hash, const uint64_t* key, AlwaysMatch_1426e69f0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1426e69f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_1426e69f0* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_1426e69f0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_1426e69f0();
                    } else {
                        cur->~ScatterEntry_1426e69f0();
                        memcpy_s(cur, sizeof(ScatterEntry_1426e69f0), next, sizeof(ScatterEntry_1426e69f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1426e69f0

// @f4 0x1426e6b80
namespace f4m_1426e6b80 {
struct BSTSmartPointerIntrusiveRefCount {};
class BSFixedString { public: ~BSFixedString() throw(); void* data; };
class BSScrapArrayAllocator { public: void* allocator; void* data; uint64_t capacity; };
namespace BSScript { class BoundScript; }

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apName, unsigned int* apState) throw();
    friend class BSScript::BoundScript;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void* ourMalloc(unsigned __int64 aSize) throw();

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { ClearProperties(); }
    void ClearProperties() throw();
    static void operator delete(void* apMem) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, (unsigned int*)&DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMem, false);
    }
    volatile long refCount;
    BSFixedString name;
};
}

template <class T, class Policy> class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->refCount);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw()
    {
        T* incoming = other.pPtr;
        T* old = pPtr;
        if (incoming != old) {
            if (incoming)
                _InterlockedIncrement(&incoming->refCount);
            pPtr = incoming;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
        return *this;
    }
    T* pPtr;
};

template <class T, class A> class BSTArray;
template <class T> class BSTSmallSharedArray {
public:
    template <class A> void CopyFrom(const BSTArray<T, A>& arInArray);
    void Clear() throw();

    uint32_t uiSize;
    uint32_t pad;
    T* pExternalStorage;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* Data() const { return (T*)this->data; }
};

typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;

// src: PC_PDB_2019 0x1426e6b80
template <>
template <>
void BSTSmallSharedArray<BoundScriptPtr>::CopyFrom<BSScrapArrayAllocator>(const BSTArray<BoundScriptPtr, BSScrapArrayAllocator>& arInArray)
{
    uint32_t newSize = arInArray.size;
    if (newSize != uiSize) {
        Clear();
        uiSize = newSize;
        if (newSize == 1) {
            new (&pExternalStorage) BoundScriptPtr(arInArray.Data()[0]);
        } else if (newSize > 1) {
            pExternalStorage = (BoundScriptPtr*)ourMalloc((unsigned __int64)newSize << 3);
            for (uint32_t i = 0; i < uiSize; ++i)
                new (&pExternalStorage[i]) BoundScriptPtr(arInArray.Data()[i]);
        }
    } else {
        BoundScriptPtr* dest = uiSize > 1 ? pExternalStorage : (BoundScriptPtr*)&pExternalStorage;
        for (uint32_t i = 0; i < uiSize; ++i)
            dest[i] = arInArray.Data()[i];
    }
}
}   // namespace f4m_1426e6b80

// @f4 0x1426e6cf0
namespace f4m_1426e6cf0 {
extern "C" void FUN_1426ebbc0(void* self, uint32_t count);
extern "C" void FUN_1426ff320(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* self, void* a);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_1426e6cf0 {
    volatile long refCount;
};

struct Cls_1426e6cf0 {
    uint32_t size;
    uint32_t unk04;
    void* data;
};

struct Dst_1426e6cf0 {
    uint8_t unk00[8];
    void** data;
};

extern "C" void FUN_1426e6cf0(Cls_1426e6cf0* self, Dst_1426e6cf0* dst)
{
    FUN_1426ebbc0(dst, self->size);
    uint32_t count = self->size;
    void** src;
    if (count > 1) {
        src = static_cast<void**>(self->data);
    } else {
        src = &self->data;
    }
    uint32_t i = 0;
    if (count != 0) {
        do {
            void** slot = &dst->data[i];
            void* old = *slot;
            void* nw = src[i];
            if (nw != old) {
                if (nw != nullptr) {
                    _InterlockedIncrement(&static_cast<RefCounted_1426e6cf0*>(nw)->refCount);
                }
                *slot = nw;
                if (old != nullptr) {
                    if (_InterlockedDecrement(&static_cast<RefCounted_1426e6cf0*>(old)->refCount) == 0) {
                        FUN_1426ff320(old);
                        FUN_141b41e60(reinterpret_cast<uint8_t*>(old) + 8);
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, old, false);
                    }
                }
            }
            ++i;
        } while (i < self->size);
    }
}
}   // namespace f4m_1426e6cf0

// @f4 0x1426e6df0
namespace f4m_1426e6df0 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

namespace BSScript
{
    class BoundScript;
    namespace ObjBindPolicyInternal { class CalculateAttachmentSizeFunctor; }

    class ObjectBindPolicy
    {
    protected:
        static unsigned int GetBoundInfoSaveSize(const BoundScript* apScript);
        friend class ObjBindPolicyInternal::CalculateAttachmentSizeFunctor;
    };

    namespace ObjBindPolicyInternal
    {
        class CalculateAttachmentSizeFunctor
        {
        public:
            BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
            {
                uiSize += ObjectBindPolicy::GetBoundInfoSaveSize(arScript.get());
                return BSContainer::kContinue;
            }

            unsigned int uiSize;
        };
    }
}

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;       // 0x00
    void* pBuffer;          // 0x08
    uint32_t uiCapacity;    // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)this->pBuffer; }
    T* end() { return size == 0 ? 0 : (T*)this->pBuffer + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1426e6df0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ForEach<BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor>(BSScript::ObjBindPolicyInternal::CalculateAttachmentSizeFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& item : *this)
    {
        result = functor(item);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1426e6df0

// @f4 0x1426e6e50
namespace f4m_1426e6e50 {
// The callee looks up and visits one item. Declared by its address in the shared symbol map.
void FUN_1426e39a0(void* owner, void* item);

struct ListNode {
    void* value;
};

struct Chunk {
    ListNode items[32];
    Chunk* next;
};

// The iterator holds the current chunk, the current item pointer and the remaining count.
struct Iter {
    char reserved0[8];
    Chunk* chunk;
    char reserved1[0x20];
    ListNode* current;
    uint32_t remaining;
};

// Visits every remaining item, walking chunk by chunk when a chunk is exhausted.
extern "C" int FUN_1426e6e50(Iter* self, void** visitor)
{
    Chunk* chunk = self->chunk;
    uint32_t count = self->remaining;
    ListNode* item = self->current;
    ListNode* end = (ListNode*)&chunk->next;

    while (count) {
        void* value = item->value;
        void* owner = *visitor;
        --count;
        FUN_1426e39a0(owner, value);
        ++item;
        if (item >= end) {
            chunk = chunk->next;
            if (chunk) {
                item = chunk->items;
                end = (ListNode*)&chunk->next;
            }
        }
    }
    return true;
}
}   // namespace f4m_1426e6e50

// @f4 0x1426e6f00
namespace f4m_1426e6f00 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSScript
{
class BoundScript
{
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int eScriptType : 3;
};

class IFindBoundObjectFunctor
{
public:
    virtual ~IFindBoundObjectFunctor() {}
    virtual bool operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript) const = 0;
};

namespace ObjBindPolicyInternal
{
class FindBoundObjectOnChildFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arScript)
    {
        bFound = bFound || (arScript.ptr && arScript.ptr->eScriptType != 3 && kFunctor(arScript));
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    const IFindBoundObjectFunctor& kFunctor;
    bool bFound;
};
}
}

template <class T>
class BSTSmallSharedArray
{
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const;

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };
};

// src: PC_PDB_2019 0x1426e6f00
template <class T>
template <class Functor>
BSContainer::ForEachResult BSTSmallSharedArray<T>::ForEach(Functor& arFunctor) const
{
    const T* pArray = (uiSize > 1) ? pExternalStorage : reinterpret_cast<const T*>(InternalStorage);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
    {
        eResult = arFunctor(pArray[i]);
    }
    return eResult;
}

template BSContainer::ForEachResult
BSTSmallSharedArray<BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> >::ForEach<
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor>(
    BSScript::ObjBindPolicyInternal::FindBoundObjectOnChildFunctor& arFunctor) const;
}   // namespace f4m_1426e6f00

// @f4 0x1426e6fa0
namespace f4m_1426e6fa0 {
struct Stream;
struct Record;
struct Entry
{
    Record* record;
};

struct EntryArray
{
    uint32_t count;
    union
    {
        Entry* allocated;
        Entry embedded;
    };
};

uint32_t FUN_1426e99a0(Stream* stream, const Entry* entry);

void FUN_1426e6fa0(const EntryArray* entries, Stream* stream)
{
    const Entry* data;
    if (entries->count > 1)
        data = entries->allocated;
    else
        data = &entries->embedded;

    uint32_t status = 1;
    for (uint32_t index = 0; index < entries->count && status == 1; ++index)
        status = FUN_1426e99a0(stream, data + index);
}
}   // namespace f4m_1426e6fa0
