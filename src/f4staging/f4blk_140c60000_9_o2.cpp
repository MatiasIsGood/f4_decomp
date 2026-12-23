// src/f4staging/f4blk_140c60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x140c69010
namespace f4m_140c69010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c69010(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c69010

// @f4 0x140c69060
namespace f4m_140c69060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c69060(ManagedObject* const& object)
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
}   // namespace f4m_140c69060

// @f4 0x140c690e0
namespace f4m_140c690e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c690e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c690e0

// @f4 0x140c69100
namespace f4m_140c69100 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c69100(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c69100

// @f4 0x140c69150
namespace f4m_140c69150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c69150(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c69150

// @f4 0x140c691a0
namespace f4m_140c691a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c691a0(ManagedObject* const& object)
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
}   // namespace f4m_140c691a0

// @f4 0x140c69260
namespace f4m_140c69260 {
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
int FUN_140c69260(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c69260

// @f4 0x140c692a0
namespace f4m_140c692a0 {
void FUN_1400115b0(void* apArg1);

int FUN_140c692a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140c692a0

// @f4 0x140c692e0
namespace f4m_140c692e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140c692e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c692e0

// @f4 0x140c69320
namespace f4m_140c69320 {
extern "C" bool FUN_140fc8aa0(void* a, void* b, void* c);

struct Cls_140c69320 {
    void** data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t FUN_140c69320(Cls_140c69320* self, void* key, uint32_t start, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = start; i < count && idx == 0xFFFFFFFF; ++i) {
        if (FUN_140fc8aa0(value, &self->data[i], key)) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_140c69320

// @f4 0x140c694d0
namespace f4m_140c694d0 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140c68790(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140c694d0(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140c694d0(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140c68790(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c694d0

// @f4 0x140c69540
namespace f4m_140c69540 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140c68da0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140c69540(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140c68da0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c69540

// @f4 0x140c695b0
namespace f4m_140c695b0 {
class TESObjectREFR;

void FUN_140c69540(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void FUN_140c695b0();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::FUN_140c695b0()
{
    unk18++;
    FUN_140c69540(this);
    unk18--;
}
}   // namespace f4m_140c695b0

// @f4 0x140c695d0
namespace f4m_140c695d0 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140c69540(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140c695d0(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140c69540(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140c695d0

// @f4 0x140c69610
namespace f4m_140c69610 {
struct FUN_140c69610_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_140c69610(FUN_140c69610_Struct* self)
{
    int32_t index = 0;
    do {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, int32_t, void*);
        Func func = reinterpret_cast<Func>(vtable[0x1C]);
        func(obj, index, arg);
        ++index;
    } while (index <= 4);
}
}   // namespace f4m_140c69610

// @f4 0x140c69650
namespace f4m_140c69650 {
struct SlotEntry
{
    uint64_t value;
};

bool FUN_141ac81f0(SlotEntry* entry);
void FUN_141ac88c0(SlotEntry* entry, uint8_t flag);

struct SlotTable
{
    uint8_t    unk00[8];
    SlotEntry* entries;
};

struct SlotWalker
{
    SlotTable* table;

    void FUN_140c69650();
};

void SlotWalker::FUN_140c69650()
{
    int i = 0;
    do
    {
        SlotTable* t = table;
        SlotEntry* e = t->entries + static_cast<uint32_t>(i);
        if (FUN_141ac81f0(e))
            FUN_141ac88c0(t->entries + static_cast<uint32_t>(i), 1);
        ++i;
    } while (i <= 4);
}
}   // namespace f4m_140c69650

// @f4 0x140c696c0
namespace f4m_140c696c0 {
uint64_t FUN_141ac8110(uint64_t, uint64_t);

uint64_t FUN_140c696c0(uint64_t arg1)
{
    uint32_t loopValue1 = 0;
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
        const uint64_t callResult271 = FUN_141ac8110(value191 + (static_cast<uint64_t>(loopValue1) * 8), value191);
        loopValue1 = (loopValue1 + 1);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(4)) {
            continue;
        } else {
            return callResult271;
        }
    }
}
}   // namespace f4m_140c696c0

// @f4 0x140c69700
namespace f4m_140c69700 {
extern "C" {
    void FUN_140c69b80(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* FUN_140c69700(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    FUN_140c69b80(unk_arg1, self);
    return self;
}
}   // namespace f4m_140c69700

// @f4 0x140c69840
namespace f4m_140c69840 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& FUN_140c69840(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140c69840

// @f4 0x140c698b0
namespace f4m_140c698b0 {
class FUN_140c698b0_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();    virtual void Apply(void* item, void* data); // 0xe0
};

// Reasoned: functor; applies the item to the target (0x00) with the data (0x08); continues.
struct FUN_140c698b0_Functor
{
    int32_t FUN_140c698b0(void* item);

    FUN_140c698b0_Target* target; // 0x00
    void*                 data;   // 0x08
};

int32_t FUN_140c698b0_Functor::FUN_140c698b0(void* item)
{
    target->Apply(item, data);
    return 1;
}
}   // namespace f4m_140c698b0

// @f4 0x140c698e0
namespace f4m_140c698e0 {
extern "C" bool FUN_141ac81f0(void* self);
extern "C" void FUN_141ac88c0(void* self, uint8_t flag);

struct FUN_140c698e0_Inner {
    uint64_t unk00;
    void* items;
};

struct FUN_140c698e0_Struct {
    FUN_140c698e0_Inner* inner;
};

extern "C" int32_t FUN_140c698e0(FUN_140c698e0_Struct* self, uint32_t index)
{
    FUN_140c698e0_Inner* inner = self->inner;
    uint8_t* item = reinterpret_cast<uint8_t*>(inner->items) + (static_cast<uint64_t>(index) * 8);
    if (FUN_141ac81f0(item)) {
        FUN_141ac88c0(reinterpret_cast<uint8_t*>(inner->items) + (static_cast<uint64_t>(index) * 8), 1);
    }
    return 1;
}
}   // namespace f4m_140c698e0

// @f4 0x140c69930
namespace f4m_140c69930 {
struct Item;
void FUN_141ac8110(Item** slot);

struct ItemTable {
    uint64_t unk00;
    Item** items;
};

struct ItemVisitor {
    ItemTable* table;
};

// Hands the slot at index to FUN_141ac8110; always continues.
uint32_t FUN_140c69930(ItemVisitor* visitor, uint32_t index) {
    FUN_141ac8110(&visitor->table->items[index]);
    return 1;
}
}   // namespace f4m_140c69930

// @f4 0x140c69960
namespace f4m_140c69960 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (.?AVActorTargetCheck@@)
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    virtual ~ActorTargetCheck() {}
};

// src: RTTI (slot 0 of ActorTargetCheck's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTargetCheck* object, unsigned int flags)
{
    object->ActorTargetCheck::~ActorTargetCheck();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c69960

// @f4 0x140c699b0
namespace f4m_140c699b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (slot 0 of ProcessLists::GetActorsFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists::GetActorsFilter* object, unsigned int flags)
{
    object->ProcessLists::GetActorsFilter::~GetActorsFilter();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c699b0

// @f4 0x140c69a00
namespace f4m_140c69a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MagicCaster;

void FUN_140c62e60(MagicCaster* object);  // MagicCaster's destructor

// src: RTTI (slot 0 of MagicCaster's vtable, .?AVMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicCaster* object, unsigned int flags)
{
    FUN_140c62e60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c69a00

// @f4 0x140c69a60
namespace f4m_140c69a60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c6c310(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c69a60(void* apArg1, int apArg2)
{
    FUN_140c6c310(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c69a60

// @f4 0x140c69b30
namespace f4m_140c69b30 {
char* FUN_141d80640(void*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c69b30(void* arg0)
{
    uint64_t out1;
    char* result1 = FUN_141d80640(arg0, &out1);
    uint16_t value2 = *reinterpret_cast<uint16_t*>((result1 + 0x2));
    return value2;
}
}   // namespace f4m_140c69b30

// @f4 0x140c69b80
namespace f4m_140c69b80 {
// src: PC_PDB_2019 0x140c69b80
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry DAT_1438cd030[];

// Owns the slot table DAT_1438cd030; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c69b80(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c69b80(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &DAT_1438cd030[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c69b80

// @f4 0x140c69cd0
namespace f4m_140c69cd0 {
extern "C" bool FUN_140d73f50(void* self);
extern "C" bool FUN_140c66c50(void* self, void* ptr);

struct Cls_140c69cd0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" bool FUN_140c69cd0(Cls_140c69cd0* self, void* ptr)
{
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(ptr);
        if (rax != nullptr) {
            if (!FUN_140d73f50(ptr)) {
                if (ptr != self->unk10) {
                    if (self->unk18 == 0) {
                        if (!FUN_140c66c50(self->unk08, ptr)) {
                            return false;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140c69cd0

// @f4 0x140c69ed0
namespace f4m_140c69ed0 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void FUN_140021bd0(void* ptr);
}

struct SoundHandle_140c69ed0 {
    SoundHandle_140c69ed0() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

struct Arr_140c69ed0 : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        SoundHandle_140c69ed0* p = static_cast<SoundHandle_140c69ed0*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) SoundHandle_140c69ed0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x140c69ed0
bool Arr_140c69ed0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(SoundHandle_140c69ed0));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(SoundHandle_140c69ed0));
        }
        if (ok) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140c69ed0
