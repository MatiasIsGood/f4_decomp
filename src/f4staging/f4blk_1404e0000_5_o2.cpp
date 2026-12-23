// src/f4staging/f4blk_1404e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1404e5100
namespace f4m_1404e5100 {
extern unsigned char DAT_1436f0bc8;
void FUN_1404e5100(unsigned char value)
{
    DAT_1436f0bc8 = value;
}
}   // namespace f4m_1404e5100

// @f4 0x1404e5110
namespace f4m_1404e5110 {
extern uint8_t DAT_1436f0bc8;

uint32_t FUN_1404e5110()
{
    return DAT_1436f0bc8;
}
}   // namespace f4m_1404e5110

// @f4 0x1404e5120
namespace f4m_1404e5120 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// Clears the profiler timers of one script (a function of an unnamed namespace); 0 stops the walk.  src: modding
// community (Buffout 4 PDB)
int32_t FUN_1404e55b0(TESForm* script);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x278];  // src: reasoned (the scripts start at +0x278)
    PointerArray<TESForm> scripts;
};

// The data handler.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// A console script.  src: RTTI
class Script {
public:
    // Script::ClearAllProfilerTimers  // src: modding community (Buffout 4 PDB)
    static void ClearAllProfilerTimers();
};

// Clears the profiler timers of every script.
void Script::ClearAllProfilerTimers()
{
    if (DAT_1458cf080) {
        for (TESForm* script : DAT_1458cf080->scripts) {
            if (script && !FUN_1404e55b0(script)) {
                break;
            }
        }
    }
}
}   // namespace f4m_1404e5120

// @f4 0x1404e5190
namespace f4m_1404e5190 {
extern __declspec(thread) uint64_t DAT_146a8c838;
extern __declspec(thread) uint64_t DAT_146a8c858;
extern __declspec(thread) uint32_t DAT_146a8c844;
extern __declspec(thread) uint64_t DAT_146a8c848;

void FUN_1404e5190()
{
    DAT_146a8c838 = static_cast<uint64_t>(0);
    DAT_146a8c858 = static_cast<uint64_t>(0);
    DAT_146a8c844 = 0xffffffffu;
    DAT_146a8c848 = static_cast<uint64_t>(0);
}
}   // namespace f4m_1404e5190

// @f4 0x1404e51e0
namespace f4m_1404e51e0 {
extern __declspec(thread) uint64_t DAT_146a8c858;
extern __declspec(thread) uint64_t DAT_146a8c848;
extern __declspec(thread) uint64_t DAT_146a8c838;
extern __declspec(thread) uint32_t DAT_146a8c844;

void FUN_1404e51e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value261 = DAT_146a8c858;
    if (!(value261 != arg1)) {
        const uint64_t value371 = DAT_146a8c848;
        if (!(value371 == 0)) {
            const uint32_t value461 = *reinterpret_cast<const uint32_t*>(value371 + 0x18);
            if (!(value461 != static_cast<uint32_t>(arg2))) {
                DAT_146a8c838 = static_cast<uint64_t>(0);
                DAT_146a8c858 = static_cast<uint64_t>(0);
                DAT_146a8c844 = 0xffffffffu;
                DAT_146a8c848 = static_cast<uint64_t>(0);
            }
        }
    }
}
}   // namespace f4m_1404e51e0

// @f4 0x1404e5240
namespace f4m_1404e5240 {
struct ListEntry {
    char field_00[0x10];
    uint64_t target;
    int32_t active;
};

struct ListNode {
    ListEntry* entry;
    ListNode* next;
};

struct ListOwner {
    char field_00[0x60];
    ListNode list;
};

extern __declspec(thread) ListOwner* DAT_146a8c838;

void FUN_1404e5240(ListOwner* owner)
{
    if (DAT_146a8c838 == owner) {
        DAT_146a8c838 = 0;
    }
    ListNode* node = &owner->list;
    while (node) {
        if (!node->next && !node->entry) {
            break;
        }
        ListEntry* entry = node->entry;
        if (entry && entry->active) {
            entry->target = 0;
        }
        node = node->next;
    }
}
}   // namespace f4m_1404e5240

// @f4 0x1404e52a0
namespace f4m_1404e52a0 {
// src: PC_PDB_2019 0x1404e52a0

struct SCRIPT_REFERENCED_OBJECT;

class Script
{
protected:
    void ClearAllReferenceObjects();

public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> m_referencedObjects;
};

struct SCRIPT_REFERENCED_OBJECT
{
    void* object;
};

extern "C"
{
    bool FUN_1404e69b0(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* apList);
    void FUN_1404e6cb0(BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* apNode,
                       void* apCallback, void* apParam);
    void FUN_141b0f2e0(char* apManager, void* apMemory, bool abUnknown);
    void FUN_141b0f450(char* apManager, unsigned int* apInitState);
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern __declspec(thread) Script* DAT_146a8c838;
}

inline void FreeMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, apMemory, false);
}

void Script::ClearAllReferenceObjects()
{
    if (DAT_146a8c838 == this)
        DAT_146a8c838 = 0;

    BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pList = &m_referencedObjects;
    while (pList && !FUN_1404e69b0(pList))
    {
        SCRIPT_REFERENCED_OBJECT* pRef = pList->m_item;
        if (pRef)
        {
            void* pObject = pRef->object;
            if (pObject)
            {
                FreeMemory(pObject);
                pRef->object = 0;
            }
            FreeMemory(pRef);
        }

        BSSimpleList<SCRIPT_REFERENCED_OBJECT*>* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            FUN_1404e6cb0(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pList->m_item = 0;
        }
    }
}
}   // namespace f4m_1404e52a0

