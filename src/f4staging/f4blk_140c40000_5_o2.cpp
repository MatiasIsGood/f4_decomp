// src/f4staging/f4blk_140c40000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140c45140
namespace f4m_140c45140 {
class BSFixedString
{
public:
	const char* pData;
	bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class K, class V>
struct BSTHashMapEntry
{
	K key;                      // 00
	V value;                    // 08
	BSTHashMapEntry* pNext;     // 10
};

template <class K, class V>
class BSTHashMap
{
public:
	typedef BSTHashMapEntry<K, V> Entry;

	unsigned int pad00;         // 00
	unsigned int uiSize;        // 04
	unsigned int uiFree;        // 08
	unsigned int uiCapacity;    // 0C
	unsigned __int64 pad10;     // 10
	Entry* pSentinel;           // 18
	unsigned __int64 pad20;     // 20
	Entry* pEntries;            // 28

	__forceinline Entry* Find(const K& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pData, 0);
		Entry* pResult = 0;
		if (pEntries)
		{
			Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == arKey)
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

class PipboyValue
{
public:
	virtual ~PipboyValue();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void SetDirty();    // 28
	unsigned __int64 pad08;
	unsigned __int64 pad10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
	T value;                    // 18

	void SetValue(T aValue)
	{
		if (value != aValue)
		{
			value = aValue;
			SetDirty();
		}
	}
};

class PipboyObject
{
public:
	char pad00[0x18];
	BSTHashMap<BSFixedString, PipboyValue*> kMembers;   // 18

	PipboyValue* GetMember(const BSFixedString& arName)
	{
		PipboyValue* pValue = 0;
		BSTHashMapEntry<BSFixedString, PipboyValue*>* pEntry = kMembers.Find(arName);
		if (pEntry)
			pValue = pEntry->value;
		return pValue;
	}
};

extern BSFixedString DAT_145a69ce0;

class PipboyDataGroup
{
public:
	virtual ~PipboyDataGroup();
	virtual void v1();
	virtual void DoClearData();
	char pad08[0xd0 - 8];
};

class PipboyStatusData : public PipboyDataGroup
{
public:
	PipboyObject& rStatusObject;    // D0
	virtual void DoClearData();
};

// src: PC_PDB_2019 0x140c45140
void PipboyStatusData::DoClearData()
{
	static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(DAT_145a69ce0))->SetValue(true);
}
}   // namespace f4m_140c45140

// @f4 0x140c451e0
namespace f4m_140c451e0 {
struct Listener_140c451e0;
struct Registry_140c451e0;
struct Player_140c451e0;

struct Owner_140c451e0 {
    uint8_t unk00[0x98];
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

struct RegistryHolder_140c451e0 {
    uint8_t unk00[0x18];
    uint8_t unk18;
};

extern RegistryHolder_140c451e0* DAT_1458d0898;
extern Player_140c451e0* DAT_145aa4388;
extern void* DAT_1458d0780;

void FUN_140e96970(uint64_t* slot);
void FUN_140e968e0(uint64_t* slot);
void FUN_1405d3ad0(uint8_t* holder, uint64_t* slot);
void FUN_1403fb3f0(Player_140c451e0* player, uint64_t* slot);
void FUN_1400f46d0(uint64_t* slot);
void FUN_140fe7100(uint64_t* slot);
void FUN_141b208e0(void* registry, uint64_t* slot);

void FUN_140c451e0(Owner_140c451e0* owner)
{
    FUN_140e96970(owner ? &owner->unk98 : 0);
    FUN_140e968e0(owner ? &owner->unka0 : 0);
    FUN_1405d3ad0(&DAT_1458d0898->unk18, owner ? &owner->unka8 : 0);
    FUN_1403fb3f0(DAT_145aa4388, owner ? &owner->unkb0 : 0);
    FUN_1400f46d0(owner ? &owner->unkb8 : 0);
    FUN_140fe7100(owner ? &owner->unkc0 : 0);
    FUN_141b208e0(DAT_1458d0780, owner ? &owner->unkc8 : 0);
}
}   // namespace f4m_140c451e0

// @f4 0x140c45490
namespace f4m_140c45490 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, uint64_t auiData, unsigned int auiSize);
}

