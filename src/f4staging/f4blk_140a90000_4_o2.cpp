// src/f4staging/f4blk_140a90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140a94000
namespace f4m_140a94000 {
struct FeatureControls;
struct PanelState;

extern FeatureControls* DAT_1458d0780;
bool FUN_141b20ce0(FeatureControls* controls, uint32_t featureMask);

struct PanelOptions
{
    const char* label;
    uint32_t labelCapacity;
    void* presentation;
    uint32_t flags;
    bool enabled;
};

const PanelOptions* FUN_140a9e1a0(PanelState* state);

struct CachedAvailability
{
    bool available;
    bool initialized;

    void Set(bool value)
    {
        available = value;
        if (!initialized)
            initialized = true;
    }
};

struct PanelAvailability
{
    CachedAvailability* feature;
    PanelState* panel;
};

bool FUN_140a94000(PanelAvailability* state)
{
    CachedAvailability* feature = state->feature;
    if (!feature->initialized)
        feature->Set(FUN_141b20ce0(DAT_1458d0780, 0xc));

    if (feature->available && FUN_140a9e1a0(state->panel)->enabled)
        return true;
    return false;
}
}   // namespace f4m_140a94000

// @f4 0x140a940a0
namespace f4m_140a940a0 {
struct FlagSlot {
    uint8_t value;
    uint8_t ready;
    uint8_t pad2[6];
    uint8_t payload;
};

unsigned char FUN_140a93d70(uint8_t* payload);
unsigned char FUN_140a939e0(uint8_t* payload);
unsigned char FUN_140a93930(uint8_t* payload);
unsigned char FUN_140a93af0(uint8_t* payload);
unsigned char FUN_140a93bd0(uint8_t* payload);

// Evaluates five cached flags, computing each once. src: reasoned from the ready byte and the short-circuit.
class FlagSet {
public:
    FlagSlot* first;
    FlagSlot* second;
    FlagSlot* third;
    FlagSlot* fourth;
    FlagSlot* fifth;
    bool FUN_140a940a0();
};

bool FlagSet::FUN_140a940a0() {
    FlagSlot* slot = first;
    if (slot->ready == 0) {
        slot->value = FUN_140a93d70(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = second;
    if (slot->ready == 0) {
        slot->value = FUN_140a939e0(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = third;
    if (slot->ready == 0) {
        slot->value = FUN_140a93930(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = fourth;
    if (slot->ready == 0) {
        slot->value = FUN_140a93af0(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = fifth;
    if (slot->ready == 0) {
        slot->value = FUN_140a93bd0(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;
missing:
    return false;
found:
    return true;
}
}   // namespace f4m_140a940a0

// @f4 0x140a941b0
namespace f4m_140a941b0 {
extern "C" bool FUN_140a93ce0(void* self);
extern "C" bool FUN_140a93e90(void* self);

struct Cls_140a93d70 {
    void* unk00;
    void* unk08;
};

struct Node_140a93d70 {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool FUN_140a941b0(Cls_140a93d70* self)
{
    Node_140a93d70* a = static_cast<Node_140a93d70*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = FUN_140a93ce0(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node_140a93d70* b = static_cast<Node_140a93d70*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = FUN_140a93e90(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace f4m_140a941b0

// @f4 0x140a94240
namespace f4m_140a94240 {
extern "C" unsigned char FUN_140a940a0(void*);
extern "C" unsigned char FUN_140a93e90(void*);
extern "C" unsigned char FUN_140a941b0(void*);
unsigned char FUN_140a94240(void* self) {

    unsigned char* node = (unsigned char*)*(void**)self;
    if (!node[1]) {
        node[0] = FUN_140a940a0(node + 8);
        if (!node[1]) node[1] = 1;
    }
    unsigned char* target;
    if (node[0]) {
        target = (unsigned char*)*(void**)((char*)self + 8);
        if (!target[1]) target[0] = FUN_140a93e90(target + 8);
    } else {
        target = (unsigned char*)*(void**)((char*)self + 0x10);
        if (!target[1]) target[0] = FUN_140a941b0(target + 8);
    }
    if (!target[1]) target[1] = 1;
    return target[0];
}
}   // namespace f4m_140a94240

// @f4 0x140a942e0
namespace f4m_140a942e0 {
class LinkKey2E0;
class LinkValue2E0;

// src: reasoned name. A pair: the target and the key whose slot is looked up.
struct LinkPair2E0 {
    void* target;      // 00
    LinkKey2E0* key;   // 08
};

LinkValue2E0** FUN_140a9e540(LinkKey2E0* key);  // the slot for the key
void FUN_140a91cd0(void* target, LinkValue2E0* value);  // the call

// src: reasoned name. Passes what the key's slot holds to 0x140a91cd0 with the target.
void FUN_140a942e0(LinkPair2E0* pair)
{
    FUN_140a91cd0(pair->target, *FUN_140a9e540(pair->key));
}
}   // namespace f4m_140a942e0

// @f4 0x140a94320
namespace f4m_140a94320 {
extern "C" void* FUN_140a9e540(void* self);
extern "C" uint32_t FUN_140a91cd0(void* self, void* arg);
extern "C" void* FUN_140a933b0(uint32_t index);
extern "C" void FUN_141b42770(void* self, void* arg);

struct Cls_140a94320 {
    uint32_t value;
    uint8_t initialized;
    uint8_t unk_field_1[3];
    void* unk08;
    void* unk10;
};

extern "C" void* FUN_140a94320(Cls_140a94320** self, void* arg)
{
    Cls_140a94320* obj = *self;
    if (obj->initialized == 0) {
        void* p = FUN_140a9e540(obj->unk10);
        uint32_t v = FUN_140a91cd0(obj->unk08, *static_cast<void**>(p));
        obj->value = v;
        if (obj->initialized == 0) {
            obj->initialized = 1;
        }
    }
    void* r = FUN_140a933b0(obj->value);
    FUN_141b42770(arg, r);
    return arg;
}
}   // namespace f4m_140a94320

// @f4 0x140a94390
namespace f4m_140a94390 {
extern "C" void* FUN_140a9e540(void* self);
extern "C" void* FUN_140480070(void* self);
extern "C" void* FUN_14047fee0(void* self);

extern "C" bool FUN_140a94390(void* self)
{
    void* a = FUN_140a9e540(*reinterpret_cast<void**>(self));
    void* b = *reinterpret_cast<void**>(a);
    void* r = FUN_140480070(b);
    void* p;
    if (r != nullptr) {
        p = *reinterpret_cast<void**>(static_cast<uint8_t*>(FUN_140480070(b)) + 0x18);
    } else {
        p = FUN_14047fee0(b);
    }
    if (p != nullptr && (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x10) & 1) != 0) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94390

// @f4 0x140a94400
namespace f4m_140a94400 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* FUN_140a9e540(ChainKey* key);    // finds the link for the key
void* FUN_14040b760(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* FUN_140a94400(const ChainHolder* holder)
{
    return FUN_14040b760(FUN_140a9e540(holder->key)->target);
}
}   // namespace f4m_140a94400

// @f4 0x140a94440
namespace f4m_140a94440 {
// src: PC_PDB_2019 0x140a94440 (declaration types; members are read and written at byte offsets)

struct ExtraDataList_140a94440;

// reference whose extra data list holds the dropped items
struct Ref_140a94440
{
    uint8_t pad0[0x100];
    ExtraDataList_140a94440* extraList;  // 100
};

// lazily resolved reference handle; the getter returns itself
struct LazyRef_140a94440
{
    Ref_140a94440* ref;  // 00
};

struct Owner_140a94440
{
    void* vtbl;                  // 00
    uint64_t lazyRef;            // 08
};

// functor handed to the dropped-item walk: target reference and the "added anything" flag
struct DroppedItemFunctor_140a94440
{
    DroppedItemFunctor_140a94440(Ref_140a94440* a_ref, bool* a_added) : ref(a_ref), added(a_added) {}
    Ref_140a94440* ref;  // 00
    bool* added;         // 08
};

LazyRef_140a94440* FUN_140a9e540(uint64_t);
void FUN_140a98470(ExtraDataList_140a94440*, const DroppedItemFunctor_140a94440&);

inline bool AddDroppedItems_140a94440(Ref_140a94440* a_ref)
{
    bool added = false;
    FUN_140a98470(a_ref->extraList, DroppedItemFunctor_140a94440(a_ref, &added));
    return added;
}

bool FUN_140a94440(Owner_140a94440* a0)
{
    return AddDroppedItems_140a94440(FUN_140a9e540(a0->lazyRef)->ref);
}
}   // namespace f4m_140a94440

// @f4 0x140a944a0
namespace f4m_140a944a0 {
class ByteLookupKey_140a944a0;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xb2.
struct ByteLookupRecord_140a944a0 {
    char unk00[0xb2];
    bool value;  // b2
};

ByteLookupRecord_140a944a0* FUN_140a9f040(ByteLookupKey_140a944a0* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool FUN_140a944a0(ByteLookupKey_140a944a0** holder)
{
    return FUN_140a9f040(*holder)->value;
}
}   // namespace f4m_140a944a0

// @f4 0x140a944e0
namespace f4m_140a944e0 {
// addr: 0x140a944e0
// src: reasoned, PC_PDB_2019 0x140a944e0
// <lambda_e659b7110c1769d5847a9e0dd511195a>::operator()
// HUDQuickContainerDataModel: combines four lazily evaluated, cached conditions.

struct CachedBool_140a944e0
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct ItemList_140a944e0;

struct QuickContainerEntry_140a944e0
{
    uint8_t pad0[0x100];
    ItemList_140a944e0* list;
};

struct ItemCheck_140a944e0
{
    QuickContainerEntry_140a944e0* entry;
    bool* found;

    ItemCheck_140a944e0(QuickContainerEntry_140a944e0* e, bool* f) : entry(e), found(f) {}
};

struct ItemState_140a944e0
{
    uint8_t pad0[0xb2];
    bool enabled;
};

extern "C" bool FUN_140a940a0(void*);
extern "C" bool FUN_140a939e0(void*);
extern "C" QuickContainerEntry_140a944e0** FUN_140a9e540(void*);
extern "C" void FUN_140a98470(ItemList_140a944e0*, const ItemCheck_140a944e0&);
extern "C" ItemState_140a944e0* FUN_140a9f040(void*);

struct CalcA_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool& GetA() {
        if (!cache.hasValue)
            cache.Assign(FUN_140a940a0(capture));
        return cache.value;
    }
    bool& GetC() {
        if (!cache.hasValue)
            cache.Assign(FUN_140a939e0(capture));
        return cache.value;
    }
};

inline bool HasQuickItems_140a944e0(QuickContainerEntry_140a944e0* entry)
{
    bool found = false;
    FUN_140a98470(entry->list, ItemCheck_140a944e0(entry, &found));
    return found;
}

struct CalcB_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0xe];
    void* source;
};

struct CalcD_140a944e0
{
    CachedBool_140a944e0 cache;
    uint8_t pad2[0x6];
    void* source;

    bool& Get() {
        if (!cache.hasValue)
            cache.Assign(FUN_140a9f040(source)->enabled);
        return cache.value;
    }
};

struct QuickContainerLambda_140a944e0
{
    CalcA_140a944e0* a;
    CalcB_140a944e0* b;
    CalcA_140a944e0* c;
    CalcD_140a944e0* d;

    bool FUN_140a944e0();
};

bool QuickContainerLambda_140a944e0::FUN_140a944e0()
{
    bool result;
    if (a->GetA())
    {
        CalcB_140a944e0* second = b;
        if (!second->cache.hasValue)
        {
            second->cache.value = HasQuickItems_140a944e0(*FUN_140a9e540(second->source));
            if (!second->cache.hasValue)
                second->cache.hasValue = true;
        }
        result = second->cache.value;
    }
    else
    {
        result = c->GetC() && d->Get();
    }
    return result;
}
}   // namespace f4m_140a944e0

// @f4 0x140a945f0
namespace f4m_140a945f0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual void vf192();
    virtual void vf193();
    virtual void vf194();
    virtual void vf195();
    virtual void vf196();
    virtual void vf197();
    virtual void vf198();
    virtual void vf199();
    virtual void vf200();
    virtual void vf201();
    virtual void vf202();
    virtual void vf203();
    virtual void vf204();
    virtual void vf205();
    virtual void vf206();
    virtual void vf207();
    virtual void vf208();
    virtual void vf209();
    virtual void vf210();
    virtual void vf211();
    virtual void vf212();
    virtual void vf213();
    virtual void vf214();
    virtual void vf215();
    virtual void vf216();
    virtual void vf217();
    virtual void vf218();
    virtual void vf219();
    virtual void vf220();
    virtual void vf221();
    virtual void vf222();
    virtual void vf223();
    virtual void vf224();
    virtual void vf225();
    virtual void vf226();
    virtual void vf227();
    virtual void vf228();
    virtual void vf229();
    virtual void vf230();
    virtual void vf231();
    virtual void vf232();
    virtual void vf233();
    virtual void vf234();
    virtual void vf235();
    virtual void vf236();
    virtual void vf237();
    virtual void vf238();
    virtual void vf239();
    virtual void vf240();
    virtual void vf241();
    virtual void vf242();
    virtual void vf243();
    virtual void vf244();
    virtual void vf245();
    virtual void vf246();
    virtual void vf247();
    virtual void vf248();
    virtual void vf249();
    virtual void vf250();
    virtual void vf251();
    virtual void vf252();
    virtual void vf253();
    virtual unsigned char vf254();
};

struct Object3
{
    void* m0; // +0x0
};

extern Object2* DAT_145aa4388;
unsigned char FUN_140315370(void*);
unsigned char FUN_14047c9a0(void*);
Object3* FUN_140a9e540(void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool FUN_140a945f0(Object* apArg1)
{
    void* value = apArg1->m0;
    if (((DAT_145aa4388->vf254() != 0 && FUN_140a9e540(value)->m0 != 0) && FUN_14047c9a0(FUN_140a9e540(value)->m0) != 0) && FUN_140315370(FUN_140a9e540(apArg1->m0)->m0) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140a945f0

// @f4 0x140a94850
namespace f4m_140a94850 {
extern void* DAT_1458d0780;
int FUN_141b20ce0(void* source, int mode);

struct ThreadState_140a94850
{
    uint8_t unk00;
    uint8_t unk01;
};

struct Queue_140a94850
{
    uint8_t unk00[0x80];
    int enabled;
};

struct Owner_140a94850
{
    uint8_t unk00[0x10];
    int* counters;
};

struct Handle_140a94850
{
    Queue_140a94850* queue;
    ThreadState_140a94850* state;
};

int FUN_140a94850(Handle_140a94850* handle)
{
    Queue_140a94850* queue = handle->queue;
    if (queue->enabled != 0)
    {
        ThreadState_140a94850* state = handle->state;
        if (state->unk01 == 0)
        {
            uint8_t result = (uint8_t)FUN_141b20ce0(DAT_1458d0780, 0xc);
            state->unk00 = result;
            if (state->unk01 == 0)
                state->unk01 = 1;
        }

        if (state->unk00 != 0)
        {
            int* counters = (int*)((Owner_140a94850*)handle)->counters;
            return counters[0x274 / 4] - counters[0x270 / 4];
        }
    }

    return -1;
}
}   // namespace f4m_140a94850

// @f4 0x140a948f0
namespace f4m_140a948f0 {
// A lazily evaluated flag with its initialisation state.  src: reasoned name
struct LazyFlag {
    uint8_t value;    // +0x00
    uint8_t ready;    // +0x01
    char pad02[0x06];
    char payload;     // +0x08
};

// The state block cleared at the end.  src: reasoned name
struct RunState {
    char pad00[0x282];
    uint8_t pending;  // +0x282
};

// The object evaluated here.  src: reasoned name
struct RunInfo {
    char pad00[0xb7];
    uint8_t flag;     // +0xb7
};

// The owner of the lazily evaluated flags.  src: reasoned name
struct RunOwner {
    LazyFlag* first;    // +0x00
    LazyFlag* second;   // +0x08
    void* extra;        // +0x10
    RunState* state;    // +0x18
};

uint8_t FUN_140a940a0(void* payload);
uint8_t FUN_140a939e0(void* payload);
RunInfo* FUN_140a9f040(void* object);

// Evaluates one lazy flag, computing it on first use.  src: reasoned name
static inline uint8_t Evaluate(LazyFlag* flag, uint8_t (*compute)(void*))
{
    if (!flag->ready) {
        flag->value = compute(&flag->payload);
        if (!flag->ready)
            flag->ready = 1;
    }
    return flag->value;
}

// Tells whether the run should continue, clearing the pending bit.  src: reasoned name
bool FUN_140a948f0(RunOwner* self)
{
    bool result;

    if (Evaluate(self->first, FUN_140a940a0) != 0)
        goto fail;
    if (Evaluate(self->second, FUN_140a939e0) != 0 && FUN_140a9f040(self->extra)->flag != 0)
        goto succeed;
    if (self->state->pending == 0)
        goto fail;

succeed:
    result = true;
    goto done;

fail:
    result = false;

done:
    self->state->pending = 0;
    return result;
}
}   // namespace f4m_140a948f0

// @f4 0x140a949d0
namespace f4m_140a949d0 {
// Item data with size at offset 0x80 // src: PDB 1.10.155
struct ItemData {
    char pad[0x80];
    unsigned int iSize;
};

// State object: result byte, ready byte, then a pointer at offset 8 // src: PDB 1.10.155
struct CachedState {
    char result;
    char ready;
    char pad2[6];
    void* pLock;
};

// Lambda capture for HUDQuickContainerDataModel // src: PDB 1.10.155
struct LambdaCapture {
    CachedState* pState;
    void* pLock;
    ItemData* pItem;
};

extern "C" bool __fastcall FUN_140a939e0(void*);
extern "C" ItemData* __fastcall FUN_140a9f040(void*);

bool __fastcall FUN_140a949d0(LambdaCapture* capture) {
    CachedState* state = capture->pState;
    if (!state->ready) {
        state->result = FUN_140a939e0(&state->pLock);
        if (!state->ready) {
            state->ready = 1;
        }
    }
    if (state->result) {
        ItemData* calcResult = FUN_140a9f040(capture->pLock);
        if (calcResult->iSize < capture->pItem->iSize) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a949d0

// @f4 0x140a94a60
namespace f4m_140a94a60 {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	char pad00[0x280];
	unsigned char u280;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char FUN_140a949d0(void*);

unsigned char FUN_140a94a60(Object* apThis)
{
	if (!apThis->p0->u280)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r0 = FUN_140a949d0(&apThis->p8->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_140a94a60

// @f4 0x140a94b20
namespace f4m_140a94b20 {
// src: reasoned name. Holds a pointer to the object tested.
struct TestedObjectSlot {
    void* object;  // 00
};

TestedObjectSlot* FUN_140a9e540(void* source);  // the slot for the source
bool FUN_14047c9a0(void* object);               // the test

// src: reasoned name. Holds the source.
struct TestedSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source has an object and it passes the
// test.
bool FUN_140a94b20(TestedSourceHolder* holder)
{
    return FUN_140a9e540(holder->source)->object && FUN_14047c9a0(FUN_140a9e540(holder->source)->object);
}
}   // namespace f4m_140a94b20

// @f4 0x140a94b70
namespace f4m_140a94b70 {
class CheckedForm;

// src: reasoned name. What is checked: a form pointer first.
struct CheckedHolder {
    CheckedForm* form;  // 00
};

bool FUN_140aed530(CheckedHolder* holder, uint32_t kind);  // the first check
bool FUN_14014f320(CheckedForm* form);                      // the second check

// src: reasoned name (one instance of a template; the first parameter is unused). Whether either check passes.
bool FUN_140a94b70(void* owner, CheckedHolder* holder, uint32_t kind)
{
    if (FUN_140aed530(holder, kind) || FUN_14014f320(holder->form)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94b70

// @f4 0x140a94bb0
namespace f4m_140a94bb0 {
bool FUN_140aed530(void* object);  // the first test
bool FUN_14014f320(void* target);  // the second test

// src: reasoned name. True when the object passes 0x140aed530 or its target passes 0x14014f320.
bool FUN_140a94bb0(void** object)
{
    if (FUN_140aed530(object) || FUN_14014f320(*object)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a94bb0

// @f4 0x140a94c10
namespace f4m_140a94c10 {
// src: PC_PDB_2019 0x140a94c10 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
bool FUN_1401a3730(uint8_t*);
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t FUN_140a94c10(uint64_t a0, uint64_t a1)
{
    uint64_t l18[2];
    bool r0;
    uint64_t t1;
    uint32_t t2;
    uint32_t r3;
    r0 = FUN_1401a3730((uint8_t*)a1);
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
        t2 = *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t1;
        r3 = FUN_141b10d80((uint8_t*)(t1 + (uint64_t)0x18), ((uint8_t*)l18), t2, 8);
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)r3 * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)r3 * (uint64_t)8))) = a1;
            return 1;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_140a94c10

// @f4 0x140a94cb0
namespace f4m_140a94cb0 {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned char u0;
};

unsigned char FUN_14008d110(Arg1*);
void FUN_1401a5db0(void*, unsigned __int64, unsigned __int64, unsigned int);
void FUN_1403fb9f0(unsigned __int64, void*);
void FUN_1401a5f50(void*);

unsigned int FUN_140a94cb0(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	unsigned char r0 = FUN_14008d110(apArg1);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	FUN_1401a5db0(&kLocalm18, apArg1->ue0, apArg1->u100, 1);
	FUN_1403fb9f0(apThis->u0, &kLocalm18);
	apThis->p8->u0 = 1;
	FUN_1401a5f50(&kLocalm18);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140a94cb0

// @f4 0x140a94d50
namespace f4m_140a94d50 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void FUN_14000ab60(unsigned __int64);

Arg1* FUN_140a94d50(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	FUN_14000ab60(v0);
	return apArg1;
}
}   // namespace f4m_140a94d50

// @f4 0x140a94e10
namespace f4m_140a94e10 {
class LookupKey4E10;
void** FUN_140a9e8b0(LookupKey4E10* key);  // the slot for the key
void* FUN_1404011f0(void* object);  // what the object refers to

// src: reasoned name. Whether the object in the held key's slot refers to something.
bool FUN_140a94e10(LookupKey4E10* const* holder)
{
    return FUN_1404011f0(*FUN_140a9e8b0(*holder)) != 0;
}
}   // namespace f4m_140a94e10

// @f4 0x140a94ec0
namespace f4m_140a94ec0 {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_145aa4388;
unsigned __int64 FUN_140eb5ce0(unsigned __int64);
Result1* FUN_140a9e8b0(unsigned __int64);
unsigned char FUN_140eb71f0(unsigned __int64, unsigned __int64);

unsigned char FUN_140a94ec0(Object* apThis)
{
	unsigned __int64 r0 = FUN_140eb5ce0(DAT_145aa4388);
	if (r0)
	{
	Result1* r1 = FUN_140a9e8b0(apThis->u0);
	unsigned char r2 = FUN_140eb71f0(DAT_145aa4388, r1->u0);
	unsigned __int64 v0 = r2;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140a94ec0

// @f4 0x140a94f20
namespace f4m_140a94f20 {
extern void* DAT_145aa4388;

extern "C" void* FUN_140a9e8b0(void* value) throw();
extern "C" void* FUN_1401e29d0() throw();
extern "C" bool FUN_14047c800(void* refr, void* actor, bool check) throw();

struct QuickContainerFilter
{
    uint8_t pad00[8];
    bool (*matches)(void* self, void* keyword, bool allow);
};

struct QuickContainerEntry
{
    void* object;
    uint8_t pad08[0x48];
    QuickContainerFilter* filter;
};

struct QuickContainerLambda
{
    void* source;
    bool operator()() const throw();
};

// src: PC_PDB_2019 0x140a94f20
bool QuickContainerLambda::operator()() const throw()
{
    QuickContainerEntry* entry = (QuickContainerEntry*)FUN_140a9e8b0(source);
    QuickContainerEntry* object = (QuickContainerEntry*)entry->object;
    QuickContainerFilter* filter = object->filter;
    void* keyword = FUN_1401e29d0();
    if (filter->matches((uint8_t*)object + 0x50, keyword, false))
    {
        void* actor = DAT_145aa4388;
        void* refr = *(void**)FUN_140a9e8b0(source);
        if (FUN_14047c800(refr, actor, false))
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a94f20

// @f4 0x140a94ff0
namespace f4m_140a94ff0 {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* FUN_140a9e8b0(ChainKey* key);    // finds the link for the key
void* FUN_14047c9a0(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* FUN_140a94ff0(const ChainHolder* holder)
{
    return FUN_14047c9a0(FUN_140a9e8b0(holder->key)->target);
}
}   // namespace f4m_140a94ff0
