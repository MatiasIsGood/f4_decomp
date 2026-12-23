// src/f4staging/f4blk_141260000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141268090
namespace f4m_141268090 {
struct SortItem { char pad[0x24]; uint8_t flags; };

struct SmallArrayU32 {
    uint32_t capacity;
    uint32_t pad;
    union { uint32_t* data; uint32_t local[4]; };
    uint32_t size;
    uint32_t GetSize() const { return size; }
    const uint32_t& operator[](uint32_t i) const { return (capacity & 0x80000000) ? local[i] : data[i]; }
};

struct SortFunctor {
    SortItem* pItem;
    int operator()(const uint32_t& a, const uint32_t& b) const { return (pItem->flags & 7) ? 1 : -1; }
};

__forceinline uint32_t SearchImpl(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFF;
    int iLow = 0;
    uint32_t uiSize = arArray.GetSize();
    if (uiSize == 0) return iLow;
    int iHigh = uiSize - 1;
    while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arArray[iMid], arValue);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xFFFFFFFF) return uiFound;
    return iLow;
}

// src: PC_PDB_2019 0x141268090
uint32_t FUN_141268090(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    return SearchImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141268090

// @f4 0x141268120
namespace f4m_141268120 {
// Visits every 32-byte entry of the array at +0x08 in order; stops and returns the visitor's result as soon as it is
// not 1 (continue), otherwise returns 1.

struct Entry20
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
};

struct EntryVisitor
{
	uint32_t FUN_141266fb0(Entry20* a_entry);
};

struct EntryOwner
{
	uint32_t FUN_141268120(EntryVisitor* a_visitor);

	uint64_t unk00;                   // 00
	BSTArrayHeapAllocator allocator;  // 08
	BSTArrayBase base;                // 18
};

uint32_t EntryOwner::FUN_141268120(EntryVisitor* a_visitor)
{
	Entry20* end = 0;
	Entry20* it = end;
	if (base.size) {
		it = static_cast<Entry20*>(allocator.data);
		end = it + base.size;
	}
	uint32_t result = 1;
	for (; it != end; ++it) {
		result = a_visitor->FUN_141266fb0(it);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_141268120

// @f4 0x141268190
namespace f4m_141268190 {
class Handler;

void FUN_140aa08d0(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int FUN_141268190(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        FUN_140aa08d0(handler, character);
    return 1;
}
}   // namespace f4m_141268190

// @f4 0x141268210
namespace f4m_141268210 {
class Handler;

void FUN_140aa08d0(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int FUN_141268210(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        FUN_140aa08d0(handler, character);
    return 1;
}
}   // namespace f4m_141268210

// @f4 0x141268290
namespace f4m_141268290 {
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t FUN_141267230(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t FUN_141268290(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->FUN_141267230(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_141268290

// @f4 0x141268430
namespace f4m_141268430 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141268430 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock141268430* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock141268430* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141268430 {
    explicit ReadLockGuard141268430(ReadWriteLock141268430* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard141268430() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock141268430* lock;
};

struct Collection141268430 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141268430 lock;  // 78

    void FUN_141268430(void* argument);
};
// Work on the items with `argument`.
void FUN_141268300(void* items, void* argument) throw();

// Run FUN_141268300 on the items under the read lock.
void Collection141268430::FUN_141268430(void* argument)
{
    ReadLockGuard141268430 guard(&lock);
    FUN_141268300(items, argument);
}
}   // namespace f4m_141268430

// @f4 0x1412685f0
namespace f4m_1412685f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, void* object, int mode);

typedef struct Node_1412685f0 {
    uint32_t handle;
    uint32_t unk04;
    Node_1412685f0* next;
} Node_1412685f0;

typedef struct HandleRef_1412685f0 {
    virtual void unk00();
    virtual void releaseRef();
    long refCount;
} HandleRef_1412685f0;

typedef struct Reference_1412685f0 {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x0c];
    HandleRef_1412685f0 handleRef;
    uint8_t unk30[0xb0];
    void* boundObject;
    uint8_t unke8[0x18];
    void* extraDataList;
} Reference_1412685f0;

typedef struct InventoryItem_1412685f0 {
    uint8_t unk00[0x10];
} InventoryItem_1412685f0;

typedef struct OwnerSlot_1412685f0 {
    void* owner;
} OwnerSlot_1412685f0;

typedef struct Target_1412685f0 {
    OwnerSlot_1412685f0* slot;
    uint8_t* updateFlag;
} Target_1412685f0;

void* FUN_14008cc40(void* extraDataList);
bool FUN_14000ab60(uint32_t* handle, void** output);
bool FUN_14008d110(Reference_1412685f0* reference);
void FUN_1401a5db0(InventoryItem_1412685f0* item, void* boundObject, void* extraDataList, uint32_t count);
void FUN_1403fb9f0(void* owner, InventoryItem_1412685f0* item);
void FUN_1401a5f50(InventoryItem_1412685f0* item);
void FUN_1400b4c40(void* list, void* callback, void* arg);

// src: PC_PDB_2019 0x1412685f0 (ExtraDataList::ForEachDroppedItem<lambda> from ContainerMenu.cpp; the lambda type cannot be named, so a free function with the list as first argument)
void ExtraDataList_ForEachDroppedItem_ContainerMenu(void* extraDataList, Target_1412685f0* target)
{
    struct RefHolder { Reference_1412685f0* p; } reference = { 0 };
    Node_1412685f0* node = (Node_1412685f0*)FUN_14008cc40(extraDataList);
    InventoryItem_1412685f0 item;

    while (node)
    {
        uint32_t handleValue = node->handle;
        if (!handleValue)
            break;

        uint32_t handleArg = handleValue;
        void* smartPtr = 0;
        FUN_14000ab60(&handleArg, &smartPtr);
        reference.p = (Reference_1412685f0*)smartPtr;

        if (reference.p)
        {
            if (FUN_14008d110(reference.p))
            {
                uint32_t flags = reference.p->flags;
                if (((uint8_t)(flags >> 11) & 1) == 0 && ((uint8_t)(flags >> 5) & 1) == 0)
                {
                    FUN_1401a5db0(&item, reference.p->boundObject, reference.p->extraDataList, 1);
                    FUN_1403fb9f0(target->slot->owner, &item);
                    target->updateFlag[0x43d] = 1;
                    FUN_1401a5f50(&item);
                }
            }

            node = node->next;
            HandleRef_1412685f0* handleRef = &reference.p->handleRef;
            long remaining = _InterlockedDecrement(&handleRef->refCount);
            if ((remaining & 0x3ff) == 0)
                handleRef->releaseRef();
        }
        else
        {
            Node_1412685f0* next = node->next;
            if (next)
            {
                (&node->next)[0] = (&next->next)[0];
                (&node->handle)[0] = (&next->handle)[0];
                (&next->next)[0] = 0;
                FUN_1400b4c40(next, 0, 0);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, next, 0);
            }
            else
            {
                (&node->handle)[0] = 0;
            }
        }
    }
}
}   // namespace f4m_1412685f0

// @f4 0x141268750
namespace f4m_141268750 {
struct VisitContext;

struct Entry
{
    uint64_t payload[4];
};

struct EntryArray
{
    Entry* entries;
    uint64_t allocationState;
    uint32_t count;

    Entry* GetIterator(uint32_t index, uint32_t available) const
    {
        Entry* iterator = 0;
        if (available)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct EntryOwner
{
    uint8_t ownerState[0x60];
    EntryArray array;
    bool stop;
};

uint32_t FUN_141267140(VisitContext* visitor, Entry* entry);

void FUN_141268750(EntryOwner* owner, VisitContext* visitor)
{
    const uint32_t count = owner->array.count;
    Entry* entry = owner->array.GetIterator(0, count);
    Entry* end = owner->array.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        if (owner->stop || !FUN_141267140(visitor, entry))
        {
            break;
        }
    }
}
}   // namespace f4m_141268750

// @f4 0x1412687c0
namespace f4m_1412687c0 {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int FUN_141266ec0(void* context, Entry32* entry);

void FUN_1412687c0(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (FUN_141266ec0(context, it) == 0)
            break;
    }
}
}   // namespace f4m_1412687c0

// @f4 0x141268830
namespace f4m_141268830 {
struct Owner;
struct Source;

struct CountVisitor
{
    Owner* owner;
    uint32_t* first;
    uint32_t* second;
    Source* source;
};

struct Collection
{
    void FUN_1412689e0(CountVisitor& visitor);
};

struct Registry
{
    Collection* FUN_1401a3650(Owner* owner);
};

extern Registry* DAT_1458d4980;

void FUN_141268830(Owner* owner, Source* source)
{
    Owner* self = owner;
    Collection* collection = DAT_1458d4980->FUN_1401a3650(owner);
    if (collection)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        CountVisitor visitor = { self, &first, &second, source };
        collection->FUN_1412689e0(visitor);
    }
}
}   // namespace f4m_141268830

// @f4 0x1412688a0
namespace f4m_1412688a0 {
struct BGSKeyword; // src: PDB 1.10.155
struct TBO_InstanceData; // src: PDB 1.10.155

struct BaseFormComponent // src: PDB 1.10.155
{
  virtual ~BaseFormComponent();
};

struct IKeywordFormBase // src: PDB 1.10.155
{
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *keyword, const TBO_InstanceData *instance);
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase // src: PDB 1.10.155
{
  BGSKeyword **pKeywordsA; // 0x10
  unsigned int uiNumKeywords; // 0x18
};

struct TESForm : BaseFormComponent // src: PDB 1.10.155
{
  void *sourceFiles; // 0x08
  unsigned int iFormFlags; // 0x10
  unsigned int iFormID; // 0x14
  unsigned short sInGameFormFlags; // 0x18
  unsigned char cFormType; // 0x1a
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data;
    }
    return p;
  }

  T *end() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data + size;
    }
    return p;
  }
};