class BSFixedString
{
public:
    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

extern BSFixedString DAT_145a69ce0;

class PipboyValue
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T m_Value;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    uint64_t m_unk00;
    uint32_t m_unk08;
    uint32_t m_uiSize;
    uint32_t m_uiFreeCount;
    uint32_t m_uiFreeOffset;
    Entry* m_pSentinel;
    uint64_t m_unk20;
    Entry* m_pEntries;

    const Entry* FindEntry(const Key& arKey, unsigned int auiHash) const
    {
        if (!m_pEntries)
        {
            return 0;
        }
        const Entry* pEntry = &m_pEntries[static_cast<uint64_t>(auiHash) & (m_uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
        {
            return 0;
        }
        const Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }

    bool GetAt(const Key& arKey, Value& arOutValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.pData), 0);
        const Entry* pFound = FindEntry(arKey, uiHash);
        if (pFound)
        {
            arOutValue = pFound->value;
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue
{
public:
    BSTHashMap<BSFixedString, PipboyValue*> m_Members;

    PipboyValue* GetMember(const BSFixedString& arName) const
    {
        PipboyValue* pResult = 0;
        m_Members.GetAt(arName, pResult);
        return pResult;
    }
};

class PipboyStatusData
{
public:
    uint64_t m_unk00, m_unk08, m_unk10, m_unk18;
    uint64_t m_unk20, m_unk28, m_unk30, m_unk38;
    uint64_t m_unk40, m_unk48, m_unk50, m_unk58;
    uint64_t m_unk60, m_unk68, m_unk70, m_unk78;
    uint64_t m_unk80, m_unk88, m_unk90, m_unk98;
    uint64_t m_unkA0, m_unkA8, m_unkB0, m_unkB8;
    uint64_t m_unkC0, m_unkC8;
    PipboyObject& rStatusObject;

    bool IsDataAvailable() const;
};

// src: PC_PDB_2019 0x140c45490
bool PipboyStatusData::IsDataAvailable() const
{
    PipboyPrimitiveValue<bool>* pUnavailable =
        static_cast<PipboyPrimitiveValue<bool>*>(rStatusObject.GetMember(DAT_145a69ce0));
    return !pUnavailable->m_Value;
}
}   // namespace f4m_140c45490

// @f4 0x140c45530
namespace f4m_140c45530 {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uint64_t HashKey() const { return reinterpret_cast<uint64_t>(data); }

private:
    const char* data;
};

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned id;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    const T& GetValue() const { return value; }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key);

    bool GetMember(const BSFixedString& key, PipboyValue*& value) const { return members.GetAt(key, value); }

private:
    BSTHashMap<BSFixedString, PipboyValue*> members;
};

extern "C" const BSFixedString DAT_145a69ce0; // IsDataUnavailable
extern "C" const BSFixedString DAT_145a69cf0; // IsPlayerDead
extern "C" const BSFixedString DAT_145a69d00; // IsMenuOpen
extern "C" const BSFixedString DAT_145a69d08; // IsPipboyNotEquipped
extern "C" const BSFixedString DAT_145a69d10; // IsInAnimation
extern "C" const BSFixedString DAT_145a69d18; // IsInVats
extern "C" const BSFixedString DAT_145a69d20; // IsInVatsPlayback
extern "C" const BSFixedString DAT_145a69d28; // IsInAutoVanity
extern "C" const BSFixedString DAT_145a69d38; // IsPlayerPipboyLocked
extern "C" const BSFixedString DAT_145a69d30; // IsPlayerMovementLocked

