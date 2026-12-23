// src/f4staging/f4blk_140510000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x140513040
namespace f4m_140513040 {
extern "C" void FUN_140514700(void* a, void* b);

struct Arg_140513040 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint8_t unk12[0x12];
    uint16_t unk24;
};

extern "C" int FUN_140513040(void* self, Arg_140513040* arg)
{
    struct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } local;
    uint32_t flags;
    uint64_t a = *reinterpret_cast<uint64_t*>(self);
    uint64_t b = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    local.unk08 = reinterpret_cast<uint64_t>(arg);
    local.unk00 = a;
    local.unk10 = b;
    flags = arg->unk24 & 7;
    FUN_140514700(&flags, &local);
    return 1;
}
}   // namespace f4m_140513040

// @f4 0x1405130b0
namespace f4m_1405130b0 {
struct RefObj {
    virtual void Release(uint32_t flag);
    uint32_t refCount;
};

struct Param {
    uint32_t value;
};

struct Form;
struct Handle;
Form* FUN_14013f6b0(const Handle* h, uint32_t idx) throw();

struct Handle {
    void* data;
    RefObj* ref;
    ~Handle() throw() {
        RefObj* p = ref;
        if (p) {
            if (_InterlockedDecrement((long*)&p->refCount) == 0) {
                p->Release(1);
            }
        }
    }
};

struct SubB {
    void* pad0;
    void* pad8;
    void* pad10;
    void* item;
};

struct SubA {
    void* ptr;
};

struct Context {
    SubA* a;
    SubB* b;
    char* buf;
};

struct Form {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

void* FUN_14008a430(void*) throw();
Handle FUN_1402f7b50(void* a, void* b) throw();

int FUN_1405130b0(Context* ctx, Param idx)
{
    void* item = ctx->b->item;
    void* ptr = ctx->a->ptr;
    Form* form = FUN_14013f6b0(&FUN_1402f7b50(ptr, FUN_14008a430(item)), idx.value);
    if (form) {
        strcat_s(ctx->buf, 0x104, " - Worn: ");
        strcat_s(ctx->buf, 0x104, form->GetName());
    } else {
        strcat_s(ctx->buf, 0x104, " - Worn");
    }
    return 1;
}
}   // namespace f4m_1405130b0

// @f4 0x140513190
namespace f4m_140513190 {
struct TESQuest;

// src: PDB 1.10.155
struct QUEST_STAGE_DATA
{
    uint16_t usIndex;
    uint8_t ucFlags;
};

// src: PDB 1.10.155
struct TESQuestStage
{
    char pad00[0x18];
    QUEST_STAGE_DATA m_Data;
};

// src: PDB 1.10.155
struct BSStringT
{
    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;

    const char* Get() const
    {
        return m_data ? m_data : "";
    }
};

extern "C" {
    extern const char DAT_142c4bde0[];  // "%u"
    extern const char DAT_142c9b448[];  // "(done)\t"
    extern const char DAT_142c9b450[];  // "(current)\t"
    extern const char DAT_142c9b460[];  // "(not set)\t"
    extern void* DAT_1458e0ae0;         // ConsoleLog*

    void* FUN_1405f8ef0(TESQuestStage* stage, uint32_t index);
    bool FUN_140044040(BSStringT* str, const char* src, uint32_t maxLen);
    uint32_t FUN_1405d76d0(TESQuest* quest);
    int FUN_1400431d0(char* buffer, size_t maxLen, const char* format, ...);
    BSStringT* FUN_14006e150(BSStringT* str, const char* append);
    void FUN_141262e90(void* consoleLog, const char* text);
}

// src: PC_PDB_2019 0x140513190
struct Lambda_140513190
{
    BSStringT* line;
    char (*buf)[260];
    TESQuest* pquest;

    int FUN_140513190(TESQuestStage* apStage);
};

// src: PC_PDB_2019 0x140513190
int Lambda_140513190::FUN_140513190(TESQuestStage* apStage)
{
    FUN_1405f8ef0(apStage, 0);
    uint32_t index = 0;
    do
    {
        FUN_140044040(line, "", 0);

        if ((apStage->m_Data.ucFlags & 1) != 0)
        {
            FUN_140044040(line, DAT_142c9b448, 0);
        }
        else
        {
            uint32_t stage = apStage->m_Data.usIndex;
            if (FUN_1405d76d0(pquest) == stage)
            {
                FUN_140044040(line, DAT_142c9b450, 0);
            }
            else
            {
                FUN_140044040(line, DAT_142c9b460, 0);
            }
        }

        FUN_1400431d0(*buf, sizeof(*buf), DAT_142c4bde0, apStage->m_Data.usIndex);
        FUN_14006e150(line, *buf);

        const char* text = line->Get();
        FUN_141262e90(DAT_1458e0ae0, text);

        ++index;
    } while (FUN_1405f8ef0(apStage, index) != nullptr);

    return 1;
}
}   // namespace f4m_140513190

// @f4 0x140513400
namespace f4m_140513400 {
// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* FUN_1401b2e10() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. A visitor that lists a quest's objectives on the console.
class PrintObjectiveVisitor {
public:
    uint32_t FUN_140513400(BGSQuestObjective* objective);
};

// Prints "<index> <text> <state>" for the objective and asks for the next one.
uint32_t PrintObjectiveVisitor::FUN_140513400(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    DAT_1458e0ae0->FUN_141262e90("%u %s %s", objective->index, objective->FUN_1401b2e10(), stateName);
    return 1;
}
}   // namespace f4m_140513400

// @f4 0x140513480
namespace f4m_140513480 {
// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// src: modding community (BGSQuestObjective: index at +0x1c, state at +0x1f)
class BGSQuestObjective {
public:
    const char* FUN_1401b2e10() const;  // the display text, without a leading "<ID=...>" tag

