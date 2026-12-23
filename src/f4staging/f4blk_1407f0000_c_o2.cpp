// src/f4staging/f4blk_1407f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSScrapArray.h"

// @f4 0x1407fc290
namespace f4m_1407fc290 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int FUN_1407fc290(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &object->entries[index];
        if (entry->first == target->first && entry->second == target->second)
            found = (int)startIndex;
    }
    return found;
}
}   // namespace f4m_1407fc290

// @f4 0x1407fc2f0
namespace f4m_1407fc2f0 {
struct PairKey_1407fc2f0 {
    uint32_t first;   
    uint32_t second;  
};

struct PairArray_1407fc2f0 {
    PairKey_1407fc2f0* items;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint32_t size;       
};

int FUN_1407fc2f0(PairArray_1407fc2f0* array, const PairKey_1407fc2f0* key)
{
    int found = -1;
    for (uint32_t index = 0; index < array->size && found == -1; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = (int)index;
    }
    return found;
}
}   // namespace f4m_1407fc2f0

// @f4 0x1407fc410
namespace f4m_1407fc410 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESQuest {
    class GetAllMatchingInfosFunctor {};  // src: PDB 1.10.155
    uint8_t pad00[0xf4];
    uint16_t flags;  // src: PDB 1.10.155 (data.usFlags)
    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& matcher);  // src: PC_PDB_2019
};

struct GetRunningQuestTopicInfoFunctor {  // src: PDB 1.10.155
    uint8_t pad00[0x20];
    TESQuest::GetAllMatchingInfosFunctor Matcher;
};

struct QuestArray1407fc410 : BSTArrayHeapAllocator, BSTArrayBase {
    TESQuest** begin() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data);
    }
    TESQuest** end() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data) + size;
    }

    BSContainer::ForEachResult FUN_1407fc410(GetRunningQuestTopicInfoFunctor& functor) const;
};

// src: PC_PDB_2019 0x1407fc410
BSContainer::ForEachResult QuestArray1407fc410::FUN_1407fc410(GetRunningQuestTopicInfoFunctor& functor) const
{
    TESQuest** pBuffer = begin();
    TESQuest** last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pBuffer != last) {
        do {
            uint16_t flags = (*pBuffer)->flags;
            bool matched;
            if (((unsigned char)(flags >> 15) & 1) != 0 && ((unsigned char)(flags >> 14) & 1) == 0)
                matched = (*pBuffer)->GetAllMatchingInfos(functor.Matcher);
            else
                matched = false;
            result = static_cast<BSContainer::ForEachResult>(!matched);
            if (result != BSContainer::kContinue)
                break;
            ++pBuffer;
        } while (pBuffer != last);
    }
    return result;
}
}   // namespace f4m_1407fc410

// @f4 0x1407fc4c0
namespace f4m_1407fc4c0 {
enum ENUM_FORM_ID : int;

class BGSStoryEvent;
class PeriodicUpdateTimer;
class BGSStoryTeller;
class TESForm;
class TESObjectList;

struct QUEST_DATA
{
    float fQuestDelay;
    unsigned short sFlags;
    bool IsFlagSet(unsigned short ausFlag) const { return (sFlags & ausFlag) != 0; }
};

class TESQuest
{
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbNeedsWait);
    void SetEnabled(bool abEnabled);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    QUEST_DATA data;
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace
{
    struct RunQuestsFunctor
    {
        BGSStoryTeller* pStoryTeller;

        void operator()(TESForm* apForm)
        {
            TESQuest* pQuest = reinterpret_cast<TESQuest*>(apForm);
            if (!pQuest || !pQuest->data.IsFlagSet(0x10))   // 0x10: meaning guessed (start-up quest)
                return;
            BGSStoryTeller* pTeller = pStoryTeller;
            if (!pQuest->FillAliases(0, 0, 0))
                pQuest->SetEnabled(false);
            else
                pTeller->BeginStartUpQuest(pQuest);
        }
    };
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407fc4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, RunQuestsFunctor&);
}   // namespace f4m_1407fc4c0

// @f4 0x1407fc570
namespace f4m_1407fc570 {
class BGSStoryEvent;
class PeriodicUpdateTimer;

struct BGSChangeFlags
{
    uint32_t uiFlags;
};

struct TESQuestData
{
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
    uint32_t unkF0;
    uint16_t usFlags;
};

class TESQuest : public TESForm
{
public:
    TESQuestData kQuestData;

    bool IsStartGameEnabled() const { return (static_cast<uint8_t>(kQuestData.usFlags >> 4) & 1) != 0; }
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbAliasesFilled);
    void SetEnabled(bool abEnabled);
};

class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags akFlags);
};

class BGSStoryTeller
{
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
    void BeginStartUpQuest(TESQuest* apQuest);
};