struct BGSListForm : TESForm // src: PDB 1.10.155
{
  BSTArray<TESForm *, BSTArrayHeapAllocator> ArrayOfForms; // 0x20
  BSTArray<unsigned int, BSTArrayHeapAllocator> *pScriptAddedTempFormA; // 0x38
  unsigned int iScriptAddedFormCount; // 0x40
};

// The ContainerMenu::TransferItem filter lambda's captures.  src: PDB 1.10.155
struct TransferItemCheck {
  TESForm **pobj; // 0x00
  bool *canContain; // 0x08
  const TBO_InstanceData **pinst; // 0x10
};

BGSKeywordForm *FUN_1401414d0(TESForm *form); // BGSKeywordForm::GetFormAsKeywordForm // src: PDB 1.10.155

// src: PDB 1.10.155 (BGSListForm::ForEachInList<<lambda_d94bfea70e93c126f990a9aa31017893>>)
void FUN_1412688a0(BGSListForm *pListForm, TransferItemCheck *arFunc)
{
  for (auto it = pListForm->ArrayOfForms.begin(),
           itEnd = pListForm->ArrayOfForms.end();
       it != itEnd; ++it) {
    TESForm *pForm = *it;
    if (pForm->cFormType != 4) {
      *arFunc->canContain = (*arFunc->pobj == pForm);
    } else {
      if (FUN_1401414d0(*arFunc->pobj) != nullptr) {
        BGSKeywordForm *pKeywordForm = FUN_1401414d0(*arFunc->pobj);
        *arFunc->canContain = pKeywordForm->HasKeyword((const BGSKeyword *)pForm, *arFunc->pinst);
      }
    }
    if (*arFunc->canContain) {
      break;
    }
  }
}
}   // namespace f4m_1412688a0

