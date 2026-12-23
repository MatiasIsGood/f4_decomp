// src/f4staging/f4blk_140830000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140830340
namespace f4m_140830340 {
// addr: 0x140830340
// src: reasoned from PC_PDB_2019 0x140830340
// <lambda_6c0173791519c260e48c027743c47461>::operator()(apKeyword), BGSAudio.cpp

extern unsigned char DAT_142c4bb83;

class Keyword_140830340
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
    virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
    virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
    virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57();

    virtual const char* GetFullName() const;
};

// BSTTuple<unsigned int, const BGSKeyword*>
struct Tuple_140830340
{
    unsigned int first;
    const Keyword_140830340* second;
};

// BSTArray<BSTTuple<unsigned int, const BGSKeyword*>, BSScrapArrayAllocator>
struct Array_140830340
{
    template <class Pred>
    unsigned int FindIf(const Pred& aPred, unsigned int auiStart = 0) const
    {
        unsigned int index = 0xffffffffu;
        for (unsigned int i = auiStart; i < uiSize; ++i)
        {
            if (index != 0xffffffffu)
                break;
            if (aPred(pData[i]))
                index = i;
        }
        return index;
    }

    void* pAllocator;
    Tuple_140830340* pData;
    unsigned int uiCapacity;
    unsigned int uiPad14;
    unsigned int uiSize;
};

// BSTArray<...>::Add<unsigned int, const BGSKeyword*>(key, value)
unsigned int FUN_1402dbf40(Array_140830340* apArray, unsigned int aKey, const Keyword_140830340* aValue);

struct KeyMatch_140830340
{
    unsigned int uiKey;

    bool operator()(const Tuple_140830340& aItem) const
    {
        return aItem.first == uiKey;
    }
};

struct Lambda_140830340
{
    Array_140830340* pArray;

    int FUN_140830340(const Keyword_140830340* apKeyword) const;
};

int Lambda_140830340::FUN_140830340(const Keyword_140830340* apKeyword) const
{
    const char* pName = apKeyword->GetFullName();
    const unsigned char* pDigit = reinterpret_cast<const unsigned char*>(
        pName ? pName : reinterpret_cast<const char*>(&DAT_142c4bb83));

    while (!isdigit(*pDigit) && *pDigit)
        ++pDigit;

    int iValue = atoi(reinterpret_cast<const char*>(pDigit));
    if (iValue < 0)
        iValue = -iValue;
    unsigned int id = iValue;

    KeyMatch_140830340 match = { id };
    unsigned int index = pArray->FindIf(match);
    if (index != 0xffffffffu)
        pArray->pData[index].second = apKeyword;
    else
        FUN_1402dbf40(pArray, id, apKeyword);
    return 1;
}
}   // namespace f4m_140830340

// @f4 0x140830460
namespace f4m_140830460 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name. The item handed to the collector; its pointer at +8 is collected.
struct CollectedItem {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned name. A visitor that appends each item's pointer to a scrap array.
struct ScrapCollectVisitor {
    ScrapPointerArray* array;  // 00
};

// src: reasoned name (one instance of a collect visitor template). Appends the item's pointer to the array and
// asks for the next item.
uint32_t FUN_140830460(ScrapCollectVisitor* visitor, CollectedItem* item)
{
    ScrapPointerArray* array = visitor->array;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<void**>(array->data)[index]) void*(item->value);
    }
    return 1;
}
}   // namespace f4m_140830460

// @f4 0x140830530
namespace f4m_140830530 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140831c60(HandleArray* array);

// Releases the array's entries and frees it; always continues.
uint32_t FUN_140830530(void* unused, HandleArray* array) {
    FUN_140831c60(array);
    if (array) {
        if (array->allocator.data) {
            array->allocator.Deallocate();
            array->base.size = 0;
        }
        FUN_141b10fc0(&array->base);
        FUN_141b11250(&array->allocator);
        GetMemoryManager().Deallocate(array, false);
    }
    return 1;
}
}   // namespace f4m_140830530

// @f4 0x1408305e0
namespace f4m_1408305e0 {
struct Node_1408305e0 {
    void* current;
};

struct State_1408305e0 {
    Node_1408305e0* node;
};

struct Item_1408305e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* key;
};

struct Registry_1408305e0 {
    Item_1408305e0** items;
    uint64_t unk08;
    uint32_t count;

    uint32_t FindIndex(const void* target) const
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
            if (items[i]->key == target)
                found = i;
        }
        return found;
    }
};

uint32_t FUN_140831af0(Registry_1408305e0* registry, const void* target);

int FUN_1408305e0(State_1408305e0* state, const void* target)
{
    Registry_1408305e0* registry = static_cast<Registry_1408305e0*>(state->node->current);
    uint32_t found = registry->FindIndex(target);
    if (found == 0xffffffff)
        found = FUN_140831af0(registry, target);
    Node_1408305e0* node = state->node;
    node->current = static_cast<Registry_1408305e0*>(node->current)->items[found];
    return 1;
}
}   // namespace f4m_1408305e0

