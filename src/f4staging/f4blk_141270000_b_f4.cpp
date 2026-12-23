// src/f4staging/f4blk_141270000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include <stdlib.h>
#include <new>
#include <type_traits>

// @f4 0x14127bac0
namespace f4m_14127bac0 {
// src: PC_PDB_2019 0x14127bac0 (function name and the local ammoEvent)
// src: PDB 1.10.155 (class, struct, member, method and template argument names, the layouts of the stand-in types;
// untouched ranges are gaps named by their offset)

// The kit's BSFixedString.h declares no members yet (flag-only under Q5), so a private stand-in with the kit's layout
// carries the constructor this function calls.
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class BSFixedString, kit flag-only Q5)
class BSFixedString
{
public:
    BSFixedString(const char* apData);
    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct PlayerAmmoCounts: ClipAmmo and ReserveAmmo)
struct PlayerAmmoCounts
{
    unsigned int ClipAmmo;
    unsigned int ReserveAmmo;
};


// src: PDB 1.10.155 (class template BSTOptional: the aligned buffer, hasValue and the members used: the constructors,
// the destructor, operator=, ClearValue, QValue, QHasValue, Create, DestructValue, QBuffer, OnCreated and OnDestructed),
// with the bodies of the game's own copies of the PlayerAmmoCounts instance
template <class TOptVal>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& arRHS) : hasValue(false)
    {
        if (arRHS.hasValue)
            Create(arRHS.QValue());
    }
    ~BSTOptional() { ClearValue(); }

    BSTOptional& operator=(const BSTOptional& arRHS)
    {
        if (&arRHS != this)
        {
            if (arRHS.hasValue)
            {
                if (hasValue)
                    QValue() = arRHS.QValue();
                else
                    Create(arRHS.QValue());
            }
            else
            {
                ClearValue();
            }
        }
        return *this;
    }

    void ClearValue()
    {
        if (hasValue)
            DestructValue();
    }
    TOptVal& QValue() { return *static_cast<TOptVal*>(QBuffer()); }
    const TOptVal& QValue() const { return *static_cast<const TOptVal*>(QBuffer()); }
    bool QHasValue() const { return hasValue; }

private:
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

// src: PDB 1.10.155 (enumeration CopyEventDataAction and its operator&). A scoped enumeration: the PDB's
// GetEventReceivedAction, also at namespace scope, uses two of the same enumerator names, and the operator exists.
enum class CopyEventDataAction
{
    DO_NOT_CLEAR = 0,
    CLEAR_EVENT_RECEIVED_FLAG = 1,
    CLEAR_EVENT_VALUE = 2,
    CLEAR_FLAG_AND_VALUE = 3
};

// src: PDB 1.10.155 (the enumeration's operator&)
inline unsigned int operator&(CopyEventDataAction aLHS, CopyEventDataAction aRHS)
{
    return static_cast<unsigned int>(aLHS) & static_cast<unsigned int>(aRHS);
}

// src: PDB 1.10.155 (class template BSTValueEvent: the member; the typedef of its value type is ours)
template <class TEventVal>
class BSTValueEvent
{
public:
    typedef TEventVal ValueType;

private:
    BSTOptional<TEventVal> OptionalValue;
};

// src: PDB 1.10.155 (class PlayerAmmoCountEvent: its base)
class PlayerAmmoCountEvent : public BSTValueEvent<PlayerAmmoCounts>
{
};

// src: PDB 1.10.155 (class template BSTValueEventSink over the kit's BSTEventSink: its nested class BSTEventValueData,
// the members and CopyEventData)
template <class TSinkEvent>
class BSTValueEventSink : public BSTEventSink<TSinkEvent>
{
public:
    class BSTEventValueData
    {
        // The PDB's labels imply this friend: the members below are private, and the sink's CopyEventData writes them.
        friend class BSTValueEventSink;

    public:
        const typename TSinkEvent::ValueType& QValue() const { return OptionalValue.QValue(); }
        bool QHasValue() const { return OptionalValue.QHasValue(); }
        bool QEventReceived() const { return EventReceived; }

    private:
        BSTOptional<typename TSinkEvent::ValueType> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag)
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        BSTEventValueData data(EventDataStruct);
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG))
            EventDataStruct.EventReceived = false;
        if (0 != (eActionFlag & CopyEventDataAction::CLEAR_EVENT_VALUE))
            EventDataStruct.OptionalValue.ClearValue();
        return data;
    }

private:
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;
};

class BSAnimationGraphChannel;
class BSAnimationGraphManager;
class BShkbAnimationGraph;
class NiAVObject;
template <class TArrElem> class BSScrapArray;
template <class TSmartVal, template <class> class TSmartRef> class BSTSmartPointer;
template <class TRefObj> struct BSTSmartPointerIntrusiveRefCount;

