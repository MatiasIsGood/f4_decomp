// src/f4staging/f4blk_140eb0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"

// @f4 0x140eb3540
namespace f4m_140eb3540 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (TESObjectREFR: a handle-reachable reference, its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRefr);
    return spRefr;
}

// src: PC_PDB_2019 (PLAYER_ACTION; only the count is used here)
enum PLAYER_ACTION
{
    PLAYER_ACTION_COUNT = 15
};

// src: PC_PDB_2019 (PlayerCharacter, 3600 bytes: PlayerActionObjectsA at 0xa64, eMostRecentAction at 0xb18)
class PlayerCharacter
{
public:
    // One recent player action, linked to the one before it (12 bytes; field names assumed).
    struct PlayerActionObject
    {
        float fTimer;                              // 0x00
        BSPointerHandle<TESObjectREFR> hRef;       // 0x04
        PLAYER_ACTION eNext;                       // 0x08
    };

    void RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject);

    char cData00[0xa64];
    PlayerActionObject PlayerActionObjectsA[PLAYER_ACTION_COUNT];   // 0xa64
    PLAYER_ACTION eMostRecentAction;                                // 0xb18
};

// Takes the action off the list of recent actions (only when it was done on the given object, if one is given).
// src: PC_PDB_2019 0x140eb3540
void PlayerCharacter::RemovePlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apActObject)
{
    PLAYER_ACTION ePrev = PLAYER_ACTION_COUNT;
    PLAYER_ACTION eCurrent = eMostRecentAction;
    while (eCurrent < PLAYER_ACTION_COUNT)
    {
        PlayerActionObject& rAction = PlayerActionObjectsA[eCurrent];
        if (eCurrent == aeAction && (!apActObject || apActObject == GetSmartPointer(rAction.hRef)))
        {
            if (eCurrent == eMostRecentAction)
                eMostRecentAction = rAction.eNext;
            else
                PlayerActionObjectsA[ePrev].eNext = rAction.eNext;
            eCurrent = rAction.eNext;
            rAction.fTimer = -1.0f;
            rAction.eNext = static_cast<PLAYER_ACTION>(PLAYER_ACTION_COUNT + 1);
        }
        else
        {
            ePrev = eCurrent;
            eCurrent = rAction.eNext;
        }
    }
}
}   // namespace f4m_140eb3540

// @f4 0x140eb37b0
namespace f4m_140eb37b0 {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

class PlayerAutoAimActorEvent;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    __forceinline void SetValue(const uint32_t& a_value)
    {
        BSAutoLock<BSSpinLock> guard(lock);
        const bool changed = !(value == a_value);
        if (changed & changed) {
            value = a_value;
            BroadcastEvent();
        }
    }

    uint64_t unk00;
    BSTValueOptional<uint32_t> value;   // +0x08
    BSSpinLock lock;                    // +0x10
};

class PlayerCharacter {
public:
    void ClearAutoAim();

    uint8_t unk000[0xc50];
    BSTValueEventSource<PlayerAutoAimActorEvent> source;   // +0xc50
};

extern const uint32_t DAT_1438cce04;

struct ActorHandle {
    ActorHandle() : bits(DAT_1438cce04) {}
    uint32_t bits;
};

// src: PC_PDB_2019 0x140eb37b0
// Sets the auto-aim actor event source's value to the empty handle and broadcasts it when it changed.
void PlayerCharacter::ClearAutoAim()
{
    ActorHandle empty;
    source.SetValue(empty.bits);
}
}   // namespace f4m_140eb37b0