class PipboyStatusData {
public:
    bool IsReadOnly() const;

private:
    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45530
bool PipboyStatusData::IsReadOnly() const
{
    PipboyValue* flag = nullptr;
    status->GetMember(DAT_145a69ce0, flag);
    return static_cast<const PipboyPrimitiveValue<bool>*>(flag)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69cf0)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d00)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d08)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d10)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d18)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d20)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d28)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d38)->GetValue() ||
           status->GetPrimitiveMember<bool>(DAT_145a69d30)->GetValue();
}
}   // namespace f4m_140c45530

// @f4 0x140c456e0
namespace f4m_140c456e0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c456e0Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c456e0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c456e0Iterator {
    explicit Unknown140c456e0Iterator(Unknown140c456e0Entry* entry) : entry(entry) {}

    Unknown140c456e0Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c456e0MemberMap {
    Unknown140c456e0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c456e0Entry* found = nullptr;
        if (entries) {
            Unknown140c456e0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c456e0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c456e0Entry* sentinel;
    void* unk20;
    Unknown140c456e0Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c456e0MemberMap MemberMap;
};

class PipboyArray;

// An actor's life state.  src: PC_PDB_2019 (ACTOR_LIFE_STATE); value names: modding community
enum ACTOR_LIFE_STATE {
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2
};

namespace PlayerLifeStateChanged {

// Sent when the player's life state changes.  src: PC_PDB_2019 (PlayerLifeStateChanged::Event)
struct Event {
    ACTOR_LIFE_STATE eLifeState;
};

}

namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsPlayerDeadKeySC.
extern const BSFixedString DAT_145a69cf0;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Marks the player dead in the status data once the player is dying or dead.
// src: PC_PDB_2019 0x140c456e0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerLifeStateChanged::Event& arEvent, BSTEventSource<PlayerLifeStateChanged::Event>*)
{
    if (arEvent.eLifeState == ACTOR_LIFE_STATE_DYING || arEvent.eLifeState == ACTOR_LIFE_STATE_DEAD) {
        *rStatusObject.GetPrimitiveMember<bool>(DAT_145a69cf0) = true;
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c456e0

// @f4 0x140c457a0
namespace f4m_140c457a0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c457a0Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c457a0Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c457a0Iterator {
    explicit Unknown140c457a0Iterator(Unknown140c457a0Entry* entry) : entry(entry) {}

    Unknown140c457a0Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c457a0MemberMap {
    Unknown140c457a0Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c457a0Entry* found = nullptr;
        if (entries) {
            Unknown140c457a0Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c457a0Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c457a0Entry* sentinel;
    void* unk20;
    Unknown140c457a0Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown140c457a0MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {

// src: PC_PDB_2019 (PlayerInDialogueChanged::Event)
struct Event {
    bool bIsPlayerInDialogue;
};

}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {
struct Event;
}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsPlayerInDialogueKeySC.
extern const BSFixedString DAT_145a69cf8;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the player is in dialogue into the status data.
// src: PC_PDB_2019 0x140c457a0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const PlayerInDialogueChanged::Event& arEvent, BSTEventSource<PlayerInDialogueChanged::Event>*)
{
    *rStatusObject.GetPrimitiveMember<bool>(DAT_145a69cf8) = arEvent.bIsPlayerInDialogue;
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c457a0

// @f4 0x140c45850
namespace f4m_140c45850 {
extern "C" void* FUN_14204c870();
extern "C" void* FUN_140b99330(void* self, void* key);
extern "C" void FUN_140c45b70(void* self);
extern "C" void* DAT_145a69d18;

struct Cls_140c45850 {
    uint8_t unk00[0x28];
    void* f28;
};

struct Key_140c45850 {
    void* f00;
    uint8_t f08;
};

extern "C" int FUN_140c45850(Cls_140c45850* self, Key_140c45850* key)
{
    void* p = FUN_14204c870();
    void* v = *reinterpret_cast<void**>(p);
    if (key->f00 == v) {
        uint8_t b = key->f08;
        void* obj = FUN_140b99330(self->f28, &DAT_145a69d18);
        if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) != b) {
            void** vt = *reinterpret_cast<void***>(obj);
            *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x18) = b;
            reinterpret_cast<void(*)(void*)>(vt[5])(obj);
        }
    }
    FUN_140c45b70(reinterpret_cast<uint8_t*>(self) - 0xa8);
    return 0;
}
}   // namespace f4m_140c45850

// @f4 0x140c458c0
namespace f4m_140c458c0 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The biped slots; the value names are not known.  src: PC_PDB_2019 (BIPED_OBJECT)
enum BIPED_OBJECT {
    BIPED_OBJECT_0 = 0
};

// The biped slots of a form.  src: PC_PDB_2019 (BGSBipedObjectForm); the virtual function names are not known
class BGSBipedObjectForm {
public:
    virtual ~BGSBipedObjectForm();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual bool Unk38(BIPED_OBJECT aeSlot);
};

// The form part of an object: the form ID at 0x14, the form type at 0x1a.  src: PC_PDB_2019 (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
};

// An object with bounds; only the form part is modelled, and the armor's biped slots at 0x1e0.
// src: PC_PDB_2019 (TESBoundObject, TESObjectARMO)
class TESBoundObject : public TESForm {
public:
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    BGSBipedObjectForm bipedObjectForm;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    // GetPipboyObject.  src: PC_PDB_2019 0x1403f5f30
    BIPED_OBJECT FUN_1403f5f30();
};

// The player.
extern TESObjectREFR* DAT_145aa4388;

// The form of the equipped pip-boy.
extern TESForm* DAT_1459dccc8;

// A handle to a reference.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>)
struct Unknown140c458c0Handle {
    uint32_t iHandle;
};

namespace BGSInventoryListEvent {

// What changed in an inventory list; the value names are not known.  src: PC_PDB_2019 (BGSInventoryListEvent::Type)
enum Type : uint16_t {
    Type_2 = 2,
    Type_3 = 3,
    Type_4 = 4
};

// Sent when an inventory list changes.  src: PC_PDB_2019 (BGSInventoryListEvent::Event)
struct Event {
    Type ChangeType;
    Unknown140c458c0Handle hOwner;
    TESBoundObject* pObjAffected;
    uint32_t uiCount;
    uint32_t uiStackId;
};

}

namespace PlayerLifeStateChanged {
struct Event;
}
namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData); only the sinks up to this one are modelled
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*);

private:
    void UpdatePipboyNotEquipped();  // src: PC_PDB_2019 0x140c45c30
};

// Updates the pip-boy-not-equipped status when the inventory list changes (type 4), or when another armor
// that uses the player's pip-boy slot is added or removed (types 2 and 3).
// src: PC_PDB_2019 0x140c458c0
BSEventNotifyControl PipboyStatusData::ProcessEvent(const BGSInventoryListEvent::Event& arEvent, BSTEventSource<BGSInventoryListEvent::Event>*)
{
    if (arEvent.ChangeType == BGSInventoryListEvent::Type_4) {
        UpdatePipboyNotEquipped();
    } else if (arEvent.ChangeType == BGSInventoryListEvent::Type_2 || arEvent.ChangeType == BGSInventoryListEvent::Type_3) {
        TESBoundObject* pObject = arEvent.pObjAffected;
        BIPED_OBJECT eSlot = DAT_145aa4388->FUN_1403f5f30();
        if (pObject->cFormType == 0x1d && pObject->bipedObjectForm.Unk38(eSlot) && pObject->iFormID != DAT_1459dccc8->iFormID) {
            UpdatePipboyNotEquipped();
        }
    }
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c458c0

// @f4 0x140c45950
namespace f4m_140c45950 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            Unk28();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown140c45950Entry {
    const char* key;
    PipboyValue* value;
    Unknown140c45950Entry* next;
};

// A position in the map, or nowhere.
struct Unknown140c45950Iterator {
    explicit Unknown140c45950Iterator(Unknown140c45950Entry* entry) : entry(entry) {}

    Unknown140c45950Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown140c45950MemberMap {
    Unknown140c45950Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown140c45950Entry* found = nullptr;
        if (entries) {
            Unknown140c45950Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c45950Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c45950Entry* sentinel;
    void* unk20;
    Unknown140c45950Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember<bool>)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    template <class T>
    void SetPrimitiveMember(const BSFixedString& arName, T aValue)
    {
        *GetPrimitiveMember<T>(arName) = aValue;
    }

    Unknown140c45950MemberMap MemberMap;
};

class PipboyArray;

namespace PlayerLifeStateChanged {
struct Event;
}

namespace PlayerInDialogueChanged {
struct Event;
}
class MenuOpenCloseEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace LoadingStatusChanged {

// src: PC_PDB_2019 (LoadingStatusChanged::Event)
struct Event {
    bool bisLoading;
};

}
namespace VATSEvents {
struct ModeChange;
}
class UserEventEnabledEvent;

// The pip-boy data groups; their members are not modelled.  src: PC_PDB_2019 (PipboyDataGroup, 152 bytes)
class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// PipboyStatusData::IsLoadingKeySC.
extern const BSFixedString DAT_145a69ce8;

// The pip-boy's status data.  src: PC_PDB_2019 (PipboyStatusData)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*);

private:
    PipboyObject& rStatusObject;
    PipboyArray* pPipboyEffectColorArray;
};

// Copies whether the game is loading into the status data.
// src: PC_PDB_2019 0x140c45950
BSEventNotifyControl PipboyStatusData::ProcessEvent(const LoadingStatusChanged::Event& arEvent, BSTEventSource<LoadingStatusChanged::Event>*)
{
    rStatusObject.SetPrimitiveMember<bool>(DAT_145a69ce8, arEvent.bisLoading);
    return BSEventNotify_Continue;
}
}   // namespace f4m_140c45950

// @f4 0x140c45a00
namespace f4m_140c45a00 {
void FUN_140c45d80(void* p);

int FUN_140c45a00(char* thisPtr)
{
    FUN_140c45d80(thisPtr - 0xc0);
    return 0;
}
}   // namespace f4m_140c45a00

// @f4 0x140c45a20
namespace f4m_140c45a20 {
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct BSFixedString_140c45a20
{
    const char* data;
};

extern BSFixedString_140c45a20 DAT_145a69d30;
extern BSFixedString_140c45a20 DAT_145a69d38;

class PipboyValue_140c45a20
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void SetDirty();        // 0x28