// @f4 0x1412689e0
namespace f4m_1412689e0 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult_140b01300 { kStop_140b01300 = 0, kContinue_140b01300 = 1 };

struct Stack_140b01300 {
	char pad00[0x10];
	Stack_140b01300* spNextStack; // +0x10
};

struct SmallArrayUInt16_140b01300 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry_140b01300 {
	char pad00[8];
	SmallArrayUInt16_140b01300 usStackIndexA;
};

struct ItemFunctor_140b01300;
extern "C" ForEachResult_140b01300 FUN_141267460(const ItemFunctor_140b01300* apThis, Stack_140b01300& arStack, uint32_t auiStackID);

struct ItemFunctor_140b01300 {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda_140b01300 {
	const Entry_140b01300& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor_140b01300& functor;
};

struct BGSInventoryItem_140b01300 {
	void* pObject;
	Stack_140b01300* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult_140b01300 FUN_1412689e0(const BGSInventoryItem_140b01300* apItem, const Lambda_140b01300& arFunctor)
{
	ForEachResult_140b01300 result = kContinue_140b01300;
	Stack_140b01300* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult_140b01300 res = kContinue_140b01300;
		const SmallArrayUInt16_140b01300& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = FUN_141267460(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue_140b01300 && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop_140b01300;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue_140b01300);
	return result;
}
}   // namespace f4m_1412689e0

// @f4 0x141268a90
namespace f4m_141268a90 {
struct Node_141268a90
{
    char pad00[0x10];
    Node_141268a90* next;       // 0x10
    char pad18[0x20 - 0x18];
    uint32_t value;             // 0x20
};

struct Source_141268a90 { void* first; };

struct Target_141268a90
{
    char pad00[0x18];
    Source_141268a90** source;  // 0x18
    uint32_t index;             // 0x20

