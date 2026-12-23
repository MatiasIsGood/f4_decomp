// src/f4staging/f4blk_140df0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140dfa070
namespace f4m_140dfa070 {
struct Node
{
    Node* unknown000;
};

void FUN_140dfe930(void* object, void* target);

int FUN_140dfa070(Node* object, void* target)
{
    FUN_140dfe930(target, object->unknown000->unknown000);
    return 1;
}
}   // namespace f4m_140dfa070

// @f4 0x140dfa0b0
namespace f4m_140dfa0b0 {
uint64_t FUN_140e25d20(uint64_t, uint64_t);
uint64_t FUN_140e92380(uint64_t, uint64_t);
uint64_t FUN_140e923c0(uint64_t, uint64_t);

uint32_t FUN_140dfa0b0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
    if (!((static_cast<uint8_t>((value101 >> 15)) & 1) == 0)) {
        const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value291 + 0x300);
        if (!(value321 == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value321 + 0x58);
            if (!(value441 == 0)) {
                FUN_140e92380(value441, arg2);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value611 + 0x300);
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value671 + 0x58);
                FUN_140e923c0(value741, arg2);
            }
        }
        const uint64_t value831 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_140e25d20((value831 + 0x338), arg2);
    }
    return 1;
}
}   // namespace f4m_140dfa0b0

// @f4 0x140dfa140
namespace f4m_140dfa140 {
uint64_t FUN_140e25d20(uint64_t);
uint64_t FUN_140e923c0(uint64_t, uint64_t);
uint64_t FUN_140e92380(uint64_t, uint64_t);

uint32_t FUN_140dfa140(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_140e25d20((value131 + 0x338));
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
    if (!(value341 == 0)) {
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value341 + 0x58);
        if (!(value461 == 0)) {
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 4)) & 1) == 0)) {
                FUN_140e92380(value461, arg2);
            }
            const uint32_t value761 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value761 >> 5)) & 1) == 0)) {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value311 + 0x300);
                const uint64_t value991 = *reinterpret_cast<const uint64_t*>(value891 + 0x58);
                FUN_140e923c0(value991, arg2);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa140