extern BGSSaveLoadGame* DAT_145a73360;
extern BGSStoryTeller* DAT_1458d0778;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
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
    void* pObjectList;
};

struct StartUpStartUpQuestsFunctor;

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

struct StartUpStartUpQuestsFunctor
{
    bool operator()(TESForm* apForm)
    {
        TESQuest* pQuest = static_cast<TESQuest*>(apForm);
        if (pQuest && pQuest->IsStartGameEnabled())
        {
            BGSChangeFlags kFlags = { 2 };
            if (!DAT_145a73360->GetChange(pQuest, kFlags))
            {
                BGSStoryTeller* pStoryTeller = DAT_1458d0778;
                if (!pStoryTeller->GetIsQuestStarted(pQuest))
                {
                    if (!pQuest->FillAliases(0, 0, 0))
                    {
                        pQuest->SetEnabled(false);
                    }
                    else
                    {
                        pStoryTeller->BeginStartUpQuest(pQuest);
                    }
                }
            }
        }
        return true;
    }
};

// src: PC_PDB_2019 0x1407fc570
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace f4m_1407fc570

// @f4 0x1407fc640
namespace f4m_1407fc640 {
int FUN_1407fb570(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1407fc640(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_1407fb570(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1407fc640

// @f4 0x1407fc6e0
namespace f4m_1407fc6e0 {
template <class T>
inline void Exchange(T& first, T& second)
{
    T temp = first;
    first = second;
    second = temp;
}

struct FUN_1407fc6e0_Heap {
    void** items;
    char unknown8[8];
    uint32_t count;

    void FUN_1407fc6e0(void* compare);
};

void FUN_1407fbb30(FUN_1407fc6e0_Heap* heap, uint32_t index, uint32_t size, void* compare);

// Sorts the array in place: builds a heap, then repeatedly moves the root to the end and sifts down.
void FUN_1407fc6e0_Heap::FUN_1407fc6e0(void* compare)
{
    if (count > 1) {
        for (int index = (int)(count >> 1) - 1; index >= 0; index--) {
            FUN_1407fbb30(this, index, count, compare);
        }
        for (int last = (int)count - 1; last > 0; last--) {
            Exchange(items[0], items[last]);
            FUN_1407fbb30(this, 0, last, compare);
        }
    }
}
}   // namespace f4m_1407fc6e0

// @f4 0x1407fc780
namespace f4m_1407fc780 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1407fc780(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1407fc780

// @f4 0x1407fc7e0
namespace f4m_1407fc7e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1407fc7e0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1407fc7e0

// @f4 0x1407fc840
namespace f4m_1407fc840 {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuest*>: a BSTArray<TESQuest*, BSScrapArrayAllocator>.
class TESQuestPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapArray* TESQuestPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(TESQuest*));
    return this;
}
}   // namespace f4m_1407fc840

// @f4 0x1407fc8b0
namespace f4m_1407fc8b0 {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
class TESQuestPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapBSTArray* TESQuestPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(TESQuest*));
    return this;
}
}   // namespace f4m_1407fc8b0

// @f4 0x1407fc920
namespace f4m_1407fc920 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1407fc920(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1407fc920

// @f4 0x1407fc940
namespace f4m_1407fc940 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1407fc940(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1407fc940

// @f4 0x1407fca50
namespace f4m_1407fca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    void* m60; // +0x60
    unsigned char m68; // +0x68
};

extern int DAT_1438cce04;
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_1407fca50(Object* apArg1)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00(&apArg1->m10);
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = DAT_1438cce04;
    apArg1->m2c = DAT_1438cce04;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 8;
    apArg1->m50 = 0x7d;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m20)[0] = apArg1;
    return apArg1;
}
}   // namespace f4m_1407fca50

// @f4 0x1407fcaf0
namespace f4m_1407fcaf0 {
struct TESTopicInfo;  // TESTopicInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1407fcaf0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESTopicInfoPtrArray::FUN_1407fcaf0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1407fcaf0

// @f4 0x1407fcb70
namespace f4m_1407fcb70 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1407fcb70(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1407fcb70

// @f4 0x1407fcbe0
namespace f4m_1407fcbe0 {
extern bool FUN_1405ddba0(void *object, void *context);
inline bool HasObjectWordFlag(uint16_t flags, uint32_t bit) {
  return (flags >> bit) & 1;
}
inline bool ObjectMatchesEmbeddedContext(void *owner, void *object) {
  uint16_t flags = *reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(object) + 0xF4);
  if (HasObjectWordFlag(flags, 15) && !HasObjectWordFlag(flags, 14))
    return FUN_1405ddba0(object, static_cast<uint8_t *>(owner) + 0x20);
  return false;
}
// src: reasoned — inverts the guarded object/context matching query.
uint32_t IsObjectOutsideEmbeddedContext(void *owner, void *object) {
  return !ObjectMatchesEmbeddedContext(owner, object);
}
}   // namespace f4m_1407fcbe0

// @f4 0x1407fcc30
namespace f4m_1407fcc30 {
// src: PC_PDB_2019 0x1407fcc30 (declaration types; members are read and written at byte offsets)

struct TESQuest1407fcc30
{
    uint8_t pad0[0xf4];
    uint16_t flags;

