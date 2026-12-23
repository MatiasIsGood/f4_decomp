// src/f4staging/f4blk_1405d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x1405d6060
namespace f4m_1405d6060 {
class TESQuest;

namespace QuestStatus {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

namespace TESQuestEvent {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
};

class BSTEventSource_1405e2fd0 : public BSTEventSource<TESQuestEvent::Event> {
};

BSTEventSource<QuestStatus::Event>* FUN_1405e2f30();
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0();

namespace SendHUDMessage {
void DisplayQuestStarted(TESQuest& akQuest);
}

class QuestMenuUtils {
public:
    static void SetDisplayingMiscObjectives(bool abDisplay);
};

class PlayerCharacter {
public:
    bool HasActiveQuests() const;
};

extern PlayerCharacter* DAT_145aa4388;

class TESQuest {
public:
    char pad[0xf4];
    uint16_t flags;     // 0xf4 QUEST_DATA::usFlags
    char pad2;
    uint8_t type;
    bool Started() const { return (flags >> 5) & 1; }
    // src: PC_PDB_2019 0x1405d6060
    void OnObjectiveDisplayed();
};

void TESQuest::OnObjectiveDisplayed()
{
    if (Started())
        return;
    if (type != 6) {
        FUN_1405e2f30()->Notify(QuestStatus::Event(1, this));
        SendHUDMessage::DisplayQuestStarted(*this);
        flags |= 0x20;
    }
    if (!DAT_145aa4388->HasActiveQuests()) {
        flags |= 0x800;
        GetEventSource_1405e2fd0()->Notify(TESQuestEvent::Event(0, this));
        if (type == 6)
            QuestMenuUtils::SetDisplayingMiscObjectives(true);
    }
}
}   // namespace f4m_1405d6060

// @f4 0x1405d6110
namespace f4m_1405d6110 {
// The engine's dynamic array, built on the shared allocator and base types.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : static_cast<T*>(data); }
    T* end() { return size == 0 ? NULL : static_cast<T*>(data) + size; }
};

struct ListedObject
{
    bool IsOddKind() const
    {
        return kind == 1 || kind == 3 || kind == 5;
    }

    uint8_t unk00[0x1F];
    uint8_t kind; // 0x1F
};

void FUN_140577840(ListedObject* object, uint32_t mode);

struct ObjectListOwner
{
    void FUN_1405d6110();

    uint8_t                 unk000[0x118];
    BSTArray<ListedObject*> objects; // 0x118
};

// Updates every listed object, using mode 3 for kinds 1, 3 and 5 and mode 2 for the rest.
void ObjectListOwner::FUN_1405d6110()
{
    for (ListedObject** object = objects.begin(), **last = objects.end(); object != last; ++object)
        FUN_140577840(*object, (*object)->IsOddKind() ? 3 : 2);
}
}   // namespace f4m_1405d6110

// @f4 0x1405d61a0
namespace f4m_1405d61a0 {
// Whether a state is 2 or 3.
inline bool IsSettledState(uint8_t state)
{
    return state == 2 || state == 3;
}

// Whether a state is 1 or 5.
inline bool IsPendingState(uint8_t state)
{
    return state == 1 || state == 5;
}

struct Item {
    void FUN_140577840(uint32_t newState);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t state;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

struct Owner {
    void FUN_1405d61a0();

    uint64_t unk00;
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
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    ItemArray items;
};

// Moves every item that is not in state 2 or 3 on: to state 5 when it was in state 1 or 5, else to state 4.
void Owner::FUN_1405d61a0()
{
    Item** item = items.begin();
    Item** last = items.end();
    for (; item != last; ++item) {
        if (*item) {
            uint8_t state = (*item)->state;
            if (!IsSettledState(state)) {
                (*item)->FUN_140577840(IsPendingState(state) ? 5 : 4);
            }
        }
    }
}
}   // namespace f4m_1405d61a0

// @f4 0x1405d6230
namespace f4m_1405d6230 {
// src: PC_PDB_2019 (BGSQuestObjective, 40 bytes: usIndex at 0x1c, uiFlags at 0x20; bit 0 read as "ORed with the previous
// objective", meaning assumed)
class BGSQuestObjective
{
public:
    bool IsORWithPrevious() const { return (uiFlags & 1) > 0; }