// The kit's IAnimationGraphManagerHolder.h is flag-only under Q5, lacks SetGraphVariable and places several virtual
// functions in the wrong slots, so this private stand-in has the PDB's virtual functions in their vtable order, with
// the PDB's access labels, and the member this function calls. The overloads of GetGraphVariableImpl are declared in
// reverse, the order in which the compiler gives them the PDB's slots 16 to 21.
// src: PC_PDB_2019 0x14081d410 (SetGraphVariable); src: PDB 1.10.155 (the virtual functions and labels)
class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);

protected:
    virtual ~IAnimationGraphManagerHolder();                                    // slot 0 (+0x00)
    virtual bool NotifyAnimationGraphImpl(const BSFixedString&);                // slot 1 (+0x08)
    virtual void EventSuccessfullyProcessed();                                  // slot 2 (+0x10)

private:
    virtual void ModifyInitialAnimationStateImpl(const bool);                   // slot 3 (+0x18)
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;  // slot 4 (+0x20)
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;  // slot 5 (+0x28)
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;  // slot 6 (+0x30)
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;  // slot 7 (+0x38)
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 8 (+0x40)
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);  // slot 9 (+0x48)
    virtual void DoFailedToLoadGraph() const;                                   // slot 10 (+0x50)
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);  // slot 11 (+0x58)
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 12 (+0x60)
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 13 (+0x68)
    virtual bool ShouldUpdateAnimation() const;                                 // slot 14 (+0x70)
    virtual unsigned int GetGraphVariableCacheSize() const;                     // slot 15 (+0x78)
    virtual bool GetGraphVariableImpl(const BSFixedString&, bool&) const;      // slot 21 (+0xa8)
    virtual bool GetGraphVariableImpl(const BSFixedString&, int&) const;       // slot 20 (+0xa0)
    virtual bool GetGraphVariableImpl(const BSFixedString&, float&) const;     // slot 19 (+0x98)
    virtual bool GetGraphVariableImpl(unsigned int, int&) const;               // slot 18 (+0x90)
    virtual bool GetGraphVariableImpl(unsigned int, bool&) const;              // slot 17 (+0x88)
    virtual bool GetGraphVariableImpl(unsigned int, float&) const;             // slot 16 (+0x80)
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 22 (+0xb0)
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;  // slot 23 (+0xb8)
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 24 (+0xc0)
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);  // slot 25 (+0xc8)
};

// src: PDB 1.10.155 (class SimpleAnimationGraphManagerHolder: base and size 0x18)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
private:
    uint8_t unknown008[0x10];
};

// src: PC_PDB_2019 (class PowerArmorGeometry; size 0x178)
class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
private:
    void UpdateAmmoCount();

    uint8_t unknown018[0x30];
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;  // 48
    uint8_t unknown068[0x10d];
    bool bAmmoDirty;                                        // 175
    uint8_t unknown176[0x2];
};

// PowerArmorGeometry's singleton instance pointer, read at its use through its placeholder because the checker binds
// only placeholders (src: PDB 1.10.155; no map name).
extern PowerArmorGeometry* DAT_145a601b0;

// The placeholders of the six counter-name helpers' function-local statics: each static BSFixedString, its guard word
// and the game's thunk that destroys it at exit (src: PDB 1.10.155; no map names).
extern BSFixedString DAT_145adb8d0;
extern uint32_t DAT_145adb8d8;
void FUN_142bf1e20();
extern BSFixedString DAT_145adb8c0;
extern uint32_t DAT_145adb8c8;
void FUN_142bf1e30();
extern BSFixedString DAT_145adb8b0;
extern uint32_t DAT_145adb8b8;
void FUN_142bf1e10();
extern BSFixedString DAT_145adb900;
extern uint32_t DAT_145adb908;
void FUN_142bf1df0();
extern BSFixedString DAT_145adb8f0;
extern uint32_t DAT_145adb8f8;
void FUN_142bf1e00();
extern BSFixedString DAT_145adb8e0;
extern uint32_t DAT_145adb8e8;
void FUN_142bf1de0();