    Source_141268a90* GetSource() const { return *source; }
};

bool FUN_1409cb2f0(void* p);
void FUN_141267ed0(Target_141268a90* t, uint32_t a, void* b, uint32_t c);

class List_141268a90
{
public:
    char pad00[8];
    Node_141268a90* head;       // 0x08

    int FUN_141268a90(Target_141268a90* t);
};

int List_141268a90::FUN_141268a90(Target_141268a90* t)
{
    bool done = false;
    Node_141268a90* n = head;
    while (!done)
    {
        if (!n)
        {
            done = true;
        }
        else
        {
            if (FUN_1409cb2f0(t->GetSource()))
                FUN_141267ed0(t, n->value, t->GetSource(), t->index);
            ++t->index;
            n = n->next;
        }
    }
    return 1;
}
}   // namespace f4m_141268a90

// @f4 0x141268af0
namespace f4m_141268af0 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_141268af0 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_141268af0(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_141268af0::FUN_141268af0(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_141268af0

// @f4 0x141268b50
namespace f4m_141268b50 {
struct Listener;

struct ListenerArray
{
    void* policy;
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;

    bool FUN_141268b50(Listener* const& listener) const;
};

bool ListenerArray::FUN_141268b50(Listener* const& listener) const
{
    const uint32_t count = elements.size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<Listener* const*>(storage.data)[index] == listener)
                found = index;
            ++index;
        } while (index < count);
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_141268b50

// @f4 0x141268bb0
namespace f4m_141268bb0 {
struct Manager141268bb0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source141268bb0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager141268bb0* DAT_145a65b08;
extern Source141268bb0* DAT_1458cec18;
extern char DAT_145a65b50[];
Manager141268bb0* FUN_140a9b970(void* storage, void* source);
void FUN_141269d20(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_141268bb0(void* item)
{
    Manager141268bb0* manager = DAT_145a65b08;
    if (manager == NULL)
    {
        manager = FUN_140a9b970(DAT_145a65b50, DAT_1458cec18->data);
        DAT_145a65b08 = manager;
    }
    FUN_141269d20(manager->items, item);
}
}   // namespace f4m_141268bb0

// @f4 0x141268c00
namespace f4m_141268c00 {
struct SortKey_141268c00
{
    uint8_t pad[0x24];
    uint8_t flags;
};

struct SortedArray_141268c00
{
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    int32_t size;
};

void FUN_141269c30(SortedArray_141268c00* self, int index, void* value);

int FUN_141268c00(SortedArray_141268c00* self, void* value, SortKey_141268c00** key)
{
    uint32_t found = 0xffffffff;
    if (self->size == 0)
        found = 0;
    else
    {
        int lo = 0;
        int hi = self->size - 1;
        while (lo <= hi)
        {
            if (found != 0xffffffff)
                break;
            int mid = ((hi - lo) >> 1) + lo;
            int cmp = ((*key)->flags & 7) ? 1 : -1;
            if (cmp > 0)
                lo = mid + 1;
            else if (cmp < 0)
                hi = mid - 1;
            else
                found = mid;
        }
        if (found == 0xffffffff)
            found = lo;
    }
    if (found != 0xffffffff)
        FUN_141269c30(self, found, value);
    return (int)found;
}
}   // namespace f4m_141268c00

// @f4 0x141268c90
namespace f4m_141268c90 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f19b0(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_141268c90(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f19b0(memory, first, second) : 0));
}
}   // namespace f4m_141268c90

// @f4 0x141268d50
namespace f4m_141268d50 {
void FUN_141b10d00(void* apThis);

void** FUN_141268d50(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141268d50

// @f4 0x141268d80
namespace f4m_141268d80 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141268d80: construct the array allocator and base, then return it.
void* FUN_141268d80(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141268d80

// @f4 0x141268da0
namespace f4m_141268da0 {
void FUN_141b10d00(void* apThis);

void** FUN_141268da0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_141268da0

// @f4 0x141268e20
namespace f4m_141268e20 {
extern unsigned char DAT_143805c60[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_141269b10();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void*);

void* FUN_141268e20(void* object, void* object2)
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143805c60, FUN_141269b10, object2);
    return object;
}
}   // namespace f4m_141268e20

// @f4 0x141268e80
namespace f4m_141268e80 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
	unsigned int u20;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_141268e80(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141268e80

// @f4 0x141268fd0
namespace f4m_141268fd0 {
void FUN_141269a60(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_141268fd0(void* apArg1)
{
    FUN_141269a60(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace f4m_141268fd0

// @f4 0x141268ff0
namespace f4m_141268ff0 {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141268ff0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NsContainerMenu_BatteryCollector_DataArray::FUN_141268ff0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141268ff0