    char pad08[0x18 - 0x8];
};

class PipboyBool_140c45a20 : public PipboyValue_140c45a20
{
public:
    PipboyBool_140c45a20& operator=(bool newValue)
    {
        if (value != newValue)
        {
            value = newValue;
            SetDirty();
        }
        return *this;
    }

    bool value;                     // 0x18
};

struct MemberEntry_140c45a20
{
    const char* key;                        // 0x00
    PipboyValue_140c45a20* value;           // 0x08
    MemberEntry_140c45a20* next;            // 0x10: null when the slot is empty
};

struct PipboyObject_140c45a20
{
    MemberEntry_140c45a20* FindEntry(const BSFixedString_140c45a20& name) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, name.data, 0);
        MemberEntry_140c45a20* result = 0;
        if (entries)
        {
            MemberEntry_140c45a20* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == name.data)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    PipboyValue_140c45a20* GetMember(const BSFixedString_140c45a20& name) const
    {
        PipboyValue_140c45a20* result = 0;
        MemberEntry_140c45a20* entry = FindEntry(name);
        if (entry)
            result = entry->value;
        return result;
    }

    char pad00[0x18];
    uint64_t pad18;
    uint32_t pad20;
    uint32_t capacity;                      // 0x24
    uint32_t free;                          // 0x28
    uint32_t good;                          // 0x2c
    MemberEntry_140c45a20* sentinel;        // 0x30
    uint64_t allocatorPad;                  // 0x38
    MemberEntry_140c45a20* entries;         // 0x40
};