    char cData00[0x1c];
    unsigned short usIndex;   // 0x1c
    char cData1e[0x20 - 0x1e];
    unsigned int uiFlags;     // 0x20
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int auiSize) const;

    void* pAllocator;
};

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        Page() : pNext(0) {}

        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    // Takes a free page, or allocates one, and links it at the tail.
    __forceinline Page* NewPage()
    {
        void* pMemory = pAvail;
        if (pMemory)
            pAvail = pAvail->pNext;
        else
            pMemory = this->Allocate(sizeof(Page));
        Page* pPage = new (pMemory) Page;
        if (pPage)
        {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void push_back(const T& arItem)
    {
        if (!pCurr || pCurrAddPos == pCurr->End())
        {
            Page* pPage = NewPage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pPos + sizeof(T);
        if (pPos)
            new (pPos) T(arItem);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuest::ListObjectivesAccess...>, 32 bytes: a slot per index hash,
// each holding the objective's position in its high half and the next slot of the chain in its low half, 0xffff
// ending either; field names assumed)
struct ObjectiveScatterTable
{
    unsigned int QFirstSlot(unsigned int auiIndex) const { return pSlots[auiIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>: the buffer, its capacity and the size)
struct ObjectiveArray
{
    BGSQuestObjective* const& operator[](unsigned int auiIndex) const { return ppData[auiIndex]; }

    BGSQuestObjective** ppData;   // 0x00
    unsigned int uiCapacity;      // 0x08
    char cData0c[0x10 - 0xc];
    unsigned int uiSize;          // 0x10
};

// src: PC_PDB_2019 (TESQuest: the objectives BSTArray at 0x118 (buffer, then the size at 0x128), the objective table
// at 0x150)
class TESQuest
{
public:
    void GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective);

    char cData00[0x118];
    ObjectiveArray m_listObjectives;          // 0x118
    char cData130[0x150 - 0x130];
    ObjectiveScatterTable ObjectiveTable;     // 0x150
};

// Collects the objective and the ones ORed with it (the run of objectives joined by the OR flag around it).
// src: PC_PDB_2019 0x1405d6230
void TESQuest::GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective)
{
    const unsigned int uiIndex = apObjective->usIndex;
    unsigned int uiStart = m_listObjectives.uiSize;
    unsigned int uiSlot = ObjectiveTable.QFirstSlot(uiIndex);
    if ((uiSlot & 0xffff0000) != 0xffff0000)
    {
        bool bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        const ObjectiveScatterTable& rTable = ObjectiveTable;
        while (!bFound)
        {
            if ((uiSlot & 0xffff) == 0xffff)
                break;
            uiSlot = rTable.QNextSlot(uiSlot);
            bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        }
        if (bFound)
            uiStart = uiSlot >> 16;
    }
    if (uiStart < m_listObjectives.uiSize)
    {
        unsigned int uiEnd = uiStart + 1;
        while (uiEnd < m_listObjectives.uiSize && m_listObjectives[uiEnd]->IsORWithPrevious())
            ++uiEnd;
        while (uiStart > 0 && m_listObjectives[uiStart]->IsORWithPrevious())
            --uiStart;
        do
        {
            BGSQuestObjective** ppObjectives = m_listObjectives.ppData;
            arArray.push_back(ppObjectives[uiStart]);
            ++uiStart;
        } while (uiStart < uiEnd);
    }
}
}   // namespace f4m_1405d6230

// @f4 0x1405d6400
namespace f4m_1405d6400 {
struct SceneNode;
struct SceneObject;

bool FUN_1402c21f0(SceneNode* node);
void FUN_14058eed0(SceneObject* object);

struct SceneObject
{
    uint8_t objectState[0xb0];
    SceneNode* node;
    uint32_t flags;

    bool IsReady()
    {
        bool ready;
        if (node)
            ready = FUN_1402c21f0(node);
        else
            ready = (static_cast<uint8_t>(flags >> 5) & 1) != 0;
        return ready;
    }
};

struct SceneObjectCollection
{
    uint8_t sceneState[0x290];
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void FUN_1405d6400();
};

void SceneObjectCollection::FUN_1405d6400()
{
    SceneObject** end = 0;
    SceneObject** current = 0;
    if (count)
        current = objects;
    if (count)
        end = objects + count;

    for (; current != end; ++current)
    {
        SceneObject* object = *current;
        if (object && object->IsReady())
            FUN_14058eed0(object);
    }
}
}   // namespace f4m_1405d6400

// @f4 0x1405d6490
namespace f4m_1405d6490 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xa8];
	Object* pa8;
};

struct Member290_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf4];
	unsigned short uf4;
	char padf6[0x19a];
	Member290_Object k290;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1405e5630(void*, void*);

void FUN_1405d6490(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x6c;
	apArg1->pa8 = apThis;
	FUN_1405e5630(&apThis->k290, &apArg1);
	apThis->uf4 = apThis->uf4 | 0x8000;
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_1405d6490

// @f4 0x1405d6510
namespace f4m_1405d6510 {
struct Attachment {
    uint8_t unk00[0xa8];
    void* owner;
};

// An array of attachment pointers.
struct AttachmentArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void RemoveAt(uint32_t index) {
        if (base.size == 1) {
            if (heap.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(heap.data, index, index + 1, base.size - index - 1, sizeof(Attachment*));
            --base.size;
        }
    }
};

struct AttachmentOwner {
    uint8_t unk00[0x290];
    AttachmentArray attachments;
};

// Detaches attachment and removes it from the owner's list.
void FUN_1405d6510(AttachmentOwner* owner, Attachment* attachment) {
    AttachmentArray& attachments = owner->attachments;
    attachment->owner = 0;
    uint32_t index = 0xffffffff;
    uint32_t size = attachments.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<Attachment**>(attachments.heap.data)[i] == attachment) {
            index = i;
        }
    }
    if (index < 0xffffffff) {
        attachments.RemoveAt(index);
    }
}
}   // namespace f4m_1405d6510

