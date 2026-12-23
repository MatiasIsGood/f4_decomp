// src/f4staging/f4blk_1426f0000_7_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x1426f74e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426f74e0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    void* pData;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            for (uint32_t i = 0, n = size; i < n; ++i)
                pData[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t GetSize() const { return size; }
    T* begin() const { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() const { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    uint32_t Add(const T& arItem);
    template <class U, class A2>
    bool AppendTo(BSTArray<U, A2>& arDest) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

// sort order for the ungrouped property names
struct lambda_129f45fbfa233876f9cae43da2d1e7ac {
    bool operator()(const BSFixedString& arA, const BSFixedString& arB) const;
};

uint32_t FUN_1426f7f90(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const lambda_129f45fbfa233876f9cae43da2d1e7ac& arCmp, uint32_t auiLo, uint32_t auiHi);
void FUN_1426f8090(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const lambda_129f45fbfa233876f9cae43da2d1e7ac& arCmp, uint32_t auiLo, uint32_t auiHi);

namespace BSScript { struct PropertyInfo; }

struct lambda_97faa5deb677ac3050ba9713194352dc {
    BSTArray<BSFixedString, BSTArrayHeapAllocator>& kmyProperties;
    BSContainer::ForEachResult operator()(const BSScript::PropertyInfo& arInfo) const;
};

namespace BSScript {

class PropertyGroupInfo {
public:
    ~PropertyGroupInfo();
    uint32_t uiRefCount;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;   // 0x20
};

struct PropertyGroupData;

class IComplexType {
public:
    virtual ~IComplexType();
    uint32_t uiRefCount;
};

struct UserFlagInfo { BSFixedString sName; };
struct VariableInfo { BSFixedString sName; uint64_t uiType; uint64_t uiPad; };
struct InitialValue { uint32_t uiVariableIndex; uint64_t uiType; uint64_t uiValue; };
struct PropertyInfo { BSFixedString sName; char cRest[0x40]; };

class ObjectTypeInfo : public IComplexType {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    enum ParentTraversalOrder { kParentsFirst = 0, kNoParents = 1, kParentsLast = 2 };

    struct MergePropertyGroupLambda {
        MergePropertyGroupLambda(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arMerged,
                                 BSTSmartPointer<PropertyGroupInfo>& arUngrouped, ParentTraversalOrder aeOrder)
            : rMerged(arMerged), rUngrouped(arUngrouped), eOrder(aeOrder) {}
        int operator()(PropertyGroupData* const& apData) const;
        BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& rMerged;
        BSTSmartPointer<PropertyGroupInfo>& rUngrouped;
        ParentTraversalOrder eOrder;
    };

    template <class F>
    BSContainer::ForEachResult ForEachProperty(F& arFunctor, ParentTraversalOrder aeTraverseParents) const;

private:
    void MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const;
    static void FindOrCreatePropertyGroupForMerge(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkGroups,
                                                  const BSFixedString& arName, const BSFixedString& arDoc,
                                                  BSTSmartPointer<PropertyGroupInfo>& arGroup);

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<PropertyGroupData*, BSTArrayHeapAllocator> kPropertyGroups;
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
    unsigned int uiInitialState : 7;
    void* pData;
};

extern BSFixedString DAT_14671e610;   // sUngroupedPropertyGroupNameC

}

inline BSContainer::ForEachResult lambda_97faa5deb677ac3050ba9713194352dc::operator()(const BSScript::PropertyInfo& arInfo) const
{
    kmyProperties.Add(arInfo.sName);
    return BSContainer::kContinue;
}

namespace BSScript {

template <class F>
inline BSContainer::ForEachResult ObjectTypeInfo::ForEachProperty(F& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (eLinkedValid == kLinkedValid) {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo)
            eResult = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);
        // the property records follow the user flags, variables and initial values in pData
        const VariableInfo* pVariables = reinterpret_cast<const VariableInfo*>(static_cast<const UserFlagInfo*>(pData) + uiUserFlagCount);
        const InitialValue* pInitialValues = reinterpret_cast<const InitialValue*>(pVariables + uiVariableCount);
        const PropertyInfo* pIter = reinterpret_cast<const PropertyInfo*>(pInitialValues + uiInitialValueCount);
        const PropertyInfo* pEnd = pIter + uiPropertyCount;
        for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter)
            eResult = arFunctor(*pIter);
        if (aeTraverseParents == kParentsLast && pParentTypeInfo && eResult == BSContainer::kContinue)
            eResult = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);
    }
    return eResult;
}