struct StatusEvent_140c45a20
{
    uint32_t flags;
};

// src: RTTI (class name; event sink at virtual slot 1)
class PipboyStatusData
{
public:
    int FUN_140c45a20(const StatusEvent_140c45a20& event);

    void* vtable;                           // 0x00
    PipboyObject_140c45a20* object;         // 0x08
};

// Mirrors the two status flags of the event into the Pipboy data object.
int PipboyStatusData::FUN_140c45a20(const StatusEvent_140c45a20& event)
{
    uint32_t flags = event.flags;
    *static_cast<PipboyBool_140c45a20*>(object->GetMember(DAT_145a69d30)) = (~flags & 1) != 0;
    flags = event.flags;
    *static_cast<PipboyBool_140c45a20*>(object->GetMember(DAT_145a69d38)) = (~(flags >> 8) & 1) != 0;
    return 0;
}
}   // namespace f4m_140c45a20

// @f4 0x140c45b70
namespace f4m_140c45b70 {
// src: PC_PDB_2019 0x140c45b70

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad08[0x10];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad08[0x10];
    PipboyMemberMap Members;   // +0x18
};

class UI
{
public:
    char pad000[0x1f8];
    unsigned int uiMenuMode;   // +0x1f8
};

extern "C" UI* DAT_1458d0898;
extern "C" BSFixedString DAT_145a69d00;   // status member name

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    char pad08[0x90];
};

