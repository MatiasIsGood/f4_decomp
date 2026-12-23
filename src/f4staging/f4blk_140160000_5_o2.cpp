// src/f4staging/f4blk_140160000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140165010
namespace f4m_140165010 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140165010(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140165010

// @f4 0x140165060
namespace f4m_140165060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140165060(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140165060

// @f4 0x1401650b0
namespace f4m_1401650b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401650b0(ManagedObject* const& object)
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
}   // namespace f4m_1401650b0

// @f4 0x140165120
namespace f4m_140165120 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4bf38;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140165120(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4bf38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140165120

// @f4 0x140165180
namespace f4m_140165180 {
struct ByteStream_140165180 {
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* cursor;
};

struct Quad_140165180 {
    uint8_t b0, b1, b2, b3;
};

struct Record_140165180 {
    uint64_t head;
    Quad_140165180 mid;
    Quad_140165180 last;
};

static inline void ReadQuad(Quad_140165180* dst, ByteStream_140165180* stream)
{
    dst->b0 = *stream->cursor++;
    dst->b1 = *stream->cursor++;
    dst->b2 = *stream->cursor++;
    dst->b3 = *stream->cursor++;
}

void FUN_140165180(Record_140165180* out, ByteStream_140165180* stream)
{
    union {
        uint32_t value;
        Quad_140165180 quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->mid, stream);
    ReadQuad(&out->last, stream);
    out->head = head.value;
}
}   // namespace f4m_140165180

// @f4 0x140165250
namespace f4m_140165250 {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows TESReactionForm: BSSimpleList<GROUP_REACTION*> m_reactionList at +8 here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// TESReactionForm: the two spin locks occupy offsets 8 and 0x10 and the
// reaction type byte sits at 0x18; the vftable is installed by the constructor.
class TESReactionForm {
public:
    TESReactionForm() : lock1(), lock2(), type(14) {}
    virtual void Update();
    PairOfUInt32 lock1;
    PairOfUInt32 lock2;
    uint8_t type;
};

TESReactionForm* FUN_140165250(TESReactionForm* p)
{
    p->TESReactionForm::TESReactionForm();
    return p;
}
}   // namespace f4m_140165250

// @f4 0x140165280
namespace f4m_140165280 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c5a278[];
void FUN_140165600(Object* apThis);
void FUN_1401660f0(void* apThis);
extern void* DAT_142c4bf38[];

void FUN_140165280(Object* apThis)
{
	apThis->pVtable = DAT_142c5a278;
	FUN_140165600(apThis);
	FUN_1401660f0(&apThis->k8);
	apThis->pVtable = DAT_142c4bf38;
}
}   // namespace f4m_140165280

// @f4 0x1401652c0
namespace f4m_1401652c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void FUN_1401652c0(UnkObject* self) {
    self->unk18 = 14;
}
}   // namespace f4m_1401652c0

// @f4 0x1401652d0
namespace f4m_1401652d0 {
extern "C" void FUN_140165600(void* self);
// src: PC_PDB_2019 0x1401652d0
void FUN_1401652d0(void* self) { FUN_140165600(self); }
}   // namespace f4m_1401652d0

// @f4 0x1401652e0
namespace f4m_1401652e0 {
class BaseFormComponent
{
public:
    virtual void Initialize();
};

class TESFaction;
struct MemoryManager;

struct Reaction
{
    TESFaction* faction;
    int32_t modifier;
    uint32_t classification;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateReactionMemory(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}

struct ReactionNode
{
    Reaction* reaction;
    ReactionNode* next;

