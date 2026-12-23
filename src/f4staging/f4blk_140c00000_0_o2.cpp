// src/f4staging/f4blk_140c00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140c00040
namespace f4m_140c00040 {
extern int DAT_145a691a8;
extern unsigned char DAT_145a691a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd1e50();

void* FUN_140c00040()
{
    if ((DAT_145a691a8 & 1) == 0)
    {
        DAT_145a691a8 = DAT_145a691a8 | 1;
        FUN_141b41d40(DAT_145a691a0, "AlternateControlsKey");
        FUN_142936bcc(FUN_142bd1e50);
    }
    return DAT_145a691a0;
}
}   // namespace f4m_140c00040

// @f4 0x140c000a0
namespace f4m_140c000a0 {
extern int DAT_145a691b8;
extern unsigned char DAT_145a691b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bd1e60();

void* FUN_140c000a0()
{
    if ((DAT_145a691b8 & 1) == 0)
    {
        DAT_145a691b8 = DAT_145a691b8 | 1;
        FUN_141b41d40(DAT_145a691b0, "CloseMenu");
        FUN_142936bcc(FUN_142bd1e60);
    }
    return DAT_145a691b0;
}
}   // namespace f4m_140c000a0

// @f4 0x140c001a0
namespace f4m_140c001a0 {
uint8_t FUN_140153cc0();
void FUN_140d14c30(char*, char*);
extern char* DAT_1458d0788;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c001a0(char* arg0)
{
    if (arg0 != 0) {
        uint8_t result1 = FUN_140153cc0();
        if (result1 != 0) {
            uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x1A));
            if (value2 == 0x30) {
                char* value3 = DAT_1458d0788;
                FUN_140d14c30(value3, arg0);
            }
        }
    }
}
}   // namespace f4m_140c001a0