// @f4 0x140830680
namespace f4m_140830680 {
struct BGSKeyword;
struct BGSSoundKeywordMapping;

// One node of the keyword search tree.  src: PDB 1.10.155
struct KeywordStringSearchNode
{
    BSTArrayHeapAllocator children;
    BSTArrayBase childrenCount;
    const BGSKeyword* pKey;
    const BGSSoundKeywordMapping* pValue;
};

// The captured state of the closest-mapping search.  src: PDB 1.10.155
struct KeywordLookup
{
    const KeywordStringSearchNode** ppCurrNode;
    const BGSSoundKeywordMapping** ppBestMapping;
};

uint32_t FUN_140830680(const KeywordLookup* self, const BGSKeyword* apKeyword)
{
    const KeywordStringSearchNode* node = *self->ppCurrNode;
    uint32_t nonEmpty = node->childrenCount.size > 0;
    if (nonEmpty == 1)
    {
        uint32_t found = (uint32_t)-1;
        for (uint32_t index = 0; index < (*self->ppCurrNode)->childrenCount.size; ++index)
        {
            if (found != (uint32_t)-1)
                break;
            if (((const KeywordStringSearchNode**)node->children.data)[index]->pKey == apKeyword)
                found = index;
        }
        if (found != (uint32_t)-1)
        {
            *self->ppCurrNode = ((const KeywordStringSearchNode**)(*self->ppCurrNode)->children.data)[found];
            const BGSSoundKeywordMapping* mapping = (*self->ppCurrNode)->pValue;
            if (mapping)
                *self->ppBestMapping = mapping;
        }
    }
    return nonEmpty;
}
}   // namespace f4m_140830680

// @f4 0x140830730
namespace f4m_140830730 {
extern float DAT_145a58a08;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainAttackSecs)
void OnSidechainAttackSecsChanged(const Setting& setting)
{
    const float seconds = setting.Float();
    DAT_145a58a08 = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace f4m_140830730

// @f4 0x140830780
namespace f4m_140830780 {
extern float DAT_145a58a0c;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainReleaseSecs)
void OnSidechainReleaseSecsChanged(const Setting& setting)
{
    const float seconds = setting.Float();
    DAT_145a58a0c = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace f4m_140830780

// @f4 0x140830850
namespace f4m_140830850 {
uint64_t FUN_140831ef0(uint64_t);

extern unsigned char DAT_145a58a20[];

uint32_t FUN_140830850(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    FUN_140831ef0(reinterpret_cast<uintptr_t>(DAT_145a58a20));
    return 1;
}
}   // namespace f4m_140830850

// @f4 0x140830880
namespace f4m_140830880 {
struct Registry;
struct Entry;

extern Registry DAT_145a58a20;
void FUN_140831ef0(Registry* registry, Entry* entry);

struct Entry {
    void* unk00;
    void* unk08;
    uint32_t flags;

    bool IsSkipped() const { return (flags >> 5) & 1; }
};

// Registers the entry with the global registry unless it is marked as skipped.
int FUN_140830880(Entry* entry)
{
    if (!entry->IsSkipped())
        FUN_140831ef0(&DAT_145a58a20, entry);
    return 1;
}
}   // namespace f4m_140830880

// @f4 0x1408308c0
namespace f4m_1408308c0 {
// src: RTTI and form record layout
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();
    const char* fullName;
};

// src: RTTI
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// src: RTTI and sound category volume accesses
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    BGSSoundCategory* parentCategory;
    uint32_t categoryFlags;
    float volumeMultiplier;
    const char* menuSliderName;
    float currentVolume;
    float targetVolume;
};

// src: RTTI and shared array base layouts
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const T* element;

        const T& operator*() const { return *element; }
        const_iterator& operator++()
        {
            ++element;
            return *this;
        }
    };

    const_iterator begin() const
    {
        const_iterator first = { nullptr };
        if (size)
            first.element = static_cast<const T*>(data);
        return first;
    }

    const T* end() const
    {
        const T* last = nullptr;
        if (size)
            last = static_cast<const T*>(data) + size;
        return last;
    }
};

template <class Event>
class BSTEventSink;

struct TESDataHandlerPostBuildFileListEvent;

// src: modding community event source layout
template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingRemovals;
    bool notifying;
};

class TESObjectList;

// src: RTTI and form-array indexing
class TESDataHandler : public BSTEventSource<TESDataHandlerPostBuildFileListEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[0x9B];
};

// src: RTTI factory form ID for BGSSoundCategory
enum { kSoundCategoryFormType = 0x86 };

// src: PC_PDB_2019 0x141acbf50
class BSAudioManager {
public:
    void VolumeChanged();
};

BSAudioManager* FUN_141ac9a70();

extern TESDataHandler* DAT_1458cf080; // src: PC_PDB_2019 pinstanceS
extern float DAT_145a58a10;           // src: PC_PDB_2019 fSidechainTransitionPct