class PipboyStatusData : public PipboyDataGroup
{
public:
    void UpdateMenuOpened();

    char pad98[0xd0 - 0x98];
    PipboyObject& rStatusObject;   // +0xd0
};

void PipboyStatusData::UpdateMenuOpened()
{
    const bool bMenuOpened = DAT_1458d0898->uiMenuMode > 0;
    PipboyPrimitiveValue<bool>* pValue = rStatusObject.GetPrimitiveMember<bool>(DAT_145a69d00);
    if (pValue->Value != bMenuOpened) {
        pValue->Value = bMenuOpened;
        pValue->SetDirty();
    }
}
}   // namespace f4m_140c45b70

// @f4 0x140c45c30
namespace f4m_140c45c30 {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

private:
    class TESBoundObject* object;
    class Stack* stacks;
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

class BGSInventoryList {
public:
    unsigned char inventoryEventState[0x58];
    BSTArray<BGSInventoryItem> inventory;
    unsigned char inventoryState[8];
    BSReadWriteLock inventoryLock;
};

class PlayerCharacter {
public:
    unsigned char referenceState[0xf8];
    BGSInventoryList* inventoryList;
};
extern "C" PlayerCharacter* DAT_145aa4388;

enum BIPED_OBJECT : int;
class TESContainer;
class PipboyStatusData;
struct FindPipboy {
    PipboyStatusData* status;
    const BIPED_OBJECT& slot;
    bool& found;
};
struct VisitPipboyContainer {
    BGSInventoryItem& scratchItem;
    const FindPipboy& findPipboy;
};
extern "C" BIPED_OBJECT FUN_1403f5f30(const PlayerCharacter* player);
extern "C" TESContainer* FUN_1404011f0(PlayerCharacter* player);
extern "C" bool FUN_140c466c0(const BSTArray<BGSInventoryItem>* items, const FindPipboy& findPipboy);
extern "C" bool FUN_140c467d0(const TESContainer* container, const VisitPipboyContainer& visitor);

class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    uintptr_t HashKey() const { return reinterpret_cast<uintptr_t>(data); }

private:
    const char* data;
};
extern "C" const BSFixedString DAT_145a69d08;
namespace BSCRC32 { void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed); }

template <class Key, class Value> class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    const Entry* Find(const Key& key) const
    {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key.HashKey(), 0);
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

private:
    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;
};

namespace Json { class Value; }
class BSBinarySerializer;

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned uiId;
    bool isDirtyToGame;
    bool isDirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> void GetPrimitiveMember(const BSFixedString& key, PipboyPrimitiveValue<T>*& member)
    {
        const auto* entry = memberMap.Find(key);
        if (entry)
            member = static_cast<PipboyPrimitiveValue<T>*>(entry->value);
    }

private:
    BSTHashMap<BSFixedString, PipboyValue*> memberMap;
};

