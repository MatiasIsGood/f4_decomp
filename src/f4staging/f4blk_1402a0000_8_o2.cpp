// src/f4staging/f4blk_1402a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"

// @f4 0x1402a8140
namespace f4m_1402a8140 {
class BGSColorForm : public TESForm
{
public:
    virtual ~BGSColorForm();
};

class TESFile;

// One entry of the color list: a form ID while loading, the resolved form afterwards.
struct ColorEntry
{
    union
    {
        uint32_t formID;
        TESForm* form;
    };
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

struct ColorIterator
{
    ColorIterator(ColorEntry* entry) : entry(entry) {}
    // The end of an array of size entries starting at data (null when the array is empty).
    ColorIterator(ColorEntry* data, uint32_t size) : entry(!size ? 0 : data + size) {}
    ~ColorIterator() {}

    ColorEntry* entry;
};

struct ColorArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct FileHolder
{
    TESFile* file;
};

struct LoadCounters
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t remaining;
};

struct ResolveContext
{
    FileHolder* holder;
    uint32_t* processed;
    LoadCounters* counters;
};

void* FUN_140153690(TESFile* file, int32_t index);
void FUN_1401549f0(uint32_t* formID, void* fileInfo);
TESForm* FUN_140152c90(uint32_t formID);

void FUN_1402a8140(ColorArray* list, ResolveContext* context, bool keepOrder)
{
    uint32_t formID;
    ColorIterator it(!list->size ? 0 : static_cast<ColorEntry*>(list->data));
    while (it.entry != ColorIterator(static_cast<ColorEntry*>(list->data), list->size).entry && true)
    {
        bool failed = false;
        uint32_t entryID = it.entry->formID;
        formID = entryID;
        if (entryID != 0)
        {
            TESFile* file = context->holder->file;
            formID = entryID;
            if (!file)
                goto next;
            FUN_1401549f0(&formID, FUN_140153690(file, -1));
            it.entry->form = dynamic_cast<BGSColorForm*>(FUN_140152c90(formID));
            if (it.entry->form)
                goto next;
        }
        if (*context->processed < context->counters->remaining)
            context->counters->remaining = context->counters->remaining - 1;
        failed = true;
next:
        ++*context->processed;
        if (failed)
        {
            if (keepOrder)
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                uint32_t after = list->size - index - 1;
                uint32_t count = after < 1 ? after : 1;
                list->MoveItems(list->data, index, list->size - count, count, sizeof(ColorEntry));
                --list->size;
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
            else
            {
                uint32_t index = (uint32_t)(it.entry - static_cast<ColorEntry*>(list->data));
                if (list->size == 1)
                {
                    if (list->data)
                        list->size = 0;
                }
                else
                {
                    list->MoveItems(list->data, index, index + 1, list->size - index - 1, sizeof(ColorEntry));
                    --list->size;
                }
                it = ColorIterator(!list->size ? 0 : static_cast<ColorEntry*>(list->data) + index);
            }
        }
        else
        {
            ++it.entry;
        }
    }
}
}   // namespace f4m_1402a8140

