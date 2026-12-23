// src/f4staging/f4blk_1426f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1426f8090
namespace f4m_1426f8090 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1426f7f90(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1426f8090(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1426f7f90(range, items, low, high);
        if (split != 0) {
            FUN_1426f8090(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1426f8090

// @f4 0x1426f8120
namespace f4m_1426f8120 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

extern "C" void FUN_141b41ed0(BSFixedString* dst, const BSFixedString* src);

inline BSFixedString& BSFixedString::operator=(const BSFixedString& other) {
    FUN_141b41ed0(this, &other);
    return *this;
}

struct NamedStateInfo {
    BSFixedString name;
    uint32_t numFuncs : 9;
    uint32_t memberFunctionOffset : 23;
};

// src: reasoned
void SwapNamedStateInfo(NamedStateInfo& lhs, NamedStateInfo& rhs) {
    NamedStateInfo temp(rhs);
    rhs = lhs;
    lhs = temp;
}
}   // namespace f4m_1426f8120

// @f4 0x1426f8270
namespace f4m_1426f8270 {
struct Base_1426f8270
{
    void* data;
};

struct Entry_1426f8270
{
    Base_1426f8270 base;    // 0x00
    uint64_t value;         // 0x08
    uint8_t flag;           // 0x10
};

void FUN_141b41d70(Base_1426f8270* self, const Base_1426f8270* source) throw();
void FUN_141b41ed0(Base_1426f8270* self, const Base_1426f8270* source) throw();
void FUN_141b41e60(Base_1426f8270* self) throw();

// Swaps two entries through a temporary.
void FUN_1426f8270(Entry_1426f8270* a, Entry_1426f8270* b)
{
    Entry_1426f8270 temp;
    FUN_141b41d70(&temp.base, &b->base);
    temp.value = b->value;
    temp.flag = b->flag;
    FUN_141b41ed0(&b->base, &a->base);
    b->value = a->value;
    b->flag = a->flag;
    FUN_141b41ed0(&a->base, &temp.base);
    a->value = temp.value;
    a->flag = temp.flag;
    FUN_141b41e60(&temp.base);
}
}   // namespace f4m_1426f8270

// @f4 0x1426f8330
namespace f4m_1426f8330 {
struct NamedEntry
{
    const char* name;
    void* value;
};
const char* FUN_141b41fe0(const NamedEntry* entry);

struct NameIndex
{
    NamedEntry* FUN_1426f8330(NamedEntry* entries, uint32_t count, const char* name);
};

NamedEntry* NameIndex::FUN_1426f8330(NamedEntry* entries, uint32_t count, const char* name)
{
    NamedEntry* found = 0;
    if (count != 0)
    {
        uint32_t lower = 0;
        uint32_t upper = count;
        do
        {
            const uint32_t midpoint = (lower + upper) / 2;
            NamedEntry* entry = entries + midpoint;
            const char* entryName = FUN_141b41fe0(entry);
            const int order = _stricmp(name, entryName);
            if (order < 0)
                upper = midpoint;
            else if (order > 0)
                lower = midpoint + 1;
            else
                found = entry;
        } while (lower < upper && !found);
    }
    return found;
}
}   // namespace f4m_1426f8330

// @f4 0x1426f83d0
namespace f4m_1426f83d0 {
struct BSFixedString { void* p; };
const char* FUN_141b41fe0(const BSFixedString*);
struct Entry { BSFixedString name; char pad[0x40]; };
struct Finder {
    Entry* FUN_1426f83d0(Entry* entries, unsigned int count, const char* name);
};
Entry* Finder::FUN_1426f83d0(Entry* entries, unsigned int count, const char* name) {
    Entry* found = 0;
    if (count) {
        unsigned int lo = 0, hi = count;
        do {
            unsigned int mid = (hi + lo) >> 1;
            Entry* e = &entries[mid];
            int c = _stricmp(name, FUN_141b41fe0(&e->name));
            if (c < 0) hi = mid;
            else if (c > 0) lo = mid + 1;
            else found = e;
        } while (lo < hi && !found);
    }
    return found;
}
}   // namespace f4m_1426f83d0

// @f4 0x1426f8460
namespace f4m_1426f8460 {
// One 24-byte element of the sorted name table.  The helper at 0x141b41fe0 reads
// the display name from the record the first pointer refers to.
struct NameEntry {
    void* record;       // +0x00
    uint64_t field08;   // +0x08
    uint64_t field10;   // +0x10
};

// src: called helper at 0x141b41fe0
const char* FUN_141b41fe0(NameEntry* entry);

// Case-insensitive binary search of the name table; returns the matching entry
// or null.  The exact game-side name of this routine is not known.
NameEntry* FUN_1426f8460(void* owner, NameEntry* entries, uint32_t count, const char* name)
{
    uint32_t lo = 0;
    NameEntry* found = nullptr;
    uint32_t hi = count;
    if (count != 0)
    {
        lo = 0;
        do
        {
            uint32_t mid = (lo + hi) >> 1;
            NameEntry* entry = &entries[mid];
            int cmp = _stricmp(name, FUN_141b41fe0(entry));
            if (cmp < 0)
                hi = mid;
            else if (cmp > 0)
                lo = mid + 1;
            else
                found = entry;
        } while (lo < hi && found == nullptr);
    }
    return found;
}
}   // namespace f4m_1426f8460

// @f4 0x1426f84f0
namespace f4m_1426f84f0 {
typedef uint64_t code_t(...);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char *, const char *);

void *FUN_141b41fe0(void *);

uint64_t *FUN_1426f84f0(uint64_t a1, int64_t a2, uint32_t a3, char *a4)
{
    uint64_t *result = 0;
    if (a3 != 0)
    {
        uint32_t low = 0;
        uint32_t high = a3;
        do
        {
            uint32_t mid = (high + low) >> 1;
            uint64_t *item = (uint64_t *)(a2 + (uint64_t)mid * 8);
            uint64_t obj = *item;
            uint64_t vtable = *(uint64_t *)obj;
            uint64_t nameObj = ((code_t **)vtable)[1](obj);
            char *name = (char *)FUN_141b41fe0((void *)nameObj);
            int cmp = _stricmp(a4, name);
            if (cmp < 0)
            {
                high = mid;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                result = item;
            }
        } while (low < high && result == 0);
    }
    return result;
}
}   // namespace f4m_1426f84f0

// @f4 0x1426f85d0
namespace f4m_1426f85d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1426f85d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1426f85d0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A script property group with an intrusive reference count at 0x00.
class Unknown1426f85d0Object {
public:
    uint32_t refCount;
};

void FUN_14054afd0(Unknown1426f85d0Object* object);

// A BSTSmartPointer with an intrusive reference count.
class Unknown1426f85d0Ptr {
public:
    static void Acquire(Unknown1426f85d0Object* object) { _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount)); }
    static void Release(Unknown1426f85d0Object* object)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            FUN_14054afd0(object);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(object, false);
        }
    }

    Unknown1426f85d0Ptr(const Unknown1426f85d0Ptr& other) : object(other.object)
    {
        if (other.object) {
            Acquire(other.object);
        }
    }
    void Assign(const Unknown1426f85d0Ptr& other)
    {
        Unknown1426f85d0Object* old = object;
        Unknown1426f85d0Object* newObject = other.object;
        if (newObject != old) {
            if (newObject) {
                Acquire(newObject);
            }
            object = newObject;
            if (old) {
                Release(old);
            }
        }
    }

    Unknown1426f85d0Object* object;
};

