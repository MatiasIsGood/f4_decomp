// src/f4staging/f4blk_140c30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140c3c130
namespace f4m_140c3c130 {
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& rhs) const { return this->handle == rhs.handle; }
};

typedef BSPointerHandle<class TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {
    unsigned char playerState[0xd80];

public:
    TESObjectREFR* linkedInventory;
};

extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" ObjectRefHandle DAT_145aa4390;

class TESObject {
    unsigned char formState[0x1a];

public:
    enum FormType : unsigned char { kArmor = 0x1d, kWeapon = 0x2b };
    FormType formType;
};

class TESContainer {
public:
    static bool IsGold(const TESObject* object);
};

namespace BGSInventoryListEvent {
struct Event {
    enum Type : unsigned short {
        kInventoryChangeA = 0,
        kInventoryChangeB = 1,
        kInventoryChangeC = 2,
        kObjectChange = 3,
        kWeightChange = 5
    };
    Type type;
    ObjectRefHandle owner;
    TESObject* object;
};
}

enum BSEventNotifyControl { kContinue, kStop };

template <class Event> class BSTEventSource;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*);
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

private:
    unsigned char groupState[0x90];
};

class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>, public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& event,
        BSTEventSource<BGSInventoryListEvent::Event>* source) override;

private:
    void UpdateCarryWeightData();
    void UpdateGoldData();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3c130
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const BGSInventoryListEvent::Event& event,
    BSTEventSource<BGSInventoryListEvent::Event>*)
{
    typedef BGSInventoryListEvent::Event Event;
    if (event.owner == DAT_145aa4390) {
        if (event.type >= Event::kObjectChange) {
            if (event.type == Event::kObjectChange) {
                UpdateCarryWeightData();
                if (TESContainer::IsGold(event.object))
                    UpdateGoldData();
                else if (event.object->formType == TESObject::kWeapon)
                    FillWeaponData();
                else if (event.object->formType == TESObject::kArmor)
                    FillArmorData();
            } else if (event.type == Event::kWeightChange) {
                UpdateCarryWeightData();
            }
        } else {
            if (TESContainer::IsGold(event.object))
                UpdateGoldData();
            UpdateCarryWeightData();
        }
    } else if (DAT_145aa4388->linkedInventory && event.owner == DAT_145aa4388->linkedInventory->GetHandle() &&
        event.type == Event::kObjectChange) {
        UpdateCarryWeightData();
    }
    return kContinue;
}
}   // namespace f4m_140c3c130

// @f4 0x140c3c260
namespace f4m_140c3c260 {
uint64_t FUN_140c3cda0(uint64_t, uint64_t);
uint64_t FUN_140c3c870(uint64_t);
uint64_t FUN_140c3ca20(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

uint32_t FUN_140c3c260(uint64_t arg1, uint64_t arg2)
{
    uint32_t result;
    const uint64_t value41 = DAT_145aa4388;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value111 != value41)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value171);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value211 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x2b)) {
            FUN_140c3ca20((arg1 + 0xffffffffffffff58ULL), value211);
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x1d)) {
                FUN_140c3cda0(arg1 - 0xa8, value211);
                FUN_140c3c870(arg1 - 0xa8);
            }
        }
    }
    result = 0;
    return result;
}
}   // namespace f4m_140c3c260

// @f4 0x140c3c2d0
namespace f4m_140c3c2d0 {
uint64_t FUN_140c05110(uint64_t);
uint64_t FUN_140c3c870(uint64_t);
uint64_t FUN_140c3cda0(uint64_t);
uint64_t FUN_140c3ca20(uint64_t);
uint64_t FUN_140c05130(uint64_t);

extern uint32_t DAT_145aa4390;

uint32_t FUN_140c3c2d0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value41 = DAT_145aa4390;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value101 != value41)) {
        FUN_140c05110(arg1 - 0xc0);
        FUN_140c3c870(arg1 - 0xc0);
        FUN_140c3cda0(arg1 - 0xc0);
        FUN_140c3ca20(arg1 - 0xc0);
        FUN_140c05130(arg1 - 0xc0);
    }
    return 0;
}
}   // namespace f4m_140c3c2d0

// @f4 0x140c3c580
namespace f4m_140c3c580 {
// addr: 0x140c3c580
// src: PC_PDB_2019 0x140c3c580
// src: public symbol name, PC_PDB_2019 0x140c3c580

// PipboyPlayerInfoData::ProcessEvent

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiHash, uint64_t auiKey, uint32_t auiSeed) throw();
}

// BSFixedStringCS
class BSFixedStringCS_140c3c580
{
public:
    const char* pData;
    BSFixedStringCS_140c3c580* FUN_141b42740(const char* apString) throw();                 // constructor
    void FUN_141b427e0() throw();                                                            // destructor
    BSFixedStringCS_140c3c580* FUN_141b42850(const BSFixedStringCS_140c3c580& arRhs) throw(); // assignment
};

// TESObjectREFR
struct TESObjectREFR_140c3c580
{
    const char* FUN_14040bc60() const throw();  // GetBaseFullName
};

struct PipboyValue_140c3c580
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetDirty_140c3c580() throw();  // +0x28
    char pad08[0x18 - 0x08];
    BSFixedStringCS_140c3c580 kValue;           // +0x18

    void SetString_140c3c580(const BSFixedStringCS_140c3c580& arValue) throw()
    {
        if (kValue.pData != arValue.pData)
        {
            kValue.FUN_141b42850(arValue);
            SetDirty_140c3c580();
        }
    }
};

// PipboyObject member map entry
struct Key_140c3c580
{
    uint64_t uiData;
    bool operator==(const Key_140c3c580& arRhs) const throw() { return uiData == arRhs.uiData; }
};

