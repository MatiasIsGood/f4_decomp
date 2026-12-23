// src/f4staging/f4blk_140310000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1403160d0
namespace f4m_1403160d0 {
struct Condition;
struct Reference;
struct ReferenceSource;

struct ConditionEvaluator
{
    virtual void Reset();
    virtual bool Evaluate(Condition* condition, Reference* target);
};

struct ReferenceCount
{
    virtual void Retain();
    virtual void DeleteThis();

    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct Reference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCount lifetime;
    uint64_t attachedState[4];
    ConditionEvaluator evaluator;
};

struct ReferencePtr
{
    Reference* pointer;
};

struct Candidate
{
    void* definition;
    void* data;
    Condition* condition;
    uint64_t flags;
};

struct Candidates
{
    Candidate* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ConditionGroup
{
    uint64_t groupState[49];
    Candidates candidates;
};

struct ReferenceHandle
{
    uint32_t value;
};

ReferenceHandle* FUN_14047bd90(ReferenceSource* source, ReferenceHandle* handle, uint32_t index, bool includeDisabled);
bool FUN_14000ac90(const ReferenceHandle* handle, ReferencePtr* reference);

inline Reference* ResolveCandidate(ReferenceHandle candidateHandle)
{
    ReferencePtr candidate = { 0 };
    FUN_14000ac90(&candidateHandle, &candidate);
    return candidate.pointer;
}

bool FUN_1403160d0(const ConditionGroup* group, Reference* subject, ReferenceSource* source)
{
    bool matched = false;
    const Candidates& candidates = group->candidates;
    if (candidates.count > 1)
    {
        bool hasOtherCondition = false;
        bool hasMatchingCandidate = false;
        for (uint32_t index = 0; index < candidates.count; ++index)
        {
            if (matched)
            {
                break;
            }

            Condition* condition = candidates.entries[index].condition;
            ReferenceHandle handle;
            Reference* candidateReference = ResolveCandidate(*FUN_14047bd90(source, &handle, index, false));
            if (candidateReference && candidateReference != subject)
            {
                if (condition)
                {
                    hasOtherCondition = true;
                    matched = hasMatchingCandidate;
                }
            }
            else if (condition)
            {
                hasMatchingCandidate = subject->evaluator.Evaluate(condition, 0);
                matched = hasMatchingCandidate;
            }
            else
            {
                hasMatchingCandidate = true;
                matched = hasOtherCondition;
            }
            if (candidateReference)
            {
                candidateReference->lifetime.Release();
            }
        }
    }
    return matched;
}
}   // namespace f4m_1403160d0

// @f4 0x140316910
namespace f4m_140316910 {
struct ConditionTarget;

// Condition interface; slot 1 evaluates it against a target.
class ConditionCheck
{
public:
    virtual ~ConditionCheck();
    virtual bool Evaluate(ConditionTarget* target, ConditionTarget* other);
};

// Object with an embedded condition and a flag (bit 28) that bypasses it.
struct ConditionalObject
{
    uint8_t headerData[0xd8];
    ConditionCheck condition;   // 0xd8
    uint8_t pade0[0x17c - 0xe0];
    uint32_t flags;             // 0x17c

    bool IsAlwaysTrue() const { return (flags >> 28) & 1; }
};

ConditionTarget* FUN_1401e29d0(ConditionalObject* object);

// True when the bypass flag is set or the condition passes for the object's target.
bool FUN_140316910(ConditionalObject* object)
{
    return object->IsAlwaysTrue() || object->condition.Evaluate(FUN_1401e29d0(object), 0);
}
}   // namespace f4m_140316910

// @f4 0x140316970
namespace f4m_140316970 {
// src: reasoned (an embedded condition list with a check in slot 1)
class Conditions_140316970
{
public:
    virtual void Unk00();
    virtual bool Evaluate(void* subject, void* target); // slot 1
};

void* FUN_1401e29d0(); // the player

// src: RTTI
class BGSTerminal
{
public:
    bool FUN_140316970();
    bool IsDeleted() const { return (flags10 >> 25) & 1; }
    bool IsLocked() const { return (flags17C >> 28) & 1; }