// @f4 0x1402a8410
namespace f4m_1402a8410 {
namespace BGSCharacterTint {
namespace Template {
class Palette
{
public:
    struct ColorValue
    {
        void* pColor;
        float fAlpha;
        uint32_t uiBlendOperation;
        uint16_t usTemplateIndex;
    };
};
}
}

typedef BGSCharacterTint::Template::Palette::ColorValue ColorValue_1402a8410;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

struct BGSCharacterTint_Template_Palette_ColorValue;

class BGSCharacterTint_Template_Palette_ColorValueArray
{
public:
    uint32_t Add(const BGSCharacterTint_Template_Palette_ColorValue& arItem);
};

template <>
inline uint32_t BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>::Add(const ColorValue_1402a8410& arItem)
{
    return reinterpret_cast<BGSCharacterTint_Template_Palette_ColorValueArray*>(this)->Add(
        reinterpret_cast<const BGSCharacterTint_Template_Palette_ColorValue&>(arItem));
}

// src: PC_PDB_2019 0x1402a8410
template <>
template <>
bool BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>::CopyTo<ColorValue_1402a8410, BSTArrayHeapAllocator>(BSTArray<ColorValue_1402a8410, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ColorValue_1402a8410)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_1402a8410

// @f4 0x1402a8570
namespace f4m_1402a8570 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1402a8570(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a8570

// @f4 0x1402a85c0
namespace f4m_1402a85c0 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1402a85c0(BGSCharacterTint_EntryPtrArray& array, BGSCharacterTint_Entry*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSCharacterTint_Entry**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1402a85c0

// @f4 0x1402a8610
namespace f4m_1402a8610 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1402a8610();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1402a8610()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1402a8610

// @f4 0x1402a8670
namespace f4m_1402a8670 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Base_FUN_141b427e0
{
public:
    ~Base_FUN_141b427e0() throw();
    char pad[0x10];
};

class RawArray_1402a8670 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~RawArray_1402a8670() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Entry_1402a8670 : public Base_FUN_141b427e0
{
public:
    ~Entry_1402a8670() throw() {}

    static void operator delete(void* p) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
    }

    RawArray_1402a8670 items;   // 0x10
};

class EntryArray_1402a8670 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Entry_1402a8670** begin() { return size == 0 ? 0 : (Entry_1402a8670**)data; }
    Entry_1402a8670** end() { return size == 0 ? 0 : (Entry_1402a8670**)data + size; }

    int FUN_1402a8670();
};

int EntryArray_1402a8670::FUN_1402a8670()
{
    Entry_1402a8670** it = begin();
    Entry_1402a8670** last = end();
    for (; it != last; ++it)
    {
        Entry_1402a8670* entry = *it;
        if (entry)
            delete entry;
    }
    return 1;
}
}   // namespace f4m_1402a8670

// @f4 0x1402a8750
namespace f4m_1402a8750 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

template <class T>
class SimpleArrayIterator
{
public:
    SimpleArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    SimpleArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const SimpleArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T>
class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline SimpleArrayIterator<T> begin() const
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = (T*)data;
        return SimpleArrayIterator<T>(pFirst);
    }

    __forceinline SimpleArrayIterator<T> end() const
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = (T*)data + size;
        return SimpleArrayIterator<T>(pLast);
    }
};

namespace BGSCharacterTint
{
class Entry
{
public:
    virtual ~Entry();

    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

namespace Template
{
class Entry
{
public:
    virtual ~Entry();

    unsigned char Name[0x8];
    void* pChargenConditions;
    unsigned int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
};

class Group
{
public:
    unsigned char Name[0x8];
    unsigned int uiID;
    unsigned int uiChargenIndex;
    SimpleArray<Entry*> Entries;
};
}
}

struct NoOpPreviousValueFunctor
{
};

struct TintScatterEntry;

bool FUN_1402a9310(void* apTable, TintScatterEntry* apEntries, unsigned int auiHash, BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arFunctor);
void FUN_1402aafc0(void* apTable);

struct TintEntryHashPolicy
{
    __forceinline unsigned int operator()(BGSCharacterTint::Entry* const& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)arKey, 0);
        return uiCRC;
    }
};

class TintPositionScatterTable
{
public:
    __forceinline void Insert(BGSCharacterTint::Entry* const& arKey, const unsigned int& arValue)
    {
        NoOpPreviousValueFunctor functor;
        unsigned int uiHash = TintEntryHashPolicy()(arKey);
        while (!FUN_1402a9310(this, pEntries, uiHash, arKey, arValue, functor))
            FUN_1402aafc0(this);
    }

    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    void* pEOL;
    unsigned __int64 uiPad18;
    TintScatterEntry* pEntries;
};

class TintPositionMap
{
public:
    unsigned __int64 uiPad00;
    TintPositionScatterTable kTable;
};

struct TintPositionFinder
{
    BGSCharacterTint::Entry*& rpEntry;
    TintPositionMap& rPositionInTemplateMap;
    unsigned int& ruiCursor;

    __forceinline BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (BGSCharacterTint::Template::Entry* pTemplateEntry : apGroup->Entries)
        {
            if (rpEntry->usIDLink == pTemplateEntry->usUniqueID)
            {
                rPositionInTemplateMap.kTable.Insert(rpEntry, ruiCursor);
                eResult = BSContainer::kStop;
            }
            ++ruiCursor;
        }
        return eResult;
    }
};

