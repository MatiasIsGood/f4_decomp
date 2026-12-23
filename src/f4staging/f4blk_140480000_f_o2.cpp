// src/f4staging/f4blk_140480000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x14048f030
namespace f4m_14048f030 {
class MemoryManager;
class TESWeather;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESWeather* FUN_14048c090(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESWeather* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESWeather* ConcreteFormFactory<TESWeather, static_cast<ENUM_FORM_ID>(57)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xfc8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14048c090(storage);
    }
    return nullptr;
}
}   // namespace f4m_14048f030

// @f4 0x14048f090
namespace f4m_14048f090 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESWeatherFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x39);
}
}   // namespace f4m_14048f090

// @f4 0x14048f0a0
namespace f4m_14048f0a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14048f0a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0a0

// @f4 0x14048f0b0
namespace f4m_14048f0b0 {
int64_t FUN_14048f0b0(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_14048f0b0

// @f4 0x14048f0c0
namespace f4m_14048f0c0 {
// Returns the object itself.
void* FUN_14048f0c0(void* self) { return self; }
}   // namespace f4m_14048f0c0

// @f4 0x14048f0d0
namespace f4m_14048f0d0 {
class TESTexture1024;

unsigned int FUN_14048f0d0(const TESTexture1024*)
{
    return 0x400u;
}
}   // namespace f4m_14048f0d0

// @f4 0x14048f0e0
namespace f4m_14048f0e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14048f0e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f0e0

// @f4 0x14048f0f0
namespace f4m_14048f0f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESWeatherFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_14048f0f0

// @f4 0x14048f100
namespace f4m_14048f100 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14048f100(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14048f100

// @f4 0x14048f110
namespace f4m_14048f110 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESWeather factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESWeatherFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x37);
}
}   // namespace f4m_14048f110

// @f4 0x14048f120
namespace f4m_14048f120 {
struct TESObjectSTAT;  // TESObjectSTAT

// BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator>
struct TESObjectSTATPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectSTATPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESObjectSTAT*));
}
}   // namespace f4m_14048f120

// @f4 0x14048f150
namespace f4m_14048f150 {
void FUN_14048f150(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14048f150

// @f4 0x14048f1b0
namespace f4m_14048f1b0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    typedef void (*NodeDisposer)(ListNode* node, void* context);

    void* value;
    ListNode* next;

    void FUN_14048f1b0(NodeDisposer dispose, void* context);
};

void ListNode::FUN_14048f1b0(NodeDisposer dispose, void* context)
{
    while (next)
    {
        ListNode* following = next->next;
        next->next = 0;
        if (dispose)
            dispose(next, context);
        else
        {
            ListNode* detached = next;
            if (detached)
            {
                detached->FUN_14048f1b0(0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, detached, false);
            }
        }
        next = following;
    }
    value = 0;
}
}   // namespace f4m_14048f1b0

// @f4 0x14048f280
namespace f4m_14048f280 {
struct ArrayEntry;

class EntryIterator
{
public:
    ArrayEntry** position;

    explicit EntryIterator(ArrayEntry** position) : position(position) {}
    EntryIterator(const EntryIterator& other) : position(other.position) {}
};

void FUN_141b10d10(uint32_t* count, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t growBy;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    EntryIterator FUN_14048f280(const EntryIterator& position);
};

EntryIterator EntryArray::FUN_14048f280(const EntryIterator& position)
{
    const uint32_t index = IndexOf(position);
    if (count == 1)
    {
        if (entries)
        {
            count = 0;
        }
    }
    else
    {
        FUN_141b10d10(&count, entries, index, index + 1, count - index - 1, sizeof(*entries));
        --count;
    }
    if (count == 0)
    {
        return EntryIterator(0);
    }
    return EntryIterator(entries + index);
}
}   // namespace f4m_14048f280