// @f4 0x140c00260
namespace f4m_140c00260 {
struct Elem_140c00260 {
    uint8_t unk00[0x60];
};

struct Arr_140c00260 {
    Elem_140c00260* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void FUN_141289d20(Elem_140c00260* elem);

void FUN_140c00260(Arr_140c00260* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Elem_140c00260* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    FUN_141289d20(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem_140c00260* p = arr->data + index;
        if (count) {
            size_t i = count;
            do {
                FUN_141289d20(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, index, index + count, arr->base.size - index - count, sizeof(Elem_140c00260));
        arr->base.size -= count;
    }
}
}   // namespace f4m_140c00260

// @f4 0x140c00320
namespace f4m_140c00320 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00320
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_140c00320

// @f4 0x140c00410
namespace f4m_140c00410 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140c00410 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_140c00320(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_140c00410(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140c00410::FUN_140c00410(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	FUN_140c00320(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140c00410

// @f4 0x140c004a0
namespace f4m_140c004a0 {
// An element of 24 bytes.
struct Entry18
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry18* a_entry) : m_entry(a_entry) {}

	Entry18* m_entry;
};

// A BSTArray of 24-byte elements.
struct EntryArray_140c004a0 : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void FUN_140c00530(uint32_t a_index, uint32_t a_count);
	EntryIterator FUN_140c004a0(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray_140c004a0::FUN_140c004a0(const EntryIterator& a_where)
{
	uint32_t index = (uint32_t)(a_where.m_entry - (Entry18*)data);
	FUN_140c00530(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry18*)data + index);
}
}   // namespace f4m_140c004a0

// @f4 0x140c00530
namespace f4m_140c00530 {
extern "C" long _InterlockedDecrement(long volatile* value);

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();

    long DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }

private:
    unsigned char taskState[0x28];
    long refCount;
};
}

template <class T> class NiPointer {
public:
    ~NiPointer() {
        T* task = ptr;
        if (task) {
            const long newRefCount = task->DecRefCount();
            if (newRefCount == 0)
                delete task;
        }
    }

private:
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LoadEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140c00530
void BSTArray<LoadEntry, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LoadEntry Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140c00530

// @f4 0x140c00710
namespace f4m_140c00710 {
extern int64_t DAT_145b5b6d8;
extern const float DAT_142c4b1ec;
extern const float DAT_142c4b194;

void* FUN_141ba3be0(void*, void*);

struct UpdateData
{
    float m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    uint32_t m18; // +0x18
};

class WorkshopMenuGeometry
{
public:
    bool FUN_14081ce90(float a);
    void FUN_140c00710(float afDeltaTime);

    bool pad0[0x20];
    void* spdbGlass;
    void* spDisplay3DRoot;
};

void WorkshopMenuGeometry::FUN_140c00710(float afDeltaTime)
{
    FUN_14081ce90(afDeltaTime);
    UpdateData updateData;
    updateData.m0 = (float)DAT_145b5b6d8;
    if (DAT_145b5b6d8 < 0)
        updateData.m0 += DAT_142c4b1ec;
    updateData.m0 *= DAT_142c4b194;
    updateData.m10 = 1;
    updateData.m8 = 0;
    updateData.m18 = 0;
    FUN_141ba3be0(spdbGlass, &updateData);
}
}   // namespace f4m_140c00710

// @f4 0x140c008f0
namespace f4m_140c008f0 {
struct PromptState;
struct WorkshopContext;
struct WorkshopMenuSystem;

extern PromptState* DAT_1458d0780;
extern WorkshopContext* DAT_145aa4388;
extern WorkshopMenuSystem* DAT_1459da218;

enum WorkshopPromptEvent : unsigned char {
    kWorkshopPromptRequested = 4
};

extern bool FUN_141b20ce0(PromptState*, int);
extern void FUN_140ea38b0(WorkshopContext*, int, int);
extern void FUN_1401ee6f0(WorkshopPromptEvent*);
extern void FUN_140f437a0(WorkshopMenuSystem*);

void FUN_140c008f0(void*)
{
    if (FUN_141b20ce0(DAT_1458d0780, 1)) {
        FUN_140ea38b0(DAT_145aa4388, 0, 0);
        WorkshopPromptEvent event = kWorkshopPromptRequested;
        FUN_1401ee6f0(&event);
        FUN_140f437a0(DAT_1459da218);
    }
}
}   // namespace f4m_140c008f0

// @f4 0x140c00960
namespace f4m_140c00960 {
class Owned_140c00960
{
public:
    virtual void* DeletingDtor(uint32_t flags);
};

struct Holder_140c00960
{
    Owned_140c00960* ptr;
};

void FUN_140c00960(Holder_140c00960* self, Owned_140c00960* value)
{
    if (value != self->ptr)
    {
        if (self->ptr)
            self->ptr->DeletingDtor(1);
        self->ptr = value;
    }
}
}   // namespace f4m_140c00960

// @f4 0x140c00a10
namespace f4m_140c00a10 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c00a10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c00a10

// @f4 0x140c00a60
namespace f4m_140c00a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c00a60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c00a60

// @f4 0x140c00c60
namespace f4m_140c00c60 {
extern "C" void* DAT_142d29e58;
extern "C" void* DAT_142d29f08;
extern "C" void* FUN_140a508c0();
extern "C" void FUN_140ae2030(void* self);
extern "C" void FUN_140c03b70(void* self);
extern "C" void FUN_140b325a0(void* self);

extern "C" void FUN_140c00c60(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &DAT_142d29e58;
    *reinterpret_cast<void**>(p + 0x10) = &DAT_142d29f08;
    void* obj = FUN_140a508c0();
    FUN_140ae2030(obj);
    FUN_140c03b70(p + 0xE0);
    FUN_140b325a0(p);
}
}   // namespace f4m_140c00c60

// @f4 0x140c00f20
namespace f4m_140c00f20 {
void FUN_142110390(void*, const char*, int);

void FUN_140c00f20(void* apArg1)
{
    FUN_142110390(apArg1, "populateCaravanList", 0);
    FUN_142110390(apArg1, "onLocationConfirm", 1);
    FUN_142110390(apArg1, "closeMenu", 2);
}
}   // namespace f4m_140c00f20
