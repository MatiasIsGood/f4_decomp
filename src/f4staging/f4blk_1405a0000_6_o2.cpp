// src/f4staging/f4blk_1405a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include <stdint.h>

// @f4 0x1405a6080
namespace f4m_1405a6080 {
extern float DAT_145ac7a08;
extern void* DAT_1458cee98;

void FUN_140f0f090(void* manager, void* object);

struct ObjectWithVtable_1405a6080
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(uint32_t flags);

    uint8_t unk08_pad[0xF8 - sizeof(void*)];
    uint32_t valueBits;
};

void FUN_1405a6080(ObjectWithVtable_1405a6080* self)
{
    float value = DAT_145ac7a08;
    uint32_t bits = *(uint32_t*)&value;
    self->valueBits = bits;
    FUN_140f0f090(DAT_1458cee98, self);
    self->unk68(0x80000000);
}
}   // namespace f4m_1405a6080

// @f4 0x1405a60d0
namespace f4m_1405a60d0 {
extern float DAT_142c4b1f4; // the default value

// A float kept as a one-member struct.
struct FUN_1405a60d0_Value
{
    float value;
};

// Reasoned: resets the value at 0xf8 to the default.
struct FUN_1405a60d0_Object
{
    void FUN_1405a60d0();

    uint8_t             unk00[0xf8];
    FUN_1405a60d0_Value value; // 0xf8
};

void FUN_1405a60d0_Object::FUN_1405a60d0()
{
    FUN_1405a60d0_Value v = { DAT_142c4b1f4 };
    value = v;
}
}   // namespace f4m_1405a60d0

// @f4 0x1405a6160
namespace f4m_1405a6160 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// Checks the reactions of one faction (a function of an unnamed namespace); 0 stops the walk.  src: modding community
// (Buffout 4 PDB)
int32_t FUN_1405a65c0(TESForm* faction);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x1b8];  // src: reasoned (the factions start at +0x1b8)
    PointerArray<TESForm> factions;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A faction.  src: RTTI
class TESFaction {
public:
    // TESFaction::CheckFactionReactions  // src: modding community (Buffout 4 PDB)
    static void CheckFactionReactions();
};

// Checks the reactions of every faction, until one check fails.
void TESFaction::CheckFactionReactions()
{
    for (TESForm* faction : DAT_1458cf080->factions) {
        if (faction && !FUN_1405a65c0(faction)) {
            break;
        }
    }
}
}   // namespace f4m_1405a6160

// @f4 0x1405a61c0
namespace f4m_1405a61c0 {
// Reasoned: sets or clears flags (0x58) and notifies (virtual at 0x68, with 2).
class FUN_1405a61c0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Notify(int32_t what); // 0x68

    void FUN_1405a61c0(uint32_t mask, bool set);

    uint8_t  unk08[0x50];
    uint32_t flags; // 0x58
};

void FUN_1405a61c0_Object::FUN_1405a61c0(uint32_t mask, bool set)
{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
    Notify(2);
}
}   // namespace f4m_1405a61c0

// @f4 0x1405a61f0
namespace f4m_1405a61f0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

struct BSStringT_1405a61f0
{
    void FUN_141b427e0(); // destructor

    uint64_t data;
};

struct Member_1405a61f0
{
    void FUN_1401690c0(); // destructor

    uint64_t data;
};

// One queued request.
struct Request_1405a61f0
{
    BSStringT_1405a61f0 name;   // 0x00
    BSStringT_1405a61f0 text;   // 0x08
    Member_1405a61f0    member; // 0x10
};

// A link of the pending list.
struct Node_1405a61f0
{
    void FUN_1405a7fd0(uint64_t unk2, uint64_t unk3); // destructor

    Request_1405a61f0* request; // 0x00
    Node_1405a61f0*    next;    // 0x08
};

struct Queue_1405a61f0
{
    void FUN_1405a61f0();

    uint8_t            unk00[0xE0];
    Request_1405a61f0* current; // 0xE0
    Node_1405a61f0*    pending; // 0xE8
};

