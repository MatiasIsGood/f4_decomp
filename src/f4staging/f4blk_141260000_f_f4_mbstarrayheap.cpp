// src/f4staging/f4blk_141260000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <new>
#include <type_traits>

// @f4 0x14126f6c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14126f6c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14126f6c0 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in
// types; untouched ranges are gaps named by their offset)

class ButtonEvent;
class InputEvent;
struct QuickContainerStateEvent;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString and its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// The symbol information lists no equality operator for this class; the comparison the game
// makes is on the interned entry pointers, written here as a free inline operator.
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class BSFixedStringCS and its member)
class BSFixedStringCS
{
public:
    BSFixedStringCS();
    ~BSFixedStringCS();

    BSStringPool::Entry* pData;
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204b250
    const BSFixedString& QFavoritesMenu();
}

namespace UserEvents
{
    // src: PC_PDB_2019 0x141275d90
    const BSFixedString& QQuickkeys();
    // src: PC_PDB_2019 0x141275d30
    const BSFixedString& QQuickkeyUp();
    // src: PC_PDB_2019 0x141275c10
    const BSFixedString& QQuickkeyDown();
    // src: PC_PDB_2019 0x141275c70
    const BSFixedString& QQuickkeyLeft();
    // src: PC_PDB_2019 0x141275cd0
    const BSFixedString& QQuickkeyRight();
}

namespace Workshop
{
    // src: PC_PDB_2019 0x1401ef270
    bool QEnabled();
}

// src: PDB 1.10.155 (enumeration ACTOR_LIFE_STATE)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
    ACTOR_LIFE_STATE_REANIMATE = 4,
    ACTOR_LIFE_STATE_RECYCLE = 5,
    ACTOR_LIFE_STATE_RESTRAINED = 6,
    ACTOR_LIFE_STATE_ESSENTIAL_DOWN = 7,
    ACTOR_LIFE_STATE_BLEEDOUT = 8
};

// src: PDB 1.10.155 (class ActorState: the state fields)
class ActorState
{
public:
    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    uint8_t unknown000[0x8];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
    unsigned int : 10;
};

// src: PDB 1.10.155 (class, the second base; the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class, the first base; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xf0];
};

// src: PDB 1.10.155 (class, bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PDB 1.10.155 (class PlayerCharacter: its base Actor)
class PlayerCharacter : public Actor
{
};

// src: PDB 1.10.155 (class template BSUntypedPointerHandle: its member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (class InventoryItemDisplayData: the first member; the size, 0x18)
class InventoryItemDisplayData
{
public:
    BSFixedStringCS ItemName;

    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the destructor)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer
// union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and
// QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (enumeration QuickContainerMode; no enumerator is used here)
enum QuickContainerMode
{
    LOOT = 0,
    TEAMMATE = 1,
    POWER_ARMOR = 2,
    TURRET = 3,
    WORKSHOP = 4,
    CRAFTING = 5,
    STEALING = 6,
    STEALING_POWER_ARMOR = 7
};

// src: PC_PDB_2019 0x140a8f960 (the copy constructor); src: PDB 1.10.155 (struct, members)
struct QuickContainerStateData
{
    QuickContainerStateData(const QuickContainerStateData& arOther);

    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;              // 00
    BSPointerHandle<TESObjectREFR> hContainerRef;                      // 88
    BSPointerHandle<TESObjectREFR> hInventoryRef;                      // 8c
    BSFixedStringCS AButtonText;                                       // 90
    BSFixedString ContainerName;                                       // 98
    BSFixedStringCS PerkButtonText;                                    // a0
    int SelectedClipIndex;                                             // a8
    QuickContainerMode eMode;                                          // ac
    bool PerkButtonEnabled;                                            // b0
    bool IsNewContainer;                                               // b1
    bool AddedDroppedItems;                                            // b2
    bool IsLocked;                                                     // b3
    bool ButtonAEnabled;                                               // b4
    bool ButtonXEnabled;                                               // b5
    bool RefreshContainerSize;                                         // b6
    bool ContainerActivated;                                           // b7
};

// src: PDB 1.10.155 (class template BSTOptional: aligned buffer, hasValue and members)
template <class TOptVal>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : hasValue(false)
    {
        if (arOther.hasValue)
        {
            Create(arOther.QValue());
        }
    }
    ~BSTOptional()
    {
        if (hasValue)
        {
            DestructValue();
        }
    }

    void ClearValue() { DestructValue(); }
    TOptVal& QValue() { return *static_cast<TOptVal*>(QBuffer()); }
    const TOptVal& QValue() const { return *static_cast<const TOptVal*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

    void Create(const TOptVal& arValue)
    {
        new (QBuffer()) TOptVal(arValue);
        OnCreated();
    }
    void DestructValue()
    {
        QValue().~TOptVal();
        OnDestructed();
    }
    const void* QBuffer() const { return &AlignedBuffer; }
    void* QBuffer() { return &AlignedBuffer; }
    void OnCreated() { hasValue = true; }
    void OnDestructed() { hasValue = false; }

    typename std::aligned_storage<sizeof(TOptVal), std::alignment_of<TOptVal>::value>::type AlignedBuffer;
    bool hasValue;
};

// src: PDB 1.10.155 (class template BSTValueEventSink over the kit's BSTEventSink, with
// BSTEventValueData, CopyEventData and DataLock)
template <class TEvent>
class BSTValueEventSink : public BSTEventSink<TEvent>
{
public:
    struct BSTEventValueData
    {
        BSTOptional<QuickContainerStateData> OptionalValue;
        bool EventReceived;
    };