// @f4 0x140dfa260
namespace f4m_140dfa260 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dfa260(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa260

// @f4 0x140dfa2e0
namespace f4m_140dfa2e0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dfa2e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa2e0

// @f4 0x140dfa360
namespace f4m_140dfa360 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140dfa360(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140dfa360

// @f4 0x140dfa3f0
namespace f4m_140dfa3f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dfa3f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dfa3f0

// @f4 0x140dfa440
namespace f4m_140dfa440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dfa440(ManagedObject* const& object)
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
}   // namespace f4m_140dfa440

// @f4 0x140dfa4c0
namespace f4m_140dfa4c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140dfa4c0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140dfa4c0

// @f4 0x140dfa4e0
namespace f4m_140dfa4e0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140dfa4e0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140dfa4e0

// @f4 0x140dfa530
namespace f4m_140dfa530 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dfa530(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140dfa530

// @f4 0x140dfa580
namespace f4m_140dfa580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140dfa580(ManagedObject* const& object)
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
}   // namespace f4m_140dfa580

// @f4 0x140dfa650
namespace f4m_140dfa650 {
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
int FUN_140dfa650(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140dfa650

// @f4 0x140dfa690
namespace f4m_140dfa690 {
void FUN_1400115b0(void* apArg1);

int FUN_140dfa690(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140dfa690

// @f4 0x140dfa6d0
namespace f4m_140dfa6d0 {
struct Target_140dfa6d0
{
    uint8_t unk00[0x16c];
    uint32_t flags;
    uint32_t type;
    bool Bit1() const { return ((flags >> 1) & 1) != 0; }
    bool Bit28() const { return ((flags >> 0x1c) & 1) != 0; }
};

struct Dispatcher_140dfa6d0
{
    virtual void unk00() {}
    virtual void unk08() {}
    virtual void unk10() {}
    virtual void unk18() {}
    virtual void unk20() {}
    virtual void unk28() {}
    virtual void unk30() {}
    virtual void unk38() {}
    virtual void unk40(Target_140dfa6d0* target, float amount) {}
};

struct Object_140dfa6d0
{
    uint8_t unk00[0x58];
    Dispatcher_140dfa6d0 dispatcher;
};

struct FloatValue_140dfa6d0
{
    float value;
};

struct Node_140dfa6d0
{
    Object_140dfa6d0* object;
    FloatValue_140dfa6d0* scale;
};

struct TypeInfo_140dfa6d0
{
    uint32_t typeId;
};

struct Context_140dfa6d0
{
    TypeInfo_140dfa6d0* unk00;
    Node_140dfa6d0* unk08;
};

extern float FUN_140df66c0(Object_140dfa6d0* object, Target_140dfa6d0* target);

// src: PC_PDB_2019 0x140dfa6d0
int FUN_140dfa6d0(Context_140dfa6d0* context, Target_140dfa6d0* target)
{
    Context_140dfa6d0* savedContext = context;
    if (target != 0) {
        uint32_t typeId = context->unk00->typeId;
        if (typeId == 10 || target->type == typeId) {
            if (!target->Bit1()) {
                Node_140dfa6d0* node = savedContext->unk08;
                if (!target->Bit28()) {
                    float factor = node->scale->value;
                    Object_140dfa6d0* object = node->object;
                    float amount = FUN_140df66c0(object, target);
                    if (amount > 0.0f) {
                        Dispatcher_140dfa6d0* dispatcher = &object->dispatcher;
                        dispatcher->unk40(target, amount * factor);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa6d0

// @f4 0x140dfa780
namespace f4m_140dfa780 {
extern "C" void FUN_140023740(void* self, void** out);
extern "C" void FUN_140dfe930(void* self, void* arg);

struct RefCounted_140dfa780 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140dfa780 {
    void*** vtblSlot;
};

extern "C" uint32_t FUN_140dfa780(Cls_140dfa780* self, void* arg)
{
    void* result = nullptr;
    FUN_140023740(arg, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *self->vtblSlot;
        void* method = *vtbl;
        FUN_140dfe930(ptr, method);
        RefCounted_140dfa780* rc = reinterpret_cast<RefCounted_140dfa780*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(v[1])(rc);
        }
    }
    return true;
}
}   // namespace f4m_140dfa780

// @f4 0x140dfa820
namespace f4m_140dfa820 {
struct Actor {
    __forceinline bool IsDead() const {
        return ((flags >> 1) & 1) != 0;
    }
    __forceinline bool IsTracked() const {
        return ((flags >> 15) & 1) != 0;
    }
    uint8_t unk000[0x16c];
    uint32_t flags;
    uint32_t type;
};

struct Middle {
    uint8_t unk00[0x58];
    void* target;
};

void FUN_140e92380(void* target, Actor* actor);
void FUN_140e923c0(void* target, Actor* actor);

struct Tracker {
    void FUN_140e25d20(Actor* actor);
};

struct Manager {
    uint8_t unk000[0x300];
    Middle* middle;
    uint8_t unk308[0x30];
    Tracker tracker;
};

struct ManagerRef {
    Manager* manager;
};

struct Handler {
    uint32_t FUN_140dfa820(Actor* actor);

    uint32_t* type;
    ManagerRef* ref;
};

// Registers actor with the manager when it matches.
uint32_t Handler::FUN_140dfa820(Actor* actor) {
    if (actor) {
        uint32_t wanted = *type;
        if (wanted == 10 || actor->type == wanted) {
            if (!actor->IsDead()) {
                ManagerRef* owner = ref;
                if (actor->IsTracked()) {
                Middle* middle = owner->manager->middle;
                if (middle && middle->target) {
                    FUN_140e92380(middle->target, actor);
                    FUN_140e923c0(owner->manager->middle->target, actor);
                }
                owner->manager->tracker.FUN_140e25d20(actor);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140dfa820

// @f4 0x140dfa980
namespace f4m_140dfa980 {
struct Form_140dfa980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140dfa980
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140dfa980** form);

struct Functor_140dfa980
{
    const uint8_t* formType;
    Collector_140dfa980** collector;

    uint32_t operator()(Form_140dfa980** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140dfa980(Functor_140dfa980* self, Form_140dfa980** form)
{
    return (*self)(form);
}
}   // namespace f4m_140dfa980

// @f4 0x140dfae90
namespace f4m_140dfae90 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140dfae90(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dfae90

// @f4 0x140dfaee0
namespace f4m_140dfaee0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140dfaee0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140dfaee0

// @f4 0x140dfaf30
namespace f4m_140dfaf30 {
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    T* object;
};

void FUN_140023740(const uint32_t& handle, NiPointer<TESObjectREFR>& out);
void FUN_140dfe930(TESObjectREFR* ref, void* target);

struct TargetHolder
{
    void* target;
};

struct ResetFunctor
{
    TargetHolder** holder;
};

struct HandleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* begin()
    {
        uint32_t* first = 0;
        if (size)
            first = static_cast<uint32_t*>(data);
        return first;
    }

    uint32_t* end()
    {
        return size == 0 ? 0 : static_cast<uint32_t*>(data) + size;
    }

    int FUN_140dfaf30(ResetFunctor& functor);
};

int HandleArray::FUN_140dfaf30(ResetFunctor& functor)
{
    for (uint32_t handle : *this)
    {
        NiPointer<TESObjectREFR> ref;
        FUN_140023740(handle, ref);
        TESObjectREFR* refr = ref.object;
        if (refr)
        {
            FUN_140dfe930(refr, (*functor.holder)->target);
            refr->DecRefCount();
        }
    }
    return 1;
}
}   // namespace f4m_140dfaf30

// @f4 0x140dfaff0
namespace f4m_140dfaff0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140dfb640(void* element, void* first, void* second);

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
int FUN_140dfaff0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140dfb640(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140dfaff0