Unknown1426f85d0Ptr& FUN_14054b260(Unknown1426f85d0Ptr* self, const Unknown1426f85d0Ptr& other);

// A position in an array.
class Unknown1426f85d0Iterator {
public:
    explicit Unknown1426f85d0Iterator(Unknown1426f85d0Ptr* item) : item(item) {}
    Unknown1426f85d0Ptr& operator*() const { return *item; }
    Unknown1426f85d0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1426f85d0Iterator& other) const { return item != other.item; }

    Unknown1426f85d0Ptr* item;
};

class Unknown1426f85d0Array;

void FUN_1426fc710(Unknown1426f85d0Array* array, uint32_t size);

// A BSTArray of property groups on the heap allocator.
class Unknown1426f85d0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1426f85d0Ptr& operator[](uint32_t index) { return static_cast<Unknown1426f85d0Ptr*>(data)[index]; }
};

// The scrap-heap block of a BSTArray.
class Unknown1426f85d0ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of property groups on the scrap allocator.
class Unknown1426f85d0ScrapArray : public Unknown1426f85d0ScrapAllocator, public BSTArrayBase {
public:
    Unknown1426f85d0Iterator begin()
    {
        Unknown1426f85d0Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown1426f85d0Ptr*>(data);
        }
        return Unknown1426f85d0Iterator(first);
    }
    Unknown1426f85d0Iterator end()
    {
        Unknown1426f85d0Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown1426f85d0Ptr*>(data) + size;
        }
        return Unknown1426f85d0Iterator(last);
    }

    // Copies every property group of this array into other; false when other cannot grow.
    bool FUN_1426f85d0(Unknown1426f85d0Array& other);
};

