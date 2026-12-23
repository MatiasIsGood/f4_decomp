// src/f4staging/f4blk_140120000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"

// @f4 0x140120010
namespace f4m_140120010 {
int32_t FUN_140120010(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140120010

// @f4 0x140120060
namespace f4m_140120060 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFile*, TESFile*>: tells whether two items are the same.
struct TESFileEqualFunctor {
    bool operator()(const TESFile* a, const TESFile* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140120060(TESFilePtrArray& array, TESFile*& key, uint32_t start, TESFileEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESFile**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140120060

// @f4 0x1401200b0
namespace f4m_1401200b0 {
struct PointerTable
{
    void* allocator;
    const void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t FUN_1401200b0(const PointerTable* table, const void* const& key)
{
    const uint32_t count = table->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
        {
            break;
        }
        if (table->entries[index] == key)
        {
            found = index;
        }
    }
    return found;
}
}   // namespace f4m_1401200b0

// @f4 0x140120100
namespace f4m_140120100 {
int32_t FUN_140120100(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140120100

// @f4 0x140120150
namespace f4m_140120150 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140120150(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140120150

// @f4 0x1401201a0
namespace f4m_1401201a0 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1401201a0(TESFormPtrArray& array, TESForm*& key, uint32_t start, TESFormEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESForm**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401201a0

// @f4 0x1401201f0
namespace f4m_1401201f0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1401201f0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401201f0

// @f4 0x140120240
namespace f4m_140120240 {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140120240(TESFormPtrArray& array, TESForm*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140120240

// @f4 0x140120290
namespace f4m_140120290 {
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

    uint32_t FUN_140120290();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140120290()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140120290

// @f4 0x1401202f0
namespace f4m_1401202f0 {
class Item;
class ItemProcessor;

extern "C" void FUN_14010e850(ItemProcessor* processor, Item* item);

extern ItemProcessor* DAT_1458cf080;

class ItemList
{
public:
    uint32_t FUN_1401202f0();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::FUN_1401202f0()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        FUN_14010e850(DAT_1458cf080, *begin);
    }
    return 1;
}
}   // namespace f4m_1401202f0

// @f4 0x140120350
namespace f4m_140120350 {
// Each element is tested against two values carried by the caller's context.
int FUN_140120bb0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140120350(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140120bb0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140120350

// @f4 0x1401203d0
namespace f4m_1401203d0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_14011e550(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_1401203d0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_14011e550(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401203d0

// @f4 0x140120440
namespace f4m_140120440 {
class TESFile {
public:
    uint32_t fileState[0x32c / sizeof(uint32_t)];
    uint32_t recordCount;
};

enum class FileOpenMode : uint32_t { Read = 0 };

bool FUN_14012e470(TESFile* file, FileOpenMode mode, bool temporary);
extern uint32_t DAT_1458d3058;

namespace BSContainer {
enum ForEachResult { kContinue = 1 };
}

struct PluginFileArray : BSTArrayHeapAllocator, BSTArrayBase {
    class ConstIterator {
    public:
        explicit ConstIterator(TESFile* const* item) : current(item) {}
        TESFile* const& operator*() const { return *current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        void operator++() { ++current; }

    private:
        TESFile* const* current;
    };

    ConstIterator begin() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data));
    }

    ConstIterator end() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data) + size);
    }
};

BSContainer::ForEachResult FUN_140120440(const PluginFileArray& plugins)
{
    for (TESFile* const& entry : plugins) {
        TESFile* file = entry;
        if (FUN_14012e470(file, FileOpenMode::Read, false))
            DAT_1458d3058 += file->recordCount;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140120440

// @f4 0x1401204b0
namespace f4m_1401204b0 {
// A file record; only the filename field at offset 0x70 is used here.
// src: PDB 1.10.155
struct TESFile
{
    char pad0[0x70];
    char m_Filename[8];
};

// src: PDB 1.10.155
extern "C" bool FUN_140130540(TESFile* file);
// src: PDB 1.10.155
extern "C" bool FUN_1401304d0(TESFile* file);
// src: PDB 1.10.155
extern "C" bool FUN_14292bbe0(const void* filename);

// The array of files being walked. src: PDB 1.10.155
struct FileArray
{
    TESFile** pBuffer;
    char pad0[8];
    uint32_t iSize;
};

// The functor's captured flag. src: PDB 1.10.155
struct CheckModsFunctor
{
    bool* bmodded;
};

// BSTArray<TESFile*, BSTArrayHeapAllocator>::ForEach for the
// CheckModsLoaded lambda. src: PDB 1.10.155
int FUN_1401204b0(FileArray* self, CheckModsFunctor* functor)
{
    TESFile** pBuffer;
    TESFile** end;
    if (self->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = self->pBuffer;
    if (self->iSize == 0)
        end = nullptr;
    else
        end = self->pBuffer + self->iSize;
    if (pBuffer != end)
    {
        int result;
        do
        {
            TESFile* file = *pBuffer;
            if (file != nullptr && FUN_140130540(file) && FUN_1401304d0(file)
                && !FUN_14292bbe0(&file->m_Filename))
            {
                *functor->bmodded = true;
            }
            result = (*functor->bmodded == false);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return 1;
}
}   // namespace f4m_1401204b0

// @f4 0x140120570
namespace f4m_140120570 {
class Item;

extern "C" void FUN_140133420(Item* item);
extern "C" void FUN_140130530(Item* item);

class ItemContainer
{
public:
    uint32_t FUN_140120570();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemContainer::FUN_140120570()
{
    Item** current = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Item* item = *current;
        if (item != 0)
        {
            FUN_140133420(item);
            FUN_140130530(item);
        }
    }
    return 1;
}
}   // namespace f4m_140120570

// @f4 0x140120680
namespace f4m_140120680 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
    bool operator!=(const BSPointerHandle& akOther) const { return this->m_uiHandle != akOther.m_uiHandle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The handle that stands for no reference.
extern const ObjectRefHandle DAT_1438cce04;

class TESBoundObject;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    char unk00[0xE0];
    TESBoundObject* pBaseObject;
};

class ExtraDataList {
public:
    ObjectRefHandle GetOriginalReference() const;
};

// The items of one kind in an inventory: the object and a chain of stacks.
class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

// Looks for the inventory item that came from a given reference.
class BarterFindFunctor {
public:
    // The first original reference recorded on the item's stacks; it is also kept in the functor.
    ObjectRefHandle FindOriginal(const BGSInventoryItem& arItem)
    {
        BGSInventoryItem::Stack* pStack = arItem.pStackData;
        do {
            if (!pStack) {
                break;
            }
            m_hOriginal = pStack->pExtra->GetOriginalReference();
            pStack = pStack->pNextStack;
        } while (m_hOriginal == DAT_1438cce04);
        return m_hOriginal;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        m_bFound = arItem.pObject == m_pRef->pBaseObject && FindOriginal(arItem) == m_pRef->GetHandle();
        return m_bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESObjectREFR* m_pRef;
    bool m_bFound;
    ObjectRefHandle m_hOriginal;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }

    // src: PC_PDB_2019 0x140120680
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const T* pIter = begin();
        const T* pEnd = end();
        while (pIter != pEnd) {
            eResult = functor(*pIter);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++pIter;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>(BarterFindFunctor&) const;
}   // namespace f4m_140120680

// @f4 0x140120750
namespace f4m_140120750 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140120750 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140120750* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140120750* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140120750 {
    explicit ReadLockGuard140120750(ReadWriteLock140120750* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140120750() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140120750* lock;
};

struct Collection140120750 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140120750 lock;  // 78

    void FUN_140120750(void* argument);
};
// Work on the items with `argument`.
void FUN_140120680(void* items, void* argument) throw();

// Run FUN_140120680 on the items under the read lock.
void Collection140120750::FUN_140120750(void* argument)
{
    ReadLockGuard140120750 guard(&lock);
    FUN_140120680(items, argument);
}
}   // namespace f4m_140120750

// @f4 0x1401207a0
namespace f4m_1401207a0 {
struct Form
{
    uint8_t formHeader[0x44];
    uint8_t type;
};

struct FormMatrix
{
    Form*** rows;
    void* storage;
    uint32_t count;
};

Form** FUN_1401d2d00(FormMatrix* matrix, uint32_t row, uint32_t column);
void FUN_1403b8210(Form* form);

uint32_t FUN_1401207a0(FormMatrix* matrix, void* context, Form* selected)
{
    for (uint32_t row = 0; row < matrix->count; ++row)
    {
        for (uint32_t column = 0; column < matrix->count; ++column)
        {
            Form* form = *FUN_1401d2d00(matrix, row, column);
            if (form && form->type == 8)
            {
                if (!selected)
                {
                    FUN_1403b8210(form);
                }
                else if (selected == form)
                {
                    selected = 0;
                    FUN_1403b8210(form);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1401207a0

// @f4 0x140120830
namespace f4m_140120830 {
// FUN_140120830: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// FUN_1403b8330. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
void FUN_1403b8330(Occupant* occupant);

uint32_t FUN_140120830(Grid* grid, void* context, Occupant* start)
{
    for (uint32_t column = 0; column < grid->dimension; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                FUN_1403b8330(occupant);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140120830

// @f4 0x1401208c0
namespace f4m_1401208c0 {
extern uint64_t DAT_145aa4288;
uint64_t FUN_1401d2d00(uint64_t, uint32_t, uint32_t);
void FUN_1403b1af0(uint64_t, uint64_t);
void FUN_1403b99d0(uint64_t, uint8_t);

uint64_t FUN_1401208c0(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)FUN_1401d2d00((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            FUN_1403b1af0((uint64_t)(value1),(uint64_t)(*(uint64_t *)(DAT_145aa4288 + 0x20)));
            FUN_1403b99d0((uint64_t)(value1),(uint8_t)(1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_1401208c0

// @f4 0x140120980
namespace f4m_140120980 {
uint64_t FUN_1401d2d00(uint64_t, uint32_t, uint32_t);
void FUN_1403bfe60(uint64_t, uint8_t, uint64_t);
void FUN_1403b8ee0(uint64_t);
void FUN_1403b8fb0(uint64_t);
void FUN_1403b3110(uint64_t);

uint64_t FUN_140120980(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)FUN_1401d2d00((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            FUN_1403bfe60((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            FUN_1403b8ee0((uint64_t)(value1));
            FUN_1403b8fb0((uint64_t)(value1));
            FUN_1403b3110((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140120980

// @f4 0x140120a40
namespace f4m_140120a40 {
uint64_t FUN_1401d2d00(uint64_t, uint32_t, uint32_t);
void FUN_1403bfe60(uint64_t, uint8_t, uint64_t);
void FUN_1403b8ee0(uint64_t);
void FUN_1403b8fb0(uint64_t);
void FUN_1403b3110(uint64_t);

uint64_t FUN_140120a40(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)FUN_1401d2d00((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            FUN_1403bfe60((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            FUN_1403b8ee0((uint64_t)(value1));
            FUN_1403b8fb0((uint64_t)(value1));
            FUN_1403b3110((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140120a40

// @f4 0x140120b00
namespace f4m_140120b00 {
struct RecordTable_140120b00 {
    uint8_t* payload;    
    uint32_t length;     
    uint32_t unk0c;      
};

struct TableEntry_140120b00 {
    uint64_t unk00;      
    uint64_t unk08;      
};

int FUN_14011e700(void* context, TableEntry_140120b00* entry);

int FUN_140120b00(RecordTable_140120b00* table, void* context)
{
    uint32_t index = 0;
    uint32_t count = 0;
    TableEntry_140120b00* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140120b00*)(payload + offset);
                    count &= 0xfffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    int result = 1;
    do
    {
        if (index >= count)
            break;
        result = FUN_14011e700(context, &entries[index]);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140120b00

// @f4 0x140120bb0
namespace f4m_140120bb0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140120bb0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140120bb0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140120bb0

// @f4 0x140120c80
namespace f4m_140120c80 {
struct TESFile;

// src: RTTI (class name)
class TESDataHandler
{
public:
	uint8_t ConstructObjectList(TESFile* file, bool flag);
};

struct LoadContext_140120c80
{
	TESDataHandler* handler;
	bool* flag;
};

bool FUN_140130540(TESFile* file);

class FileOwner_140120c80
{
public:
	char pad[0xfa8];
	TESFile* activeFile;                     // 0xfa8
	BSSimpleList<TESFile*> files;            // 0xfb0

	int FUN_140120c80(LoadContext_140120c80* context);
};

int FileOwner_140120c80::FUN_140120c80(LoadContext_140120c80* context)
{
	BSSimpleList<TESFile*>* node = &files;
	while (node && (node->m_pkNext || node->m_item)) {
		TESFile* file = node->m_item;
		node = node->m_pkNext;
		if (FUN_140130540(file) && file != activeFile) {
			context->handler->ConstructObjectList(file, *context->flag);
			*context->flag = false;
		}
	}
	if (activeFile) {
		context->handler->ConstructObjectList(activeFile, *context->flag);
		*context->flag = false;
	}
	return 1;
}
}   // namespace f4m_140120c80

// @f4 0x140120e30
namespace f4m_140120e30 {
struct Object;

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    Object** begin() const { return empty() ? 0 : static_cast<Object**>(allocator.data); }
    Object** end() const { return empty() ? 0 : static_cast<Object**>(allocator.data) + base.size; }
};

struct Manager;
extern ObjectArray* DAT_1458e2e78;
extern Manager* DAT_1458cf080;
void FUN_14010e850(Manager* manager, Object* object);

void FUN_140120e30()
{
    if (DAT_1458e2e78) {
        Object** begin = DAT_1458e2e78->begin();
        Object** end = DAT_1458e2e78->end();
        for (Object** entry = begin; entry != end; ++entry) {
            FUN_14010e850(DAT_1458cf080, *entry);
        }
    }
}
}   // namespace f4m_140120e30

// @f4 0x140120ea0
namespace f4m_140120ea0 {
struct ListedObject;

// Link of a singly linked object list.
struct ObjectNode
{
    uint8_t headerData[0x10];
    ObjectNode* next;       // 0x10
    ListedObject* object;   // 0x18
};

// Object list: its first link at 0x08.
struct ObjectList
{
    void* vtable;
    ObjectNode* head;  // 0x08

    int FUN_140120ea0(struct HandleResult* result);
};

// Receives the handle found for an object.
struct HandleResult
{
    uint8_t headerData[0xc];
    uint32_t handle;  // 0x0c
};

extern uint32_t DAT_1438cce04;

const uint32_t* FUN_14008acc0(ListedObject* object, uint32_t* handle);

// Stores the first valid handle among the objects; returns 1 when none was found.
int ObjectList::FUN_140120ea0(HandleResult* result)
{
    int keepLooking = 1;
    for (ObjectNode* node = head; keepLooking == 1 && node; node = node->next)
    {
        uint32_t handle;
        result->handle = *FUN_14008acc0(node->object, &handle);
        keepLooking = result->handle == DAT_1438cce04;
    }
    return keepLooking;
}
}   // namespace f4m_140120ea0

// @f4 0x140120ef0
namespace f4m_140120ef0 {
struct Object {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

int FUN_140120440(void* object, void* value);

int FUN_140120ef0(Object* object, void* value)
{
    int result = FUN_140120440(object, value);
    if (result == 1)
        result = FUN_140120440(&object->unknown018, value);
    return result;
}
}   // namespace f4m_140120ef0

// @f4 0x140120f30
namespace f4m_140120f30 {
struct Obj { uint8_t unknown0[0x18]; void* f18; };
int FUN_1401204b0(void* a, void* b);
// Queries the object, and on a positive result queries its sub-slot.
void FUN_140120f30(Obj* a, void* b)
{
    if (FUN_1401204b0(a, b) == 1)
        FUN_1401204b0(&a->f18, b);
}
}   // namespace f4m_140120f30

// @f4 0x140120f70
namespace f4m_140120f70 {
class Object;
class ObjectHolder;

void FUN_140133420(Object* object);
void FUN_140130530(Object* object);
bool FUN_140121860(ObjectHolder* holder, Object* context);

// An engine dynamic array holding object pointers.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Object** begin();
    Object** end();
};

inline Object** ObjectPointerArray::begin() { if (!size) return 0; return static_cast<Object**>(data); }
inline Object** ObjectPointerArray::end() { if (!size) return 0; return static_cast<Object**>(data) + size; }

// Holds the arrays of live and pending objects.
class ObjectHolder {
public:
    ObjectPointerArray active;   // 0x00
    ObjectPointerArray pending;  // 0x18

    bool FUN_140120f70(Object* context);
};

// Retires every live object, then the pending ones.
bool ObjectHolder::FUN_140120f70(Object* context)
{
    Object** first = active.begin();
    Object** last = active.end();
    for (Object** it = first; it != last; ++it) {
        Object* object = *it;
        if (object) {
            FUN_140133420(object);
            FUN_140130530(object);
        }
    }
    return FUN_140121860(this, context);
}
}   // namespace f4m_140120f70