// Deletes the current request and every pending one.
void Queue_1405a61f0::FUN_1405a61f0()
{
    while (pending || current)
    {
        Request_1405a61f0* request = current;
        if (request)
        {
            request->member.FUN_1401690c0();
            request->text.FUN_141b427e0();
            request->name.FUN_141b427e0();
            FUN_141b0f2e0(&MemoryManager::GetSingleton(), request, false);
        }
        Node_1405a61f0* node = pending;
        if (node)
        {
            pending = node->next;
            current = node->request;
            node->next = NULL;
            node->FUN_1405a7fd0(0, 0);
            FUN_141b0f2e0(&MemoryManager::GetSingleton(), node, false);
        }
        else
        {
            current = NULL;
        }
    }
}
}   // namespace f4m_1405a61f0

// @f4 0x1405a6300
namespace f4m_1405a6300 {
struct RANK_DATA;
extern char DAT_1438cc980[];          // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

void FUN_141b0f450(char* pBuffer, unsigned int* pFence);   // MemoryManager::UpdateInitState

// BSSimpleList<RANK_DATA*>::Remove. noalias is what lets the later call stay a tail jmp
// although the address of apRemove is passed here.
__declspec(noalias) void FUN_1405a7e30(BSSimpleList<RANK_DATA*>* apList, RANK_DATA* const* apItem, void (*apCallback)(BSSimpleList<RANK_DATA*>*, void*), void* apContext);
// BSSimpleList<RANK_DATA*>::RemoveAll
void FUN_1405a7fd0(BSSimpleList<RANK_DATA*>* apList, void (*apCallback)(BSSimpleList<RANK_DATA*>*, void*));

// src: PC_PDB_2019 (TESFaction layout: bases and the members before m_rankDataList by name and offset)
class TESFaction {
public:
    __int64 TESForm_unk00[4];
    __int64 TESFullName_unk20[2];
    __int64 TESReactionForm_unk30[4];
    void* pCrimeGoldMap;            // 0x50
    __int64 data[1];                // 0x58 FACTION_DATA
    __int64 CrimeData[9];           // 0x60 FACTION_CRIME_DATA
    __int64 VendorData[7];          // 0xa8 FACTION_VENDOR_DATA
    BSSimpleList<RANK_DATA*> m_rankDataList;   // 0xe0

protected:
    void RemoveRankData(RANK_DATA* apRemove);
};

static __forceinline void FreeNode(BSSimpleList<RANK_DATA*>* pNext)
{
    FUN_1405a7fd0(pNext, 0);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(pNext, false);
}

// src: PC_PDB_2019 0x1405a6300
void TESFaction::RemoveRankData(RANK_DATA* apRemove)
{
    BSSimpleList<RANK_DATA*>* pPrev = 0;
    BSSimpleList<RANK_DATA*>* pNode = &m_rankDataList;
    while (pNode) {
        if (!pNode->m_pkNext && !pNode->m_item)
            return;
        if (pNode->m_item == apRemove)
            break;
        pPrev = pNode;
        pNode = pNode->m_pkNext;
    }
    if (!pNode)
        return;
    if (pPrev) {
        FUN_1405a7e30(pPrev, &apRemove, 0, 0);
        return;
    }
    BSSimpleList<RANK_DATA*>* pNext = pNode->m_pkNext;
    if (pNext) {
        pNode->m_pkNext = pNext->m_pkNext;
        pNode->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        FreeNode(pNext);
    } else {
        pNode->m_item = 0;
    }
}
}   // namespace f4m_1405a6300