class PipboyStatusData {
    void UpdatePipboyNotEquipped();

    unsigned char statusState[0xd0];
    PipboyObject* status;
};

// src: PC_PDB_2019 0x140c45c30
void PipboyStatusData::UpdatePipboyNotEquipped()
{
    bool equipped = false;
    if (DAT_145aa4388) {
        const BIPED_OBJECT slot = FUN_1403f5f30(DAT_145aa4388);
        const FindPipboy findPipboy = { this, slot, equipped };
        PlayerCharacter* player = DAT_145aa4388;
        if (BGSInventoryList* list = player->inventoryList) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(list->inventoryLock);
            FUN_140c466c0(&list->inventory, findPipboy);
        } else if (TESContainer* container = FUN_1404011f0(player)) {
            const VisitPipboyContainer visitor = { BGSInventoryItem::GetScratchItem(), findPipboy };
            FUN_140c467d0(container, visitor);
        }
    }
    PipboyPrimitiveValue<bool>* notEquipped = nullptr;
    status->GetPrimitiveMember(DAT_145a69d08, notEquipped);
    const bool newValue = !equipped;
    notEquipped->SetValue(newValue);
}
}   // namespace f4m_140c45c30

// @f4 0x140c45d80
namespace f4m_140c45d80 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSFixedString
{
    uint64_t data;

    inline bool operator==(const BSFixedString& arOther) const
    {
        return data == arOther.data;
    }
};

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void NotifyChanged();
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;

    inline void SetValue(T aValue)
    {
        if (value != aValue)
        {
            value = aValue;
            NotifyChanged();
        }
    }
};

struct PipboyMemberEntry
{
    BSFixedString key;
    PipboyValue* value;
    PipboyMemberEntry* pNext;
};

struct PipboyMemberTable
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    PipboyMemberEntry* pSentinel;
    uint64_t unk20;
    PipboyMemberEntry* pEntries;

    inline PipboyMemberEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.data, 0);
        PipboyMemberEntry* pFound = 0;
        if (pEntries)
        {
            PipboyMemberEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    inline bool Find(const BSFixedString& arKey, PipboyValue*& arpValue) const
    {
        PipboyMemberEntry* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arpValue = pEntry->value;
            return true;
        }
        return false;
    }
};

class PipboyObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PipboyMemberTable memberMap;

    template <class T>
    inline void SetMemberValue(const BSFixedString& arKey, const T& arValue)
    {
        PipboyValue* pVal = 0;
        memberMap.Find(arKey, pVal);
        static_cast<PipboyPrimitiveValue<T>*>(pVal)->SetValue(arValue);
    }
};

struct VATS
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    int32_t eMode;
};

extern VATS* DAT_1458e2a30;
extern BSFixedString DAT_145a69d20;

class PipboyDataGroup
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8;
    uint64_t unkC0; uint64_t unkC8;
};

class PipboyStatusData : public PipboyDataGroup
{
public:
    PipboyObject& rStatusObject;
    void* pPipboyEffectColorArray;

private:
    void UpdateInVatsPlayback();
};

// src: PC_PDB_2019 0x140c45d80
void PipboyStatusData::UpdateInVatsPlayback()
{
    rStatusObject.SetMemberValue<bool>(DAT_145a69d20, DAT_1458e2a30->eMode != 0);
}
}   // namespace f4m_140c45d80

// @f4 0x140c45e40
namespace f4m_140c45e40 {
struct Player_140c451e0;

struct VirtualThing_140c45e40 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual uint8_t unk38(uint32_t value);
};

struct Object_140c45e40 {
    uint8_t unk00[0x14];              
    uint32_t value;                   
    uint8_t unk18[2];                 
    uint8_t type;                     
    uint8_t unk1b[0x1c5];             
    VirtualThing_140c45e40 subObject; 
};

struct GlobalThing_140c45e40 {
    uint8_t unk00[0x14]; 
    uint32_t value;      
};

