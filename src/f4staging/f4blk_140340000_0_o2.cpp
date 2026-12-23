// src/f4staging/f4blk_140340000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403400a0
namespace f4m_1403400a0 {
extern unsigned __int64 DAT_1459d6fd0;

extern "C" bool FUN_14033fc50(void* ref);
extern "C" void FUN_14033fce0(void* a1, void* a2, void* a3, void* a4);
extern "C" void* FUN_141b94b00(void* obj);
extern "C" unsigned int FUN_1403416b0(void* a1, void* a2);
extern "C" void FUN_141ba3be0(void* a1, void* a2);
extern "C" bool FUN_141d70a50(void* world, void* obj, bool a3, bool a4, unsigned int a5, bool a6, void* a7);

struct RefVTable
{
    char pad0[8];
    void (*DeleteThis)(void* self);
    char pad1[0x460 - 0x10];
    void* (*Get3D)(void* self);
};
struct RefObj
{
    RefVTable* vtbl;
    long refCount;
};
struct CallbackVTable
{
    char pad[0x1d0];
    void (*callback)(void* self, void* obj, bool flag);
};
struct CallbackObj
{
    CallbackVTable* vtbl;
};
struct Capture
{
    void* field0;
    void** field8;
    void* field10;
    char* field18;
    CallbackObj** field20;
    void* field28;
    void** field30;
};

// <lambda_967a31034e3e0bb2cabbe4becbf0a191>::operator()  // src: PC_PDB_2019 0x1403400a0
int FUN_1403400a0(Capture* cap, RefObj* ref)
{
    if ((unsigned __int64)ref == DAT_1459d6fd0)
        return 1;
    if (FUN_14033fc50(ref))
    {
        FUN_14033fce0(cap->field0, *cap->field8, cap->field10, ref);
        return 1;
    }
    if (*cap->field18 == 0 || ref == *cap->field8)
        return 1;
    if (ref->vtbl->Get3D(ref) == nullptr)
        return 1;
    void* model = ref->vtbl->Get3D(ref);
    ref = (RefObj*)FUN_141b94b00(model);
    if (ref != nullptr)
        _InterlockedIncrement(&ref->refCount);
    CallbackObj* cb = *cap->field20;
    cb->vtbl->callback(cb, ref, true);
    struct EmptyFunctor { char unused; } functor = {};
    FUN_1403416b0(*(CallbackObj**)cap->field20, &functor);
    FUN_141ba3be0(ref, cap->field28);
    void* world = *cap->field30;
    FUN_141d70a50(world, ref, true, true, 0, true, nullptr);
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
        ref->vtbl->DeleteThis(ref);
    return 1;
}
}   // namespace f4m_1403400a0