namespace
{
    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterOnesStr)
    inline const BSFixedString& QfHUD_ClipCounterOnes()
    {
        if ((DAT_145adb8d8 & 1) == 0)
        {
            DAT_145adb8d8 |= 1;
            new (&DAT_145adb8d0) BSFixedString("fHUD_ClipCounterOnes");
            atexit(FUN_142bf1e20);
        }
        return DAT_145adb8d0;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterTensStr)
    inline const BSFixedString& QfHUD_ClipCounterTens()
    {
        if ((DAT_145adb8c8 & 1) == 0)
        {
            DAT_145adb8c8 |= 1;
            new (&DAT_145adb8c0) BSFixedString("fHUD_ClipCounterTens");
            atexit(FUN_142bf1e30);
        }
        return DAT_145adb8c0;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_ClipCounterHundsStr)
    inline const BSFixedString& QfHUD_ClipCounterHunds()
    {
        if ((DAT_145adb8b8 & 1) == 0)
        {
            DAT_145adb8b8 |= 1;
            new (&DAT_145adb8b0) BSFixedString("fHUD_ClipCounterHunds");
            atexit(FUN_142bf1e10);
        }
        return DAT_145adb8b0;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterOnesStr)
    inline const BSFixedString& QfHUD_AmmoCounterOnes()
    {
        if ((DAT_145adb908 & 1) == 0)
        {
            DAT_145adb908 |= 1;
            new (&DAT_145adb900) BSFixedString("fHUD_AmmoCounterOnes");
            atexit(FUN_142bf1df0);
        }
        return DAT_145adb900;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterTensStr)
    inline const BSFixedString& QfHUD_AmmoCounterTens()
    {
        if ((DAT_145adb8f8 & 1) == 0)
        {
            DAT_145adb8f8 |= 1;
            new (&DAT_145adb8f0) BSFixedString("fHUD_AmmoCounterTens");
            atexit(FUN_142bf1e00);
        }
        return DAT_145adb8f0;
    }

    // The function-local static of this function, written out as the compiler generates it (guard bit, construction,
    // registration), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the helper and its function-local static BSFixedString fHUD_AmmoCounterHundsStr)
    inline const BSFixedString& QfHUD_AmmoCounterHunds()
    {
        if ((DAT_145adb8e8 & 1) == 0)
        {
            DAT_145adb8e8 |= 1;
            new (&DAT_145adb8e0) BSFixedString("fHUD_AmmoCounterHunds");
            atexit(FUN_142bf1de0);
        }
        return DAT_145adb8e0;
    }
}

void PowerArmorGeometry::UpdateAmmoCount()
{
    BSTValueEventSink<PlayerAmmoCountEvent>::BSTEventValueData ammoEvent = NextAmmoCount.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG);

    if (ammoEvent.QEventReceived() || bAmmoDirty)
    {
        bAmmoDirty = false;

        if (ammoEvent.QHasValue())
        {
            unsigned int uiClip = (ammoEvent.QValue().ClipAmmo > 999)
                                      ? 999
                                      : ammoEvent.QValue().ClipAmmo;

            // Q14: scaled clip ones digit float, kept for the bytes (the PDB lists no such local)
            const float fClipOnes = static_cast<float>(uiClip % 10) * 0.1f;
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterOnes(), fClipOnes);
            uiClip = (uiClip / 10) * 10;

            // Q14: scaled clip tens digit float, kept for the bytes (the PDB lists no such local)
            const float fClipTens = static_cast<float>(uiClip % 100) * 0.01f;
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterTens(), fClipTens);
            uiClip = (uiClip / 100) * 100;

            // Q14: scaled clip hundreds digit float, kept for the bytes (the PDB lists no such local)
            const float fClipHunds = static_cast<float>(uiClip % 1000) * 0.001f;
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterHunds(), fClipHunds);

            unsigned int uiReserve = (ammoEvent.QValue().ReserveAmmo > 999)
                                         ? 999
                                         : ammoEvent.QValue().ReserveAmmo;

            // Q14: scaled reserve ammo ones digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoOnes = static_cast<float>(uiReserve % 10) * 0.1f;
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterOnes(), fAmmoOnes);
            uiReserve = (uiReserve / 10) * 10;

            // Q14: scaled reserve ammo tens digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoTens = static_cast<float>(uiReserve % 100) * 0.01f;
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterTens(), fAmmoTens);
            uiReserve = (uiReserve / 100) * 100;

            // Q14: scaled reserve ammo hundreds digit float, kept for the bytes (the PDB lists no such local)
            const float fAmmoHunds = static_cast<float>(uiReserve % 1000) * 0.001f;
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterHunds(), fAmmoHunds);
        }
        else
        {
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterOnes(), 1.0f);
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterTens(), 1.0f);
            DAT_145a601b0->SetGraphVariable(QfHUD_ClipCounterHunds(), 1.0f);
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterOnes(), 1.0f);
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterTens(), 1.0f);
            DAT_145a601b0->SetGraphVariable(QfHUD_AmmoCounterHunds(), 1.0f);
        }
    }
}
}   // namespace f4m_14127bac0