// @f4 0x1405d65c0
namespace f4m_1405d65c0 {
struct Widget_1405d65c0
{
    void** vtable;
    uint8_t unk08[236];
    uint16_t flag;
};

void FUN_1405d65c0(Widget_1405d65c0* widget, bool enabled)
{
    if (enabled)
        widget->flag |= 1;
    else
        widget->flag &= 0xfffe;

    ((void (*)(Widget_1405d65c0*, int))widget->vtable[13])(widget, 2);
}
}   // namespace f4m_1405d65c0

// @f4 0x1405d6600
namespace f4m_1405d6600 {
class DispatchInterface1405d6600_7d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1405de200(uint64_t);
uint64_t FUN_1407fad00(uint64_t, uint64_t);
uint64_t FUN_1407fa850(uint64_t, uint64_t);

extern uint64_t DAT_1458d0778;

void FUN_1405d6600(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(arg1 + 0xf4);
    if (!(static_cast<uint8_t>(arg2) == (static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value91)))) >> 14)) & 1))) {
        if (!(static_cast<uint8_t>(arg2) == 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (static_cast<uint16_t>(static_cast<uint32_t>(value91)) | static_cast<uint16_t>(0x4000));
            const uint64_t value511 = DAT_1458d0778;
            FUN_1407fa850(value511, arg1);
        } else {
            const uint8_t value651 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf4);
            if (!((value651 & 1) == 0)) {
                FUN_1405de200(arg1);
                const uint64_t value821 = DAT_1458d0778;
                FUN_1407fad00(value821, arg1);
            }
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (*reinterpret_cast<const uint16_t*>(arg1 + 0xf4) & static_cast<uint16_t>(0xbfff));
        }
        const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg1);
        reinterpret_cast<DispatchInterface1405d6600_7d*>(arg1)->Invoke(2);
    }
}
}   // namespace f4m_1405d6600