    explicit ReactionNode(Reaction* value) : reaction(value), next(0) {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    void FUN_1401652e0(BaseFormComponent* component);
    void FUN_140165600();

    ReactionNode reactions;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

void TESReactionForm::FUN_1401652e0(BaseFormComponent* component)
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    TESReactionForm* source = dynamic_cast<TESReactionForm*>(component);
    if (source)
    {
        FUN_140165600();
        ReactionNode* destination = &reactions;
        ReactionNode* current = &source->reactions;
        while (current)
        {
            Reaction* original = current->reaction;
            if (!original)
                break;
            Reaction* copied = static_cast<Reaction*>(AllocateReactionMemory(sizeof(Reaction)));
            copied->faction = original->faction;
            copied->modifier = original->modifier;
            copied->classification = original->classification;

            ReactionNode* tail = destination;
            while (tail->next)
                tail = tail->next;
            if (tail->reaction)
            {
                void* memory = AllocateReactionMemory(sizeof(ReactionNode));
                tail->next = memory ? new (memory) ReactionNode(copied) : 0;
            }
            else
            {
                tail->reaction = copied;
            }
            if (destination->next)
                destination = destination->next;
            current = current->next;
        }
    }
    allocation.Leave();
}
}   // namespace f4m_1401652e0

// @f4 0x140165490
namespace f4m_140165490 {
// src: PC_PDB_2019 0x140165490

class TESForm;
class TESFile;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    TESFile* FUN_140153690(TESForm* apForm, int aiIndex);
    void FUN_1401549f0(unsigned int* apID, TESFile* apFile);
    TESForm* FUN_140152c90(unsigned int auiID);
    void FUN_140166560(BSSimpleList<GROUP_REACTION*>* apNode,
                       void* apCallback, void* apParam);
    void FUN_141b0f2e0(char* apManager, void* apMemory, bool abUnknown);
    void FUN_141b0f450(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void FreeMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apMemory, false);
}

void TESReactionForm::InitComponent(TESForm* apOwner)
{
    BSMemoryContext context(0x62);
    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    TESFile* pFile = apOwner ? FUN_140153690(apOwner, -1) : 0;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;

        uint32_t tempID = (uint32_t)(uintptr_t)pReaction->form;
        FUN_1401549f0(&tempID, pFile);
        pReaction->form = FUN_140152c90(tempID);
        if (pReaction->form)
        {
            pNode = pNode->m_pkNext;
            continue;
        }

        BSSimpleList<GROUP_REACTION*>* pNext = pNode->m_pkNext;
        if (pNext)
        {
            pNode->m_pkNext = pNext->m_pkNext;
            pNode->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            FUN_140166560(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pNode->m_item = 0;
        }
        FreeMemory(pReaction);
    }
}
}   // namespace f4m_140165490

// @f4 0x140165710
namespace f4m_140165710 {
struct RankedItem
{
    void*   object;
    int32_t rank;
};

// A node of the engine's singly linked list; the head node is stored in the owner.
struct RankedItemNode
{
    RankedItem*     item;
    RankedItemNode* next;
};

struct RankedItemOwner
{
    int32_t FUN_140165710(void** bestObject, bool (*filter)(void* object, void* context), void* context);

    uint64_t       unk00;
    RankedItemNode items; // 0x08
};

// Finds the lowest rank among the items the filter accepts (all of them without a filter), optionally returning
// the object that has it. Returns 0 when nothing qualifies.
int32_t RankedItemOwner::FUN_140165710(void** bestObject, bool (*filter)(void* object, void* context), void* context)
{
    int32_t best = 0x7FFFFFFF;
    for (RankedItemNode* node = &items; node; node = node->next)
    {
        RankedItem* item = node->item;
        if (!item)
            break;
        if (!filter || filter(item->object, context))
        {
            if (item->rank < best)
            {
                best = item->rank;
                if (bestObject)
                    *bestObject = item->object;
            }
        }
    }
    if (best == 0x7FFFFFFF)
        return 0;
    return best;
}
}   // namespace f4m_140165710

// @f4 0x1401657b0
namespace f4m_1401657b0 {
struct PriorityEntry {
    void* object;
    int32_t priority;
};

struct PriorityNode {
    PriorityEntry* entry;
    PriorityNode* next;
};

typedef bool (*PriorityFilter)(void* object, void* context);

struct PriorityList {
    int32_t FUN_1401657b0(void** best, PriorityFilter filter, void* context);

