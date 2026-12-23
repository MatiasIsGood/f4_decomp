// src/f4staging/f4blk_140590000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <type_traits>
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14059c0e0
namespace f4m_14059c0e0 {
struct BGSSceneActionPackage;
struct BGSScene;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct BGSSceneActionPackage
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned int m10; // +0x10
    unsigned char m14; // +0x14
    uint8_t pad15[0xb];
    unsigned int iCurrentPackIndex; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

struct BGSScene
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
};

struct Object3
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object4
{
    uint8_t pad0[0x300];
    Object5* m300; // +0x300
    uint8_t pad308[0x134];
    int m43c; // +0x43c
};

struct Object5
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object7
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ac90(void*, void*);
unsigned char FUN_14058e660(void*, void*, Object4*);
void* FUN_1405dcf60(void*, void*, int);
void* FUN_140e28f80(void*, Object4*, unsigned char);

void FUN_14059c0e0(BGSSceneActionPackage* apThis, BGSScene* apParentScene)
{
    char tmp;
    Object3* tmp2;
    apThis->m14 &= -2;
    void* result = FUN_1405dcf60(apParentScene->ma8, &tmp, apThis->m8);
    tmp2 = 0;
    FUN_14000ac90(result, &tmp2);
    void* value3 = 0;
    if (apThis->m38 != 0)
    {
        value3 = ((void**)apThis->m28)[(unsigned int)apThis->iCurrentPackIndex];
    }
    Object4* value18 = 0;
    void* value19 = tmp2;
    if (tmp2 != 0)
    {
        Object4* value13 = 0;
        Object6* value14 = (Object6*)tmp2;
        if (value3 != 0)
        {
            Object4* value11 = (Object4*)(tmp2->m1a == 0x41 ? tmp2 : 0);
            void* value12 = tmp2;
            if ((tmp2->m1a == 0x41 ? tmp2 : 0) != 0)
            {
                Object4* sub = (Object4*)(tmp2->m1a == 0x41 ? tmp2 : 0);
                void* value9 = tmp2;
                void* value10 = sub->m300;
                if (sub->m300 != 0 && (void*)sub->m300->m20 == (void*)value3)
                {
                    void* value5 = tmp2;
                    void* value6 = sub->m300;
                    unsigned char result3 = FUN_14058e660(apParentScene, value3, sub);
                    if (result3 == 0)
                    {
                        sub->m43c &= -2;
                        if ((((uint8_t)(apThis->m10 >> 7) & 1)) == 0)
                        {
                            FUN_140e28f80(value6, sub, 1);
                        }
                    }
                    value9 = value5;
                    value10 = value6;
                }
                value11 = sub;
                value12 = value9;
            }
            value13 = value11;
            value14 = (Object6*)value12;
        }
        Object7* sub2 = (Object7*)&value14->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
        value18 = value13;
        value19 = value14;
    }
}
}   // namespace f4m_14059c0e0

// @f4 0x14059c1d0
namespace f4m_14059c1d0 {
struct LoadContext;
struct SaveStream;

void FUN_140d06e20(SaveStream* stream, void* destination, uint32_t size, uint32_t count) throw();

// src: RTTI
struct BGSSceneActionPackage {
    void FUN_14059c1d0(LoadContext* context, SaveStream* stream) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t index;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

void FUN_1405977c0(BGSSceneActionPackage* package, LoadContext* context, SaveStream* stream) throw();

// Reads the selected index, keeps it inside the list, then lets the base loader continue.
void BGSSceneActionPackage::FUN_14059c1d0(LoadContext* context, SaveStream* stream) throw()
{
    FUN_140d06e20(stream, &index, 4, 4);
    if (index >= count) {
        index = count - 1;
    }
    FUN_1405977c0(this, context, stream);
}
}   // namespace f4m_14059c1d0

// @f4 0x14059c240
namespace f4m_14059c240 {
struct SceneWriteBuffer;
void FUN_140d0a110(SceneWriteBuffer* buffer, uint32_t capacity);

struct SceneWriteBuffer
{
    void* allocator;
    uint8_t* data;
    uint32_t capacity;
    uint32_t length;

