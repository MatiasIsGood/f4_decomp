// src/f4staging/f4blk_140aa0000_a_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"

// @f4 0x140aaa6c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aaa6c0 {
// HUDRadiationModel::ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*)
// src: PC_PDB_2019 0x140aaa6c0
// src: PDB 1.10.155 (class, struct, member, parameter, local and enumerator names of the stand-in types; untouched ranges
// are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0> class BSTEventSource;

enum BSEventNotifyControl : int
{
    Continue = 0,
    Stop = 1
};

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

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

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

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

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiNewIndex, 1, aValue);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory);
    void RemoveFast(unsigned int, unsigned int);

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }
};

template <class T, int ELEMENT_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ELEMENT_COUNT> >
{
};

template <class T, class TSought>
struct ArrayEqualFunctor
{
    bool operator()(const T& arElement, const TSought& arKey) const { return arElement == arKey; }
};

template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

class ActorValueInfo
{
public:
    bool operator==(const ActorValueInfo* apInfo) const { return this == apInfo; }
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo& QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }

private:
    uint8_t unknown000[0x1d0];
    ActorValueInfo* pRADS;                       // 1d0
    uint8_t unknown1d8[0x128];
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 300
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        uint8_t unknown00[0x68];
        ActorValueInfo* pPrimaryAV;     // 68
        uint8_t unknown70[0x18];
        ActorValueInfo* pSecondaryAV;   // 88
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }
    const ActorValueInfo* QSecondaryAV() const { return data.pSecondaryAV; }
    const ActorValueInfo* GetResistanceVariable() const;

protected:
    uint8_t unknown00[0x70];
    EffectSettingData data;   // 70
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    enum ActiveEffectFlags : int
    {
        INACTIVE = 0x8000
    };

    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    bool IsFlagSet(ActiveEffectFlags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool IsActive() const { return !IsFlagSet(INACTIVE); }

private:
    uint8_t unknown0c[0x78];
    unsigned int uiFlags;   // 84
};

class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

protected:
    uint8_t unknown00[0x18];
    unsigned __int64 uiLastTime;   // 18
};

// a .data global with no name in the shared map: the application timer (appTimer, src: PDB 1.10.155)
extern BSTimer DAT_145b5b6c0;

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int auiCountdownMS)
    {
        StartTime = DAT_145b5b6c0.QTimeMS();
        EndTime = DAT_145b5b6c0.QTimeMS() + auiCountdownMS;
        IsActive = true;
    }

private:
    unsigned __int64 StartTime;   // 0
    unsigned __int64 EndTime;     // 8
    bool IsActive;                // 10
};

struct PlayerRadiationDamageData
{
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);
    bool operator==(const PlayerRadiationDamageData& arRHS) const;
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
};

namespace PlayerActiveEffectChanged
{
    enum Status : int
    {
        ADDED = 0,
        REMOVED = 1,
        ACTIVE_STATUS_CHANGED = 2
    };

    struct Event
    {
        BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
        Status eStatus;                                                             // 8
    };
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDRadiationModel();

private:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*);
    void AddActiveEffect(const PlayerRadiationDamageData& arDamageData);
    void RemoveActiveEffect(const PlayerRadiationDamageData& arDamageData);

    uint8_t unknown010[0xe8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;   // f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;       // 188
    CountdownTimer RadsSoundTimer;                                       // 218
    CountdownTimer RadWarningDisplayTimer;                               // 230
    CountdownTimer IngestionRadiationTimer;                              // 248
    uint8_t unknown260[0x8];
    unsigned int CurrSoundTier;                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                 // 26c
};

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) :
    spEffect(arspEffect)
{
}

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData& arRHS) const
{
    return spEffect == arRHS.spEffect;
}

bool PlayerRadiationDamageData::IsActive() const
{
    return spEffect != nullptr && spEffect->IsActive();
}

bool PlayerRadiationDamageData::IsRadsEffect() const
{
    bool bRadsEffect = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bRadsEffect = ActorValue::QRADS() == pSetting->QPrimaryAV() || ActorValue::QRADS() == pSetting->QSecondaryAV();
    }
    return bRadsEffect;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const
{
    bool bIngestionDamage = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == pSetting->GetResistanceVariable();
    }
    return bIngestionDamage;
}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PlayerRadiationDamageData damageData(arEvent.spEffect);
    if (damageData.IsRadsEffect())
    {
        switch (arEvent.eStatus)
        {
        case PlayerActiveEffectChanged::ADDED:
            if (damageData.IsActive())
            {
                AddActiveEffect(damageData);
            }
            break;

        case PlayerActiveEffectChanged::REMOVED:
            if (damageData.IsActive())
            {
                RemoveActiveEffect(damageData);
            }
            break;

        case PlayerActiveEffectChanged::ACTIVE_STATUS_CHANGED:
            if (damageData.IsActive())
            {
                AddActiveEffect(damageData);
            }
            else
            {
                RemoveActiveEffect(damageData);
            }
            break;
        }
    }
    return Continue;
}

// @f4-second-body 0x140aaa960
// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage())
    {
        if (!bAccumulateInstantDamage.uValue.b)
        {
            IngestionDamageA.Clear(true);
        }
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.uValue.u);
    }
    else
    {
        const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
        if (uiFoundIndex == 0xFFFFFFFF)
        {
            EnvironmentalDamageA.Add(arDamageData);
        }
    }
}

