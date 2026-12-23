// src/f4staging/f4blk_140b20000_5_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140b25290
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b25290 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x140b25290 (the lambda's call operator, its parameters and captures)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESBoundObject;
class BGSInventoryItem;
class TESObjectREFR;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal: its members)
struct BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// src: PDB 1.10.155 (struct BSTTuple: its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace Scaleform
{
    class RefCountImpl
    {
    public:
        void AddRef();
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apValue, void* apData);
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool PushBack(void* apData, const Value& arValue);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Boolean = 0x02,
                VT_UInt = 0x04,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            void SetUInt(unsigned long v)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = v;
            }

            void SetString(const char* p)
            {
                ChangeType(VT_String);
                mValue.pString = p;
            }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
            }

            bool PushBack(const Value& val)
            {
                return pObjectInterface->PushBack(mValue.pData, val);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void ChangeType(ValueType type)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = type;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        // src: PDB 1.10.155 (class Movie: its reference-counted base, Release and CreateObject)
        class Movie : public RefCountImpl
        {
        public:
            void Release();
            // Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
            void FUN_1420ff480(Value* apValue, const char* apName, const Value* apArgs, unsigned int auiArgCount);
        };
    }

    // src: PDB 1.10.155 (class template Ptr: its member, the constructors and the destructor)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(T* apObject)
        {
            if (apObject) apObject->AddRef();
            pObject = apObject;
        }
        Ptr(T& arObject)
        {
            arObject.AddRef();
            pObject = &arObject;
        }
        ~Ptr()
        {
            if (pObject) pObject->Release();
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PC_PDB_2019 0x1401599b0 (GetFullName); src: PDB 1.10.155 (class)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0; src: PDB 1.10.155 (its members)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, the count, begin, end,
// operator[], AddUninitialized, Add, Clear and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class BSScrapArray: the scrap array over the kit's scrap allocator and base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x1401a5f80 (GetScratchItem); src: PDB 1.10.155 (members)
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (members)
class ContainerObject
{
public:
    uint8_t unknown000[0x18];
};

namespace
{
    class MiscItemFinder;
}

// The lambda of TESObjectREFR::ForEachInventoryItem, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders. It is at namespace scope here, as the header template's lambda is; its
// call operator is declared only: it runs only inside the declared-only FUN_140b2b4d0 instance below.
struct MiscItemContainerVisit
{
    BGSInventoryItem& rScratchItem;
    const MiscItemFinder& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const;
};

// src: PDB 1.10.155 (class)
class TESContainer
{
public:
    // TESContainer::ForEachContainerObject over the closure of ForEachInventoryItem's lambda (src: PDB 1.10.155): the one instance
    // this unit calls; the shared map has no name for it.
    BSContainer::ForEachResult FUN_140b2b4d0(const MiscItemContainerVisit& arFunc);
};

// src: PDB 1.10.155 (members, the member template ForEach)
class BGSInventoryList
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    float fCachedWeight;                                      // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    mutable BSReadWriteLock RWLock;                           // 78
};

// src: PDB 1.10.155 (bases; the member at 0xf8, the size 0x110; HasContainer and the member template ForEachInventoryItem)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* FUN_1404011f0() const;

    template <class TFunctor>
    void ForEachInventoryItem(TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = FUN_1404011f0();
            if (pContainer)
            {
                BGSInventoryItem& rScratchItem = BGSInventoryItem::GetScratchItem();
                const MiscItemContainerVisit itemVisit = { rScratchItem, arFunctor };
                pContainer->FUN_140b2b4d0(itemVisit);
            }
        }
    }

    uint8_t unknown030[0xc8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (the nested struct ModChoiceData with its member at 0x10; the members at 0x40, 0xe0, 0x250, 0x2d0 and 0x2e8;
// GenerateBestRecipe; the size, 0x340)
class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        uint8_t unknown000[0x10];
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;  // 10
        uint8_t unknown018[0x20];
    };

    bool GenerateBestRecipe(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                            const BGSInventoryList& arInventoryList,
                            BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arRequiredItems);

    uint8_t unknown000[0x40];
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;  // 40
    uint8_t unknown048[0x98];
    NiPointer<TESObjectREFR> spSharedContainerRef;  // e0
    uint8_t unknown0e8[0x168];
    BGSInventoryList OptimizedAutoBuildInv;                                       // 250
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;                // 2d0
    unsigned int uiModChoiceIndex;                                                // 2e8
    uint8_t unknown2ec[0x54];
};

