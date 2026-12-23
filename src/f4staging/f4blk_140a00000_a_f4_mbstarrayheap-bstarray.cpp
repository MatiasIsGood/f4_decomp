// src/f4staging/f4blk_140a00000_a_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140a0a740
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140a0a740 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140a0a740 (function name and the local)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison and the dereference)
template <class T>
class BSTArrayConstIterator
{
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer)
template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + SIZE];
    } ExtendedBuffer;
};

class ActiveEffect;

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    template <class TCallback>
    BSContainer::ForEachResult ForEach(TCallback& functor);
};

// src: PDB 1.10.155 (class ActiveEffect: its reference-counted base and flags)
class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();

private:
    uint8_t unknown00c[0x78];
    unsigned int uiFlags;   // 84
};

// src: PDB 1.10.155 (class ActiveEffectList: members and the member template ForEach)
class ActiveEffectList
{
public:
    template <class TCallback>
    void ForEach(TCallback& arFunctor)
    {
        ++ucIterating;
        DataA.ForEach(arFunctor);
        --ucIterating;
    }

private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;   // 0
    unsigned char ucIterating;                                                                               // 18
};

class TESObjectREFR;

// src: PDB 1.10.155 (class MagicTarget: virtual slots and the member template ForEachActiveEffect)
class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;

    template <class TCallback>
    void ForEachActiveEffect(TCallback& arFunc)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunc);
    }

private:
    uint8_t unknown08[0x10];
};

// src: PDB 1.10.155 (base; the size, 0x110)
class TESObjectREFR : public TESForm
{
protected:
    virtual ~TESObjectREFR();

private:
    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (bases)
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual ~Actor();
};

// src: PDB 1.10.155 (base)
class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

// src: PDB 1.10.155 (member, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

namespace PlayerActiveEffectChanged
{
    struct Event;
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    // src: PDB 1.10.155 (class)
    class UIDebugLogger_NoOp
    {
    };
}

// src: PDB 1.10.155 (bases, the member function; the size, 0x460)
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDActiveEffectsModel();

private:
    void PopulateActiveEffects();

    uint8_t unknown010[0x450];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of PopulateActiveEffects: its captured this)
struct AddActiveRadiationEffectsVisit
{
    HUDActiveEffectsModel* pThis;

    // <lambda_7136aa7daa797b028adedcd7ff014b98>::operator() (src: PDB 1.10.155): the shared map has no name at this address.
    BSContainer::ForEachResult FUN_140a0ac00(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) const;
};

// src: PDB 1.10.155 (BSTArray::ForEach, the instance for this function's lambda; the game inlines it)
template <>
template <>
inline BSContainer::ForEachResult BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ForEach<AddActiveRadiationEffectsVisit>(
    AddActiveRadiationEffectsVisit& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArrayIterator<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        eResult = functor.FUN_140a0ac00(*iter);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

void HUDActiveEffectsModel::PopulateActiveEffects()
{
    if (DAT_145aa4388)
    {
        AddActiveRadiationEffectsVisit addActiveRadiationEffectsFunc = { this };
        DAT_145aa4388->ForEachActiveEffect(addActiveRadiationEffectsFunc);
    }
}
}   // namespace f4m_140a0a740
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
