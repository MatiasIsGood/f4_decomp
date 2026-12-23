// src/f4staging/f4blk_140e20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x140e25010
namespace f4m_140e25010 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e25010(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e25010

// @f4 0x140e250a0
namespace f4m_140e250a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e250a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e250a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e250a0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140e250a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140e250a0(void* context, Entry140e250a0** item)
{
    EntryManager140e250a0* manager = DAT_1458cd0a0;
    Entry140e250a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e250a0

// @f4 0x140e250f0
namespace f4m_140e250f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e250f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140e250f0

// @f4 0x140e25150
namespace f4m_140e25150 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140e25150(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140e25150

// @f4 0x140e25170
namespace f4m_140e25170 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_140e25170(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140e25170

// @f4 0x140e251a0
namespace f4m_140e251a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140e251a0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140e251a0

// @f4 0x140e251c0
namespace f4m_140e251c0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* apManager, void* apArg);

bool FUN_140e251c0(void* apArg)
{
	FUN_140109b50(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140e251c0

// @f4 0x140e25210
namespace f4m_140e25210 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e25210(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e25210

// @f4 0x140e25260
namespace f4m_140e25260 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e25260(ManagedObject* const& object)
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
}   // namespace f4m_140e25260

// @f4 0x140e252e0
namespace f4m_140e252e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e252e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e252e0

// @f4 0x140e25300
namespace f4m_140e25300 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e25300(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e25300

// @f4 0x140e25350
namespace f4m_140e25350 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e25350(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e25350

// @f4 0x140e25390
namespace f4m_140e25390 {
void FUN_1400115b0(void* apArg1);

int FUN_140e25390(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e25390

// @f4 0x140e253f0
namespace f4m_140e253f0 {
struct Form_140e253f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e253f0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e253f0** form);

struct Functor_140e253f0
{
    const uint8_t* formType;
    Collector_140e253f0** collector;

    uint32_t operator()(Form_140e253f0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e253f0(Functor_140e253f0* self, Form_140e253f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e253f0

// @f4 0x140e254d0
namespace f4m_140e254d0 {
// FUN_140e254d0: hands each item of an array whose object has the filter's type to FUN_140e24b80 with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t FUN_140e24b80(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? FUN_140e24b80(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t FUN_140e254d0(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::FUN_140e254d0(TypeFilter& filter)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e254d0

// @f4 0x140e25570
namespace f4m_140e25570 {
// Holds the spin lock (if any) for its scope.
struct BSAutoLock_140e25570
{
    explicit BSAutoLock_140e25570(BSSpinLock* lock) throw() : lock(lock)
    {
        if (lock)
            lock->Lock();
    }
    ~BSAutoLock_140e25570() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Target_140e25570
{
    char pad00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Entry_140e25570
{
    Target_140e25570* target;       // 0x00
    char pad08[0x20];
};

struct EntryArray_140e25570
{
    Entry_140e25570* begin() { return size == 0 ? 0 : data; }
    Entry_140e25570* end() { return size == 0 ? 0 : data + size; }

    Entry_140e25570* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10
};

struct Visitor_140e25570;

int FUN_140e24b80(Visitor_140e25570* visitor, Entry_140e25570* entry) throw();

struct Owner_140e25570
{
    BSSpinLock* FUN_140e7ace0() throw();
    EntryArray_140e25570* FUN_140e7ad00() throw();

    int FUN_140e25570(uint8_t type, Visitor_140e25570** visitor);
};

// Under the owner's lock, visits every entry whose target has this type until the visitor stops (result other than 1).
int Owner_140e25570::FUN_140e25570(uint8_t type, Visitor_140e25570** visitor)
{
    BSAutoLock_140e25570 guard(FUN_140e7ace0());
    EntryArray_140e25570* entries = FUN_140e7ad00();
    if (entries)
    {
        int result = 1;
        Entry_140e25570* it = entries->begin();
        Entry_140e25570* last = entries->end();
        for (; it != last; ++it)
        {
            result = it->target->type == type ? FUN_140e24b80(*visitor, it) : 1;
            if (result != 1)
                break;
        }
        return result;
    }
    return 1;
}
}   // namespace f4m_140e25570

// @f4 0x140e25660
namespace f4m_140e25660 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_140e25570(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_140e25660(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_140e25570(process, 0x2b, &slot);
}
}   // namespace f4m_140e25660

// @f4 0x140e25680
namespace f4m_140e25680 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetHealthPerc  // src: modding community (Buffout 4 PDB)
    float FUN_14008b320();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};


// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_81e8e7cbea1be36707c52aa4d7e3cc8a_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_140e25680(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_81e8e7cbea1be36707c52aa4d7e3cc8a_: finds the highest health of the stacks (its type has no name in C++).
struct BestHealth81e8e7cb {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        float health = stack.extra->FUN_14008b320();
        if (!(health >= 0.0f)) {
            health = 1.0f;
        }
        best = health > best ? health : best;
        return BSContainer::kContinue;
    }

    float& best;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_140e25680<BestHealth81e8e7cb>(BestHealth81e8e7cb& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140e25680

// @f4 0x140e256f0
namespace f4m_140e256f0 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    __forceinline uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

inline void* operator new(size_t, void* where) { return where; }

struct HandlePair {
    uint64_t first;
    uint64_t second;
};

struct HandlePairList {
    uint32_t FUN_140e256f0(const HandlePair* pair);

    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// Appends a copy of pair; returns its index.
uint32_t HandlePairList::FUN_140e256f0(const HandlePair* pair) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(HandlePair));
    if (index != 0xffffffff) {
        new (&static_cast<HandlePair*>(allocator.GetData())[index]) HandlePair(*pair);
    }
    return index;
}
}   // namespace f4m_140e256f0

// @f4 0x140e25770
namespace f4m_140e25770 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t FUN_140e25770();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_140e25770()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace f4m_140e25770

// @f4 0x140e257e0
namespace f4m_140e257e0 {
void** FUN_140e257e0(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace f4m_140e257e0

// @f4 0x140e25800
namespace f4m_140e25800 {
uint32_t *FUN_140e25800(uint32_t *destination, const uint32_t *source) {
  destination[0] = source[0];
  destination[1] = source[1];
  destination[2] = source[2];
  return destination;
}
}   // namespace f4m_140e25800

// @f4 0x140e25820
namespace f4m_140e25820 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* FUN_140e25820(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace f4m_140e25820

// @f4 0x140e25880
namespace f4m_140e25880 {
// src: reasoned - sums the first three scalar float components in order.
float SumThreeFloatComponents(const float* values)
{
    __m128 sum = _mm_load_ss(values);
    sum = _mm_add_ss(sum, _mm_load_ss(values + 1));
    sum = _mm_add_ss(sum, _mm_load_ss(values + 2));
    return _mm_cvtss_f32(sum);
}
}   // namespace f4m_140e25880

// @f4 0x140e258d0
namespace f4m_140e258d0 {
// addr: 0x140e258d0
// src: public symbol name, PC_PDB_2019 0x140e258d0 Modifiers::SaveGame

class BGSSaveGameBuffer_140e258d0
{
public:
    virtual ~BGSSaveGameBuffer_140e258d0();

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = iBufferPosition + auiSize;
        if (uiNewPosition > iBufferSize)
            FUN_140d0a110(uiNewPosition);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        switch (auiSize)
        {
        case 1:
            Put(*static_cast<const unsigned char*>(apData), auiSize);
            break;
        case 2:
            Put(*static_cast<const unsigned short*>(apData), auiSize);
            break;
        case 4:
            Put(*static_cast<const unsigned int*>(apData), auiSize);
            break;
        default:
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
            break;
        }
    }

    void SaveData(const float* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*apData, auiSize);
        else
            FUN_140d09d10(apData, auiSize, auiType, auiMeta);
    }

    void FUN_140d09d10(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void FUN_140d0a110(unsigned int auiNewSize);   // ExpandBuffer

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class Modifiers_140e258d0
{
public:
    void FUN_140e258d0(BGSSaveGameBuffer_140e258d0* apSaveGameBuffer);

    float fModifiers[3];
};

// Writes the modifier count followed by each modifier value.
void Modifiers_140e258d0::FUN_140e258d0(BGSSaveGameBuffer_140e258d0* apSaveGameBuffer)
{
    unsigned int icount = 3;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 1, 0);
    for (unsigned int i = 0; i < 3; ++i)
        apSaveGameBuffer->SaveData(&fModifiers[i], sizeof(float), 1, 0);
}
}   // namespace f4m_140e258d0

// @f4 0x140e25980
namespace f4m_140e25980 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The three actor value modifiers.  src: PC_PDB_2019 Modifiers
class Modifiers {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    float fModifiers[3];
};

// Reads the saved modifiers; any the save does not hold are cleared.  src: PC_PDB_2019 0x140e25980
void Modifiers::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t icount = 0;
    apLoadGameBuffer->LoadDataEndian(&icount, sizeof(icount), sizeof(icount));
    for (uint32_t i = 0; i < 3; ++i) {
        if (i < icount) {
            apLoadGameBuffer->LoadDataEndian(&fModifiers[i], sizeof(fModifiers[i]), sizeof(fModifiers[i]));
        } else {
            fModifiers[i] = 0.0f;
        }
    }
}
}   // namespace f4m_140e25980

// @f4 0x140e25a10
namespace f4m_140e25a10 {
struct Self140e25a10 {
    void* f00;
    int f08;
};

// src: reasoned — clears a pointer and an int field
void FUN_140e25a10(Self140e25a10* self)
{
    self->f00 = 0;
    self->f08 = 0;
}
}   // namespace f4m_140e25a10

// @f4 0x140e25a20
namespace f4m_140e25a20 {
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

struct Modifiers {
    float permanent;
    float temporary;
    float damage;
};

template <class Value>
struct ActorValueEntry {
    uint32_t formID;
    Value value;
};

class ActorValueStorage {
public:
    ActorValueStorage();

private:
    BSTArray<ActorValueEntry<float> > baseValues;
    BSTArray<ActorValueEntry<Modifiers> > modifiers;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140e25a20
ActorValueStorage::ActorValueStorage() : lock(BSReadWriteLock()) {}
}   // namespace f4m_140e25a20

// @f4 0x140e25a70
namespace f4m_140e25a70 {
extern void FUN_140e266b0(void);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_140e25a70(int64_t *argument1)
{
  FUN_140e266b0();
  if (argument1[3] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 5));
  FUN_141b11250((uint64_t)(argument1 + 3));
  if (*argument1 != 0) {
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140e25a70

// @f4 0x140e25af0
namespace f4m_140e25af0 {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x14];
    uint32_t unk28;
};

extern "C" bool FUN_140e25af0(TargetStruct* self)
{
    if (self->unk10 == 0)
    {
        if (self->unk28 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140e25af0

// @f4 0x140e25b10
namespace f4m_140e25b10 {
struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t owner;
    volatile long count;
};
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& l) : p(&l) { p->LockForRead(); }
    ~BSAutoReadLock() { if (p) p->UnlockRead(); }
    BSReadWriteLock* p;
};
struct AVTuple { uint32_t key; float value; };
struct AVIter { AVTuple* p; AVIter(AVTuple* q) : p(q) {} bool operator!=(const AVIter& o) const { return p != o.p; } AVIter& operator++() { ++p; return *this; } AVTuple& operator*() const { return *p; } };
struct AVArr : BSTArrayHeapAllocator, BSTArrayBase {
    AVIter begin() const { return AVIter(!size ? 0 : (AVTuple*)data); }
    AVIter end() const { return AVIter(!size ? 0 : (AVTuple*)data + size); }
};
struct ModArr : BSTArrayHeapAllocator, BSTArrayBase {};
class ActorValueInfo {
public:
    char pad[0x14];
    uint32_t formID;
    char pad2[0x184 - 0x18];
    float fDefaultValue;
};
class ActorValueStorage {
public:
    AVArr BaseValuesA;
    ModArr ModifiersA;
    mutable BSReadWriteLock AVLock;
    float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};
// src: PC_PDB_2019 0x140e25b10
float ActorValueStorage::GetBaseActorValue(const ActorValueInfo& arInfo) const
{
    BSAutoReadLock lock(AVLock);
    float result = arInfo.fDefaultValue;
    for (auto& t : BaseValuesA) {
        if (t.key == arInfo.formID) { result = t.value; break; }
    }
    return result;
}
}   // namespace f4m_140e25b10

// @f4 0x140e25ba0
namespace f4m_140e25ba0 {
// addr: 0x140e25ba0
// src: public symbol PC_PDB_2019 0x140e25ba0
// ActorValueStorage::GetBaseValueAt(arInfo, arResult)

class BSReadWriteLock_140e25ba0;

// BSReadWriteLock::LockForRead, UnlockRead
extern void FUN_141b10930(BSReadWriteLock_140e25ba0* self);
extern void FUN_141b10bf0(BSReadWriteLock_140e25ba0* self);

class BSReadWriteLock_140e25ba0
{
public:
    void LockForRead() { FUN_141b10930(this); }
    void UnlockRead() { FUN_141b10bf0(this); }
};

struct BSAutoReadLock_140e25ba0
{
    BSReadWriteLock_140e25ba0* pLock;
    BSAutoReadLock_140e25ba0(BSReadWriteLock_140e25ba0& l) : pLock(&l) { pLock->LockForRead(); }
    ~BSAutoReadLock_140e25ba0() { if (pLock) pLock->UnlockRead(); }
};

struct ActorValueInfo_140e25ba0
{
    char pad[0x14];
    unsigned int formID;
};

struct BaseValue_140e25ba0
{
    unsigned int key;
    float value;
};

struct BaseValueIter_140e25ba0
{
    BaseValue_140e25ba0* p;

    BaseValueIter_140e25ba0() : p(0) {}
    bool operator!=(BaseValueIter_140e25ba0 o) const { return p != o.p; }
    BaseValueIter_140e25ba0& operator++() { ++p; return *this; }
    BaseValue_140e25ba0* operator->() const { return p; }
};

struct BaseValueArray_140e25ba0
{
    BaseValue_140e25ba0* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;

    BaseValueIter_140e25ba0 begin()
    {
        BaseValueIter_140e25ba0 r;
        if (size) r.p = data;
        return r;
    }
    BaseValueIter_140e25ba0 end()
    {
        BaseValueIter_140e25ba0 r;
        if (size) r.p = data + size;
        return r;
    }
};

struct ActorValueStorage_140e25ba0
{
    BaseValueArray_140e25ba0 baseValues;
    char pad[0x30 - 0x18];
    BSReadWriteLock_140e25ba0 AVLock;

    bool FUN_140e25ba0(const ActorValueInfo_140e25ba0& arInfo, float& arResult);
};

bool ActorValueStorage_140e25ba0::FUN_140e25ba0(const ActorValueInfo_140e25ba0& arInfo, float& arResult)
{
    BSAutoReadLock_140e25ba0 guard(AVLock);
    bool found = false;
    BaseValueIter_140e25ba0 it = baseValues.begin();
    BaseValueIter_140e25ba0 end = baseValues.end();
    for (; it != end; ++it)
    {
        if (it->key == arInfo.formID)
        {
            arResult = it->value;
            found = true;
            break;
        }
    }
    return found;
}
}   // namespace f4m_140e25ba0

// @f4 0x140e25ec0
namespace f4m_140e25ec0 {
struct BSReadWriteLock140e25ec0 {
    uint8_t data[8];
};

void FUN_141b10930(BSReadWriteLock140e25ec0* lock) throw();
void FUN_141b10bf0(BSReadWriteLock140e25ec0* lock) throw();

struct ReadLockGuard140e25ec0 {
    BSReadWriteLock140e25ec0* lock;
    ReadLockGuard140e25ec0(BSReadWriteLock140e25ec0* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140e25ec0()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

struct Modifiers {
    float fModifiers[3];
};

struct ModifierEntry140e25ec0 {
    uint32_t avCode;
    Modifiers modifiers;
};

struct ModifierArray140e25ec0 {
    ModifierEntry140e25ec0* entries;
    uint32_t capacity;
    uint32_t pad24;
    uint32_t count;
    uint8_t pad2C[4];

    inline ModifierEntry140e25ec0* Begin() const { return !count ? 0 : entries; }
    inline ModifierEntry140e25ec0* End() const { return !count ? 0 : entries + count; }
};

struct ActorValueInfo140e25ec0 {
    uint8_t pad00[0x14];
    uint32_t avCode;
};

class ActorValueStorage {
public:
    uint8_t pad00[0x18];
    ModifierArray140e25ec0 ModifiersA;
    BSReadWriteLock140e25ec0 AVLock;

    Modifiers const* GetModifiers(ActorValueInfo140e25ec0 const& arInfo) const;
};

// src: PC_PDB_2019 0x140e25ec0
Modifiers const* ActorValueStorage::GetModifiers(ActorValueInfo140e25ec0 const& arInfo) const
{
    ReadLockGuard140e25ec0 guard(const_cast<BSReadWriteLock140e25ec0*>(&AVLock));
    ModifierEntry140e25ec0* it = ModifiersA.Begin();
    ModifierEntry140e25ec0* end = ModifiersA.End();
    for (; it != end; ++it) {
        if (it->avCode == arInfo.avCode)
            return &it->modifiers;
    }
    return 0;
}
}   // namespace f4m_140e25ec0