// @f4 0x14048f3c0
namespace f4m_14048f3c0 {
extern "C" {
    void FUN_14048f570(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* FUN_14048f3c0(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    FUN_14048f570(self);

    return self;
}
}   // namespace f4m_14048f3c0

// @f4 0x14048f3f0
namespace f4m_14048f3f0 {
void FUN_140399140(void*);
void FUN_14048f570(void*);

void FUN_14048f3f0(void* apArg1)
{
    FUN_14048f570(apArg1);
    FUN_140399140(apArg1);
}
}   // namespace f4m_14048f3f0

// @f4 0x14048f660
namespace f4m_14048f660 {
uint32_t FUN_141b12c80(uint32_t count) throw();

struct Weight_14048f660
{
    char pad00[0x30];
    float value;                // 0x30
};

struct Item_14048f660
{
    void* first;                // 0x00
    uint32_t weight;            // 0x08
    uint32_t pad0c;
    Weight_14048f660* override; // 0x10

    static uint32_t GetWeight(const Item_14048f660* item)
    {
        if (!item)
            return 0;
        return item->GetWeightOf();
    }

    uint32_t GetWeightOf() const
    {
        if (override)
            return (uint32_t)(int64_t)override->value;
        return weight;
    }
};

struct Node_14048f660
{
    Item_14048f660* item;
    Node_14048f660* next;
};

void* FUN_14048f660(Node_14048f660* list)
{
    uint32_t total = 0;
    for (Node_14048f660* n = list; n; n = n->next)
    {
        if (n->item)
            total += n->item->GetWeightOf();
    }
    if (!list || total == 0)
        return 0;

    uint32_t roll = FUN_141b12c80(0xffffffff) % total;
    uint32_t low = 0;
    uint32_t high = 0xffffffff;
    Item_14048f660* item;
    for (Node_14048f660* n = list; n; n = n->next)
    {
        item = n->item;
        uint32_t w = Item_14048f660::GetWeight(item);
        if (w)
        {
            high += w;
            if (low <= roll && roll <= high)
                break;
            low += w;
        }
    }
    if (item)
        return item->first;
    return 0;
}
}   // namespace f4m_14048f660

// @f4 0x14048f730
namespace f4m_14048f730 {
// Weather type selection data, laid out as the game stores it.
struct TESWeather;

struct TESGlobal
{
    char pad0[0x30];
    float fValue; // +0x30
};

struct WeatherEntry
{
    TESWeather* pWeather;  // +0x00
    unsigned int uiChance; // +0x08
    char padC[4];
    TESGlobal* pChanceVar; // +0x10
};

struct TESWeather
{
    char pad0[0xA6C];
    unsigned char ucWeatherData[12]; // +0xA6C; index 11 is the type flags at +0xA77
};

struct TESWeatherList
{
    WeatherEntry* m_item;     // +0x00
    TESWeatherList* m_pkNext; // +0x08
};

// Picks the lowest-value weather of the requested type from a list chain.
// src: PDB 1.10.155 TESWeatherList::GetWeatherOfType
TESWeather* FUN_14048f730(TESWeatherList* pList, int auiFlagNum)
{
    TESWeather* pBestWeather = nullptr;
    unsigned int uiBestValue = 0xFFFFFFFFu;

    for (TESWeatherList* pNode = pList; pNode != nullptr; pNode = pNode->m_pkNext)
    {
        WeatherEntry* pEntry = pNode->m_item;
        if (pEntry == nullptr)
            break;

        TESGlobal* pChanceVar = pEntry->pChanceVar;
        TESWeather* pWeather = pEntry->pWeather;
        __int64 fValue = (pChanceVar != nullptr) ? (__int64)pChanceVar->fValue
                                                 : (__int64)pEntry->uiChance;

        if (pWeather != nullptr
            && ((1 << auiFlagNum) & pWeather->ucWeatherData[11]) != 0
            && (unsigned int)fValue < uiBestValue)
        {
            pBestWeather = pWeather;
            uiBestValue = (unsigned int)fValue;
        }
    }

    return pBestWeather;
}
}   // namespace f4m_14048f730

// @f4 0x14048f7a0
namespace f4m_14048f7a0 {
struct Owner {
    uint8_t unk00[0x30];
    float value;
};

struct Item {
    __forceinline uint32_t GetValue() const {
        return owner ? static_cast<uint32_t>(owner->value) : value;
    }

    void* key;
    uint32_t value;
    uint32_t pad0c;
    Owner* owner;
};

struct Node {
    Item* item;
    Node* next;
};

// Returns whether the list holds a nonzero entry for key.
uint32_t FUN_14048f7a0(Node* node, void* key) {
    bool found = false;
    for (; !found && node && node->item; node = node->next) {
        Item* item = node->item;
        if (item->key == key && item->GetValue() != 0) {
            found = true;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace f4m_14048f7a0

// @f4 0x14048f7f0
namespace f4m_14048f7f0 {
class TESFile {
public:
  char fileState[0x2b8];
  unsigned uiChunkSize;
};
class TESWeather : public TESForm {};
class TESGlobal : public TESForm {};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *memory, bool aligned);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned auiMaxSize);
extern TESFile *FUN_140153690(const TESForm *self, int index);
extern void FUN_1401549f0(unsigned &id, TESFile *file);
extern TESForm *FUN_140152c90(unsigned id);
class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};
struct WeatherEntry {
  TESWeather *pWeather;
  unsigned uiChance;
  TESGlobal *pChanceVar;
  WeatherEntry() : pWeather(0), uiChance(0), pChanceVar(0) {}
  static void *operator new(size_t size) throw() {
    return FUN_141b0efd0(MemoryManager::GetSingleton(), size, 0, false);
  }
};
struct WeatherListNode : BSSimpleList<WeatherEntry *> {
  explicit WeatherListNode(WeatherEntry *const &item) {
    m_item = item;
    m_pkNext = 0;
  }
};
struct tmpWeatherEntry {
  unsigned weatherID, chance, globalID;
  tmpWeatherEntry() : weatherID(0), chance(0), globalID(0) {}
};
class TESWeatherList;
extern void FUN_14048f570(TESWeatherList *self);
extern void FUN_14048ff30(BSSimpleList<WeatherEntry *> *self,
                          int (*compare)(WeatherEntry *, WeatherEntry *));
extern int FUN_1404900d0(WeatherEntry *, WeatherEntry *);
class TESWeatherList : public BSSimpleList<WeatherEntry *> {
public:
  static void LoadWeatherListChunk(TESWeatherList *apWeatherList,
                                   TESFile *apFile, TESForm *pForm);
};

// src: PC_PDB_2019 0x14048f7f0
void TESWeatherList::LoadWeatherListChunk(TESWeatherList *apWeatherList,
                                          TESFile *apFile, TESForm *pForm) {
  if (!apFile || !apWeatherList || !pForm)
    return;
  unsigned count =
      static_cast<unsigned>(apFile->uiChunkSize / sizeof(tmpWeatherEntry));
  if (count) {
    FUN_14048f570(apWeatherList);
    tmpWeatherEntry *entries = new tmpWeatherEntry[count];
    FUN_1401317f0(apFile, entries, count * sizeof(tmpWeatherEntry));
    for (unsigned i = 0; i < count; ++i) {
      TESWeather *weather = reinterpret_cast<TESWeather *>(
          static_cast<uintptr_t>(entries[i].weatherID));
      unsigned uitempint =
          static_cast<unsigned>(reinterpret_cast<uintptr_t>(weather));
      if (uitempint) {
        FUN_1401549f0(uitempint, FUN_140153690(pForm, -1));
        weather = dynamic_cast<TESWeather *>(FUN_140152c90(uitempint));
      }
      if (weather) {
        TESGlobal *global = reinterpret_cast<TESGlobal *>(
            static_cast<uintptr_t>(entries[i].globalID));
        uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(global));
        if (uitempint) {
          FUN_1401549f0(uitempint, FUN_140153690(pForm, -1));
          global = dynamic_cast<TESGlobal *>(FUN_140152c90(uitempint));
        }
        WeatherEntry *entry = new WeatherEntry;
        if (entry) {
          if (apWeatherList->m_item) {
            typedef BSSimpleList<WeatherEntry *> Node;
            if (DAT_1438cce00 != 2)
              FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void *storage =
                FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                              sizeof(Node), 0, false);
            Node *node = new (storage) WeatherListNode(apWeatherList->m_item);
            node->m_pkNext = apWeatherList->m_pkNext;
            apWeatherList->m_pkNext = node;
            apWeatherList->m_item = entry;
          } else {
            apWeatherList->m_item = entry;
          }
        }
        apWeatherList->m_item->pWeather = weather;
        apWeatherList->m_item->uiChance = entries[i].chance;
        apWeatherList->m_item->pChanceVar = global;
      }
    }
    FUN_14048ff30(apWeatherList, FUN_1404900d0);
    FUN_141b0f2e0(MemoryManager::GetSingleton(), entries, false);
  }
}
}   // namespace f4m_14048f7f0

// @f4 0x14048faf0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")
namespace f4m_14048faf0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWeather_DEFINED
#define F4_FORM_REFERENCE_TESWeather_DEFINED
class TESWeather : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_14048faf0(FormReference<TESWeather>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESWeather*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14048faf0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWeather_DEFINED")

// @f4 0x14048fb90
namespace f4m_14048fb90 {
// src: RTTI
class TESWeather : public TESForm {
};

struct Context;
TESForm* FUN_140152c90(uint32_t formID);

// Looks the form id up and returns it only if it is a TESWeather.
TESWeather* FUN_14048fb90(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESWeather*>(FUN_140152c90(*formID));
}
}   // namespace f4m_14048fb90

// @f4 0x14048fbc0
namespace f4m_14048fbc0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode14048fbc0 {
    explicit ListNode14048fbc0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode14048fbc0* next;  // 08

    void FUN_14048fbc0(void* const& value, ListNode14048fbc0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode14048fbc0::FUN_14048fbc0(void* const& value, ListNode14048fbc0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode14048fbc0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode14048fbc0), 0, false);
        node->next = memory ? new (memory) ListNode14048fbc0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_14048fbc0

// @f4 0x14048fc90
namespace f4m_14048fc90 {
struct WeatherEntry;

// Real name: BSSimpleList<WeatherEntry*>::BubbleSort(int (*)(WeatherEntry*, WeatherEntry*)), a private member
// that the shared BSSimpleList.h does not declare yet, so it is written here as a free function over the list head.
// The game's sort keeps pPrev/pCurr across passes (it never rewinds them), so only the first pass does any work.
// src: PC_PDB_2019 0x14048fc90
void FUN_14048fc90(BSSimpleList<WeatherEntry*>* apThis, int (*apCompareFn)(WeatherEntry*, WeatherEntry*))
{
    BSSimpleList<WeatherEntry*>* pPrev = 0;
    BSSimpleList<WeatherEntry*>* pCurr = apThis;

    if (!apThis)
        return;

    unsigned int uiCount = 0;
    for (BSSimpleList<WeatherEntry*>* pNode = apThis; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item)
            ++uiCount;
    }

    bool bSwapped = true;
    while (uiCount != 0) {
        if (!bSwapped)
            break;
        bSwapped = false;
        while (pCurr) {
            if (pPrev) {
                WeatherEntry* pCurrItem = pCurr->m_item;
                WeatherEntry* pPrevItem = pPrev->m_item;
                if (apCompareFn(pPrevItem, pCurrItem) > 0) {
                    if (pPrevItem)
                        pCurr->m_item = pPrevItem;
                    if (pCurrItem)
                        pPrev->m_item = pCurrItem;
                    bSwapped = true;
                }
            }
            pPrev = pCurr;
            pCurr = pCurr->m_pkNext;
        }
        --uiCount;
    }
}
}   // namespace f4m_14048fc90

// @f4 0x14048fdc0
namespace f4m_14048fdc0 {
// src: PC_PDB_2019 0x14048fdc0
struct WeatherEntry;

void FUN_14048fdc0(void* self, WeatherEntry** apArray, int (*aCompare)(WeatherEntry*, WeatherEntry*), int aiCount)
{
    int n = aiCount - 1;
    int h = 1;
    while (h <= n / 9)
        h = 3 * h + 1;
    for (; h > 0; h /= 3) {
        for (int i = h; i <= n; i++) {
            WeatherEntry* v = apArray[i];
            int j = i;
            while (j >= h && aCompare(v, apArray[j - h]) < 0) {
                apArray[j] = apArray[j - h];
                j -= h;
            }
            apArray[j] = v;
        }
    }
}
}   // namespace f4m_14048fdc0

// @f4 0x14048ff30
namespace f4m_14048ff30 {
// BSSimpleList<WeatherEntry*>::Sort(int (*)(WeatherEntry*, WeatherEntry*))
// src: PC_PDB_2019 0x14048ff30
//
// Sorts the list in place with the supplied comparison function. The entries are
// copied into a temporary array, sorted with ShellSort, and the list is rebuilt
// from the sorted array. The list node is the first parameter of this free form
// of the member function.

struct WeatherEntry;

typedef int (*WeatherEntryCompare)(WeatherEntry*, WeatherEntry*);
typedef BSSimpleList<WeatherEntry*> WeatherList;

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;

void FUN_1403994b0(WeatherList* apList, void (*apFn)(WeatherList*, void*), void* apArg);
void FUN_14048fc90(WeatherList* apList, WeatherEntryCompare apCompareFn);
void FUN_14048fdc0(WeatherList* apList, WeatherEntry** apArray, WeatherEntryCompare apCompareFn, int aCount);
void* FUN_141b0efd0(void* apManager, unsigned __int64 aSize, unsigned int aAlign, bool abFlag);
void FUN_141b0f2e0(void* apManager, void* apBlock, bool abFlag);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0ecc0(void** apBuffer, unsigned __int64 aSize, unsigned __int64 aAlign);
void FUN_141b0ed40(void** apBuffer);

void FUN_14048ff30(WeatherList* apList, WeatherEntryCompare apCompareFn)
{
    int count = 0;
    WeatherList* pNode = apList;
    while (pNode) {
        if (pNode->m_item)
            ++count;
        pNode = pNode->m_pkNext;
    }

    void* pBuffer;
    FUN_141b0ecc0(&pBuffer, (count + 1) * sizeof(WeatherEntry*), 8);
    WeatherEntry** pArray = (WeatherEntry**)pBuffer;

    if (!pArray) {
        FUN_14048fc90(apList, apCompareFn);
    } else {
        pNode = apList;
        __int64 i = 0;
        while (i < count) {
            pArray[i++] = pNode->m_item;
            pNode = pNode->m_pkNext;
        }

        FUN_14048fdc0(apList, pArray, apCompareFn, count);

        while (apList->m_pkNext) {
            WeatherList* pNext = apList->m_pkNext->m_pkNext;
            apList->m_pkNext->m_pkNext = nullptr;
            WeatherList* pOld = apList->m_pkNext;
            if (pOld) {
                FUN_1403994b0(pOld, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, pOld, false);
            }
            apList->m_pkNext = pNext;
        }

        apList->m_item = nullptr;
        WeatherList* pPrev = nullptr;
        pNode = apList;
        for (i = 0; i < count; ++i) {
            if (i > 0) {
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                pNode = (WeatherList*)FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
                if (!pNode) {
                    pNode = nullptr;
                } else {
                    pNode->m_item = pArray[i];
                    pNode->m_pkNext = nullptr;
                }
            } else {
                pNode->m_item = pArray[i];
                pNode->m_pkNext = nullptr;
            }
            if (pPrev)
                pPrev->m_pkNext = pNode;
            pPrev = pNode;
        }
    }

    FUN_141b0ed40(&pBuffer);
}
}   // namespace f4m_14048ff30