// @f4 0x1405d6690
namespace f4m_1405d6690 {
class BSTEventSource_1405e2fd0;
BSTEventSource_1405e2fd0* GetEventSource_1405e2fd0();
void FUN_1405f5110(BSTEventSource_1405e2fd0* source, void* event);
void FUN_140ae2270(void* obj);

struct StateEvent {
    uint32_t type;
    void* object;
};

class StateObject {
public:
    virtual void Slot00(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12();
    virtual void SetMode(uint32_t mode);
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    uint32_t unkF0;
    uint16_t flags;
    uint8_t unkF6;
    uint8_t kind;
};

void FUN_1405d6690(StateObject* self, bool enable)
{
    if (enable) {
        uint16_t f = self->flags;
        if ((uint8_t)((uint32_t)f >> 1) & 1) return;
        if (f & 0x40) return;
        self->flags = f | 0x42;
        self->SetMode(2);
        if ((uint8_t)((uint32_t)self->flags >> 5) & 1)
            FUN_140ae2270(self);
        StateEvent ev;
        if (self->kind != 6) {
            ev.type = 0;
            ev.object = self;
            self->flags &= 0xf7ff;
            FUN_1405f5110(GetEventSource_1405e2fd0(), &ev);
        }
        ev.type = 1;
        ev.object = self;
        FUN_1405f5110(GetEventSource_1405e2fd0(), &ev);
    } else {
        uint16_t f = self->flags;
        if (f & 0x40) {
            self->flags = f & 0xffbf;
            self->SetMode(2);
        }
    }
}
}   // namespace f4m_1405d6690

// @f4 0x1405d6780
namespace f4m_1405d6780 {
extern "C" void FUN_1405d6780(void* self, uint8_t value);

extern "C" void FUN_1405d6780(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint16_t flags = *reinterpret_cast<uint16_t*>(p + 0xF4);
    uint8_t current = static_cast<uint8_t>((flags >> 13) & 1);
    if (value == current) {
        return;
    }
    if (value != 0) {
        flags |= 0x2000;
    } else {
        flags &= 0xDFFF;
    }
    *reinterpret_cast<uint16_t*>(p + 0xF4) = flags;
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, int);
    Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
    func(p, 2);
}
}   // namespace f4m_1405d6780

// @f4 0x1405d69b0
namespace f4m_1405d69b0 {
uint64_t FUN_1405e2fd0();
uint64_t FUN_1405f5110(uint64_t, uint64_t);
class DispatchInterface1405d69b0_b8 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1405d69b0_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t FUN_1405e2f30();
uint64_t FUN_1405f4e10(uint64_t, uint64_t);
uint64_t FUN_140ea41a0(uint64_t, uint64_t);

extern uint64_t DAT_145aa4388;

uint64_t FUN_1405d69b0(uint64_t arg1, uint8_t arg2)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value61 = *reinterpret_cast<const uint16_t*>(arg1 + 0xf4);
    if (!(arg2 == 0)) {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) != 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) | 2)));
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1405d69b0_33*>(arg1)->Invoke(2);
            localState1.value1 = 0;
            localState1.value2 = arg1;
            const uint64_t callResult671 = FUN_1405e2f30();
            FUN_1405f4e10(callResult671, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value851 = DAT_145aa4388;
            FUN_140ea41a0(value851, arg1);
            const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(arg1 + 0xf7);
            if (!(value1001 == 6)) {
                localState1.value1 = 0;
                localState1.value2 = arg1;
                *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = (*reinterpret_cast<const uint16_t*>(arg1 + 0xf4) & static_cast<uint16_t>(0xf7ff));
                const uint64_t callResult1341 = FUN_1405e2fd0();
                FUN_1405f5110(callResult1341, reinterpret_cast<uintptr_t>(&localState1));
            }
        }
    } else {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) == 0)) {
            *reinterpret_cast<uint16_t*>(arg1 + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) & static_cast<uint16_t>(0xfffd))));
            const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(arg1);
            reinterpret_cast<DispatchInterface1405d69b0_b8*>(arg1)->Invoke(2);
        }
    }
    localState1.value1 = 1;
    localState1.value2 = arg1;
    const uint64_t callResult2001 = FUN_1405e2fd0();
    const uint64_t callResult2131 = FUN_1405f5110(callResult2001, reinterpret_cast<uintptr_t>(&localState1));
    return callResult2131;
}
}   // namespace f4m_1405d69b0