// @f4 0x1404e5520
namespace f4m_1404e5520 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1404e5520(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1404e5520

// @f4 0x1404e5550
namespace f4m_1404e5550 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1404e5550(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1404e5550

// @f4 0x1404e55b0
namespace f4m_1404e55b0 {
struct Object
{
	char pad00[0x48];
	unsigned int u48;
};


int FUN_1404e55b0(Object* apThis)
{
	apThis->u48 = 0;
	return 1;
}
}   // namespace f4m_1404e55b0

// @f4 0x1404e55d0
namespace f4m_1404e55d0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1404e55d0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1404e55d0

// @f4 0x1404e55e0
namespace f4m_1404e55e0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e55e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e55e0

// @f4 0x1404e5660
namespace f4m_1404e5660 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e5660(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e5660

// @f4 0x1404e56e0
namespace f4m_1404e56e0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404e56e0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404e56e0

// @f4 0x1404e5770
namespace f4m_1404e5770 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404e5770(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404e5770

// @f4 0x1404e5790
namespace f4m_1404e5790 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404e5790(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404e5790

// @f4 0x1404e57e0
namespace f4m_1404e57e0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404e57e0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e57e0

// @f4 0x1404e5830
namespace f4m_1404e5830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404e5830(ManagedObject* const& object)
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
}   // namespace f4m_1404e5830

// @f4 0x1404e58d0
namespace f4m_1404e58d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1404e58d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404e58d0

// @f4 0x1404e5920
namespace f4m_1404e5920 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404e5920(ManagedObject* const& object)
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
}   // namespace f4m_1404e5920

// @f4 0x1404e5980
namespace f4m_1404e5980 {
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

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x5];
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11,
    kLCTN = 0x6b
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<BSContainer::ForEachResult_(TESForm*)>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1404e5980(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::FUN_1404e5980<BSContainer::ForEachResult(TESForm*)>(ENUM_FORM_ID type, BSContainer::ForEachResult (&functor)(TESForm*))
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_1404e5980

// @f4 0x1404e5ab0
namespace f4m_1404e5ab0 {
class TESForm;
class Script;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<Script, 22>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(22, this);
}
}   // namespace f4m_1404e5ab0

// @f4 0x1404e5b40
namespace f4m_1404e5b40 {
// A heap string with 16-bit length and capacity.
struct BSString {
    void FUN_140044040(const char* text, size_t maxLength);

    const char* c_str() const { return data ? data : ""; }

    char* data;
    uint16_t length;
    uint16_t capacity;
};

// A named entry: the name string, a pointer and a 32-bit value.
struct NamedEntry {
    BSString name;
    void* unk10;
    uint32_t unk18;

    NamedEntry* FUN_1404e5b40(const NamedEntry& other);
};

// Copies another entry: an empty name set to the other's text, then the remaining fields.
NamedEntry* NamedEntry::FUN_1404e5b40(const NamedEntry& other)
{
    name.data = 0;
    name.length = 0;
    name.capacity = 0;
    name.FUN_140044040(other.name.c_str(), 0);
    unk10 = other.unk10;
    unk18 = other.unk18;
    return this;
}
}   // namespace f4m_1404e5b40

// @f4 0x1404e5bb0
namespace f4m_1404e5bb0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404e5bb0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404e5bb0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404e5bb0

// @f4 0x1404e5c50
namespace f4m_1404e5c50 {
// FUN_1404e5c50: clears a singly linked list, unlinking and freeing every node after the head
// to the pool, then empties the head item.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct SimpleListNode
{
    void FUN_1404e5c50();

    void* item;
    SimpleListNode* next;
};

void SimpleListNode::FUN_1404e5c50()
{
    while (next) {
        SimpleListNode* following = next->next;
        next->next = 0;
        SimpleListNode* node = next;
        if (node) {
            node->FUN_1404e5c50();
            if (DAT_1438cce00.state != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        next = following;
    }
    item = 0;
}
}   // namespace f4m_1404e5c50

// @f4 0x1404e5cf0
namespace f4m_1404e5cf0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404e5cf0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404e5cf0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404e5cf0

// @f4 0x1404e5d90
namespace f4m_1404e5d90 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1404e5d90(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1404e5d90(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1404e5d90

// @f4 0x1404e5e30
namespace f4m_1404e5e30 {
class TESForm;
class Script;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<Script, 22>::~ConcreteFormFactory()
{
    FUN_140151c30(22);
    FUN_140151af0(this);
}
}   // namespace f4m_1404e5e30

// @f4 0x1404e5e90
namespace f4m_1404e5e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1404e5e90(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_1404e5e90

// @f4 0x1404e5ef0
namespace f4m_1404e5ef0 {
struct Object
{
    uint8_t unknown000[0x10];
    void* allocation;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* counter);

void FUN_1404e5ef0(Object* object)
{
    void* allocation = object->allocation;
    if (allocation != NULL)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(allocation, false);
        object->allocation = NULL;
    }
}
}   // namespace f4m_1404e5ef0

// @f4 0x1404e5f50
namespace f4m_1404e5f50 {
uint64_t FUN_140044040(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142c4bb83[];

uint64_t FUN_1404e5f50(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    FUN_140044040(arg1, (value1 != 0) ? value1 : reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    return arg1;
}
}   // namespace f4m_1404e5f50

// @f4 0x1404e5f80
namespace f4m_1404e5f80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404e5bb0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404e5f80(void* object, uint32_t flags)
{
    FUN_1404e5bb0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404e5f80

// @f4 0x1404e5fe0
namespace f4m_1404e5fe0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1404e5c50(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1404e5fe0(void* object, uint32_t flags)
{
    FUN_1404e5c50(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404e5fe0