// src: reasoned (thin wrapper over ArrayQuickSortRecursive)
template <class T, class Sorter, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Sorter& arCmp)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        uint32_t uiHi = uiSize - 1;
        if (0 < uiHi) {
            uint32_t uiPivot = FUN_1426f7f90(arArray, arCmp, 0, uiHi);
            if (uiPivot > 0)
                FUN_1426f8090(arArray, arCmp, 0, uiPivot - 1);
            if (uiPivot < arArray.GetSize() - 1)
                FUN_1426f8090(arArray, arCmp, uiPivot + 1, uiHi);
        }
    }
}

// src: PC_PDB_2019 0x1426f74e0
void ObjectTypeInfo::MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const
{
    if (pParentTypeInfo && aeTraverseParents == kParentsFirst)
        pParentTypeInfo->MergePropertyGroupsImpl(arkMergedGroupInfos, aeTraverseParents);

    BSTSmartPointer<PropertyGroupInfo> kungroupedGroup;
    if (kPropertyGroups.GetSize() > 0) {
        MergePropertyGroupLambda kLambda(arkMergedGroupInfos, kungroupedGroup, aeTraverseParents);
        for (PropertyGroupData** pIter = kPropertyGroups.begin(), **pEnd = kPropertyGroups.end(); pIter != pEnd; ++pIter) {
            if (kLambda(*pIter) != BSContainer::kContinue)
                break;
        }
    } else if (uiPropertyCount > 0) {
        BSTArray<BSFixedString, BSTArrayHeapAllocator> kmyProperties;
        lambda_97faa5deb677ac3050ba9713194352dc kFunctor = { kmyProperties };
        ForEachProperty(kFunctor, kNoParents);
        FindOrCreatePropertyGroupForMerge(arkMergedGroupInfos, DAT_14671e610, BSFixedString::QEmptyString(), kungroupedGroup);
        kmyProperties.AppendTo(kungroupedGroup->kPropertyNames);
    }

    if (kungroupedGroup) {
        ArrayQuickSort(kungroupedGroup->kPropertyNames, lambda_129f45fbfa233876f9cae43da2d1e7ac());
    }

    if (pParentTypeInfo && aeTraverseParents == kParentsLast)
        pParentTypeInfo->MergePropertyGroupsImpl(arkMergedGroupInfos, aeTraverseParents);
}

}
}   // namespace f4m_1426f74e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426f7790
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426f7790 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* object);

    void Reset()
    {
        if (T* previous = pPtr) {
            pPtr = 0;
            if (_InterlockedDecrement(&previous->iRefCount) == 0)
                delete previous;
        }
    }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    ~BSTArray();
};

namespace BSScript {
class PropertyGroupInfo {
    friend class ObjectTypeInfo;

    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& docString, uint32_t userFlags)
        : iRefCount(0), sGroupName(name), sDocString(docString), uiUserFlags(userFlags)
    {}

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    long iRefCount;

private:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSTArray<BSFixedString> kProperties;
};

typedef BSTSmartPointer<PropertyGroupInfo> PropertyGroupInfoPtr;
typedef BSTArray<PropertyGroupInfoPtr> PropertyGroupInfoArray;

struct FindPropertyGroup {
    const BSFixedString& groupName;
    PropertyGroupInfoPtr& output;
};

class ObjectTypeInfo {
    static void FindOrCreatePropertyGroupForMerge(PropertyGroupInfoArray& arkMergedGroupInfos,
        const BSFixedString& asGroupName, const BSFixedString& asDocString,
        PropertyGroupInfoPtr& arkOutput);
};
}

extern "C" void FUN_1426f88e0(BSScript::PropertyGroupInfoArray& groups,
    const BSScript::FindPropertyGroup& find);

// src: PC_PDB_2019 0x1426f7790
void BSScript::ObjectTypeInfo::FindOrCreatePropertyGroupForMerge(PropertyGroupInfoArray& arkMergedGroupInfos,
    const BSFixedString& asGroupName, const BSFixedString& asDocString,
    PropertyGroupInfoPtr& arkOutput)
{
    arkOutput.Reset();

    const FindPropertyGroup find = { asGroupName, arkOutput };
    FUN_1426f88e0(arkMergedGroupInfos, find);
    if (!arkOutput.get()) {
        arkOutput = new PropertyGroupInfo(asGroupName, asDocString, 0);
        arkMergedGroupInfos.Add(arkOutput);
    }
}
}   // namespace f4m_1426f7790
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426f7e90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1426f7e90 {
// src: PC_PDB_2019 0x1426f7e90
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arSource);

    void* pData;
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo<BSFixedString, BSTArrayHeapAllocator>(
    BSTArray<BSFixedString, BSTArrayHeapAllocator>&) const;
}   // namespace f4m_1426f7e90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