// @f4 0x1405d6aa0
namespace f4m_1405d6aa0 {
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t FUN_1405d6aa0() const;
};

// The 1-bit field at bit 11.
uint32_t Flags::FUN_1405d6aa0() const
{
    return (bits >> 11) & 1;
}
}   // namespace f4m_1405d6aa0

// @f4 0x1405d6ac0
namespace f4m_1405d6ac0 {
struct ActorState
{
    unsigned char actorData[0xf4];
    uint16_t flags;
};

struct ActorStateEvent
{
    uint32_t kind;
    ActorState* actor;
};

struct ActorStateEventSource;
ActorStateEventSource* FUN_1405e2fd0();
void FUN_1405f5110(ActorStateEventSource* source, const ActorStateEvent* event);

void FUN_1405d6ac0(ActorState* actor, bool enabled)
{
    const uint16_t stateMask = 0x0800;
    if (enabled)
    {
        actor->flags |= stateMask;
    }
    else
    {
        actor->flags &= static_cast<uint16_t>(~stateMask);
    }

    const ActorStateEvent event = { 0, actor };
    FUN_1405f5110(FUN_1405e2fd0(), &event);
}
}   // namespace f4m_1405d6ac0

// @f4 0x1405d6b10
namespace f4m_1405d6b10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown1405d6b10ScrapAllocator {
    void FUN_141b114b0();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405d6b10Functor {
    const void* const* vtable;
    Unknown1405d6b10ScrapAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

class Unknown1405d6b10Target;

// A BSScrapArray of targets.
struct Unknown1405d6b10Array {
    Unknown1405d6b10Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    void Release()
    {
        if (allocator.data) {
            allocator.FUN_141b114b0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Unknown1405d6b10Target** Data() const { return static_cast<Unknown1405d6b10Target**>(allocator.data); }

    void Push(Unknown1405d6b10Target* target)
    {
        Unknown1405d6b10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown1405d6b10Target*(target);
        }
    }

    Unknown1405d6b10ScrapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_14072acd0(Unknown1405d6b10Target* target, Unknown1405d6b10Target* other);

// The type record an entry reports.
struct Unknown1405d6b10Type {
    void* unk00;
};

extern void* DAT_1459da838;
extern void* DAT_1458e29a8;

// An entry of the owner's list.
class Unknown1405d6b10Entry {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual Unknown1405d6b10Type* Unk18();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown1405d6b10Target* target;
};

// The owner of the entries.
class Unknown1405d6b10 {
public:
    void FUN_1405d6b10();

    uint64_t unk00;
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
    Unknown1405d6b10Entry** entries;
    uint32_t entriesCapacity;
    uint32_t unk7C;
    uint32_t entryCount;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint32_t unkF0;
    uint16_t flags;
};

static const uint16_t kUnknown1405d6b10Conflict = 0x1000;

// Collects the targets of the entries and sets the conflict flag when two of them clash.
void Unknown1405d6b10::FUN_1405d6b10()
{
    bool conflict = false;
    Unknown1405d6b10Array targets;
    uint32_t count = entryCount;
    uint32_t added = 0;
    for (uint32_t i = 0; i < count && !conflict; ++i) {
        Unknown1405d6b10Entry* entry = entries[i];
        if (entry && (entry->Unk18()->unk00 == DAT_1459da838 || entry->Unk18()->unk00 == DAT_1458e29a8)) {
            if (entry->unk20 == 0 && entry->target) {
                for (uint32_t j = 0; j < added && !conflict; ++j) {
                    conflict = !FUN_14072acd0(entry->target, targets.Data()[j]);
                }
                if (!conflict) {
                    targets.Push(entry->target);
                    ++added;
                }
            }
        }
    }
    if (conflict) {
        flags |= kUnknown1405d6b10Conflict;
    } else {
        flags &= ~kUnknown1405d6b10Conflict;
    }
    targets.Release();
}
}   // namespace f4m_1405d6b10

// @f4 0x1405d6d10
namespace f4m_1405d6d10 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A reference.  src: RTTI
class TESObjectREFR;

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::CompleteActionforRef  // src: modding community (Buffout 4 PDB)
    void FUN_14058d820(TESObjectREFR* ref);

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::CompleteREFSceneAction  // src: modding community (Buffout 4 PDB)
    void CompleteREFSceneAction(TESObjectREFR* ref);

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Completes the actions of the reference in every running scene.
void TESQuest::CompleteREFSceneAction(TESObjectREFR* ref)
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->stateFlags & 1)) {
            scene->FUN_14058d820(ref);
        }
    }
}
}   // namespace f4m_1405d6d10