    bool StartsEnabled() const { return ((flags >> 4) & 1) != 0; }
};

bool FUN_1405da140(TESQuest1407fcc30*, void*, void*, bool*);
void FUN_1405d65c0(TESQuest1407fcc30*, bool);
void FUN_1407f9480(void*, TESQuest1407fcc30*);

struct Functor1407fcc30
{
    void* storyTeller;

    uint32_t FUN_1407fcc30(TESQuest1407fcc30* quest);
};

uint32_t Functor1407fcc30::FUN_1407fcc30(TESQuest1407fcc30* quest)
{
    if (quest && quest->StartsEnabled()) {
        void* teller = storyTeller;
        if (!FUN_1405da140(quest, 0, 0, 0)) {
            FUN_1405d65c0(quest, false);
        } else {
            FUN_1407f9480(teller, quest);
        }
    }
    return 1;
}
}   // namespace f4m_1407fcc30

// @f4 0x1407fcca0
namespace f4m_1407fcca0 {
struct QUEST_DATA {
 float fQuestDelayTime;unsigned short usFlags;unsigned char ucPriority,ucQuestType;
 bool TestFlag(unsigned int bit)const {unsigned char shifted=static_cast<unsigned char>(usFlags>>bit);return (shifted&1)!=0;}
};
class TESQuest:public TESForm {public:const QUEST_DATA& Data()const{return *reinterpret_cast<const QUEST_DATA*>(reinterpret_cast<const char*>(this)+240);}};
struct BGSChangeFlags {unsigned int flags;BGSChangeFlags(unsigned int value):flags(value){}};
class BGSSaveLoadGame {public:bool GetChange(TESForm*,BGSChangeFlags);};
class BGSStoryTeller {public:bool GetIsQuestStarted(TESQuest*)const;};
extern BGSSaveLoadGame* DAT_145a73360;
extern BGSStoryTeller* DAT_1458d0778;
extern void FUN_1407fce80(bool,BGSStoryTeller*,TESQuest*);
namespace BSContainer {enum ForEachResult {STOP,CONTINUE};}
namespace {
struct StartUpStartUpQuestsFunctor {BSContainer::ForEachResult operator()(TESForm*);};
// src: PC_PDB_2019 0x1407fcca0
BSContainer::ForEachResult StartUpStartUpQuestsFunctor::operator()(TESForm* apForm) {
 TESQuest* quest=static_cast<TESQuest*>(apForm);
 if(quest && quest->Data().TestFlag(4) && !DAT_145a73360->GetChange(apForm,BGSChangeFlags(2)) && !DAT_1458d0778->GetIsQuestStarted(quest))FUN_1407fce80(false,DAT_1458d0778,quest);
 return BSContainer::CONTINUE;
}
}
}   // namespace f4m_1407fcca0

// @f4 0x1407fcd10
namespace f4m_1407fcd10 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d04548;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407fcd10(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d04548;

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
}   // namespace f4m_1407fcd10

// @f4 0x1407fcd60
namespace f4m_1407fcd60 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407f8ab0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1407fcd60(void* object, uint32_t flags)
{
    FUN_1407f8ab0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1407fcd60

// @f4 0x1407fce80
namespace f4m_1407fce80 {
void FUN_1405d65c0(void*, int);
uint8_t FUN_1405da140(void*, int, int, int);
void FUN_1407f9480(void*, void*);

void FUN_1407fce80(void*, void* object, void* object2)
{
    if (FUN_1405da140(object2, 0, 0, 0) == 0) {
        FUN_1405d65c0(object2, 0);
        return;
    }
    FUN_1407f9480(object, object2);
}
}   // namespace f4m_1407fce80

// @f4 0x1407fced0
namespace f4m_1407fced0 {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESTopicInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407fced0

// @f4 0x1407fcf60
namespace f4m_1407fcf60 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1407fcf60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1407fcf60(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1407fcf60::FUN_1407fcf60(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1407fcf60

// @f4 0x1407fcfa0
namespace f4m_1407fcfa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_1407fcfa0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1407fcfa0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_1407fcfa0

// @f4 0x1407fcfe0
namespace f4m_1407fcfe0 {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESTopicInfoPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESTopicInfo*));
}
}   // namespace f4m_1407fcfe0