bool Unknown1426f85d0ScrapArray::FUN_1426f85d0(Unknown1426f85d0Array& other)
{
    if (other.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            other[index++].Assign(item);
        }
        FUN_1426fc710(&other, size);
        return true;
    } else {
        if (other.capacity < size) {
            Unknown1426f85d0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &other;
            if (!FUN_141b10f40(&other, functor, other.capacity, size, sizeof(Unknown1426f85d0Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = other.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                Unknown1426f85d0Ptr& slot = other[index++];
                FUN_14054b260(&slot, item);
            } else {
                Unknown1426f85d0Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &other;
                uint32_t added = other.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), other.capacity, sizeof(Unknown1426f85d0Ptr));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&other[added]) Unknown1426f85d0Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1426f85d0

// @f4 0x1426f87b0
namespace f4m_1426f87b0 {
const char* FUN_141b41fe0(const BSFixedString* apString);

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;

    class const_iterator {
    public:
        explicit const_iterator(T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

    private:
        T* pCurrent;
    };

    const_iterator begin() const
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = QData();
        return const_iterator(pFirst);
    }

    const_iterator end() const
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = QData() + size;
        return const_iterator(pLast);
    }

    T* QData() const { return static_cast<T*>(data); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

namespace BSScript {

class PropertyGroupInfo : public BSIntrusiveRefCounted {
public:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    unsigned int uiUserFlags;
};

class ObjectTypeInfo {
public:
    class UserFlagInfo {
    public:
        BSFixedString sName;
    };

    enum LinkValidState {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3
    };

    const UserFlagInfo* GetUserFlags() const { return static_cast<const UserFlagInfo*>(pData); }

    __forceinline unsigned int GetUserFlagMask(const BSFixedString& asFlagName, bool abAllowInvalid) const
    {
        unsigned int uiMask = 0;
        if (eLinkedValid == kLinkedValid || (!abAllowInvalid && eLinkedValid == kLinkedInvalid)) {
            const char* pFlagName = FUN_141b41fe0(&asFlagName);
            const UserFlagInfo* pFlag = LinearSearch<UserFlagInfo>(GetUserFlags(), uiUserFlagCount, pFlagName);
            if (pFlag)
                uiMask = 1 << static_cast<unsigned char>(pFlag - GetUserFlags());
        }
        return uiMask;
    }

    bool PropertyGroupHasUserFlag(const BSFixedString& asGroupName, const BSFixedString& asFlagName, bool abAllowInvalid) const;

private:
    template <class T>
    const T* LinearSearch(const T* apArray, unsigned int auiCount, const char* apName) const;

public:
    char pad00[0x28];
    BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int pad44[3];
    void* pData;
};

}

struct lambda_35d1acc042f17d463c383fc1615b6c90 {
    bool& bFound;
    const BSFixedString& asGroupName;
    bool& bHasFlag;
    const BSScript::ObjectTypeInfo* pThis;
    const BSFixedString& asFlagName;
    bool& abAllowInvalid;

    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::PropertyGroupInfo>& arGroup) const
    {
        bFound = arGroup->sGroupName.pData == asGroupName.pData;
        if (bFound && arGroup->uiUserFlags)
            bHasFlag = (arGroup->uiUserFlags & pThis->GetUserFlagMask(asFlagName, abAllowInvalid)) != 0;
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};


// src: PC_PDB_2019 0x1426f87b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo>, BSTArrayHeapAllocator>::ForEach<lambda_35d1acc042f17d463c383fc1615b6c90>(lambda_35d1acc042f17d463c383fc1615b6c90& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (auto& rElement : *this) {
        eResult = functor(rElement);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1426f87b0

// @f4 0x1426f88e0
namespace f4m_1426f88e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* ptr)
    {
        if (ptr)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(&ptr->uiRefCount));
        }
    }

    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pNew = other.pPtr;
        if (pNew != pPtr)
        {
            T* pOld = pPtr;
            Policy<T>::Acquire(pNew);
            pPtr = pNew;
            Policy<T>::Release(pOld);
        }
        return *this;
    }
};