// src: PDB 1.10.155 (base; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
};

namespace
{
    // src: PDB 1.10.155 (class, members, the constructor with its parameters, QAccountedFor and the call operator)
    class MiscItemFinder
    {
    public:
        MiscItemFinder(ExamineMenu& arExamineMenu, TESBoundObject* apIngredient, Scaleform::GFx::Value* apOutArray,
                        Scaleform::GFx::Movie* arUIMovie, unsigned int auiCount,
                       BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                       const BGSInventoryList& arOptimizedList)
            : pSearchIngredient(apIngredient), pOutItemsA(apOutArray), pUIMovie(arUIMovie), uiCount(auiCount), uiAccountedFor(0)
        {
            arExamineMenu.GenerateBestRecipe(apRequiredItems, arOptimizedList, RequiredItems);
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
        unsigned int QAccountedFor() { return uiAccountedFor; }

        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > RequiredItems;  // 00
        TESBoundObject* pSearchIngredient;                                     // 20
        Scaleform::GFx::Value* pOutItemsA;                                     // 28
        Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;                        // 30
        unsigned int uiCount;                                                  // 38
        unsigned int uiAccountedFor;                                           // 3c
    };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders.
// src: PDB 1.10.155 (the captured locals' names)
class lambda_a53904bf36f58ee2e3a05f6d6e838a85
{
public:
    ExamineMenu* __this;                        // 00
    Scaleform::GFx::Value& itemArray;           // 08
    unsigned int& uicount;                      // 10
    Scaleform::GFx::Value& categoryName;        // 18

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const;
};

// src: PDB 1.10.155 0x140b25290 (the lambda's call operator)
BSContainer::ForEachResult lambda_a53904bf36f58ee2e3a05f6d6e838a85::operator()(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm->IsBoundObject())
    {
        const char* pFullName = TESFullName::GetFullName(apForm);  // Q14: the form's full name for the length test, kept for the bytes (1073 B with it, 1079 B without; the PDB lists no such local)
        if (strlen(pFullName))
        {
            MiscItemFinder invfunc(*__this, static_cast<TESBoundObject*>(apForm), &itemArray, __this->pUIMovie, uicount,
                                   __this->ModChoiceArray[__this->uiModChoiceIndex].pRequiredItems, __this->OptimizedAutoBuildInv);
            __this->spSharedContainerRef->ForEachInventoryItem(invfunc, false);

            Scaleform::GFx::Value tmpObj;
            __this->pUIMovie->FUN_1420ff480(&tmpObj, 0, 0, 0);
            Scaleform::GFx::Value tmpVal;
            tmpVal.SetString(TESFullName::GetFullName(apForm));
            tmpObj.SetMember("text", tmpVal);
            tmpVal.SetUInt(auiCount);
            tmpObj.SetMember("requiredCount", tmpVal);
            tmpVal.SetUInt(invfunc.QAccountedFor());
            tmpObj.SetMember("accountedFor", tmpVal);
            tmpVal.SetUInt(apForm->iFormID);
            tmpObj.SetMember("componentFormID", tmpVal);
            tmpObj.SetMember("enabled", Scaleform::GFx::Value(true));
            categoryName.PushBack(tmpObj);
        }
    }
    ++uicount;
    return BSContainer::Continue;
}
}   // namespace f4m_140b25290
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b25af0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b25af0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b25af0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class TESBoundObject;
class TESObjectMISC;
struct GiveSpareInnerVisit;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal: its members)
namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