    void WritePackageId(uint32_t id)
    {
        const uint32_t newLength = length + sizeof(id);
        if (newLength > capacity)
            FUN_140d0a110(this, newLength);
        memcpy(data + length, &id, sizeof(id));
        length = newLength;
    }
};

struct SceneActionPackage
{
    std::aligned_storage<0x20, 8>::type actionState;
    uint32_t packageId;
};

void FUN_140597830(const SceneActionPackage* action, SceneWriteBuffer* buffer);

void FUN_14059c240(const SceneActionPackage* action, SceneWriteBuffer* buffer)
{
    buffer->WritePackageId(action->packageId);
    FUN_140597830(action, buffer);
}
}   // namespace f4m_14059c240

// @f4 0x14059c2b0
namespace f4m_14059c2b0 {
// Resets the package action: the value at +0x20 to zero, then the scene action's own reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    void FUN_1405978d0();   // the scene action's own reset at slot 0B
    void FUN_1405978f0();   // the scene action's own reset at slot 0D
};

// src: RTTI (BGSSceneActionPackage); the fields are named by their offset
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    void FUN_14059c2b0();

    unsigned char unknown008[0x18];
    uint32_t unknown020;   // 020
};

void BGSSceneActionPackage::FUN_14059c2b0()
{
    unknown020 = 0;
    BGSSceneAction::FUN_1405978d0();
}
}   // namespace f4m_14059c2b0

// @f4 0x14059c370
namespace f4m_14059c370 {
class Actor;
class BGSScene;
class TESPackage;
class TESFile;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSSceneAction_59c370
{
public:
    virtual void dtr_BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy(BGSSceneAction_59c370* apAction);
    virtual bool QIsLooping();
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);
    virtual int GetActionType();
    virtual bool QActionCanEnd();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor);
    virtual void LoadGame(BGSScene* apScene, void* apBuffer);
    virtual void SaveGame(void* apBuffer);
    virtual void Revert(void* apBuffer);
    virtual void InitLoadGame(BGSScene* apScene, void* apBuffer);
    virtual void ResetActionData(BGSScene* apScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* apScene);
    virtual void StartAction(BGSScene* apScene);
    virtual void EndAction(BGSScene* apScene);
    virtual void CleanUpActionActor(BGSScene* apScene);
    virtual void UpdateAction(BGSScene* apScene);

    uint8_t pad08[0x18];
};

class BGSSceneActionPackage : public BGSSceneAction_59c370
{
public:
    struct CalculateCurrentScenePackageFunctor
    {
        BSContainer::ForEachResult operator()(TESPackage* apPackage);

        uint32_t iIndex;
        Actor* pActor;
    };

    struct PackagesArray : BSTArrayHeapAllocator, BSTArrayBase
    {
        TESPackage** begin()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data);
            return p;
        }

        TESPackage** end()
        {
            TESPackage** p;
            if (size == 0)
                p = nullptr;
            else
                p = static_cast<TESPackage**>(data) + size;
            return p;
        }
    };

    void CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor);

    uint32_t iCurrentPackIndex;
    uint8_t pad24[4];
    PackagesArray PackagesA;
};

extern "C" BSContainer::ForEachResult FUN_14059c430(BGSSceneActionPackage::CalculateCurrentScenePackageFunctor* func, TESPackage* package);

// src: PC_PDB_2019 0x14059c370
void BGSSceneActionPackage::CalculateCurrentScenePackage(BGSScene* apParentScene, Actor* apActor)
{
    CalculateCurrentScenePackageFunctor func;
    func.iIndex = 0;
    func.pActor = apActor;

    TESPackage** packageBegin;
    if (PackagesA.size == 0)
        packageBegin = nullptr;
    else
        packageBegin = static_cast<TESPackage**>(PackagesA.data);

    TESPackage** packageEnd;
    if (PackagesA.size == 0)
        packageEnd = nullptr;
    else
        packageEnd = static_cast<TESPackage**>(PackagesA.data) + PackagesA.size;

    for (TESPackage** package = packageBegin; package != packageEnd; ++package)
    {
        if (FUN_14059c430(&func, *package) != BSContainer::kContinue)
            break;
    }

    uint32_t index = func.iIndex;
    if (index < PackagesA.size)
    {
        iCurrentPackIndex = index;
    }
    else
    {
        EndAction(apParentScene);
        if (PackagesA.size != 0)
            iCurrentPackIndex = PackagesA.size - 1;
        else
            iCurrentPackIndex = 0;
    }
}
}   // namespace f4m_14059c370