    uint64_t unk00;
    PriorityNode head;
};

// Returns the highest priority accepted by the filter (0 when none) and its object.
int32_t PriorityList::FUN_1401657b0(void** best, PriorityFilter filter, void* context) {
    int32_t highest = static_cast<int32_t>(0x80000000);
    for (PriorityNode* node = &head; node; node = node->next) {
        PriorityEntry* entry = node->entry;
        if (!entry) {
            break;
        }
        if (!filter || filter(entry->object, context)) {
            if (entry->priority > highest) {
                highest = entry->priority;
                if (best) {
                    *best = entry->object;
                }
            }
        }
    }
    if (highest != static_cast<int32_t>(0x80000000)) {
        return highest;
    }
    return 0;
}
}   // namespace f4m_1401657b0

// @f4 0x1401659e0
namespace f4m_1401659e0 {
struct Node
{
    void* key;
    uint32_t value;
};

struct Link
{
    Node* node;
    Link* next;
};

struct Object
{
    uint8_t unknown000[8];
    Link link;
};

uint32_t FUN_1401659e0(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Link* link = &object->link;
    while (link != nullptr)
    {
        Node* node = link->node;
        if (node == nullptr)
            return 0;
        if (node->key == key)
            return node->value;
        link = link->next;
    }
    return 0;
}
}   // namespace f4m_1401659e0

// @f4 0x140165a20
namespace f4m_140165a20 {
// src: PC_PDB_2019 0x140165a20

class TESForm;

struct GROUP_REACTION
{
    TESForm* form;
    int reaction;
    int unk0C;
};

class BaseFormComponent
{
public:
    uint64_t m_unk00;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void ModReaction(TESForm* apForm, int aiReaction);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    void FUN_140003110(void* apMemory);
    void FUN_140166430(BSSimpleList<GROUP_REACTION*>* apList,
                       GROUP_REACTION* const& arReaction,
                       void* apUnused1, void* apUnused2);
    void* FUN_141b0efd0(char* apManager, uint64_t auiSize, unsigned int auiAlign,
                        bool abUnknown);
    void FUN_141b0f450(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = auiContext;
    }

    ~BSMemoryContext()
    {
        DAT_146a8c9c0 = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void* AllocateMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, auiSize, 0, false);
}

inline BSSimpleList<GROUP_REACTION*>* NewListNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew =
        (BSSimpleList<GROUP_REACTION*>*)AllocateMemory(0x10);
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::ModReaction(TESForm* apForm, int aiReaction)
{
    BSMemoryContext context(0x62);
    if (!apForm || !aiReaction)
        return;
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    for (BSSimpleList<GROUP_REACTION*>* pNode = pList; pNode;
         pNode = pNode->m_pkNext)
    {
        GROUP_REACTION* pItem = pNode->m_item;
        if (!pItem)
            break;
        GROUP_REACTION* fr = pItem;
        if (pItem->form == apForm)
        {
            pItem->reaction += aiReaction;
            if (!pItem->reaction)
            {
                FUN_140166430(pList, fr, 0, 0);
                FUN_140003110(pItem);
            }
            return;
        }
    }

    GROUP_REACTION* pReaction = (GROUP_REACTION*)AllocateMemory(0x10);
    pReaction->form = apForm;
    pReaction->reaction = aiReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = pList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewListNode(pReaction);
    else
        pTail->m_item = pReaction;

}
}   // namespace f4m_140165a20

// @f4 0x140165ba0
namespace f4m_140165ba0 {
struct Entry
{
    void* unknown000;
    uint8_t unknown008[4];
    uint32_t unknown00c;
};

struct Node
{
    Entry* unknown000;
    Node* unknown008;
};

struct Object
{
    uint8_t unknown000[8];
    Node unknown008;
};

uint32_t FUN_140165ba0(Object* object, void* key)
{
    if (key == nullptr)
        return 0;
    Node* node = &object->unknown008;
    while (node != nullptr)
    {
        Entry* entry = node->unknown000;
        if (entry == nullptr)
            return 0;
        if (entry->unknown000 == key)
            return entry->unknown00c;
        node = node->unknown008;
    }
    return 0;
}
}   // namespace f4m_140165ba0

// @f4 0x140165d30
namespace f4m_140165d30 {
class TESForm;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

struct GROUP_REACTION {
    TESForm* pGroup;
    int32_t iModifier;
    int32_t iGroupCombatReaction;
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t cFormID[3];
    uint32_t iChangeFlags;

    bool GetChangeFlag(unsigned int auiBit) const { return ((iChangeFlags >> auiBit) & 1) != 0; }
};
#pragma pack(pop)

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int auiValue, unsigned int auiStart);

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    void* pUnknown;
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
};