    // src: PDB 1.10.155 (BSTEventValueData CopyEventData(void) const); the game inlines it into its
    // callers.
    BSTEventValueData CopyEventData() const
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        return EventDataStruct;
    }

    BSTEventValueData EventDataStruct;
    mutable BSSpinLock DataLock;
};

// src: PDB 1.10.155 (class template, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class UI: the member at 0x1e0, QMenuModeCount and GetMenuOpen)
class UI
{
public:
    unsigned int QMenuModeCount() const { return uiMenuMode; }
    bool GetMenuOpen(const BSFixedString& arMenuName);

    uint8_t unknown000[0x1e0];
    unsigned int uiMenuMode;  // 1e0
    uint8_t unknown1e4[0x6c];
};

// src: PC_PDB_2019 0x141b20d70 (OtherEventEnabled); src: PDB 1.10.155 (class)
class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

// src: PC_PDB_2019 0x140f42a90 (QAllowChangePOV); src: PDB 1.10.155 (class)
class PlayerControls
{
public:
    bool QAllowChangePOV() const;
};

// src: PC_PDB_2019 0x14124e7f0 (QCameraEquals); src: PDB 1.10.155 (class, QCameraEquals; its
// private access and this function's call imply the friend line below)
class PlayerCamera
{
private:
    bool QCameraEquals(unsigned int auiState) const;

    friend class FavoritesManager;
};

// src: PDB 1.10.155 (class InputEvent: virtual slots 0 to 2)
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (class BSInputEventReceiver: virtual slot 0; the size, 0x10)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent* apEvent) = 0;

    unsigned int uiCurrInputTimeCount;  // 08
    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (class BSInputEventUser: virtual slots 0 to 2; the member at 0x08; the size,
// 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool InputEventHandlingEnabled;     // 08
    uint8_t unknown009[0x7];
};

// src: PDB 1.10.155 (class BSInputEventSingleUser: bases)
class BSInputEventSingleUser : public BSInputEventReceiver, public BSInputEventUser
{
};

// src: PDB 1.10.155 (class FavoritesManager: base and the members at their offsets; the
// intermediate bases and untouched members are one gap)
class FavoritesManager : public BSInputEventSingleUser
{
public:
    // src: PDB 1.10.155 (enumeration FAVORITE_SLOT)
    enum FAVORITE_SLOT
    {
        FS_LEFT_3 = 0,
        FS_LEFT_2 = 1,
        FS_LEFT_1 = 2,
        FS_RIGHT_1 = 3,
        FS_RIGHT_2 = 4,
        FS_RIGHT_3 = 5,
        FS_UP_3 = 6,
        FS_UP_2 = 7,
        FS_UP_1 = 8,
        FS_DOWN_1 = 9,
        FS_DOWN_2 = 10,
        FS_DOWN_3 = 11,
        FS_COUNT = 12
    };

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);

private:
    FAVORITE_SLOT GetQuickkeyIndexFromString(const BSFixedString&);

public:
    uint8_t unknown020[0x1d0];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerMode;  // 1f0
    uint8_t unknown2c8[0x8];
};

// The singletons' instance pointers, each read at its use through its placeholder: the
// zero-initialised static pinstanceS of each singleton base (src: PDB 1.10.155), which the game
// reads where the code calls QInstance().
extern UI* DAT_1458d0898;                      // UI's pinstanceS (src: PDB 1.10.155)
extern BSInputEnableManager* DAT_1458d0780;    // BSInputEnableManager's pinstanceS (src: PDB 1.10.155)
extern PlayerControls* DAT_1459da218;         // PlayerControls's pinstanceS (src: PDB 1.10.155)
extern PlayerCamera* DAT_1458ceb28;           // PlayerCamera's pinstanceS (src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;  // the player (pPlayer, src: PDB 1.10.155)

bool FavoritesManager::ShouldHandleEvent(const InputEvent* apEvent)
{
    UI* pUI = DAT_1458d0898;
    const bool bCanHandleEvent = !(pUI->QMenuModeCount() > 0) &&
        !pUI->GetMenuOpen(InterfaceStrings::QFavoritesMenu()) &&
        DAT_1458d0780->OtherEventEnabled(0x20) && DAT_1459da218->QAllowChangePOV() &&
        !DAT_1458ceb28->QCameraEquals(0xc);
    const bool bPlayerDyingOrDead = DAT_145aa4388 &&
        (DAT_145aa4388->GetLifeState() == ACTOR_LIFE_STATE_DYING ||
         DAT_145aa4388->GetLifeState() == ACTOR_LIFE_STATE_DEAD);
    const bool bWorkshopEnabled = Workshop::QEnabled();
    bool bHasQuickContainerEvent = false;
    {
        BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData quickContainerEvent =
            QuickContainerMode.CopyEventData();
        bHasQuickContainerEvent = quickContainerEvent.OptionalValue.QHasValue();
    }

    return bCanHandleEvent && !bPlayerDyingOrDead && !bWorkshopEnabled && !bHasQuickContainerEvent &&
        (apEvent->QUserEvent() == UserEvents::QQuickkeys() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyUp() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyDown() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyLeft() ||
         apEvent->QUserEvent() == UserEvents::QQuickkeyRight() ||
         GetQuickkeyIndexFromString(apEvent->QUserEvent()) != FS_COUNT);
}
}   // namespace f4m_14126f6c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