// @f4 0x14059c430
namespace f4m_14059c430 {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
uint32_t FUN_14059c430(uint8_t *self,uint8_t *a1);
class AIProcess {
public:
    void SetCurrentPackage(TESPackage *, Actor *);
    int GetProcedureIndexRunning() const;
    void SetupNewPackage();
    void SetCommandType(COMMAND_TYPE);
    void StartNewPackage(Actor *, TESPackage *);
    void ClearCurrentDataforProcess(Actor *);
};
class Actor {
public:
    void EndInterruptPackage(bool);
    void RememberPackageStartLocation();
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool QualifyAsCurrentPackage(Actor *);
    void InitializeChosenPackage(Actor *);
};

extern uint8_t* DAT_143797790;

inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

uint32_t FUN_14059c430(uint8_t *self,uint8_t *a1)
{
    int64_t v1;
    uint8_t *v2;
    uint8_t *this_00;
    bool v3;
    bool v4;
    int v5;

    v3 = false;
    if (((a1 != (uint8_t *)0x0) && (v2 = *(uint8_t **)(self + 8), v2 != (uint8_t *)0x0)) && (*(int64_t *)(v2 + 0x300) != 0)) {
        v4 = ((TESPackage *)(a1))->QualifyAsCurrentPackage((Actor *)(v2));
        if (v4) {
            *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) = *(uint32_t *)(*(int64_t *)(self + 8) + 0x43c) | 1;
            v2 = *(uint8_t **)(self + 8);
            this_00 = *(uint8_t **)(v2 + 0x300);
            if (*(uint8_t **)(this_00 + 0x20) != a1) {
                if (!bit_3(*(uint32_t *)(v2 + 0x440))) {
                    ((Actor *)(v2))->EndInterruptPackage(false);
                }
                ((TESPackage *)(a1))->InitializeChosenPackage((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetCurrentPackage((TESPackage *)(a1), (Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->ClearCurrentDataforProcess((Actor *)(*(uint8_t **)(self + 8)));
                ((AIProcess *)(this_00))->SetupNewPackage();
                ((AIProcess *)(this_00))->StartNewPackage((Actor *)(*(uint8_t **)(self + 8)), (TESPackage *)(a1));
                ((AIProcess *)(this_00))->SetCommandType((COMMAND_TYPE)(0));
            }
            v1 = *(int *)(a1 + 0xc0);
            v5 = ((AIProcess *)(this_00))->GetProcedureIndexRunning();
            if (*(int *)((&DAT_143797790)[v1] + (int64_t)v5 * 4) == 0x37) {
                ((TESObjectREFR *)(*(uint8_t **)(self + 8)))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
                v3 = true;
            }
            else {
                ((Actor *)((uint8_t *)*(uint8_t **)(self + 8)))->RememberPackageStartLocation();
                v3 = true;
            }
            goto LAB_14059c536;
        }
    }
    *(int *)self = *(int *)self + 1;
LAB_14059c536:
    return (uint32_t)!v3;
}
}   // namespace f4m_14059c430

// @f4 0x14059c570
namespace f4m_14059c570 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14059c570(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14059c570

// @f4 0x14059c5a0
namespace f4m_14059c5a0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14059c5a0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14059c5a0

// @f4 0x14059c5c0
namespace f4m_14059c5c0 {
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
int FUN_14059c5c0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059c5c0

// @f4 0x14059c5f0
namespace f4m_14059c5f0 {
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
int FUN_14059c5f0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059c5f0

// @f4 0x14059c630
namespace f4m_14059c630 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059c630(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059c630

// @f4 0x14059c6b0
namespace f4m_14059c6b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14059c6b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059c6b0

// @f4 0x14059c740
namespace f4m_14059c740 {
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

bool FUN_14059c740(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059c740

// @f4 0x14059c790
namespace f4m_14059c790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14059c790(ManagedObject* const& object)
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
}   // namespace f4m_14059c790

// @f4 0x14059c810
namespace f4m_14059c810 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14059c810(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059c810

// @f4 0x14059c830
namespace f4m_14059c830 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14059c830(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059c830

// @f4 0x14059c8a0
namespace f4m_14059c8a0 {
class TESForm;
class FormEntryArray;

struct FormEntry14059c8a0 {
    TESForm* form;
};

struct FormTypeCollector14059c8a0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14059c8a0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14059c8a0(FormTypeCollector14059c8a0* collector, const FormEntry14059c8a0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14059c8a0

// @f4 0x14059c8e0
namespace f4m_14059c8e0 {
void FUN_1400115b0(void* apArg1);

int FUN_14059c8e0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14059c8e0

// @f4 0x14059c920
namespace f4m_14059c920 {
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
int FUN_14059c920(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14059c920

// @f4 0x14059c950
namespace f4m_14059c950 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool FUN_141b10f40(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void FUN_14059c950(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_14059c950

// @f4 0x14059c9c0
namespace f4m_14059c9c0 {
struct Item;
struct Context;

uint32_t FUN_14059c430(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14059c9c0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14059c430(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14059c9c0

// @f4 0x14059caa0
namespace f4m_14059caa0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_14059caa0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_14059caa0

// @f4 0x14059cb30
namespace f4m_14059cb30 {
// FUN_14059cb30: the pointer at +0x278 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14059cb30 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    void*    value;  // 278
};

Inner_14059cb30* FUN_14006b1f0();

void* FUN_14059cb30()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14059cb30

// @f4 0x14059cb50
namespace f4m_14059cb50 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14059cb50(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14059cb50(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14059cb50

// @f4 0x14059cc60
namespace f4m_14059cc60 {
__declspec(thread) extern volatile uint32_t DAT_146a8c9c0;

class BGSSceneAction
{
public:
    BGSSceneAction()
        : iActorID(-1)
        , iStartPhase(0)
        , iEndPhase(0)
        , unk10(0)
        , bBit0(false)
        , bBit1(false)
        , iFlags(0)
    {
    }

    virtual ~BGSSceneAction() {}

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t unk10;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint32_t iFlags : 30;
};

class BGSSceneActionTimer : public BGSSceneAction
{
public:
    BGSSceneActionTimer();

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

// src: PC_PDB_2019 0x14059cc60
BGSSceneActionTimer::BGSSceneActionTimer()
    : fSeconds(0.0f)
    , fMinSeconds(0.0f)
{
    uint32_t saved = DAT_146a8c9c0;
    bScriptEndRun = false;
    bRunEnd = false;
    fTimer = 0.0f;
    fCurrentSeconds = 0.0f;
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_14059cc60

// @f4 0x14059ccd0
namespace f4m_14059ccd0 {
// Object whose vtable is installed here (src: RTTI BGSSceneAction).
struct BGSSceneAction {
    const void* const* vtable;
};

// vtable of BGSSceneAction (src: RTTI .?AVBGSSceneAction@@)
extern const void* const DAT_142c6b658[];

// src: RTTI (constructor of BGSSceneAction with nothing to do but install its vtable)
void ConstructBGSSceneAction(BGSSceneAction* object)
{
    object->vtable = DAT_142c6b658;
}
}   // namespace f4m_14059ccd0

// @f4 0x14059ccf0
namespace f4m_14059ccf0 {
// src: PC_PDB_2019 0x14059ccf0

enum CHUNK_ID {
    CHUNK_ANAM = 0x4d414e41,
    CHUNK_SNAM = 0x4d414e53,
    CHUNK_TNAM = 0x4d414e54,
    CHUNK_SCQS = 0x53514353,
    CHUNK_INTV = 0x56544e49
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, uint64_t aulValue, unsigned int auiStart);
}

inline unsigned int HashTimerPtr(const void* apKey) {
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apKey), 0);
    return hash;
}

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
    virtual bool Load(TESFile* apFile);
    void SetQuestStage(unsigned short ausStage);
    inline void SetStageID(unsigned short ausStageID);

    float fSeconds;
    float fMinSeconds;
    float fTimer;
    bool bScriptEndRun;
    bool bRunEnd;
    float fCurrentSeconds;
};

struct TimerStageEntry {
    const BGSSceneActionTimer* key;
    unsigned short value;
    TimerStageEntry* next;
};

struct NoOpPreviousValueFunctor {
};

extern bool FUN_14059db20(
    void* apTable,
    TimerStageEntry* apEntries,
    unsigned int auiHash,
    const BGSSceneActionTimer* const& arKey,
    const unsigned short& arValue,
    NoOpPreviousValueFunctor& arPrev);
extern void FUN_14059e700(void* apTable);

struct TimerStageMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TimerStageEntry* sentinel;
    uint64_t allocatorPad;
    TimerStageEntry* entries;
};

extern unsigned short DAT_142cbbbc0;
extern TimerStageMap DAT_143714aa8;

inline void BGSSceneActionTimer::SetStageID(unsigned short ausStageID) {
    if (ausStageID != DAT_142cbbbc0) {
        const BGSSceneActionTimer* key = this;
        const unsigned int hash = HashTimerPtr(key);
        NoOpPreviousValueFunctor prev;
        while (!FUN_14059db20(&DAT_143714aa8, DAT_143714aa8.entries, hash, key, ausStageID, prev)) {
            FUN_14059e700(&DAT_143714aa8);
        }
    } else {
        const unsigned int hash = HashTimerPtr(this);
        TimerStageEntry* table = DAT_143714aa8.entries;
        if (table) {
            TimerStageEntry* entry = &table[hash & (DAT_143714aa8.capacity - 1)];
            if (entry->next != 0) {
                TimerStageEntry* end = DAT_143714aa8.sentinel;
                TimerStageEntry* prev = 0;
                do {
                    if (entry->key == this) {
                        TimerStageEntry* next = entry->next;
                        if (next == end) {
                            if (prev) {
                                prev->next = end;
                            }
                            entry->next = 0;
                            ++DAT_143714aa8.freeCount;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(TimerStageEntry), next, sizeof(TimerStageEntry));
                            next->next = 0;
                            ++DAT_143714aa8.freeCount;
                        }
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}

bool BGSSceneActionTimer::Load(TESFile* apFile) {
    bool loaded = BGSSceneAction::Load(apFile);
    bool done = false;
    while (!done && loaded) {
        apFile->NextChunk();
        switch (apFile->GetTESChunk()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_SNAM:
            apFile->GetChunkData(&fSeconds, sizeof(fSeconds));
            fMinSeconds = fSeconds;
            break;
        case CHUNK_TNAM:
            apFile->GetChunkData(&fMinSeconds, sizeof(fMinSeconds));
            break;
        case CHUNK_SCQS: {
            unsigned short usquestStage;
            apFile->GetChunkData(&usquestStage, sizeof(usquestStage));
            SetQuestStage(usquestStage);
            break;
        }
        case CHUNK_INTV: {
            unsigned short usstageID = DAT_142cbbbc0;
            apFile->GetChunkData(&usstageID, sizeof(usstageID));
            SetStageID(usstageID);
            break;
        }
        default:
            break;
        }
    }
    return loaded;
}
}   // namespace f4m_14059ccf0

// @f4 0x14059cf60
namespace f4m_14059cf60 {
extern uint16_t DAT_142cbbbc0;

void FUN_140597750(void*);
void FUN_14059d080(void*, uint32_t);

void FUN_14059cf60(void* object)
{
    FUN_140597750(object);
    FUN_14059d080(object, DAT_142cbbbc0);
}
}   // namespace f4m_14059cf60

// @f4 0x14059cf90
namespace f4m_14059cf90 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

struct Object
{
	char pad00[0x20];
	unsigned int u20;
	unsigned int u24;
};

void FUN_140597760();
unsigned short FUN_14059cfe0(Arg1*);
void FUN_14059d080(Object*, unsigned int);

void FUN_14059cf90(Object* apThis, Arg1* apArg1)
{
	FUN_140597760();
	apThis->u20 = apArg1->u20;
	unsigned int v0 = apArg1->u20;
	unsigned short r1 = FUN_14059cfe0(apArg1);
	FUN_14059d080(apThis, (unsigned short)r1);
	unsigned int v1 = apArg1->u24;
	apThis->u24 = v1;
}
}   // namespace f4m_14059cf90

// @f4 0x14059cfe0
namespace f4m_14059cfe0 {
// src: RTTI (class key)
class BGSSceneActionTimer;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const uint16_t DAT_142cbbbc0;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the quest-stage hash table.  src: reasoned (key, value, next: 24 bytes)
struct QuestStageEntry {
    const BGSSceneActionTimer* key;
    uint16_t value;
    QuestStageEntry* next;
};

// A hash table from scene action timer to quest stage.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct QuestStageMap {
    QuestStageEntry* Find(const BGSSceneActionTimer* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        QuestStageEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    QuestStageEntry* sentinel;
    uint64_t pad20;
    QuestStageEntry* entries;
};

// The quest stage of each scene action timer.  src: reasoned (read by GetQuestStage)
extern QuestStageMap DAT_143714aa0;

// src: RTTI
class BGSSceneActionTimer {
public:
    uint16_t GetQuestStage() const;
};

// The quest stage this timer action sets, or the no-stage value.  src: modding community (Buffout 4 PDB)
uint16_t BGSSceneActionTimer::GetQuestStage() const
{
    uint16_t result = DAT_142cbbbc0;
    QuestStageEntry* entry = DAT_143714aa0.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_14059cfe0
