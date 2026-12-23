// src/f4staging/f4blk_141260000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14126fcb0
namespace f4m_14126fcb0 {
class BSFixedString;
class ActorValueInfo;
class BGSEquipSlot;
class Actor;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

public:
    enum FormType { kWeapon = 0x2b };
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TESObjectWEAP : public TESBoundObject {
    unsigned char WeaponState[0x2cf - 0x20];

public:
    enum WeaponType { kGun = 7, kLauncher = 9 };
    unsigned char weaponType;
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> const T* GetMember(const BSFixedString& name) const;
    template <class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

struct BGSEquipIndex { unsigned int index; };

class AIProcess {
public:
    void Update3dModel(Actor* actor, bool force);
};

class Actor {
    unsigned char ActorState[0x300];

public:
    AIProcess* currentProcess;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex index);
};

class PlayerCharacter : public Actor {
    unsigned char PlayerState[0xd88 - 0x308];

public:
    class ScopedInventoryChangeMessageContext {
        bool suppressChangeMessages;
        bool suppressEquipMessages;

    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();
    };

    int queuedWeaponAmmo;
    void SetStimpakTarget(const ActorValueInfo* target);
};

namespace InventoryInterface {
class Handle {
    unsigned int id;

public:
    explicit Handle(const unsigned int& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* FUN_1401a34b0(InventoryInterface::Handle* handle, const unsigned int& id);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { FUN_1401a34b0(this, id); }

class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned int& handleID) const;
};

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor* actor, const InventoryInterface::Handle& handle, unsigned int stackIndex,
                         const BGSEquipSlot* slot, bool queue, bool force);
};

extern "C" unsigned int FUN_141272060();
extern "C" const BGSEquipIndex DAT_1458e2998;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" BGSInventoryInterface* DAT_1458d4980;
extern "C" ActorEquipManager* DAT_1459d75c8;
extern "C" TESBoundObject* DAT_1459dcbe8;
extern "C" TESBoundObject* DAT_1459dcbb0;
extern "C" const BSFixedString DAT_145a69378;
extern "C" const BSFixedString DAT_145a69380;

class FavoritesManager {
    enum { kQuickkeyCount = 12 };

    class QuickkeyAmmoArray {
        uint32_t capacity;
        union {
            int inlineData[kQuickkeyCount];
            int* heapData;
        };

    public:
        int& operator[](unsigned int index) { return (capacity >> 31 ? inlineData : heapData)[index]; }
    };

    unsigned char FavoritesState[0x1b0];
    QuickkeyAmmoArray QuickkeyAmmo;
    unsigned char QuickkeyState[0x2c8 - 0x1b0 - sizeof(QuickkeyAmmoArray)];
    bool allowStimpak;

    const PipboyObject* GetQuickkeyInvEntry(int index);

public:
    bool UseQuickkeyItem(int index);
};

// src: PC_PDB_2019 0x14126fcb0
bool FavoritesManager::UseQuickkeyItem(int index) {
    PlayerCharacter::ScopedInventoryChangeMessageContext changeContext(true, false);
    const PipboyObject* entry = GetQuickkeyInvEntry(index);
    bool equipped = false;
    if (entry) {
        const unsigned int currentQuickkey = FUN_141272060();
        if (currentQuickkey <= kQuickkeyCount - 1) {
            const unsigned int ammo = DAT_145aa4388->GetCurrentAmmoCount(DAT_1458e2998);
            QuickkeyAmmo[currentQuickkey] = static_cast<int>(ammo);
        }

        const unsigned int handleID = entry->GetPrimitiveMember<unsigned int>(DAT_145a69378)->Value;
        const PipboyArray* stacks = entry->GetMember<PipboyArray>(DAT_145a69380);
        const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
        const TESBoundObject* object = DAT_1458d4980->GetObjectA(handleID);
        const bool isStimpak = object == DAT_1459dcbe8 || object == DAT_1459dcbb0;
        if (!allowStimpak) {
            if (isStimpak)
                goto done;
        } else if (isStimpak) {
            DAT_145aa4388->SetStimpakTarget(nullptr);
        }

        if (object && object->formType == TESForm::kWeapon) {
            const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(object);
            if ((weapon->weaponType == TESObjectWEAP::kGun || weapon->weaponType == TESObjectWEAP::kLauncher) &&
                QuickkeyAmmo[index] >= 0) {
                DAT_145aa4388->queuedWeaponAmmo = QuickkeyAmmo[index];
                QuickkeyAmmo[index] = -1;
            }
        }
        {
            const InventoryInterface::Handle handle(handleID);
            equipped = DAT_1459d75c8->ToggleEquipItem(DAT_145aa4388, handle, stackIndex, nullptr, false, false);
        }
        PlayerCharacter* player = DAT_145aa4388;
        if (AIProcess* process = player->currentProcess)
            process->Update3dModel(player, true);
    }
done:
    return equipped;
}
}   // namespace f4m_14126fcb0