// @f4-second-body 0x140aaaac0
// src: PC_PDB_2019 0x140aaaac0
void HUDRadiationModel::RemoveActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);

    const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
    if (uiFoundIndex != 0xFFFFFFFF)
    {
        EnvironmentalDamageA.RemoveFast(uiFoundIndex, 1);
    }
}
}   // namespace f4m_140aaa6c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aaa800
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140aaa800 {
// HUDRadiationModel::AcquireActiveRadiationEffects()
// src: PC_PDB_2019 0x140aaa800
// src: PDB 1.10.155 (class, struct, member, parameter, local and enumerator names of the stand-in types; untouched ranges
// are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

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

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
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

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiNewIndex, 1, aValue);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory);

    template <class TCallback>
    BSContainer::ForEachResult ForEach(TCallback& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }
};

template <class T, int ELEMENT_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ELEMENT_COUNT> >
{
};

template <class T, class TSought>
struct ArrayEqualFunctor
{
    bool operator()(const T& arElement, const TSought& arKey) const { return arElement == arKey; }
};

template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

class ActorValueInfo
{
public:
    bool operator==(const ActorValueInfo* apInfo) const { return this == apInfo; }
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo& QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }

private:
    uint8_t unknown000[0x1d0];
    ActorValueInfo* pRADS;                       // 1d0
    uint8_t unknown1d8[0x128];
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 300
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        uint8_t unknown00[0x68];
        ActorValueInfo* pPrimaryAV;     // 68
        uint8_t unknown70[0x18];
        ActorValueInfo* pSecondaryAV;   // 88
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }
    const ActorValueInfo* QSecondaryAV() const { return data.pSecondaryAV; }
    const ActorValueInfo* GetResistanceVariable() const;

protected:
    uint8_t unknown00[0x70];
    EffectSettingData data;   // 70
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    enum ActiveEffectFlags : int
    {
        INACTIVE = 0x8000
    };

    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    bool IsFlagSet(ActiveEffectFlags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool IsActive() const { return !IsFlagSet(INACTIVE); }

private:
    uint8_t unknown0c[0x78];
    unsigned int uiFlags;   // 84
};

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

class TESObjectREFR : public TESForm
{
protected:
    virtual ~TESObjectREFR();

private:
    uint8_t unknown020[0xf0];
};

class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual ~Actor();
};

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* m_pObject;
};

class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

protected:
    uint8_t unknown00[0x18];
    unsigned __int64 uiLastTime;   // 18
};

// a .data global with no name in the shared map: the application timer (appTimer, src: PDB 1.10.155)
extern BSTimer DAT_145b5b6c0;

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int auiCountdownMS)
    {
        StartTime = DAT_145b5b6c0.QTimeMS();
        EndTime = DAT_145b5b6c0.QTimeMS() + auiCountdownMS;
        IsActive = true;
    }

private:
    unsigned __int64 StartTime;   // 0
    unsigned __int64 EndTime;     // 8
    bool IsActive;                // 10
};

struct PlayerRadiationDamageData
{
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);
    bool operator==(const PlayerRadiationDamageData& arRHS) const;
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
};

namespace PlayerActiveEffectChanged
{
    struct Event;
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDRadiationModel();

private:
    void AcquireActiveRadiationEffects();
    void AddActiveEffect(const PlayerRadiationDamageData& arDamageData);

    uint8_t unknown010[0xe8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;   // f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;       // 188
    CountdownTimer RadsSoundTimer;                                       // 218
    CountdownTimer RadWarningDisplayTimer;                               // 230
    CountdownTimer IngestionRadiationTimer;                              // 248
    uint8_t unknown260[0x8];
    unsigned int CurrSoundTier;                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                 // 26c
};

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) :
    spEffect(arspEffect)
{
}

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData& arRHS) const
{
    return spEffect == arRHS.spEffect;
}

bool PlayerRadiationDamageData::IsActive() const
{
    return spEffect != nullptr && spEffect->IsActive();
}

bool PlayerRadiationDamageData::IsRadsEffect() const
{
    bool bRadsEffect = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bRadsEffect = ActorValue::QRADS() == pSetting->QPrimaryAV() || ActorValue::QRADS() == pSetting->QSecondaryAV();
    }
    return bRadsEffect;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const
{
    bool bIngestionDamage = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == pSetting->GetResistanceVariable();
    }
    return bIngestionDamage;
}

void HUDRadiationModel::AcquireActiveRadiationEffects()
{
    if (DAT_145aa4388)
    {
        auto addRadsEffect = [this](const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) -> BSContainer::ForEachResult
        {
            PlayerRadiationDamageData damageData(arspEffect);
            if (damageData.IsActive() && damageData.IsRadsEffect())
            {
                AddActiveEffect(damageData);
            }
            return BSContainer::Continue;
        };
        DAT_145aa4388->ForEachActiveEffect(addRadsEffect);
    }
}

// @f4-second-body 0x140aaa960
// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage())
    {
        if (!bAccumulateInstantDamage.uValue.b)
        {
            IngestionDamageA.Clear(true);
        }
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.uValue.u);
    }
    else
    {
        const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
        if (uiFoundIndex == 0xFFFFFFFF)
        {
            EnvironmentalDamageA.Add(arDamageData);
        }
    }
}
}   // namespace f4m_140aaa800
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