// @f4 0x1405a6430
namespace f4m_1405a6430 {
struct RANK_DATA;
void FUN_1405a77b0(BSSimpleList<RANK_DATA*>* list, RANK_DATA* const* item, void* allocFn, void* arg);

struct TESFullNameData { void* vtbl; void* fullName; };
struct TESReactionData { void* vtbl; void* groupList; void* reactions; void* extra; };
struct FactionFlags { uint64_t flags; };
struct FactionCrime { uint64_t crimeFields[9]; };
struct FactionVendor { uint64_t vendorFields[7]; };

class TESFaction : public TESForm {
protected:
    void AddRankDataAtIndex(int aiRank, RANK_DATA* apData);

public:
    TESFullNameData fullNameData;
    TESReactionData reactionData;
    void* pCrimeGoldMap;
    FactionFlags data;
    FactionCrime CrimeData;
    FactionVendor VendorData;
    BSSimpleList<RANK_DATA*> m_rankDataList;
};

__forceinline BSSimpleList<RANK_DATA*>* ConstructNode(BSSimpleList<RANK_DATA*>* mem, RANK_DATA* item)
{
    mem->m_item = item;
    mem->m_pkNext = 0;
    return mem;
}

__forceinline void AddHeadItem(BSSimpleList<RANK_DATA*>* list, RANK_DATA* item)
{
    if (!list->m_item)
    {
        list->m_item = item;
        return;
    }
    void* mem = MemoryManager::Instance().Allocate(sizeof(BSSimpleList<RANK_DATA*>), 0, false);
    BSSimpleList<RANK_DATA*>* node = mem ? ConstructNode(static_cast<BSSimpleList<RANK_DATA*>*>(mem), list->m_item) : 0;
    node->m_pkNext = list->m_pkNext;
    list->m_pkNext = node;
    list->m_item = item;
}

// src: PC_PDB_2019 0x1405a6430
void TESFaction::AddRankDataAtIndex(int aiRank, RANK_DATA* apData)
{
    if (!apData)
        return;
    BSSimpleList<RANK_DATA*>* head = &m_rankDataList;
    int index = 0;
    BSSimpleList<RANK_DATA*>* last = 0;
    for (BSSimpleList<RANK_DATA*>* node = head; node; node = node->m_pkNext)
    {
        if (!node->m_pkNext && !node->m_item)
            break;
        if (index == aiRank)
        {
            AddHeadItem(node, apData);
            return;
        }
        ++index;
        last = node;
    }
    if (!last)
    {
        AddHeadItem(head, apData);
        return;
    }
    FUN_1405a77b0(last, &apData, 0, 0);
}
}   // namespace f4m_1405a6430

// @f4 0x1405a65c0
namespace f4m_1405a65c0 {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: modding community (FormType 0x0E = FACT)
enum FormType
{
    FORM_TYPE_FACTION = 0x0E
};

// src: PC_PDB_2019 (TESForm, reduced; vtable slot 13 = AddChange)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t auiChangeFlags);   // 13

    void* SourceFiles;               // 08
    unsigned int iFormFlags;         // 10
    unsigned int iFormID;            // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;         // 1a
};

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: PC_PDB_2019 (GROUP_REACTION)
struct GROUP_REACTION
{
    TESForm* pForm;          // 00
    int iReaction;           // 08
    int iFightReaction;      // 0c
};

// src: PC_PDB_2019 (TESFullName component)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* sFullName;   // 08
};

// src: PC_PDB_2019 (TESReactionForm component)
class TESReactionForm
{
public:
    virtual ~TESReactionForm();

    FIGHT_REACTION GetFactionCombatRelation(TESForm* apForm);
    void SetFightReaction(TESForm* apForm, int aiFightReaction);

    BSSimpleList<GROUP_REACTION*> ReactionList;   // 08
};

// src: PC_PDB_2019 (TESFaction, reduced)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
};