// src: PDB 1.10.155 (struct BSTTuple: its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}

    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140080790 (the destructor); src: PDB 1.10.155 (base; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ~ExtraDataList();

    uint8_t unknown004[0x24];
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, the count, begin, end,
// operator[], AddUninitialized, Add, Clear, the member template CopyTo and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    unsigned int QSize() const { return size; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    template <class TItem, class TAllocator2>
    bool CopyTo(BSTArray<TItem, TAllocator2>& arDestArray) const;

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    BSContainer::ForEachResult FUN_140b2ad50(const GiveSpareInnerVisit& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor.FUN_140b26300(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (class BSScrapArray: the scrap array over the kit's scrap allocator and base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PC_PDB_2019 0x1401fb000 (AdjustComponentCount)
namespace Workshop
{
    unsigned int AdjustComponentCount(bool abRepairing, unsigned int auiCount);
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the first lambda of GiveSpareChangeToPlayer, at namespace scope; its call operator is
// reached through the declared-only FUN_140b25f50 below: it runs only inside BGSTypedFormValuePair::ForEachPair's instance over it.
struct GiveSpareSourceVisit
{
    GiveSpareSourceVisit(BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arComponentSourcesA)
        : componentSourcesA(arComponentSourcesA)
    {
    }

    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& componentSourcesA;

    BSContainer::ForEachResult FUN_140b25f50(TESForm* apForm, unsigned int auiCount) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the inner lambda of the second lambda of GiveSpareChangeToPlayer, at namespace scope; its
// call operator is reached through the declared-only FUN_140b26300 below.
struct GiveSpareInnerVisit
{
    GiveSpareInnerVisit(TESForm*& arApForm, unsigned int& arAuiCount, unsigned int& arRequired,
                        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpareChangeCounts)
        : apForm(arApForm), auiCount(arAuiCount), required(arRequired), spareChangeCounts(arSpareChangeCounts)
    {
    }

    TESForm*& apForm;
    unsigned int& auiCount;
    unsigned int& required;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    BSContainer::ForEachResult FUN_140b26300(BSTTuple<TESBoundObject*, unsigned int> arItem) const;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the
// checker binds only placeholders. It is the second lambda of GiveSpareChangeToPlayer, at namespace scope; the game inlines its
// call operator into this function, so its body is written here.
struct GiveSpareRequiredVisit
{
    GiveSpareRequiredVisit(bool& arRepairing, BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& arComponentSourcesA,
                           BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpareChangeCounts)
        : aRepairing(arRepairing), componentSourcesA(arComponentSourcesA), spareChangeCounts(arSpareChangeCounts)
    {
    }

    bool& aRepairing;
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& componentSourcesA;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const
    {
        auiCount = Workshop::AdjustComponentCount(aRepairing, auiCount);
        unsigned int required = 0;
        componentSourcesA.FUN_140b2ad50(GiveSpareInnerVisit(apForm, auiCount, required, spareChangeCounts));
        return BSContainer::Continue;
    }
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (the function template ForEachPair)
    template <class TFunctor>
    __forceinline void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
    {
        if (apPairs)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apPairs->begin(), iterEnd = apPairs->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunc((*iter).First, (*iter).Second.i) == BSContainer::Stop) break;
            }
        }
    }

    // src: PDB 1.10.155 0x140b2d930 (ForEachPair over the first lambda): the one instance this unit inlines over that closure, the
    // shared map having no name for the lambda-typed instance.
    inline void FUN_140b2d930(const GiveSpareSourceVisit& arFunc,
                              const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
    {
        if (apPairs)
        {
            for (BSTArrayConstIterator<BSTTuple<TESForm*, SharedVal> > iter = apPairs->begin(), iterEnd = apPairs->end();
                 iter != iterEnd; ++iter)
            {
                if (arFunc.FUN_140b25f50((*iter).First, (*iter).Second.i) == BSContainer::Stop) break;
            }
        }
    }
}

// src: PDB 1.10.155 (base; the member at 0x98; the size, 0xa8)
class BGSComponent : public TESBoundObject
{
public:
    TESObjectMISC* GetScrapItem() const { return pScrapItem; }

    uint8_t unknown068[0x30];
    TESObjectMISC* pScrapItem;  // 98
};

// src: PDB 1.10.155 (base; the member at 0x158; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;  // 158
};

struct INSTANCE_FILTER;

// src: PDB 1.10.155 (base; the size, 0x110; AddInventoryItem)
class TESObjectREFR : public TESForm
{
public:
    void AddInventoryItem(TESBoundObject* apObject,
                          BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtraData, unsigned int auiCount,
                          TESObjectREFR* apOtherContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apSourceContainer);

    uint8_t unknown020[0xf0];
};

struct GiveSpareCountVisit
{
    GiveSpareCountVisit(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& arReq, unsigned int& arCount,
                        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& arSpare)
        : apRequiredItems(arReq), uiCount(arCount), spareChangeCounts(arSpare)
    {
    }

    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>*& apRequiredItems;
    unsigned int uiCount;
    BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator>& spareChangeCounts;

    __forceinline BSContainer::ForEachResult operator()(TESForm* apForm, unsigned int auiCount) const
    {
        bool bRequired = false;
        if (apRequiredItems)
        {
            for (BSTArrayIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > reqIter = apRequiredItems->begin(),
                 reqEnd = apRequiredItems->end(); reqIter != reqEnd; ++reqIter)
            {
                bRequired = (*reqIter).First == apForm;
                if (bRequired) break;
            }
        }
        if (!bRequired) spareChangeCounts.Add(BSTTuple<TESForm*, unsigned int>(apForm, uiCount * auiCount));
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 0x140b25af0 (the function, its parameters and locals)
namespace nsWorkbenchUtils
{
    void GiveSpareChangeToPlayer(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequiredItems,
                                 BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& aUseItems, TESObjectREFR& arRefToReceiveComponents,
                                 bool aRepairing)
    {
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > componentSourcesA;
        aUseItems.CopyTo(componentSourcesA);

        BGSTypedFormValuePair::FUN_140b2d930(GiveSpareSourceVisit(componentSourcesA), apRequiredItems);

        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > spareChange;
        BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator> spareChangeCounts;
        BGSTypedFormValuePair::ForEachPair(GiveSpareRequiredVisit(aRepairing, componentSourcesA, spareChangeCounts),
                                           apRequiredItems);

        for (BSTArrayIterator<BSTTuple<TESBoundObject*, unsigned int> > iter = componentSourcesA.begin(),
                                                                              iterEnd = componentSourcesA.end();
             iter != iterEnd; ++iter)
        {
            TESForm* pOuterForm = (*iter).First;
            unsigned int uiCount = (*iter).Second;
            GiveSpareCountVisit kVisit(apRequiredItems, uiCount, spareChangeCounts);
            if (pOuterForm->cFormType == 0x23)
            {
                TESObjectMISC* pMisc = static_cast<TESObjectMISC*>(pOuterForm);
                BGSTypedFormValuePair::ForEachPair(kVisit, pMisc->pComponentDataA);
            }
        }

        TESObjectREFR* pDestRef = &arRefToReceiveComponents;
        for (BSTArrayIterator<BSTTuple<TESForm*, unsigned int> > iter = spareChangeCounts.begin(),
                                                                       iterEnd = spareChangeCounts.end();
             iter != iterEnd; ++iter)
        {
            TESForm* pSpareForm = (*iter).First;
            TESBoundObject* pItem = (pSpareForm && pSpareForm->cFormType == 0x8) ? static_cast<BGSComponent*>(pSpareForm)->GetScrapItem() : 0;
            if (!pItem)
            {
                if (pSpareForm)
                    pItem = static_cast<TESBoundObject*>(pSpareForm);
            }
            if (pItem)
                pDestRef->AddInventoryItem(pItem,
                                                          BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(),
                                                          (*iter).Second, 0, 0, 0);
        }
    }
}
}   // namespace f4m_140b25af0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