class TintGroupArray : public SimpleArray<BGSCharacterTint::Template::Group*>
{
public:
    BSContainer::ForEachResult FUN_1402a8750(const TintPositionFinder& arFunctor) const;
};

// BSTArray<BGSCharacterTint::Template::Group*>::ForEach over a BGSCharacterTint.cpp lambda
BSContainer::ForEachResult TintGroupArray::FUN_1402a8750(const TintPositionFinder& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSCharacterTint::Template::Group* pGroup : *this)
    {
        eResult = arFunctor(pGroup);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1402a8750

// @f4 0x1402a88e0
namespace f4m_1402a88e0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BGSCharacterTint {
enum EntrySlot {
    kEntrySlot_Invalid = -1
};
}

struct BGSLocalizedString {
    BSFixedString StringData;
};

struct TESCondition {
    void* pHead;
};

namespace BGSCharacterTint {
namespace Template {
struct Entry;
struct Group;
}
}

struct BGSCharacterTint::Template::Entry {
    void* pVftable;
    BGSLocalizedString Name;
    TESCondition ChargenConditions;
    BGSCharacterTint::EntrySlot eSlot;
    uint16_t usUniqueID;
    uint8_t cFlags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const_iterator it = begin();
        const_iterator itEnd = end();
        while (it != itEnd) {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++it;
        }
        return eResult;
    }
};

struct BGSCharacterTint::Template::Group {
    BGSLocalizedString Name;
    uint32_t ID;
    uint32_t ChargenIndex;
    BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> EntriesA;
};