namespace
{
    // src: PC_PDB_2019 0x1405a65c0
    // Every faction this one counts as an ally or friend gets at least a friendly reaction back.
    BSContainer::ForEachResult FactionReactionsFunctor(TESForm* apForm)
    {
        TESFaction* pFaction = static_cast<TESFaction*>(apForm);
        if (pFaction)
        {
            BSSimpleList<GROUP_REACTION*>& list = pFaction->ReactionList;
            if (list.m_pkNext || list.m_item)
            {
                for (BSSimpleList<GROUP_REACTION*>* pNode = &list; pNode; pNode = pNode->m_pkNext)
                {
                    GROUP_REACTION* pReaction = pNode->m_item;
                    if (!pReaction)
                        continue;
                    TESFaction* pOther = static_cast<TESFaction*>(pReaction->pForm);
                    if (pOther && pOther->cFormType == FORM_TYPE_FACTION
                        && (pReaction->iFightReaction == FIGHT_REACTION_ALLY || pReaction->iFightReaction == FIGHT_REACTION_FRIEND))
                    {
                        FIGHT_REACTION eBack = pOther->GetFactionCombatRelation(pFaction);
                        if (eBack != FIGHT_REACTION_ALLY && eBack != FIGHT_REACTION_FRIEND)
                        {
                            pOther->SetFightReaction(pFaction, FIGHT_REACTION_FRIEND);
                            pOther->AddChange(4);
                        }
                    }
                }
            }
        }
        return BSContainer::kContinue;
    }
}
}   // namespace f4m_1405a65c0

// @f4 0x1405a66a0
namespace f4m_1405a66a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405a66a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405a66a0

// @f4 0x1405a6720
namespace f4m_1405a6720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405a6720(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405a6720

// @f4 0x1405a67b0
namespace f4m_1405a67b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405a67b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405a67b0

// @f4 0x1405a67d0
namespace f4m_1405a67d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405a67d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405a67d0

// @f4 0x1405a6820
namespace f4m_1405a6820 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1405a6820(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405a6820

// @f4 0x1405a6870
namespace f4m_1405a6870 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405a6870(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405a6870

// @f4 0x1405a68d0
namespace f4m_1405a68d0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1405a68d0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1405a68d0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1405a68d0

// @f4 0x1405a68f0
namespace f4m_1405a68f0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1405a68f0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1405a68f0

// @f4 0x1405a6910
namespace f4m_1405a6910 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1405a6910(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405a6910

// @f4 0x1405a69e0
namespace f4m_1405a69e0 {
struct ListItem;

// The visitor handed each item of the list; returns 1 to go on.
struct ItemVisitor
{
	int FUN_1405a73a0(ListItem* a_item);
};

// A node of a singly linked list whose head node is held inline.
struct ListNode
{
	ListItem* m_item;
	ListNode* m_next;
};

// An object holding a list of items after its first field.
struct ItemListOwner
{
	void* m_unk00;
	ListNode m_head;

	void FUN_1405a69e0(ItemVisitor* a_visitor);
};

// Visits every item of the list in order until the visitor asks to stop.
void ItemListOwner::FUN_1405a69e0(ItemVisitor* a_visitor)
{
	ListNode* node = &m_head;
	if (node->m_next == 0 && node->m_item == 0)
		return;
	do
	{
		if (a_visitor->FUN_1405a73a0(node->m_item) != 1)
			return;
		node = node->m_next;
	} while (node);
}
}   // namespace f4m_1405a69e0

// @f4 0x1405a6a30
namespace f4m_1405a6a30 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_1405a6a30(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1405a6a30

// @f4 0x1405a6ba0
namespace f4m_1405a6ba0 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e2268[];
extern unsigned char DAT_1436cb140[];

bool FUN_1405a6ba0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    bool result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2) = value101;
    if (!(value101 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t callResult351 = FUN_140153690(arg3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            FUN_1401549f0(arg2, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2);
            const uint64_t callResult531 = FUN_140152c90(value511);
            const uint64_t callResult851 = FUN_142936c62(callResult531, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e2268), 0);
            *reinterpret_cast<uint64_t*>(arg1) = callResult851;
            result = callResult851 != 0;
        } else {
            result = static_cast<bool>(1);
        }
    } else {
        result = static_cast<bool>(1);
    }
    return result;
}
}   // namespace f4m_1405a6ba0

// @f4 0x1405a6c20
namespace f4m_1405a6c20 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1405a6c20(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405a6c20

// @f4 0x1405a6ce0
namespace f4m_1405a6ce0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1405a7ad0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1405a6ce0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1405a7ad0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405a6ce0

// @f4 0x1405a6e50
namespace f4m_1405a6e50 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405a7d20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405a6ce0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405a6e50(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405a6ce0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405a7d20(table);
    }
}
}   // namespace f4m_1405a6e50