namespace {
// src: PC_PDB_2019 0x1408308c0
void UpdateCategoryCompressionLevels()
{
    bool changed = false;
    const auto& categories = DAT_1458cf080->formArrays[kSoundCategoryFormType];
    auto first = categories.begin();
    const auto last = categories.end();
    // Q14: Keep separate iterator and end pointer values.
    for (; first.element != last; ++first) {
        BGSSoundCategory* category = static_cast<BGSSoundCategory*>(*first);
        if (category && !category->IsDeleted()) {
            const float targetVolume = category->targetVolume;
            if (!(targetVolume >= 1.0f)) {
                category->currentVolume = (targetVolume - 1.0f) * DAT_145a58a10 + 1.0f;
                changed = true;
            }
        }
    }

    if (changed)
        FUN_141ac9a70()->VolumeChanged();
}
}
}   // namespace f4m_1408308c0

// @f4 0x1408309d0
namespace f4m_1408309d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408309d0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408309d0

// @f4 0x140830a60
namespace f4m_140830a60 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140830a60(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140830a60

// @f4 0x140830a80
namespace f4m_140830a80 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140830a80(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140830a80

// @f4 0x140830ab0
namespace f4m_140830ab0 {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct KeywordTuple_140830ab0
{
    unsigned int first;
    const BGSKeyword* second;
};

struct KeywordTupleArray_140830ab0
{
    void* pAllocator;
    KeywordTuple_140830ab0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare_140830ab0
{
};

unsigned int FUN_140830ab0(KeywordTupleArray_140830ab0& arArray, KeywordTupleCompare_140830ab0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const KeywordTuple_140830ab0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.first - arArray.pData[high].first) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.first - arArray.pData[low].first) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
    return high;
}
}   // namespace f4m_140830ab0

// @f4 0x140830ba0
namespace f4m_140830ba0 {
// BSTTuple<unsigned int, BGSKeyword const*>: the sort key and the keyword it names.  src: PDB 1.10.155
struct KeywordSortEntry
{
    unsigned int uiKey;
    const void* pKeyword;
};

// BSTArray<BSTTuple<unsigned int, BGSKeyword const*>, BSScrapArrayAllocator>.  src: PDB 1.10.155
struct KeywordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The ordering predicate the sort hands down to the partition step.  src: PDB 1.10.155
struct KeywordCompare;

unsigned int FUN_140830ab0(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                           unsigned int aiHighIndex);

// Sorts the keyword array in place: partition around a pivot, recurse on the left part, then walk on with the right
// part instead of recursing into it.
void FUN_140830ba0(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                   unsigned int aiHighIndex)
{
    if (aiLowIndex >= aiHighIndex)
        return;

    unsigned int lowIndex = aiLowIndex;
    const KeywordCompare* pCompare = arFunctor;
    unsigned int pivotIndex;

    do
    {
        pivotIndex = FUN_140830ab0(arArray, pCompare, lowIndex, aiHighIndex);
        if (pivotIndex != 0)
            FUN_140830ba0(arArray, arFunctor, lowIndex, pivotIndex - 1);
        if (pivotIndex >= arArray->size - 1)
            break;
        pCompare = arFunctor;
        lowIndex = pivotIndex + 1;
    } while (lowIndex < aiHighIndex);
}
}   // namespace f4m_140830ba0

// @f4 0x140830c80
namespace f4m_140830c80 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140830c80Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140830c80Functor {
    const void* const* vtable;
    Unknown140830c80Allocator* allocator;
};

class Unknown140830c80Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown140830c80Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_1400dd280(Unknown140830c80Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown140830c80Iterator {
public:
    explicit Unknown140830c80Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140830c80Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140830c80Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown140830c80Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown140830c80Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140830c80Iterator<void*>(first);
    }
    Unknown140830c80Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140830c80Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown140830c80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown140830c80Array& other) const;

    Unknown140830c80Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown140830c80Array::CopyTo(Unknown140830c80Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_1400dd280(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown140830c80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140830c80

// @f4 0x140830e60
namespace f4m_140830e60 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* FUN_14006b2a0();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* FUN_140830e60(int index)
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830e60

// @f4 0x140830eb0
namespace f4m_140830eb0 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* FUN_14006b2a0();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* FUN_140830eb0(int index)
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830eb0

// @f4 0x140830f00
namespace f4m_140830f00 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* FUN_14006b2a0();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* FUN_140830f00(int index)
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830f00

// @f4 0x140830f90
namespace f4m_140830f90 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* FUN_14006b2a0();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* FUN_140830f90(int index)
{
    if (DAT_145a58a14) {
        return FUN_14006b2a0()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830f90

// @f4 0x140830fc0
namespace f4m_140830fc0 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* key;
};

struct Array
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct KeyHolder
{
    void* key;
};

int FUN_140830fc0(Array* object, KeyHolder* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries[index];
        if (entry->key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140830fc0