struct FindEntryContext {
    BGSCharacterTint::EntrySlot* aeSlot;
    BGSCharacterTint::Template::Entry** pret;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const {
        if (pEntry->eSlot == *aeSlot) {
            *pret = pEntry;
        }
        return *pret == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct ForEachEntryLambda {
    const FindEntryContext* t;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const {
        return pGroup->EntriesA.ForEach(*t);
    }
};

// src: PC_PDB_2019 0x1402a88e0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>::ForEach<ForEachEntryLambda>(const ForEachEntryLambda& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace f4m_1402a88e0

// @f4 0x1402a89c0
namespace f4m_1402a89c0 {
struct Item;
struct Context;

uint32_t FUN_1402a6e00(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402a89c0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402a6e00(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a89c0

// @f4 0x1402a8a30
namespace f4m_1402a8a30 {
struct Item;
struct Context;

uint32_t FUN_1402a7120(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402a8a30(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402a7120(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a8a30

// @f4 0x1402a8aa0
namespace f4m_1402a8aa0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

namespace Tint {
struct Entry;
}

// Returns a new copy of a tint entry.  src: modding community (symbol map)
Tint::Entry* CloneCharacterTintEntry(Tint::Entry* entry);

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a8aa0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown1402a8aa0Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<Tint::Entry*> on the heap allocator.
class Unknown1402a8aa0Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(Tint::Entry* const& item)
    {
        Unknown1402a8aa0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Tint::Entry*));
        functor.vtable = DAT_142c496c8;
        Tint::Entry** slot = static_cast<Tint::Entry**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }
};

// Adds a copy of every visited entry to another array.
struct Unknown1402a8aa0Clone {
    Unknown1402a8aa0Result operator()(Tint::Entry* const& entry) const
    {
        Tint::Entry* copy = CloneCharacterTintEntry(entry);
        copies.Add(copy);
        return kContinue;
    }

    Unknown1402a8aa0Entries& copies;
};

// A position in the array.
class Unknown1402a8aa0Iterator {
public:
    explicit Unknown1402a8aa0Iterator(Tint::Entry** item) : item(item) {}
    Tint::Entry**& Get() { return item; }
    Tint::Entry*& operator*() const { return *item; }
    Unknown1402a8aa0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1402a8aa0Iterator& other) const { return item != other.item; }

    Tint::Entry** item;
};

// A BSTArray<BGSCharacterTint::Entry*> on the heap allocator.
class Unknown1402a8aa0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1402a8aa0Iterator begin()
    {
        Tint::Entry** first = nullptr;
        if (size) {
            first = static_cast<Tint::Entry**>(data);
        }
        return Unknown1402a8aa0Iterator(first);
    }
    Unknown1402a8aa0Iterator end()
    {
        Tint::Entry** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Tint::Entry**>(data) + size;
        }
        return Unknown1402a8aa0Iterator(last);
    }

    // Visits every entry until the functor stops.  src: PC_PDB_2019 0x1402a8aa0 (BSTArray::ForEach)
    Unknown1402a8aa0Result FUN_1402a8aa0(Unknown1402a8aa0Clone& functor);
};

Unknown1402a8aa0Result Unknown1402a8aa0Array::FUN_1402a8aa0(Unknown1402a8aa0Clone& functor)
{
    Unknown1402a8aa0Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1402a8aa0

// @f4 0x1402a8c50
namespace f4m_1402a8c50 {
struct Record;
struct RecordWriter;
struct RecordCollection
{
    Record** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

int FUN_1402a7320(RecordWriter* writer, Record* record);

int FUN_1402a8c50(const RecordCollection* collection, RecordWriter* writer)
{
    Record** end = 0;
    Record** begin = end;
    if (collection->count)
        begin = collection->entries;
    if (collection->count)
        end = collection->entries + collection->count;

    int result = 1;
    for (; begin != end; ++begin)
    {
        const int status = FUN_1402a7320(writer, *begin);
        result = status;
        if (status != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1402a8c50

// @f4 0x1402a8cc0
namespace f4m_1402a8cc0 {
struct Item;
struct Context;

uint32_t FUN_1402a6f50(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_1402a8cc0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_1402a6f50(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1402a8cc0

// @f4 0x1402a8d30
namespace f4m_1402a8d30 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Option;
        class Group;
    }
}

class OptionVisitor
{
public:
    BSContainer::ForEachResult FUN_1402a6f50(BGSCharacterTint::Template::Option* apOption) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    BSContainer::ForEachResult ForEachOption(const OptionVisitor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor.FUN_1402a6f50(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group
        {
        public:
            const char* pNameData;
            unsigned __int64 uiNamePad;
            BSTArray<Option*, BSTArrayHeapAllocator> OptionsA;
        };
    }
}

class GroupVisitor
{
public:
    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* apGroup) const { return apGroup->OptionsA.ForEachOption(rOptionFunctor); }

    const OptionVisitor& rOptionFunctor;
};

struct TintGroupArray : public BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult FUN_1402a8d30(const GroupVisitor& functor) const;
};

// src: PC_PDB_2019 0x1402a8d30
BSContainer::ForEachResult TintGroupArray::FUN_1402a8d30(const GroupVisitor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1402a8d30

// @f4 0x1402a8e00
namespace f4m_1402a8e00 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* ptr;

        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint32_t unk18;
            uint16_t usUniqueID;
        };

        class Group
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            BSTArray<Entry*, BSTArrayHeapAllocator> entries;
        };
    }
}

struct FindTintEntryInner
{
    const uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppResult;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Entry* pEntry) const
    {
        if (pEntry->usUniqueID == *pID)
            *ppResult = pEntry;
        return *ppResult == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

struct FindTintGroupFunctor
{
    const FindTintEntryInner* pInner;

    BSContainer::ForEachResult operator()(BGSCharacterTint::Template::Group* pGroup) const
    {
        return pGroup->entries.ForEach(*pInner);
    }
};

struct TintGroupArray : BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
{
    BSContainer::ForEachResult FUN_1402a8e00(const FindTintGroupFunctor& functor) const;
};

BSContainer::ForEachResult TintGroupArray::FUN_1402a8e00(const FindTintGroupFunctor& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const_iterator it = begin(), endIt = end(); it != endIt; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_1402a8e00

// @f4 0x1402a8f50
namespace f4m_1402a8f50 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void FUN_1402a8e00(void*, void*);

void FUN_1402a8f50(void* a, void* b)
{
    void* first = a;
    void* value = b;
    FUN_1402a8e00(first, &value);
}
}   // namespace f4m_1402a8f50

// @f4 0x1402a8fe0
namespace f4m_1402a8fe0 {
// addr: 0x1402a9010
// src: reasoned name

extern "C" void FUN_1402a88e0(void*, void*);

void FUN_1402a8fe0(void* a, void* b)
{
    void* first = a;
    void* value = b;
    FUN_1402a88e0(first, &value);
}
}   // namespace f4m_1402a8fe0
