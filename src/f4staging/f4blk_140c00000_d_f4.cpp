// src/f4staging/f4blk_140c00000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include <windows.h>
#include <new>

// @f4 0x140c0d460
namespace f4m_140c0d460 {
// src: PC_PDB_2019 0x140c0d460
// Game/Interface/PipboyInventoryData.cpp

// What an event handler tells its source
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0   // src: reasoned (the answer this handler gives)
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// Writes formatted text into a buffer of a given size
int BSsprintf(char* apchBuffer, unsigned __int64 auiSize, const char* apchFormat, ...);

// An interned string.  src: PC_PDB_2019 (layout, size 8)
class BSFixedString
{
public:
    BSFixedString(const char* apchString);
    ~BSFixedString();
    BSFixedString& operator=(const char* apchString);

    void* pData;   // 0x00
};

inline bool operator==(const BSFixedString& arLeft, const BSFixedString& arRight)
{
    return arLeft.pData == arRight.pData;
}

// A bound object of the game
class TESBoundObject : public TESForm
{
};

template <class T>
class BSTEventSource;

namespace FavoriteMgr_Events
{
    // A component was favorited or unfavorited.  src: PC_PDB_2019 (layout, size 16)
    struct ComponentFavoriteEvent
    {
        const TESBoundObject* pComponent;   // 0x00
        bool IsFavorited;   // 0x08
    };
}

// The other events the inventory listens to
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorEquipManagerEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
namespace InventoryInterface
{
    struct FavoriteChangedEvent;
}
namespace HolotapeStateChanged
{
    struct Event;
}
namespace BGSInventoryItemEvent
{
    struct Event;
}
namespace PlayerDifficultySettingChanged
{
    struct Event;
}

// One primitive value of a pipboy object.  src: PC_PDB_2019 (slots)
class PipboyValue
{
public:
    virtual ~PipboyValue();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void unresolved_vfunc_1();   // 0x08
    virtual void unresolved_vfunc_2();   // 0x10
    virtual void unresolved_vfunc_3();   // 0x18
    virtual void unresolved_vfunc_4();   // 0x20
    virtual void ValueChanged();         // 0x28

    void* unk08;
    void* unk10;
    T value;   // 0x18
};

// A list of values shown by the pipboy.  src: PC_PDB_2019 (layout, size 0x80; a struct, as the registry spells it)
struct PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    // The value at an index
    PipboyValue* GetAt(unsigned int auiIndex) const { return unk018[auiIndex]; }

    void* unk008;   // 0x008
    void* unk010;   // 0x010
    PipboyValue** unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
};

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

struct BSTScatterTableDefaultKVStorage
{
};

// One slot of a scatter table: the key, the value and the next slot of its chain
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    const entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        const entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
            rValue = pEntry->kValue;
        return pEntry != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// The table a hash map keeps by default
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                  8> Traits;
};

// The table object sits at +8, after the two empty bases
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableBase<typename Table<Key, Value>::Traits>
{
};

// An object shown by the pipboy; its values are looked up by name.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyObject : public PipboyValue
{
public:
    // The member stored under a name
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* apValue = 0;
        unk018.GetValue(arName, apValue);
        return static_cast<T*>(apValue);
    }

    void* unk008;   // 0x008
    void* unk010;   // 0x010
    BSTHashMap<BSFixedString, PipboyValue*> unk018;   // 0x018
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
};

// The data every pipboy screen shares.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    void* unk008;   // 0x008
    PipboyObject* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    CRITICAL_SECTION lock;   // 0x60
    void* unk088;   // 0x088
    void* unk090;   // 0x090
};

// Goes through one list of the inventory for a component event.  src: PC_PDB_2019 (name of the call operator)
struct lambda_c2c85e48c587e3423afd91b2ce165a49
{
    // Q14: noalias keeps the closure object out of the frame, as the game's code has it
    void __declspec(noalias) operator()(PipboyArray* apArray) const;

    const FavoriteMgr_Events::ComponentFavoriteEvent* m_arEvent;   // 0x00
};