extern Player_140c451e0* DAT_145aa4388;
extern GlobalThing_140c45e40* DAT_1459dccc8;

uint32_t FUN_1403f5f30(void* arg);

uint8_t FUN_140c45e40(void* arg, Object_140c45e40* object)
{
    uint32_t kind = FUN_1403f5f30(DAT_145aa4388);

    if (object->type != 0x1d)
        return 0;
    if (!object->subObject.unk38(kind))
        return 0;

    return object->value != DAT_1459dccc8->value;
}
}   // namespace f4m_140c45e40

// @f4 0x140c45ea0
namespace f4m_140c45ea0 {
struct VirtualInterface
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual bool unknown038(int value);
};

struct Object
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
    uint8_t unknown018[2];
    uint8_t unknown01a;
    uint8_t unknown01b[0x1c5];
    VirtualInterface unknown1e0;
};

struct GlobalData
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

extern GlobalData* DAT_1459dccc8;

uint8_t FUN_140c45ea0(void* context, Object* object, int value)
{
    if (object->unknown01a != 0x1d)
        return false;
    if (!object->unknown1e0.unknown038(value))
        return false;
    return object->unknown014 != DAT_1459dccc8->unknown014;
}
}   // namespace f4m_140c45ea0

// @f4 0x140c45ef0
namespace f4m_140c45ef0 {
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> aRef) const;
};

class PlayerCharacter {
public:
    bool GetUnderAIControl();

    // src: CommonLibF4 Actor.h, Actor::BOOL_FLAGS and ActorState::interactingState
    bool IsGettingOnOffMount() const { return (uiFlags & (1u << 3)) != 0; }
    enum INTERACTING_STATE : unsigned int { kNotInteracting, kWaitingToInteract, kInteracting, kWaitingToStopInteracting };

    char pad000[0x134];
    unsigned int : 18;
    INTERACTING_STATE interactingState : 2;
    char pad138[0x43C - 0x138];
    unsigned int uiFlags;
};

class PipboyManager {
public:
    // src: CommonLibF4 PipboyManager.h
    char pad000[0x1A8];
    int loweringReason;
    char pad1AC[0x1C6 - 0x1AC];
    bool pipboyOpening;
    bool pipboyClosing;
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern PipboyManager* DAT_1459d9dd0;

class PipboyStatusData {
    bool IsInAnimation() const;
};

// src: PC_PDB_2019 0x140c45ef0
bool PipboyStatusData::IsInAnimation() const
{
    if (!DAT_145aa4388) {
        return false;
    }
    if (DAT_145aa4388->IsGettingOnOffMount()
            || DAT_1459d7608->IsReferenceInSynchronizedScene(DAT_145aa4390)
            || DAT_145aa4388->GetUnderAIControl()
            || DAT_145aa4388->interactingState == PlayerCharacter::kWaitingToInteract
            || DAT_145aa4388->interactingState == PlayerCharacter::kWaitingToStopInteracting
            || DAT_1459d9dd0->pipboyOpening || DAT_1459d9dd0->pipboyClosing || DAT_1459d9dd0->loweringReason != 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140c45ef0

// @f4 0x140c45fe0
namespace f4m_140c45fe0 {
extern char* DAT_1459dccc8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c45fe0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value3 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value2);
    if (value3 == 0x1D) {
        char* value5 = *reinterpret_cast<char**>((value1 + 0x1E0));
        uint8_t result6 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>((value1 + 0x1E0)))[7]((value1 + 0x1E0), value4);
        if (result6 != 0) {
            char* value7 = DAT_1459dccc8;
            uint32_t value8 = *reinterpret_cast<uint32_t*>((value7 + 0x14));
            uint32_t value9 = *reinterpret_cast<uint32_t*>((value1 + 0x14));
            if (value9 != value8) {
                char* value10 = *reinterpret_cast<char**>((arg0 + 0x10));
                *reinterpret_cast<uint8_t*>(value10) = 1;
                return 0;
            }
            return 1;
        }
    }
    return 1;
}
}   // namespace f4m_140c45fe0