struct Entry_140c3c580
{
    Key_140c3c580 kKey;
    PipboyValue_140c3c580* pValue;
    Entry_140c3c580* pNext;
};

struct PipboyObject_140c3c580
{
    char pad00[0x24];
    uint32_t uiCapacity;              // +0x24
    char pad28[0x8];
    Entry_140c3c580* pSentinel;       // +0x30
    char pad38[0x8];
    Entry_140c3c580* pEntries;        // +0x40

    Entry_140c3c580* Find(const Key_140c3c580& arKey) throw()
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiData, 0);
        Entry_140c3c580* pResult = 0;
        if (pEntries)
        {
            Entry_140c3c580* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }
};

// PipboyPlayerInfoData, seen through its event sink base
struct PipboyPlayerInfoData_140c3c580
{
    char pad00[0x30];
    PipboyObject_140c3c580* pPlayerInfoObject;  // +0x30

    int FUN_140c3c580(const void* apEvent, void* apSource);
};

extern Key_140c3c580 DAT_145a699e0;
extern TESObjectREFR_140c3c580* DAT_145aa4388;

int PipboyPlayerInfoData_140c3c580::FUN_140c3c580(const void* apEvent, void* apSource)
{
    PipboyObject_140c3c580* pObject = pPlayerInfoObject;
    TESObjectREFR_140c3c580* pPlayer = DAT_145aa4388;
    PipboyValue_140c3c580* pValue = 0;
    Entry_140c3c580* pEntry = pObject->Find(DAT_145a699e0);
    if (pEntry)
        pValue = pEntry->pValue;
    BSFixedStringCS_140c3c580 kStorage;
    BSFixedStringCS_140c3c580& kName = *kStorage.FUN_141b42740(pPlayer->FUN_14040bc60());
    pValue->SetString_140c3c580(kName);
    kName.FUN_141b427e0();
    return 0;
}
}   // namespace f4m_140c3c580

// @f4 0x140c3c660
namespace f4m_140c3c660 {
void FUN_140c05110(char*);
void FUN_140c05130(char*);
void FUN_140c3d520(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c3c660(char* arg0)
{
    FUN_140c05110((arg0 - 0xD8));
    FUN_140c3d520((arg0 - 0xD8));
    FUN_140c05130((arg0 - 0xD8));
    return 0;
}
}   // namespace f4m_140c3c660

// @f4 0x140c3c6a0
namespace f4m_140c3c6a0 {
class PipboyPlayerInfoData;
class PipboyFormList;

// src: reasoned layout from this function: a form (its type byte at +0x1A)
struct PipboyInfoForm {
    uint8_t unk00[0x1a];
    uint8_t formType;   // 1A
};

// src: reasoned layout from this function: the inventory entry FUN_1401a3650 finds (its form first)
struct PipboyInfoEntry {
    PipboyInfoForm* form;   // 00
};

// src: reasoned layout from this function: the event (the owner's form ID, then the item's key)
struct PipboyInfoEvent {
    uint32_t ownerID;    // 00
    uint8_t key[4];      // 04
};

extern uint32_t DAT_145aa4390;              // the player's form ID
extern PipboyFormList* DAT_1458d4980;       // the list the entry is looked up in
PipboyInfoEntry* FUN_1401a3650(PipboyFormList* list, const void* key);    // finds the entry
bool FUN_14014f320(PipboyInfoForm* form);                                 // whether the form is a special item
void FUN_140c3d450(PipboyPlayerInfoData* data);                           // updates for a special item
void FUN_140c3ca20(PipboyPlayerInfoData* data);                           // updates for type 0x2B
void FUN_140c3cda0(PipboyPlayerInfoData* data);                           // updates for type 0x1D
void FUN_140c3c870(PipboyPlayerInfoData* data);                           // the common update

// src: RTTI (slot 1 of PipboyPlayerInfoData's vtable for its event sink at +0xE0); the function's name is not known.
// For the player's events, runs the update for the entry's kind, then the common update. Continues the chain (0).
uint32_t FUN_140c3c6a0(void* sink, const PipboyInfoEvent* event)
{
    if (event->ownerID == DAT_145aa4390) {
        PipboyInfoEntry* entry = FUN_1401a3650(DAT_1458d4980, event->key);
        if (entry) {
            if (FUN_14014f320(entry->form)) {
                FUN_140c3d450(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
            } else {
                uint8_t type = entry->form->formType;
                if (type == 0x2b) {
                    FUN_140c3ca20(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                } else if (type == 0x1d) {
                    FUN_140c3cda0(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                }
            }
        }
        FUN_140c3c870(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
    }
    return 0;
}
}   // namespace f4m_140c3c6a0

// @f4 0x140c3c7f0
namespace f4m_140c3c7f0 {
uint64_t FUN_140c05110(uint64_t);
uint64_t FUN_140c3c870(uint64_t);
uint64_t FUN_140c05130(uint64_t);

uint32_t FUN_140c3c7f0(uint64_t arg1)
{
    FUN_140c05110(arg1 - 0xf0);
    FUN_140c3c870(arg1 - 0xf0);
    FUN_140c05130(arg1 - 0xf0);
    return 0;
}
}   // namespace f4m_140c3c7f0

// @f4 0x140c3c830
namespace f4m_140c3c830 {
uint64_t FUN_140c05110(uint64_t);
uint64_t FUN_140c3c870(uint64_t);
uint64_t FUN_140c05130(uint64_t);

uint32_t FUN_140c3c830(uint64_t arg1)
{
    FUN_140c05110(arg1 - 0xf8);
    FUN_140c3c870(arg1 - 0xf8);
    FUN_140c05130(arg1 - 0xf8);
    return 0;
}
}   // namespace f4m_140c3c830