class TESReactionForm : public BaseFormComponent {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

// src: PC_PDB_2019 0x140165d30
void TESReactionForm::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    if (apSaveGameBuffer->Header.GetChangeFlag(2)) {
        unsigned int uiCount = 0;
        unsigned int uiStart = apSaveGameBuffer->StartVariableSizedValue();
        for (BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList; pNode; pNode = pNode->m_pkNext) {
            GROUP_REACTION* pReaction = pNode->m_item;
            if (pReaction) {
                apSaveGameBuffer->SaveFormID(pReaction->pGroup, 0);
                apSaveGameBuffer->SaveData(pReaction->iModifier);
                apSaveGameBuffer->SaveData(pReaction->iGroupCombatReaction);
                ++uiCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(uiCount, uiStart);
    }
}
}   // namespace f4m_140165d30

// @f4 0x140165e20
namespace f4m_140165e20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;                          // the memory manager
extern int DAT_1438cce00;                           // its initialization state (2 = ready)

struct ScopedMemoryContext_140165e20
{
    explicit ScopedMemoryContext_140165e20(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140165e20() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* memory, bool aligned) throw();
};

static inline void* Allocate_140165e20(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
}

static inline void Free_140165e20(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct TESFile_140165e20
{
    uint8_t pad00[0x40];
    uint32_t flags;             // 0x40

    bool IsFlag2() const { return (flags >> 2) & 1; }
};

struct TESForm;

uint32_t FUN_140d06dc0(TESFile_140165e20* file) throw();
bool FUN_140d06bc0(TESFile_140165e20* file, uint32_t* formID) throw();
void FUN_140d06e20(TESFile_140165e20* file, void* data, uint32_t size, uint32_t count) throw();
TESForm* FUN_140152c90(uint32_t formID) throw();

struct Item_140165e20
{
    TESForm* form;              // 0x00
    uint32_t value08;           // 0x08
    uint32_t value0C;           // 0x0C
};

struct ListNode_140165e20
{
    ListNode_140165e20(Item_140165e20* i) : item(i), next(0) {}

    Item_140165e20* item;
    ListNode_140165e20* next;
};

struct ItemList_140165e20
{
    void FUN_140165600() throw();
    void FUN_140165e20(TESFile_140165e20* file);

    void* vtable;
    ListNode_140165e20 head;    // 0x08
};

void ItemList_140165e20::FUN_140165e20(TESFile_140165e20* file)
{
    ScopedMemoryContext_140165e20 scope(0x62);
    if (file->IsFlag2())
    {
        FUN_140165600();
        uint32_t count = FUN_140d06dc0(file);
        if (count)
        {
            uint64_t i = count;
            do
            {
                Item_140165e20* item = (Item_140165e20*)Allocate_140165e20(sizeof(Item_140165e20));
                uint32_t formID = 0;
                FUN_140d06bc0(file, &formID);
                item->form = FUN_140152c90(formID);
                FUN_140d06e20(file, &item->value08, 4, 4);
                FUN_140d06e20(file, &item->value0C, 4, 4);
                if (item->form)
                {
                    if (head.item)
                    {
                        void* memory = Allocate_140165e20(sizeof(ListNode_140165e20));
                        ListNode_140165e20* node = memory ? new (memory) ListNode_140165e20(head.item) : 0;
                        node->next = head.next;
                        head.next = node;
                    }
                    head.item = item;
                }
                else
                    Free_140165e20(item);
            } while (--i);
        }
    }
}
}   // namespace f4m_140165e20

// @f4 0x140165fd0
namespace f4m_140165fd0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140165fd0
{
    explicit ScopedMemoryContext_140165fd0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140165fd0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned) throw();
};

struct Node_140165fd0
{
    void* item;                 // 0x00
    Node_140165fd0* next;       // 0x08
};

void FUN_140166560(Node_140165fd0* node, int a, int b) throw();

struct List_140165fd0
{
    char pad00[8];
    Node_140165fd0 first;       // 0x08

    void FUN_140165fd0(void* key);
};

void List_140165fd0::FUN_140165fd0(void* key)
{
    ScopedMemoryContext_140165fd0 scope(0x62);
    for (Node_140165fd0* node = &first; node; node = node->next)
    {
        if (node->item == key)
        {
            Node_140165fd0* next = node->next;
            if (next)
            {
                node->next = next->next;
                node->item = next->item;
                next->next = 0;
                FUN_140166560(next, 0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(next, false);
            }
            else
            {
                node->item = 0;
            }
            return;
        }
    }
}
}   // namespace f4m_140165fd0