// @f4 0x1403402d0
namespace f4m_1403402d0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int FUN_1403402d0(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace f4m_1403402d0

// @f4 0x140340300
namespace f4m_140340300 {
struct VirtualObject_140340300 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int FUN_140340300(VirtualObject_140340300* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace f4m_140340300

// @f4 0x140340340
namespace f4m_140340340 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int FUN_140340340(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace f4m_140340340

// @f4 0x140340370
namespace f4m_140340370 {
struct VirtualObject {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int FUN_140340370(VirtualObject* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace f4m_140340370

// @f4 0x1403403d0
namespace f4m_1403403d0 {
extern "C" bool FUN_14033fc50(void* self);
extern "C" bool FUN_14033e320(void* self, void* a);
extern "C" void FUN_14033fce0(void* a, void* b, void* c, void* d);
extern "C" void* DAT_1459d6fd0;

struct Cls_1403403d0 {
    void** unk00;
    void* unk08;
    void** unk10;
};

extern "C" int FUN_1403403d0(Cls_1403403d0* self, void* arg)
{
    if (arg != nullptr && arg != DAT_1459d6fd0) {
        if (FUN_14033fc50(arg)) {
            if (FUN_14033e320(arg, *self->unk00)) {
                FUN_14033fce0(self->unk08, *self->unk00, *self->unk10, arg);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403403d0

// @f4 0x140340450
namespace f4m_140340450 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140340450(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140340450

// @f4 0x1403404d0
namespace f4m_1403404d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403404d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403404d0

// @f4 0x140340550
namespace f4m_140340550 {
extern void* DAT_1458d08a8;

void FUN_1400f2bb0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140340550(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_1400f2bb0(static_cast<char*>(DAT_1458d08a8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140340550

// @f4 0x1403405e0
namespace f4m_1403405e0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1403405e0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403405e0

// @f4 0x140340600
namespace f4m_140340600 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140340600(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140340600

// @f4 0x140340690
namespace f4m_140340690 {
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

bool FUN_140340690(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140340690

// @f4 0x1403406e0
namespace f4m_1403406e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403406e0(ManagedObject* const& object)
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
}   // namespace f4m_1403406e0

// @f4 0x140340780
namespace f4m_140340780 {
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

extern Dispatcher* DAT_1458d08a8;

void FUN_1400ee8d0(DispatchSink* sink, Record* record);

bool FUN_140340780(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a8;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee8d0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140340780

// @f4 0x1403407d0
namespace f4m_1403407d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a8;

void FUN_1400ee8d0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1403407d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a8);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee8d0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1403407d0

// @f4 0x140340870
namespace f4m_140340870 {
class TESForm;
class FormEntryArray;

struct FormEntry140340870 {
    TESForm* form;
};

struct FormTypeCollector140340870 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140340870* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140340870(FormTypeCollector140340870* collector, const FormEntry140340870& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140340870

// @f4 0x1403408b0
namespace f4m_1403408b0 {
void FUN_1400115b0(void* apArg1);

int FUN_1403408b0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1403408b0

// @f4 0x1403408d0
namespace f4m_1403408d0 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_1403408d0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403408d0

// @f4 0x140340930
namespace f4m_140340930 {
class MemoryManager;
class BSXFlags;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* FUN_141cade40(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* FUN_140340930()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_141cade40(storage);
    }
    return nullptr;
}
}   // namespace f4m_140340930

// @f4 0x1403409c0
namespace f4m_1403409c0 {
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
int FUN_1403409c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1403409c0

// @f4 0x1403409f0
namespace f4m_1403409f0 {
extern "C" void* FUN_140153690(void* obj, int32_t idx);
extern "C" void FUN_1401549f0(uint32_t* outId, void* res);
extern "C" void* FUN_140152c90(uint32_t id);

union Elem_1403409f0 { uint32_t id; void* ptr; };
struct Ctx_1403409f0 { void* obj; uint32_t* outId; };

struct Array_1403409f0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_1403409f0* Data() const { return static_cast<Elem_1403409f0*>(data); }

    Elem_1403409f0* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_1403409f0));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_1403409f0* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_1403409f0));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx_1403409f0* ctx, bool fastRemove);
};

struct EndIter_1403409f0 {
    Elem_1403409f0* ptr;
    EndIter_1403409f0(const Array_1403409f0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1403409f0() {}
};

// Resolves stored handle entries and removes entries that fail to resolve.
// src: PC_PDB_2019 0x1403409f0
void Array_1403409f0::ForEachRemovable(Ctx_1403409f0* ctx, bool fastRemove) {
    Elem_1403409f0* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1403409f0(this).ptr && result == 1) {
        uint32_t val = it->id;
        uint32_t* outId = ctx->outId;
        void* obj = ctx->obj;
        *outId = val;
        bool removeItem = false;
        if (val != 0 && obj != 0) {
            void* tmp = FUN_140153690(obj, -1);
            FUN_1401549f0(outId, tmp);
            void* resolved = FUN_140152c90(*outId);
            it->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1403409f0

// @f4 0x140340c30
namespace f4m_140340c30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140340c30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340c30

// @f4 0x140340c80
namespace f4m_140340c80 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140340c80(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340c80

// @f4 0x140340cd0
namespace f4m_140340cd0 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140340cd0(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, uint32_t start, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340cd0

// @f4 0x140340d20
namespace f4m_140340d20 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140340d20(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340d20

// @f4 0x140340d70
namespace f4m_140340d70 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_140340d70(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, uint32_t start, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340d70

// @f4 0x140340dc0
namespace f4m_140340dc0 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_140340dc0(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140340dc0

// @f4 0x140340e10
namespace f4m_140340e10 {
class RefObject
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct RefPtr
{
    RefObject* object;

    RefPtr(const RefPtr& other)
    {
        RefObject* incoming = other.object;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
    ~RefPtr()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct RefVisitor
{
    int FUN_1403401f0(RefPtr item);
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPtr* begin()
    {
        RefPtr* first = 0;
        if (size)
            first = static_cast<RefPtr*>(data);
        return first;
    }
    RefPtr* end()
    {
        RefPtr* last = 0;
        if (size)
            last = static_cast<RefPtr*>(data) + size;
        return last;
    }

    int FUN_140340e10(RefVisitor& visitor);
};

int RefArray::FUN_140340e10(RefVisitor& visitor)
{
    int result = 1;
    RefPtr* it = begin();
    RefPtr* const& current = it;
    for (RefPtr* last = end(); it != last; ++it)
    {
        result = visitor.FUN_1403401f0(*current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140340e10

// @f4 0x140340fb0
namespace f4m_140340fb0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct LockedItemVisitor;

uint32_t FUN_1403400a0(LockedItemVisitor* visitor, void* item) throw();  // visits one item

struct LockedItemArrayOwner {
    char pad00[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;

    void* GetItem(int index) const { return static_cast<void**>(allocator.data)[index]; }
    uint32_t VisitItemsReverse(LockedItemVisitor* visitor);
};

// src: reasoned name (visits the items from last to first under the lock until the visitor stops)
uint32_t LockedItemArrayOwner::VisitItemsReverse(LockedItemVisitor* visitor)
{
    BSAutoLock guard(&lock);
    uint32_t result = 1;
    for (int i = base.size - 1; i >= 0 && result == 1; --i) {
        result = FUN_1403400a0(visitor, GetItem(i));
    }
    return result;
}
}   // namespace f4m_140340fb0