    bool IsCompleted() const { return state == 2 || state == 3; }
    bool IsDisplayed() const { return state == 1 || state == 5; }

    char unk00[0x1c];
    uint16_t index;  // 1c
    uint8_t unk1e;   // 1e
    uint8_t state;   // 1f  1 displayed, 2/3 completed, 5 displayed after failing
};

// src: reasoned name. Lists one quest objective on the console, as the visitor at 0x140513400 does.
uint32_t FUN_140513480(BGSQuestObjective* objective)
{
    const char* stateName;
    if (objective->IsCompleted()) {
        stateName = "COMPLETED";
    } else {
        stateName = objective->IsDisplayed() ? "DISPLAYED" : "DORMANT";
    }
    const char* text = objective->FUN_1401b2e10();
    DAT_1458e0ae0->FUN_141262e90("%u %s %s", objective->index, text, stateName);
    return 1;
}
}   // namespace f4m_140513480

// @f4 0x140513520
namespace f4m_140513520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140513520(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140513520

// @f4 0x1405135a0
namespace f4m_1405135a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1405135a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405135a0

// @f4 0x140513620
namespace f4m_140513620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140513620(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140513620

// @f4 0x1405136a0
namespace f4m_1405136a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405136a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405136a0

// @f4 0x140513720
namespace f4m_140513720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140513720(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140513720

// @f4 0x1405137b0
namespace f4m_1405137b0 {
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

bool FUN_1405137b0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405137b0

// @f4 0x140513800
namespace f4m_140513800 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140513800(ManagedObject* const& object)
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
}   // namespace f4m_140513800

// @f4 0x1405138a0
namespace f4m_1405138a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405138a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405138a0

// @f4 0x1405138c0
namespace f4m_1405138c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405138c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405138c0

// @f4 0x1405138f0
namespace f4m_1405138f0 {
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

bool FUN_1405138f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405138f0

// @f4 0x140513940
namespace f4m_140513940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140513940(ManagedObject* const& object)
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
}   // namespace f4m_140513940

// @f4 0x1405139e0
namespace f4m_1405139e0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1405139e0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1405139e0

// @f4 0x140513a00
namespace f4m_140513a00 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140513a00(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_140513a00

// @f4 0x140513a30
namespace f4m_140513a30 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140513a30(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140513a30

// @f4 0x140513a50
namespace f4m_140513a50 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140513a50(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140513a50

// @f4 0x140513af0
namespace f4m_140513af0 {
class TESForm;
class FormEntryArray;

struct FormEntry140513af0 {
    TESForm* form;
};

struct FormTypeCollector140513af0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry140513af0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140513af0(FormTypeCollector140513af0* collector, const FormEntry140513af0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140513af0

// @f4 0x140513b30
namespace f4m_140513b30 {
void FUN_1400115b0(void* apArg1);

int FUN_140513b30(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140513b30

// @f4 0x140513be0
namespace f4m_140513be0 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool FUN_1401a6c20(uint32_t unk) const;
    uint16_t FUN_1401a61d0() const;

    TESBoundObject* object;
    InventoryStack* stackData;
};

// An object and how many of it there are.
struct ObjectCount {
    uint32_t count;
    TESBoundObject* object;
};

// What is looked for and what was learnt about it.
struct ObjectQuery {
    TESBoundObject* object;
    bool found;
    bool unk09;
    uint16_t unk0A;
};

// Fills an inventory item from an object count and notes whether it is the object that is looked for.
struct FillItemAndCheck {
    uint32_t FUN_140513be0(const ObjectCount* source) const;

    // Makes the item hold the counted object; an item always holds at least one.
    static void Fill(BGSInventoryItem& item, const ObjectCount& source)
    {
        uint32_t count = source.count;
        item.object = source.object;
        if (item.stackData) {
            item.stackData->count = count < 1 ? 1 : count;
        }
    }

    // Notes what the query wants to know when the item holds the object that is looked for; answers 0 then, else 1.
    static uint32_t Check(const BGSInventoryItem& item, ObjectQuery& query)
    {
        uint32_t result = 1;
        if (item.object == query.object) {
            query.found = true;
            query.unk09 = item.FUN_1401a6c20(0);
            query.unk0A = item.FUN_1401a61d0();
            result = 0;
        }
        return result;
    }

    BGSInventoryItem* item;
    ObjectQuery* query;
};

// Returns 1 to go on and 0 once the object that is looked for has been filled in.
uint32_t FillItemAndCheck::FUN_140513be0(const ObjectCount* source) const
{
    uint32_t result = 1;
    if (source) {
        Fill(*item, *source);
        result = Check(*item, *query);
    }
    return result;
}
}   // namespace f4m_140513be0

// @f4 0x140513d40
namespace f4m_140513d40 {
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
int FUN_140513d40(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140513d40

// @f4 0x140513e40
namespace f4m_140513e40 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140513e40(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140513e40

// @f4 0x140513f20
namespace f4m_140513f20 {
class TestTarget;

// src: reasoned name. One 0x58-byte entry; the walk only looks at its first field.
struct WideEntry {
    void* key;                 // 00
    char unk08[0x58 - 0x08];   // 08
};

// src: reasoned name. The object the entries are tested against.
class TestTarget {
public:
    bool FUN_140ca6d90(void* key);  // whether the target accepts the key
};

// src: reasoned name. A visitor holding a pointer to the target pointer.
struct RejectKeyVisitor {
    TestTarget** target;  // 00
};

// src: reasoned name. A scrap-allocator array of wide entries (block at +8, count at +0x18).
class WideEntryArray {
public:
    uint32_t FUN_140513f20(RejectKeyVisitor& visitor);

    void* heap;         // 00
    WideEntry* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Walks the entries while the target rejects their keys; returns 0 at the first key it accepts, 1 otherwise.
uint32_t WideEntryArray::FUN_140513f20(RejectKeyVisitor& visitor)
{
    WideEntry* it = size == 0 ? 0 : data;
    WideEntry* end = size == 0 ? 0 : data + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = !(*visitor.target)->FUN_140ca6d90(it->key);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140513f20

// @f4 0x140513fb0
namespace f4m_140513fb0 {
// src: PC_PDB_2019 (localized string accessor)
class BGSLocalizedString {
public:
    const char* QString() const;

private:
    BSFixedString text;
};

class TESQuest;
struct TESQuestTarget;

// src: PC_PDB_2019 (class name); fields named for the objective data they hold
class BGSQuestObjective {
public:
    // src: reasoned from the console labels for these objective states
    enum State {
        Displayed = 1,
        Completed = 2,
        CompletedAndDisplayed = 3,
        FailedAndDisplayed = 5
    };

    BGSLocalizedString displayText;
    TESQuest* ownerQuest;
    TESQuestTarget** targets;
    uint32_t targetCount;
    uint16_t index;
    uint8_t flags;
    uint8_t state;
};

// src: PC_PDB_2019 (console logging method)
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

// src: PC_PDB_2019 (console singleton)
extern ConsoleLog* DAT_1458e0ae0;

namespace BSContainer {
    // src: PC_PDB_2019 (result type); enumerator named for traversal behavior
    enum ForEachResult { Continue = 1 };
}

// src: PC_PDB_2019 (const iterator type used by BSTArray)
template <class T>
class BSTArrayConstIterator {
public:
    static BSTArrayConstIterator Begin(const BSTArray<T, BSTArrayHeapAllocator>& array)
    {
        if (array.size == 0)
            return BSTArrayConstIterator();

        BSTArrayConstIterator begin = { static_cast<const T*>(array.data) };
        return begin;
    }

    const T* item;
};

// src: PC_PDB_2019 0x140513fb0
BSContainer::ForEachResult FUN_140513fb0(
    const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& objectives)
{
    typedef BSTArrayConstIterator<BGSQuestObjective*> Iterator;
    Iterator current = Iterator::Begin(objectives);
    BGSQuestObjective* const* end;
    if (objectives.size == 0)
        end = nullptr;
    else
        end = static_cast<BGSQuestObjective* const*>(objectives.data) + objectives.size;

    for (; current.item != end; ++current.item) {
        const BGSQuestObjective* objective = *current.item;
        const uint8_t state = objective->state;
        const char* status;
        // Q14: Compare the two adjacent completed states as a byte range.
        if (static_cast<uint8_t>(state - BGSQuestObjective::Completed) <=
            BGSQuestObjective::CompletedAndDisplayed - BGSQuestObjective::Completed)
            status = "COMPLETED";
        else
            status = state == BGSQuestObjective::Displayed || state == BGSQuestObjective::FailedAndDisplayed
                ? "DISPLAYED"
                : "DORMANT";

        const char* text = objective->displayText.QString();
        DAT_1458e0ae0->PrintLine("%u %s %s", static_cast<unsigned int>(objective->index), text, status);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140513fb0