namespace BSScript
{
    class PropertyGroupInfo : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString sGroupName;
        BSFixedString sDocString;
        unsigned int uiUserFlags;
        BSTArrayHeapAllocator kPropertyNamesAlloc;
        BSTArrayBase kPropertyNamesBase;

        ~PropertyGroupInfo();

        static void operator delete(void* ptr)
        {
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    };
}

// Functor matching a property group by its interned group name and storing the match.
struct FindPropertyGroupFunctor
{
    const BSFixedString* groupName;
    BSTSmartPointer<BSScript::PropertyGroupInfo>* foundGroup;

    BSContainer::ForEachResult operator()(BSTSmartPointer<BSScript::PropertyGroupInfo>& group) const
    {
        if (group.pPtr && group.pPtr->sGroupName.pData == groupName->pData)
        {
            *foundGroup = group;
        }
        return static_cast<BSContainer::ForEachResult>(foundGroup->pPtr == 0);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        T* ptr;

        explicit iterator(T* entry) : ptr(entry) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin()
    {
        return iterator(!size ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(!size ? 0 : static_cast<T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// Iterates over property group entries until the functor signals stop or the end is reached.
// src: PC_PDB_2019 0x1426f88e0
template <> template <>
BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSScript::PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<FindPropertyGroupFunctor>(const FindPropertyGroupFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    iterator it = begin();
    iterator last = end();
    for (iterator& cur = it; cur != last; ++cur)
    {
        result = functor(*cur);
        if (result != BSContainer::kContinue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1426f88e0

// @f4 0x1426f89e0
namespace f4m_1426f89e0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_1426f7b60(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1426f89e0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_1426f7b60(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1426f89e0

// @f4 0x1426f8a50
namespace f4m_1426f8a50 {
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        uint32_t uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        struct UserFlagInfo { BSFixedString sName; };
        struct VariableInfo { BSFixedString sName; BSFixedString sTypeName; void* pType; };
        struct InitialValueInfo { uint32_t uiVariableIndex; uint32_t uiPad; uint64_t uiType; uint64_t uiValue; };
        struct PropertyInfo { BSFixedString sName; BSFixedString sGroup; BSFixedString sDoc; uint64_t uiInfo[6]; };
        const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
        const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }
        const InitialValueInfo* GetInitialValueIter() const { return reinterpret_cast<const InitialValueInfo*>(GetVariableIter() + uiVariableCount); }
        const PropertyInfo* GetPropertyIter() const { return reinterpret_cast<const PropertyInfo*>(GetInitialValueIter() + uiInitialValueCount); }
        enum ParentTraversalOrder { kParentsFirst, kSkipParents, kParentsLast };
        template<class F> BSContainer::ForEachResult ForEachProperty(F& visitor, ParentTraversalOrder order) const;

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        void* pPropertyGroups;
        uint32_t uiPropertyGroupsCapacity;
        uint32_t uiPropertyGroupsPad;
        uint32_t uiPropertyGroupsSize;
        uint32_t uiPropertyGroupsSizePad;
        uint32_t eLinkedValid : 2;
        uint32_t bConst : 1;
        uint32_t uiUserFlagCount : 5;
        uint32_t uiVariableCount : 10;
        uint32_t uiVariableUserFlagCount : 6;
        uint32_t uiInitialValueCount : 10;
        uint32_t uiPropertyCount : 10;
        uint32_t uiStaticFunctionCount : 9;
        uint32_t uiEmptyStateMemberFunctionCount : 11;
        uint32_t uiNamedStateCount : 7;
        uint32_t uiInitialState : 7;
        void* pData;
    };
}

struct lambda_97faa5deb677ac3050ba9713194352dc { void* names; };
void FUN_140046a20(void* names, const BSFixedString& name);

template<>
BSContainer::ForEachResult BSScript::ObjectTypeInfo::ForEachProperty<lambda_97faa5deb677ac3050ba9713194352dc>(lambda_97faa5deb677ac3050ba9713194352dc& visitor, ParentTraversalOrder order) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (order == kParentsFirst && pParentTypeInfo)
            result = pParentTypeInfo->ForEachProperty(visitor, order);
        const PropertyInfo* property = GetPropertyIter();
        const PropertyInfo* end = property + uiPropertyCount;
        while (property != end && result == BSContainer::kContinue) {
            FUN_140046a20(visitor.names, property->sName);
            ++property;
            result = BSContainer::kContinue;
        }
        if (order == kParentsLast && pParentTypeInfo && result == BSContainer::kContinue)
            result = pParentTypeInfo->ForEachProperty(visitor, order);
    }
    return result;
}
}   // namespace f4m_1426f8a50

// @f4 0x1426f8b60
namespace f4m_1426f8b60 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1,
    };
}

// Stand-in for the lambda type the original instantiates this template with.
struct PropertyGroupFunctor;

class PropertyGroupArray {
public:
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult FUN_1426f87b0(const PropertyGroupArray* apArray, PropertyGroupFunctor& arFunctor);   // BSTArray<...>::ForEach<lambda>

namespace BSScript {
    class ObjectTypeInfo {
    public:
        enum LinkValidState {
            LVS_NOT_LINKED = 0,
            LVS_CURRENTLY_LINKING = 1,
            LVS_LINKED_INVALID = 2,
            LVS_LINKED_VALID = 3,
        };

        enum ParentTraversalOrder {
            PTO_PARENTS_FIRST = 0,
            PTO_NO_PARENTS = 1,
            PTO_PARENTS_LAST = 2,
        };

        BSContainer::ForEachResult FUN_1426f8b60(PropertyGroupFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const;

        void* __vftable;
        uint32_t uiRefCount;
        uint32_t pad0c;
        void* sName;                       // 0x10
        ObjectTypeInfo* pParentTypeInfo;   // 0x18
        void* sDocString;                  // 0x20
        PropertyGroupArray kPropertyGroups; // 0x28
        unsigned int eLinkedValid : 2;     // 0x40
    };
}

// src: PC_PDB_2019 0x1426f8b60 (ObjectTypeInfo::ForEachPropertyGroup<lambda>)
BSContainer::ForEachResult BSScript::ObjectTypeInfo::FUN_1426f8b60(PropertyGroupFunctor& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    if (eLinkedValid == LVS_LINKED_VALID) {
        if (aeTraverseParents == PTO_PARENTS_FIRST && pParentTypeInfo)
            eResult = pParentTypeInfo->FUN_1426f8b60(arFunctor, aeTraverseParents);
        if (eResult == BSContainer::FER_CONTINUE) {
            eResult = FUN_1426f87b0(&kPropertyGroups, arFunctor);
            if (aeTraverseParents == PTO_PARENTS_LAST && pParentTypeInfo && eResult == BSContainer::FER_CONTINUE)
                eResult = pParentTypeInfo->FUN_1426f8b60(arFunctor, aeTraverseParents);
        }
    }
    return eResult;
}
}   // namespace f4m_1426f8b60

// @f4 0x1426f8d20
namespace f4m_1426f8d20 {
// Appends the name of one member variable to the array the builder holds.
// src: PDB 1.10.155 (BSTArray<BSFixedString, BSScrapArrayAllocator>::Add)
void FUN_140035720(void* apArray, const void* apVariable);

// src: PDB 1.10.155 (BSScript::ObjectTypeInfo::LinkValidState)
enum LinkValidState
{
    kNotLinked = 0,
    kCurrentlyLinking = 1,
    kLinkedInvalid = 2,
    kLinkedValid = 3
};

// src: PDB 1.10.155 (BSScript::ObjectTypeInfo::ParentTraversalOrder)
enum ParentTraversalOrder
{
    kParentsFirst = 0,
    kThisTypeOnly = 1,
    kParentsLast = 2
};

// One member variable of a script type: its name and its value.  src: PDB 1.10.155
struct VariableInfo
{
    void* pName;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

// Collects the names of a type's member variables into an array.  src: PDB 1.10.155
struct MemberArrayBuilderFunctor
{
    int32_t operator()(VariableInfo* apVariable, uint32_t auiUserFlags)
    {
        (void)auiUserFlags;
        FUN_140035720(this, apVariable);
        return 1;
    }

    void* pMemberVariableArray;  // 0x00
};

// A script object type: the fields this visitor reads.  src: PDB 1.10.155
class ObjectTypeInfo
{
public:
    // Hands every member variable of this type to the builder, and the parent type's
    // variables before or after this type's own.
    int32_t FUN_1426f8d20(MemberArrayBuilderFunctor* apFunctor, ParentTraversalOrder aeTraverseParents);

    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
    int32_t unk10;
    int32_t unk14;
    ObjectTypeInfo* pParentTypeInfo;  // 0x18
    int32_t unk20;
    int32_t unk24;
    int32_t unk28;
    int32_t unk2C;
    int32_t unk30;
    int32_t unk34;
    int32_t unk38;
    int32_t unk3C;
    uint32_t eLinkedValid : 2;             // 0x40: LinkValidState
    uint32_t bUnk2 : 1;
    uint32_t uiUserFlagCount : 5;          // the user flag words stored before the variables
    uint32_t uiVariableCount : 10;
    uint32_t uiVariableUserFlagCount : 6;  // user flag bits declared per variable
    int32_t unk44;
    int32_t unk48;
    int32_t unk4C;
    uint64_t* pData;  // 0x50: the user flag words, then the variables
};

int32_t ObjectTypeInfo::FUN_1426f8d20(MemberArrayBuilderFunctor* apFunctor, ParentTraversalOrder aeTraverseParents)
{
    int32_t iResult = 1;  // ForEachResult: keep going

    if (eLinkedValid == kLinkedValid)
    {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo != nullptr)
            iResult = pParentTypeInfo->FUN_1426f8d20(apFunctor, kParentsFirst);

        VariableInfo* pVariable = (VariableInfo*)&pData[uiUserFlagCount];
        VariableInfo* pEnd = pVariable + uiVariableCount;
        uint64_t* pUserFlagWord = pData;
        uint64_t uiFlagSlot = 0;

        for (; pVariable != pEnd; ++pVariable)
        {
            if (iResult != 1)
                break;

            uint32_t uiUserFlags = 0;
            if (uiVariableUserFlagCount > 0)
            {
                uint64_t uiBits;

                if (uiVariableUserFlagCount < 0x20)
                {
                    uint64_t uiSum = uiFlagSlot + uiVariableUserFlagCount;
                    uiBits = pUserFlagWord[0] >> uiFlagSlot;
                    if (uiSum > 0x40)
                        uiBits |= pUserFlagWord[1] << (0x40 - uiFlagSlot);
                    pUserFlagWord += uiSum >> 6;
                    uiFlagSlot = uiSum & 0x3F;
                    uiUserFlags = (uint32_t)uiBits & ((1u << uiVariableUserFlagCount) - 1);
                }
                else
                {
                    uint64_t uiSum = uiFlagSlot + 32;
                    uiBits = pUserFlagWord[0] >> uiFlagSlot;
                    if (uiSum > 0x40)
                        uiBits |= pUserFlagWord[1] << (0x40 - uiFlagSlot);
                    pUserFlagWord += uiSum >> 6;
                    uiFlagSlot = uiSum & 0x3F;
                    uiUserFlags = (uint32_t)uiBits;
                }
            }

            iResult = apFunctor->operator()(pVariable, uiUserFlags);
        }

        if (aeTraverseParents == kParentsLast && pParentTypeInfo != nullptr && iResult == 1)
            iResult = pParentTypeInfo->FUN_1426f8d20(apFunctor, kParentsLast);
    }

    return iResult;
}
}   // namespace f4m_1426f8d20

// @f4 0x1426f8e30
namespace f4m_1426f8e30 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSStringPool { class Entry; }
class BSTSmartPointerIntrusiveRefCount;
template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSBitReader {
public:
    BSBitReader(uint64_t* apPtr) : pPtr(apPtr), uiBitOffset(0) {}

    uint64_t Read(uint64_t auiBits)
    {
        uint64_t uiEnd = uiBitOffset + auiBits;
        uint64_t uiValue = *pPtr >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pPtr[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr += uiEnd >> 6;
        return uiValue & ((uint64_t(1) << auiBits) - 1);
    }

private:
    uint64_t* pPtr;
    uint64_t uiBitOffset;
};

namespace BSScript {
class PropertyGroupInfo;
class IComplexType;

class TypeInfo {
    IComplexType* pComplexType;
};

class IComplexType {
public:
    virtual ~IComplexType();
    unsigned int uiRefCount;
};

namespace {
struct MemberHashBuilderFunctor;
}

class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentsFirst, kNoParents, kParentsLast };

    template <class F>
    BSContainer::ForEachResult ForEachVariable(F& arFunctor, ParentTraversalOrder aeTraverseParents) const;

private:
    struct VariableInfo {
        BSFixedString sName;
        TypeInfo kType;
        bool bConst;    // name is a guess: passed straight to the functor
    };

    struct NamedStateInfo {
        BSFixedString sName;
        unsigned int uiFunctionCount : 9;
        unsigned int uiFunctionOffset : 23;
    };

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    void* pData;
};

}

// BSScript::`anonymous namespace'::MemberHashBuilderFunctor::operator()
BSContainer::ForEachResult FUN_1426fa6d0(BSScript::MemberHashBuilderFunctor& arFunctor, const BSFixedString& asName,
    const BSScript::TypeInfo& aType, uint32_t auiUserFlags, bool abConst);

namespace BSScript {
// src: PC_PDB_2019 0x1426f8e30
template <class F>
BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(
    F& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo.pPtr)
            result = pParentTypeInfo.pPtr->ForEachVariable(arFunctor, kParentsFirst);

        const size_t flagOffset = sizeof(void*) * uiUserFlagCount + sizeof(VariableInfo) * uiVariableCount
            + 24 * size_t(uiInitialValueCount) + 72 * size_t(uiPropertyCount)
            + sizeof(void*) * uiStaticFunctionCount + sizeof(void*) * uiEmptyStateMemberFunctionCount
            + sizeof(NamedStateInfo) * uiNamedStateCount;
        BSBitReader kReader(reinterpret_cast<uint64_t*>(static_cast<char*>(pData) + flagOffset));
        const VariableInfo* var = reinterpret_cast<const VariableInfo*>(
            static_cast<const char*>(pData) + sizeof(void*) * uiUserFlagCount);
        const VariableInfo* end = var + uiVariableCount;
        for (; var != end && result == BSContainer::kContinue; ++var) {
            uint32_t uiUserFlags = 0;
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32) {
                    const uint64_t uiBits = uiVariableUserFlagCount;
                    uiUserFlags = (uint32_t)kReader.Read(uiBits);
                } else {
                    uiUserFlags = (uint32_t)kReader.Read(32);
                }
            }
            result = FUN_1426fa6d0(arFunctor, var->sName, var->kType, uiUserFlags, var->bConst);
        }

        if (aeTraverseParents == kParentsLast && pParentTypeInfo.pPtr && result == BSContainer::kContinue)
            result = pParentTypeInfo.pPtr->ForEachVariable(arFunctor, kParentsLast);
    }
    return result;
}

template BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(
    MemberHashBuilderFunctor&, ParentTraversalOrder) const;
}
}   // namespace f4m_1426f8e30