// The inventory of the pipboy.  src: PC_PDB_2019 (layout, size 408)
class PipboyInventoryData : public PipboyDataGroup,
                            public BSTEventSink<BGSInventoryListEvent::Event>,
                            public BSTEventSink<ActorEquipManagerEvent::Event>,
                            public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                            public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>,
                            public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,
                            public BSTEventSink<HolotapeStateChanged::Event>,
                            public BSTEventSink<BGSInventoryItemEvent::Event>,
                            public BSTEventSink<FavoriteMgr_Events::ComponentFavoriteEvent>,
                            public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
protected:
    virtual BSEventNotifyControl ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent& arEvent,
                                              BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>* apSource);
};

// The names of the lists and values the inventory keeps for components
extern BSFixedString DAT_145a69450;
extern BSFixedString DAT_145a69370;
extern BSFixedString DAT_145a69360;
extern const char DAT_142c4c18c;

// Stores a flag in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<bool>& arValue, bool abValue)
{
    if (arValue.value != abValue)
    {
        arValue.value = abValue;
        arValue.ValueChanged();
    }
}

BSEventNotifyControl PipboyInventoryData::ProcessEvent(const FavoriteMgr_Events::ComponentFavoriteEvent& arEvent,
                                                       BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>*)
{
    PipboyArray* pComponents = unk010->GetMember<PipboyArray>(DAT_145a69450);
    unsigned int uiIndex = 0;
    // Q14: the loop is left through its own end flag, so that its condition stays at its head
    bool bDone = false;
    while (!bDone)
    {
        if (uiIndex >= pComponents->GetSize())
        {
            bDone = true;
            break;
        }
        PipboyObject* pComponent = static_cast<PipboyObject*>(pComponents->GetAt(uiIndex));
        if (pComponent->GetMember<PipboyPrimitiveValue<unsigned int>>(DAT_145a69370)->value == arEvent.pComponent->iFormID)
        {
            SetPipboyValue(*pComponent->GetMember<PipboyPrimitiveValue<bool>>(DAT_145a69360), arEvent.IsFavorited);
        }
        ++uiIndex;
    }

    lambda_c2c85e48c587e3423afd91b2ce165a49 fnProcessPipboyArray = { &arEvent };
    char arrayKeyChar[10];
    BSsprintf(arrayKeyChar, 10, &DAT_142c4c18c, 35);
    BSFixedString arrayKey(arrayKeyChar);
    fnProcessPipboyArray(unk010->GetMember<PipboyArray>(arrayKey));
    BSsprintf(arrayKeyChar, 10, &DAT_142c4c18c, 48);
    arrayKey = arrayKeyChar;
    fnProcessPipboyArray(unk010->GetMember<PipboyArray>(arrayKey));
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c0d460

// @f4 0x140c0df50
namespace f4m_140c0df50 {
// src: RTTI (PipboyPrimitiveValue<T>). Fills a Pipboy object with the members
// of one form entry (id, name, counts, flags), then adds the common members.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool aligned);

// member names (BSFixedString)
extern char DAT_145a69338;
extern char DAT_145a69340;
extern char DAT_145a69348;
extern char DAT_145a69350;
extern char DAT_145a69358;
extern char DAT_145a69360;
extern char DAT_145a69368;
extern char DAT_145a69378;
extern char DAT_145a69380;
extern char DAT_145a693c8;
extern char DAT_145a69480;
extern char DAT_145a69488;
extern char DAT_145a69490;
extern const char* DAT_143731078;
extern void* DAT_145a5fc90;

class PipboyObject;

class PipboyValue_FUN_140c47ac0
{
public:
    PipboyValue_FUN_140c47ac0(PipboyObject* parent);
    virtual ~PipboyValue_FUN_140c47ac0();

    uint64_t unk08[2];
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue_FUN_140c47ac0
{
public:
    PipboyPrimitiveValue(PipboyObject* parent, T v) : PipboyValue_FUN_140c47ac0(parent), value(v) {}
    virtual ~PipboyPrimitiveValue();

    T value;                     // +0x18
};

struct FixedString
{
    void* data;
};

struct TESForm
{
    void*    vtbl;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;             // +0x14
};

struct EntrySource
{
    TESForm* form;
};

struct EntryData
{
    uint64_t unk00[3];
    void*    unk18;              // +0x18
    uint32_t count;              // +0x20
};

bool        FUN_14014f320(TESForm* form);
void*       FUN_1401414d0(TESForm* form);
const char* FUN_1401a6590(EntrySource* source, void* data);
FixedString* FUN_141b42740(FixedString* text, const char* value);
void        FUN_141b427e0(FixedString* text);
void        FUN_140c31a60(PipboyObject* object, void* name, PipboyValue_FUN_140c47ac0* value);
void        FUN_140c156a0(PipboyObject* object, void* name, FixedString* value);
void        FUN_140c15550(PipboyObject* object, void* name, void* value);
uint32_t    FUN_140c0b4a0(EntrySource* source, EntryData* data);
uint32_t    FUN_140c0b610(EntrySource* source, EntryData* data);
uint32_t    FUN_140c0c4a0(TESForm* form, EntryData* data);
bool        FUN_14126fc00(void* manager, TESForm* form);
bool        FUN_1412707b0(void* manager, TESForm* form);
void*       FUN_140089f10(void* data);
int8_t      FUN_14008a700(void* data);
void*       FUN_1401e2a10();
bool        FUN_1401a5980(EntryData* data, void* actor, void* owner);
PipboyValue_FUN_140c47ac0* FUN_140c04160(void* memory, PipboyObject* parent);
void        FUN_140c15260(PipboyValue_FUN_140c47ac0* array, uint32_t value);
void        FUN_140c0e590(void* owner, EntrySource* source, EntryData* data, PipboyObject* object);

void FUN_140c0df50(void* owner, EntrySource* source, EntryData* data, PipboyObject* object, void* extra, uint32_t index)
{
    bool useDefaultName = FUN_14014f320(source->form);
    void* formOwner = source->form ? FUN_1401414d0(source->form) : 0;

    {
        int id = source->form->formID;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, id);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69340, value);
    }
    {
        FixedString name;
        FUN_140c156a0(object, &DAT_145a69338, FUN_141b42740(&name, useDefaultName ? DAT_143731078 : FUN_1401a6590(source, data->unk18)));
        FUN_141b427e0(&name);
    }
    {
        uint32_t count = data->count;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69348, value);
    }
    {
        uint32_t count = FUN_140c0b4a0(source, data);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69350, value);
    }
    {
        uint32_t count = FUN_140c0b610(source, data);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a693c8, value);
    }
    FUN_140c15550(object, &DAT_145a69378, extra);

    {
        uint32_t count = FUN_140c0c4a0(source->form, data);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<uint32_t>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<uint32_t>(object, count);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69480, value);
    }
    {
        bool flag = FUN_14126fc00(DAT_145a5fc90, source->form);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, flag);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69368, value);
    }
    {
        bool flag = FUN_140089f10(data->unk18) != 0;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, flag);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69488, value);
    }
    {
        bool flag = FUN_1401a5980(data, FUN_1401e2a10(), formOwner);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, flag);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69490, value);
    }
    {
        int id = FUN_14008a700(data->unk18);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<int>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<int>(object, id);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69358, value);
    }
    {
        bool flag = FUN_1412707b0(DAT_145a5fc90, source->form);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
        PipboyPrimitiveValue<bool>* value;
        if (memory)
            value = new (memory) PipboyPrimitiveValue<bool>(object, flag);
        else
            value = 0;
        FUN_140c31a60(object, &DAT_145a69360, value);
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x80, 0, false);
    PipboyValue_FUN_140c47ac0* array = 0;
    if (memory)
        array = FUN_140c04160(memory, object);
    FUN_140c31a60(object, &DAT_145a69380, array);
    FUN_140c15260(array, index);

    FUN_140c0e590(owner, source, data, object);
}
}   // namespace f4m_140c0df50
