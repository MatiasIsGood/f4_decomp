// src/f4staging/f4blk_140010000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14001b0c0
namespace f4m_14001b0c0 {
void FUN_140011500(void*);

int FUN_14001b0c0(void** self)
{
    FUN_140011500(*self);
    return 1;
}
}   // namespace f4m_14001b0c0

// @f4 0x14001b0f0
namespace f4m_14001b0f0 {
void FUN_1400115b0(void*);

int FUN_14001b0f0(void** self)
{
    FUN_1400115b0(*self);
    return 1;
}
}   // namespace f4m_14001b0f0

// @f4 0x14001b790
namespace f4m_14001b790 {
extern float DAT_1436cc468;
extern float DAT_1436cc480;
extern float DAT_1436cc498;

extern "C" void FUN_140e3bc40(void* sink, void* owner, uint32_t flags, uint32_t extra);

struct Owner300 {
    char pad[0x300];
    void* sink;
};

void FUN_14001b790(Owner300* self, float value)
{
    uint32_t flags = 0x41;
    if (value > DAT_1436cc468)
        flags = 0x81;
    else if (value > DAT_1436cc480)
        flags = 0x1001;
    else if (value > DAT_1436cc498)
        flags = 0x2001;

    void* sink = self->sink;
    if (sink)
        FUN_140e3bc40(sink, self, flags, 0);
}
}   // namespace f4m_14001b790

// @f4 0x14001b8e0
namespace f4m_14001b8e0 {
extern void* DAT_1458ceb30;
extern void* DAT_1458ceb28;
bool FUN_14124e7f0(void*, int);

struct Obj {
    char pad[0x4c];
    char field4c;
};

bool FUN_14001b8e0()
{
    Obj* p = (Obj*)DAT_1458ceb30;
    if (p->field4c != 0 || FUN_14124e7f0(DAT_1458ceb28, 0xc))
        return true;
    return false;
}
}   // namespace f4m_14001b8e0

// @f4 0x14001b920
namespace f4m_14001b920 {
extern "C" bool FUN_14248afc0(void*, bool);
extern "C" bool FUN_142489490(void*, float*);

struct Vec3 {
    float x, y, z;
    void FUN_14001b920(float target, bool flag);
};

void Vec3::FUN_14001b920(float target, bool flag)
{
    Vec3 v = *this;
    if (FUN_14248afc0(this, true) || flag)
        v.z = target;
    else {
        float out;
        if (FUN_142489490(this, &out))
            v.z = out;
    }
    *this = v;
}
}   // namespace f4m_14001b920

// @f4 0x14001b9c0
namespace f4m_14001b9c0 {
struct R { char pad[4]; uint32_t d; };
extern "C" R* FUN_14001a300(void*, int*);
extern void* DAT_1458ceb20;

int FUN_14001b9c0(void* self, int* a, int* b)
{
    int v;
    v = *a;
    R* r1 = FUN_14001a300(DAT_1458ceb20, &v);
    v = *b;
    R* r2 = FUN_14001a300(DAT_1458ceb20, &v);
    uint32_t d1 = r1 ? r1->d : 0xffffffffu;
    uint32_t d2 = r2 ? r2->d : 0xffffffffu;
    int r = 0;
    if (d1 > d2) {
        r = 1;
    } else {
        if (d2 > d1) r = -1;
    }
    return r;
}
}   // namespace f4m_14001b9c0

// @f4 0x14001ba50
namespace f4m_14001ba50 {
extern "C" int FUN_14001b9c0(void*, void*, void*);

int FUN_14001ba50(int* self, int* a)
{
    int v1 = *a;
    int v2 = *self;
    return FUN_14001b9c0(0, &v2, &v1);
}
}   // namespace f4m_14001ba50

// @f4 0x14001bc00
namespace f4m_14001bc00 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14001bc00(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14001bc00

// @f4 0x14001bc80
namespace f4m_14001bc80 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14001bc80(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14001bc80

// @f4 0x14001bd30
namespace f4m_14001bd30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14001bd30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14001bd30

// @f4 0x14001bd80
namespace f4m_14001bd80 {
struct AnimationSingleton;

// Singleton instance pointer for the animation entry database.
extern AnimationSingleton* DAT_1438ccfd0;

// Forces the given entry to load. // src: PDB 1.10.155
extern void FUN_1400041b0(void* aDatabase, void* aEntry);

// State word of a resource entry. // src: PDB 1.10.155
struct EntryCtrl
{
    volatile unsigned int Value;
};

// BSResource::EntryBase layout up to the state word. // src: PDB 1.10.155
struct ResourceEntry
{
    char Reserved[0xC];
    EntryCtrl Ctrl;
};

// Handle holding a pointer to its resource entry. // src: PDB 1.10.155
struct EntryHandle
{
    ResourceEntry* pEntry;
};

// Entry database embedded in the animation singleton. // src: PDB 1.10.155
struct EntryDBBase
{
    char Opaque[1];
};

// Animation database singleton layout. // src: PDB 1.10.155
struct AnimationSingleton
{
    char Reserved[0x100];
    EntryDBBase Database;
};

// Lambda helper for BGSProcedureRange: force-loads entries still in a
// pending state, then reports success. // src: PDB 1.10.155
bool FUN_14001bd80(const EntryHandle* aHandle)
{
    AnimationSingleton* instance = DAT_1438ccfd0;
    ResourceEntry* entry = aHandle->pEntry;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        void* db = &instance->Database;
        FUN_1400041b0(db, entry);
        (void)entry->Ctrl.Value;
    }
    return true;
}
}   // namespace f4m_14001bd80

// @f4 0x14001be00
namespace f4m_14001be00 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14001be00(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14001be00

// @f4 0x14001be20
namespace f4m_14001be20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14001be20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14001be20

// @f4 0x14001beb0
namespace f4m_14001beb0 {
class TESForm;
class FormEntryArray;

struct FormEntry14001beb0 {
    TESForm* form;
};

struct FormTypeCollector14001beb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14001beb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14001beb0(FormTypeCollector14001beb0* collector, const FormEntry14001beb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14001beb0

// @f4 0x14001bef0
namespace f4m_14001bef0 {
extern "C" void FUN_1400115b0(void*);

int FUN_14001bef0(void** self)
{
    void* p = *self;
    void* q = *(void**)p;
    FUN_1400115b0(q);
    return 1;
}
}   // namespace f4m_14001bef0

// @f4 0x14001bf30
namespace f4m_14001bf30 {
struct Form_14001bf30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14001bf30
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_14001bf30** form);

struct Functor_14001bf30
{
    const uint8_t* formType;
    Collector_14001bf30** collector;

    uint32_t operator()(Form_14001bf30** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_14001bf30(Functor_14001bf30* self, Form_14001bf30** form)
{
    return (*self)(form);
}
}   // namespace f4m_14001bf30

// @f4 0x14001bfc0
namespace f4m_14001bfc0 {
extern int FUN_14001cf90(void*, void*, int, void*);
extern void FUN_140021ca0(void*, void*);

void FUN_14001bfc0(void* p1, void* p2)
{
    uint64_t tmp;
    int r = FUN_14001cf90(p1, p2, 0, &tmp);
    if (r == -1) {
        FUN_140021ca0(p1, p2);
    }
}
}   // namespace f4m_14001bfc0