// @f4 0x1405d6e90
namespace f4m_1405d6e90 {
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8;
    uint32_t unkF0;
    uint16_t flags;   // 0xf4
    unsigned char priority;   // 0xf6
};

// src: reasoned name (sorts the array of TESQuest pointers in BGSStoryTeller::UpdateRunningQuests)
// Highest priority first, then highest form id; missing quests go last.
int CompareQuests(TESQuest* const& left, TESQuest* const& right)
{
    int result = 0;
    if (left) {
        if (right) {
            if (left->priority > right->priority)
                return -1;
            if (left->priority < right->priority)
                return 1;
            if (left->iFormID > right->iFormID)
                result = -1;
            else
                result = left->iFormID < right->iFormID;
        } else {
            return -1;
        }
    } else if (right) {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1405d6e90

// @f4 0x1405d6ef0
namespace f4m_1405d6ef0 {
struct Child_1405d6ef0
{
    char pad00[0x18];
    uint16_t value;     // 0x18
    uint8_t flags;      // 0x1a
};

struct Owner_1405d6ef0;
void FUN_1405f90b0(Child_1405d6ef0* child, Owner_1405d6ef0* owner, uint32_t arg) throw();

struct Owner_1405d6ef0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Notify(uint32_t flags);

    char pad08[0xf8];
    Child_1405d6ef0** children;     // 0x100
    uint32_t capacity;              // 0x108
    uint32_t pad10c;
    uint32_t count;                 // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t maxValue;              // 0x2b4

    void FUN_1405d6ef0();
};

void Owner_1405d6ef0::FUN_1405d6ef0()
{
    bool any = false;
    Child_1405d6ef0** it = count == 0 ? 0 : children;
    Child_1405d6ef0** last = count == 0 ? 0 : children + count;
    for (; it != last; ++it)
    {
        Child_1405d6ef0* child = *it;
        if (child->flags & 2)
        {
            FUN_1405f90b0(child, this, 0);
            if (child->value > maxValue)
                maxValue = child->value;
            any = true;
        }
    }
    if (any)
        Notify(0x80000000);
}
}   // namespace f4m_1405d6ef0

// @f4 0x1405d6fa0
namespace f4m_1405d6fa0 {
class TESQuest;

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abDone);

    char pad00[0x18];
    uint16_t index;             // 0x18
    uint8_t flags;              // 0x1a
};

class TESQuest
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void MarkChanged(uint32_t flags);       // 0x68

    void RunShutDownStage();

    char pad08[0x100 - 8];
    TESQuestStage** stagesData;     // 0x100
    uint32_t stagesCapacity;        // 0x108
    uint32_t pad10c;
    uint32_t stagesSize;            // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t usCurrentStage;        // 0x2b4

    TESQuestStage** begin() { return stagesSize == 0 ? 0 : stagesData; }
    TESQuestStage** end() { return stagesSize == 0 ? 0 : stagesData + stagesSize; }
};

// src: PC_PDB_2019 0x1405d6fa0
void TESQuest::RunShutDownStage()
{
    bool changed = false;
    TESQuestStage** it = begin();
    TESQuestStage** last = end();
    for (; it != last; ++it)
    {
        TESQuestStage* stage = *it;
        if (stage->flags & 4)
        {
            stage->SetDone(this, false);
            if (stage->index > usCurrentStage)
                usCurrentStage = stage->index;
            changed = true;
        }
    }
    if (changed)
        MarkChanged(0x80000000);
}
}   // namespace f4m_1405d6fa0
