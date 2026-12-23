// src/f4staging/f4blk_1413b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x1413bbae0
namespace f4m_1413bbae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1413bbae0()
{
}
}   // namespace f4m_1413bbae0

// @f4 0x1413bbaf0
namespace f4m_1413bbaf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSLog
{
public:
    ~BSLog();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace BSScript
{
    class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x00
};

extern BSLog* DAT_145ade4c0;
extern BSSpinLock DAT_145ade518;

// The memory context id of the calling thread, saved and restored around the cleanup.
struct SavedContext
{
    uint32_t value;
};

namespace GameScript
{
    // Deletes the alias dump log under its lock.
    // src: PC_PDB_2019 0x1413bbaf0
    void CleanupDebugBindings(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>&)
    {
        SavedContext saved = { DAT_146a8c9c0 };
        DAT_146a8c9c0 = 0x17;
        DAT_145ade518.Lock();
        delete DAT_145ade4c0;
        DAT_145ade518.Unlock();
        DAT_146a8c9c0 = saved.value;
    }
}
}   // namespace f4m_1413bbaf0

// @f4 0x1413bbbe0
namespace f4m_1413bbbe0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bbbe0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bbbe0

// @f4 0x1413bbc60
namespace f4m_1413bbc60 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bbc60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bbc60

// @f4 0x1413bbd10
namespace f4m_1413bbd10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413bbd10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413bbd10

// @f4 0x1413bbd30
namespace f4m_1413bbd30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413bbd30(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413bbd30

// @f4 0x1413bbd80
namespace f4m_1413bbd80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bbd80(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413bbd80

// @f4 0x1413bbdd0
namespace f4m_1413bbdd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413bbdd0(ManagedObject* const& object)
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
}   // namespace f4m_1413bbdd0

// @f4 0x1413bbe90
namespace f4m_1413bbe90 {
// src: modding community (TESForm_1413bbe90, formType at 0x1A)
struct TESForm_1413bbe90
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_1413bbe90* const& form);

struct FormTypeFilter_1413bbe90
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_1413bbe90(const FormTypeFilter_1413bbe90* filter, TESForm_1413bbe90* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_1413bbe90

// @f4 0x1413bbed0
namespace f4m_1413bbed0 {
// Callback: runs FUN_1400115b0 on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void FUN_1400115b0();
};

struct CallbackContext
{
	uint32_t FUN_1413bbed0();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::FUN_1413bbed0()
{
	(*target)->FUN_1400115b0();
	return 1;
}
}   // namespace f4m_1413bbed0

// @f4 0x1413bbf00
namespace f4m_1413bbf00 {
void FUN_140f5d870(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413bbf00(void* p0, char* p1)
{
    char* v1 = *reinterpret_cast<char**>((p1 + 0x8));
    FUN_140f5d870(v1);
    return 1;
}
}   // namespace f4m_1413bbf00

// @f4 0x1413bbf40
namespace f4m_1413bbf40 {
struct Form_1413bbf40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1413bbf40
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1413bbf40** form);

struct Functor_1413bbf40
{
    const uint8_t* formType;
    Collector_1413bbf40** collector;

    uint32_t operator()(Form_1413bbf40** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1413bbf40(Functor_1413bbf40* self, Form_1413bbf40** form)
{
    return (*self)(form);
}
}   // namespace f4m_1413bbf40

// @f4 0x1413bbf70
namespace f4m_1413bbf70 {
struct MenuEntry;
void FUN_140f5d870(MenuEntry* entry);

struct MenuEntryRecord
{
    void* key;
    MenuEntry* entry;
};

struct MenuEntryArray
{
    MenuEntryRecord* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_1413bbf70() const;
};

uint32_t MenuEntryArray::FUN_1413bbf70() const
{
    MenuEntryRecord* end = 0;
    MenuEntryRecord* current = end;
    const uint32_t length = count;
    if (length)
        current = entries;
    if (count)
        end = entries + count;

    for (; current != end; ++current)
        FUN_140f5d870(current->entry);
    return 1;
}
}   // namespace f4m_1413bbf70

// @f4 0x1413bbfc0
namespace f4m_1413bbfc0 {
struct Item_1413bbfc0;
int FUN_1413bce00(void* visitor, Item_1413bbfc0* item);

struct ItemList_1413bbfc0
{
    Item_1413bbfc0** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_1413bbfc0** begin() { return size == 0 ? 0 : data; }
    Item_1413bbfc0** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int FUN_1413bbfc0(ItemList_1413bbfc0* list, void* visitor)
{
    Item_1413bbfc0** it = list->begin();
    Item_1413bbfc0** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_1413bce00(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1413bbfc0