    uint8_t              unk000[0x10];
    uint32_t             flags10;    // 0x10
    uint8_t              unk014[0xC4];
    Conditions_140316970 conditions; // 0xD8
    uint8_t              unk0E0[0x9C];
    uint32_t             flags17C;   // 0x17C
};

// Virtual slot 34: true when the terminal is not locked, its conditions fail for the player, and flag 25 is set.
bool BGSTerminal::FUN_140316970()
{
    if (!IsLocked() && !conditions.Evaluate(FUN_1401e29d0(), NULL) && IsDeleted())
        return true;
    return false;
}
}   // namespace f4m_140316970

// @f4 0x1403169e0
namespace f4m_1403169e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    // GetAt, GetAtImpl, RemoveAt and RemoveImpl follow the symbol map; their bodies and parameters are reasoned.
    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (class TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    struct ContainerObject;

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESFurniture;

// The furniture-to-container map of TESFurniture.cpp (its real symbol name is unknown).
extern BSTHashMap<TESFurniture*, TESContainer*, BSTDefaultScatterTable> DAT_1436e33b8;

class TESFurniture
{
protected:
    void ClearContainer();
};

// src: PC_PDB_2019 0x1403169e0
void TESFurniture::ClearContainer()
{
    TESContainer* pcont = 0;
    DAT_1436e33b8.GetAtImpl(this, pcont);
    if (pcont)
    {
        DAT_1436e33b8.RemoveImpl(this);
        delete pcont;
    }
}
}   // namespace f4m_1403169e0

// @f4 0x140316cc0
namespace f4m_140316cc0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x40000000;
    } else {
        fields[95] &= ~0x40000000;
    }
}
}   // namespace f4m_140316cc0

// @f4 0x140316ce0
namespace f4m_140316ce0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask80000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x80000000;
    } else {
        fields[95] &= ~0x80000000;
    }
}
}   // namespace f4m_140316ce0

// @f4 0x140316d00
namespace f4m_140316d00 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_14006b2a0();

void FUN_140316d00(int64_t argument1)

{
  int64_t value1;
  char value2;
  
  value1 = FUN_14006b2a0();
  value2 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0xd8) + 8)))((uint64_t)((int64_t *)(argument1 + 0xd8)), (uint64_t)(*(uint64_t *)(value1 + 0x708)), (uint64_t)(0)));
  if (value2 != '\0') {
    *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) | 0x20000000;
    return;
  }
  *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) & 0xdfffffff;
  return;
}
}   // namespace f4m_140316d00

// @f4 0x140316d80
namespace f4m_140316d80 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140316d80(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140316d80

// @f4 0x140316db0
namespace f4m_140316db0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140316db0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140316db0

// @f4 0x140316dd0
namespace f4m_140316dd0 {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* aStr);
    ~BSFixedString();

    void* m_pData;
};

// The looked-up record.  src: reasoned name
struct Record
{
    char pad000[0x1a];
    unsigned char m_type;   // 0x1a
};

// Looks the record up by name.  src: reasoned name
extern "C" Record* FUN_140152d40(BSFixedString& aName);

// Looks up the named record and keeps it only when it has the wanted type.
// src: reasoned name
Record* FUN_140316dd0(const char* a1)
{
    Record* result = NULL;
    Record* r = FUN_140152d40(BSFixedString(a1));
    if (r != NULL && r->m_type == 4)
        result = r;
    return result;
}
}   // namespace f4m_140316dd0

// @f4 0x140316e20
namespace f4m_140316e20 {
// Form whose sub-records can be looked up by their four-character type.
class RecordedForm
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void* GetObjectTemplateData();

    void* FUN_140316e20(uint32_t type);

    uint8_t pad008[0x158];
    uint8_t appearanceData[8];  // 0x160
};

void* FUN_140315260(RecordedForm* form);
void* FUN_140152370(RecordedForm* form, uint32_t componentKind, uint32_t type);

// Returns the data for the given record type ('OBJT', 'APPA', 'CCNT'), falling back to the generic component lookup.
void* RecordedForm::FUN_140316e20(uint32_t type)
{
    void* data = 0;
    if (type == 0x544a424f)  // 'OBJT'
        data = GetObjectTemplateData();
    else if (type == 0x41505041)  // 'APPA'
        data = appearanceData;
    else if (type == 0x544e4343)  // 'CCNT'
        data = FUN_140315260(this);
    if (!data)
        data = FUN_140152370(this, 0x1b, type);
    return data;
}
}   // namespace f4m_140316e20

// @f4 0x140316eb0
namespace f4m_140316eb0 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436cdf48[];
extern unsigned char DAT_1436cb140[];

uint32_t FUN_140316eb0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value2) = static_cast<uint32_t>(value1);
    if (!(static_cast<uint32_t>(value1) == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = FUN_140153690(value3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(value2, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value2);
            const uint64_t callResult3 = FUN_140152c90(value7);
            const uint64_t callResult4 = FUN_142936c62(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cdf48), 0);
            *reinterpret_cast<uint64_t*>(arg2 + 0x10) = callResult4;
            return 1;
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
    return 1;
}
}   // namespace f4m_140316eb0

// @f4 0x140316f50
namespace f4m_140316f50 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140316f50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140316f50

// @f4 0x140316fd0
namespace f4m_140316fd0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140316fd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140316fd0
