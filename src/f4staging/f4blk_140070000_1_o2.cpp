// src/f4staging/f4blk_140070000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>

// @f4 0x140071060
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")
namespace f4m_140071060 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
#define F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
class BGSReferenceEffect : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140071060(FormReference<BGSReferenceEffect>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSReferenceEffect*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140071060
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")

// @f4 0x1400710e0
namespace f4m_1400710e0 {
struct Form;
struct LoadBuffer;
struct LoadContext;

union FormHandle
{
    uint32_t serializedId;
    Form* form;

    bool FUN_1400710e0(uint32_t& id, LoadContext* context);
};

LoadBuffer* FUN_140153690(LoadContext* context, int32_t sourceIndex);
void FUN_1401549f0(uint32_t* id, LoadBuffer* buffer);
Form* FUN_140152c90(uint32_t id);

bool FormHandle::FUN_1400710e0(uint32_t& id, LoadContext* context)
{
    id = serializedId;
    if (id && context)
    {
        FUN_1401549f0(&id, FUN_140153690(context, -1));
        Form* resolved = FUN_140152c90(id);
        form = resolved;
        return resolved != 0;
    }
    return true;
}
}   // namespace f4m_1400710e0

// @f4 0x140071140
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")
namespace f4m_140071140 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
#define F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
class TESImageSpaceModifier : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_140071140(FormReference<TESImageSpaceModifier>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESImageSpaceModifier*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140071140
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")

// @f4 0x1400711c0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")
namespace f4m_1400711c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
#define F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
class TESObjectLIGH : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400711c0(FormReference<TESObjectLIGH>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectLIGH*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400711c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")

// @f4 0x140071270
namespace f4m_140071270 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140071270(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140071270

// @f4 0x140071290
namespace f4m_140071290 {
// ConcreteFormFactory<EffectSetting, 21> constructor: 42 bytes
// (src: RTTI). The stored pointer lands at offset 8 through the
// base, this class's vtable is installed next, and the body hands
// the form type and the object to FUN_140151bd0. Neither type is in
// the shared headers yet, so only what this function needs is
// declared here.

class EffectSetting;

template <typename T, int N>
struct ConcreteFormFactory;

void FUN_140151bd0(unsigned char formType, void* factory);

struct FactoryStoredPointer
{
    void* stored;

    FactoryStoredPointer(void* value)
        : stored(value)
    {
    }
};

template <>
struct ConcreteFormFactory<EffectSetting, 21> : FactoryStoredPointer
{
    virtual ~ConcreteFormFactory();

    ConcreteFormFactory(void* value);
};

ConcreteFormFactory<EffectSetting, 21>::ConcreteFormFactory(void* value)
    : FactoryStoredPointer(value)
{
    FUN_140151bd0(21, this);
}
}   // namespace f4m_140071290

// @f4 0x1400712c0
namespace f4m_1400712c0 {
class EffectSetting;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { FUN_140151bd0(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EffectSetting, 21>(name)
{}
}   // namespace f4m_1400712c0

// @f4 0x140071300
namespace f4m_140071300 {
struct S1300 {
    uint64_t a00, a08, a10, a18;
    uint16_t a20;
    char pad22[6];
    uint64_t a28;
    uint32_t a30;
    char pad34[4];
    uint64_t a38, a40, a48, a50, a58;
    uint32_t a60;
    char pad64[4];
    uint64_t a68, a70, a78;
    uint32_t a80, a84;
    uint64_t a88, a90, a98, aA0;
    uint32_t aA8;
    char padAC[4];
    uint64_t aB0;
    uint32_t aB8;
    char padBC[4];
    uint64_t aC0, aC8, aD0, aD8, aE0, aE8;
    uint64_t aF0;
    uint32_t aF8;
};

S1300* FUN_140071300(S1300* self)
{
    self->a80 = 3;
    self->a84 = 5;
    self->a00 = 0;
    self->a08 = 0;
    self->a10 = 0;
    self->a18 = 0;
    self->a20 = 0;
    self->a28 = 0;
    self->a30 = 0;
    self->a38 = 0;
    self->a40 = 0;
    self->a48 = 0;
    self->a50 = 0;
    self->a58 = 0;
    self->a60 = 0;
    self->a68 = 0;
    self->a70 = 0;
    self->a78 = 0;
    self->a88 = 0;
    self->a90 = 0;
    self->a98 = 0;
    self->aA0 = 0;
    self->aA8 = 0;
    self->aB0 = 0;
    self->aC0 = 0;
    self->aC8 = 0;
    self->aD0 = 0;
    self->aD8 = 0;
    self->aE0 = 0;
    self->aE8 = 0;
    self->aF8 = 0;
    self->aB8 = 0x3f800000u;
    self->aF0 = 1;
    return self;
}
}   // namespace f4m_140071300

// @f4 0x1400713d0
namespace f4m_1400713d0 {
// src: reasoned name (stores an id and a pointer into a node and returns it)
struct TaggedNode
{
    int unk00;
    int unk04;
    void* unk08;
};

TaggedNode* FUN_1400713d0(TaggedNode* node, int id, void* payload)
{
    node->unk00 = id;
    node->unk08 = payload;
    return node;
}
}   // namespace f4m_1400713d0

// @f4 0x1400713e0
namespace f4m_1400713e0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_1400713e0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_1400713e0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1400713e0

// @f4 0x140071480
namespace f4m_140071480 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140071480();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectSetting_SoundPairArray::FUN_140071480()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140071480

// @f4 0x1400714c0
namespace f4m_1400714c0 {
class EffectSetting;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EffectSetting, 21>; unregisters the form factory.
template <>
ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory()
{
    FUN_140151c30(21);
    FUN_140151af0(this);
}
}   // namespace f4m_1400714c0

// @f4 0x1400714f0
namespace f4m_1400714f0 {
class EffectSetting;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        FUN_140151c30(static_cast<uint8_t>(Type));
        FUN_140151af0(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EffectSetting object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_1400714f0

// @f4 0x140071540
namespace f4m_140071540 {
class ActorValueInfo : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and ActorValueInfo; looks up a form and checks the requested type.
ActorValueInfo* LookupActorValueInfo(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<ActorValueInfo*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140071540

// @f4 0x140071570
namespace f4m_140071570 {
class BGSDualCastData : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSDualCastData; looks up a form and checks the requested type.
BGSDualCastData* LookupDualCastData(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSDualCastData*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140071570

// @f4 0x1400715a0
namespace f4m_1400715a0 {
class BGSPerk : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and BGSPerk; looks up a form and checks the requested type.
BGSPerk* LookupPerk(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSPerk*>(FUN_140152c90(*formID));
}
}   // namespace f4m_1400715a0

// @f4 0x1400715d0
namespace f4m_1400715d0 {
class BGSReferenceEffect : public TESForm
{
};

struct FormID
{
    uint32_t value;
};

TESForm* FUN_140152c90(uint32_t formID);

BGSReferenceEffect* FUN_1400715d0(const void* resolver, const FormID& formID)
{
    return dynamic_cast<BGSReferenceEffect*>(FUN_140152c90(formID.value));
}
}   // namespace f4m_1400715d0

// @f4 0x140071610
namespace f4m_140071610 {
class TESImageSpaceModifier : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESImageSpaceModifier; looks up a form and checks the requested type.
TESImageSpaceModifier* LookupImageSpaceModifier(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESImageSpaceModifier*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140071610

// @f4 0x140071640
namespace f4m_140071640 {
class TESObjectLIGH : public TESForm {};
extern TESForm* FUN_140152c90(uint32_t formID);

// src: RTTI for TESForm and TESObjectLIGH; looks up a form and checks the requested type.
TESObjectLIGH* LookupLightForm(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESObjectLIGH*>(FUN_140152c90(*formID));
}
}   // namespace f4m_140071640

// @f4 0x1400716a0
namespace f4m_1400716a0 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);
extern void FUN_140071ee0(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1400716a0 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1400716a0* FUN_1400716a0(int flags);
};

Cls1400716a0* Cls1400716a0::FUN_1400716a0(int flags)
{
    FUN_140071ee0(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1400716a0

// @f4 0x140071700
namespace f4m_140071700 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for EffectSetting (form type 0x15).
struct EffectSettingFormFactory {
    const void* vtable;
};

extern const void* const DAT_142c4e698; // ConcreteFormFactory<EffectSetting, 21> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(EffectSettingFormFactory* factory);

// src: RTTI ConcreteFormFactory<EffectSetting,21> (scalar deleting destructor)
EffectSettingFormFactory* EffectSettingFormFactory_DeletingDestructor(EffectSettingFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142c4e698;
    FUN_140151c30(0x15);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_140071700

// @f4 0x140071770
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140071770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class EffectSetting;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<EffectSetting, 21>* FUN_140071770(ConcreteFormFactory<EffectSetting, 21>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140071770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400717e0
namespace f4m_1400717e0 {
class EffectSetting {
public:
    void* FUN_1400717e0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14006e6d0(void* object);

void* EffectSetting::FUN_1400717e0(unsigned int flags)
{
    FUN_14006e6d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1400717e0

// @f4 0x140071840
namespace f4m_140071840 {
// Always false (a trivial override).
bool FUN_140071840()
{
    return false;
}
}   // namespace f4m_140071840

// @f4 0x140071850
namespace f4m_140071850 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140071850(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_140071850

// @f4 0x1400718c0
namespace f4m_1400718c0 {
struct Effect;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void* FUN_141b0efd0(MemoryManager*, size_t, uint32_t, bool);

struct EffectNode
{
    Effect* effect;
    EffectNode* next;

    explicit EffectNode(Effect* value) : effect(value), next(0) {}
};

inline void* AllocateEffectNode()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, sizeof(EffectNode), 0, false);
}

typedef EffectNode* (*MakeEffectNode)(Effect* previous, void* context);

void FUN_1400718c0(EffectNode* head, const EffectNode& replacement,
                    MakeEffectNode makeNode, void* context)
{
    Effect* incoming = replacement.effect;
    if (incoming)
    {
        if (head->effect)
        {
            EffectNode* saved;
            if (makeNode)
                saved = makeNode(head->effect, context);
            else
                saved = new (AllocateEffectNode()) EffectNode(head->effect);
            saved->next = head->next;
            head->next = saved;
            incoming = replacement.effect;
        }
        head->effect = incoming;
    }
}
}   // namespace f4m_1400718c0

// @f4 0x140071960
namespace f4m_140071960 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectSetting_SoundPairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071960

// @f4 0x1400719a0
namespace f4m_1400719a0 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectSetting_SoundPairArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1400719a0

// @f4 0x1400719d0
namespace f4m_1400719d0 {
class MemoryManager;
class EffectSetting;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EffectSetting* FUN_14006e5e0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)> {
public:
    virtual EffectSetting* FUN_1400719d0();
};

// src: RTTI identifies the form factory specialization.
EffectSetting* ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)>::FUN_1400719d0()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x1b0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_14006e5e0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1400719d0

// @f4 0x140071a30
namespace f4m_140071a30 {
// EffectSetting, virtual function slot 7. src: RTTI
class EffectSetting {
public:
    virtual int FUN_140071a30();
};

int EffectSetting::FUN_140071a30() {
    return 0;
}
}   // namespace f4m_140071a30

// @f4 0x140071a40
namespace f4m_140071a40 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEffectSettingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x15);
}
}   // namespace f4m_140071a40

// @f4 0x140071a50
namespace f4m_140071a50 {
// Virtual slot 2 of the factory: hands back the pointer held at offset 8.
struct Holder
{
    int32_t unk00;
    void *unk08;
};

void *FUN_140071a50(Holder *self)
{
    return self->unk08;
}
}   // namespace f4m_140071a50

// @f4 0x140071a60
namespace f4m_140071a60 {
class EffectSetting;

uint32_t FUN_140071a60(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}
}   // namespace f4m_140071a60

// @f4 0x140071a70
namespace f4m_140071a70 {
// Returns the object it is given unchanged.
void* FUN_140071a70(void* object)
{
    return object;
}
}   // namespace f4m_140071a70

// @f4 0x140071a80
namespace f4m_140071a80 {
struct HolderB
{
    uint64_t unk00;
    void*    unk08;
};

void* FUN_140071a80(HolderB* self)
{
    return self->unk08;
}
}   // namespace f4m_140071a80

// @f4 0x140071a90
namespace f4m_140071a90 {
class EffectSetting;

uint32_t FUN_140071a90(const EffectSetting* setting)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xc0) & 0x7f0000;
}
}   // namespace f4m_140071a90

// @f4 0x140071aa0
namespace f4m_140071aa0 {
struct HolderC
{
    uint64_t unk00;
    void*    unk08;
};

void* FUN_140071aa0(HolderC* self)
{
    return self->unk08;
}
}   // namespace f4m_140071aa0

// @f4 0x140071ab0
namespace f4m_140071ab0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEffectSettingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace f4m_140071ab0

// @f4 0x140071ac0
namespace f4m_140071ac0 {
struct HolderD
{
    void* unk00;
    void* unk08;
};

void* FUN_140071ac0(HolderD* self)
{
    return self->unk08;
}
}   // namespace f4m_140071ac0

// @f4 0x140071ad0
namespace f4m_140071ad0 {
// Returns zero.
int FUN_140071ad0() { return 0; }
}   // namespace f4m_140071ad0

// @f4 0x140071ae0
namespace f4m_140071ae0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEffectSettingFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x43);
}
}   // namespace f4m_140071ae0

// @f4 0x140071af0
namespace f4m_140071af0 {
// Returns zero.
int FUN_140071af0() { return 0; }
}   // namespace f4m_140071af0

// @f4 0x140071b00
namespace f4m_140071b00 {
// Returns zero.
int FUN_140071b00() { return 0; }
}   // namespace f4m_140071b00

// @f4 0x140071b10
namespace f4m_140071b10 {
// Object with an optional attachment at 0xf8 and a value at 0xcc that only counts while attached.
struct AttachedValueOwner
{
    uint8_t header[0xcc];
    float value;       // 0xcc
    uint8_t padd0[0x28];
    void* attachment;  // 0xf8

    float FUN_140071b10() const;
};

// Returns the value when something is attached, otherwise zero.
float AttachedValueOwner::FUN_140071b10() const
{
    if (attachment)
        return value;
    return 0.0f;
}
}   // namespace f4m_140071b10

// @f4 0x140071b30
namespace f4m_140071b30 {
class EffectSetting;
class BGSSoundTagComponent;

// src: RTTI and CommonLibF4, TESForm::GetSoundTagComponent, slot 0x46.
extern "C" BGSSoundTagComponent* FUN_140071b30(EffectSetting*)
{
    return nullptr;
}
}   // namespace f4m_140071b30

// @f4 0x140071b40
namespace f4m_140071b40 {
struct SB40 { char pad[0x70]; uint32_t f70; char pad2[0xc4 - 0x74]; float fC4; };

float FUN_140071B40(SB40* self)
{
    if (!(self->f70 & 0x600)) return self->fC4;
    return 0.0f;
}
}   // namespace f4m_140071b40

// @f4 0x140071b60
namespace f4m_140071b60 {
struct SB60 { char pad[0x70]; uint32_t f70; char pad2[0xc8 - 0x74]; float fC8; };

float FUN_140071B60(SB60* self)
{
    if (!(self->f70 & 0x600)) return self->fC8;
    return 0.0f;
}
}   // namespace f4m_140071b60

// @f4 0x140071b80
namespace f4m_140071b80 {
struct SB80 { char pad[0x70]; uint32_t f70; char pad2[0xa0 - 0x74]; float fA0; };

float FUN_140071B80(SB80* self)
{
    if (!(self->f70 & 0x600)) return self->fA0;
    return 0.0f;
}
}   // namespace f4m_140071b80

// @f4 0x140071ba0
namespace f4m_140071ba0 {
class EffectSetting;

uint32_t FUN_140071ba0(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}
}   // namespace f4m_140071ba0

// @f4 0x140071bb0
namespace f4m_140071bb0 {
bool FUN_14006c3c0(uint32_t index, uint32_t mask);

struct Object140071bb0 {
    uint8_t unk000[0xd0];
    uint32_t typeIndex;
};

// Whether the entry this object's type index points at has flag 2 set.
bool FUN_140071bb0(Object140071bb0* object)
{
    return FUN_14006c3c0(object->typeIndex, 2);
}
}   // namespace f4m_140071bb0

// @f4 0x140071bc0
namespace f4m_140071bc0 {
// Always false (a trivial override).
bool FUN_140071bc0()
{
    return false;
}
}   // namespace f4m_140071bc0

// @f4 0x140071bd0
namespace f4m_140071bd0 {
class EffectSetting;

bool FUN_140071bd0(const EffectSetting* setting, uint32_t mask)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x90) & mask) != 0;
}
}   // namespace f4m_140071bd0

// @f4 0x140071be0
namespace f4m_140071be0 {
class EffectSetting;

bool FUN_140071be0(const EffectSetting* setting, uint32_t mask)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134) & mask) != 0;
}
}   // namespace f4m_140071be0

// @f4 0x140071bf0
namespace f4m_140071bf0 {
class EffectSetting;

// src: reasoned name; requires every requested base-effect flag.
bool HasAllEffectFlags(const EffectSetting* setting, uint32_t mask)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x70);
    return (flags & mask) == mask;
}
}   // namespace f4m_140071bf0

// @f4 0x140071c00
namespace f4m_140071c00 {
class EffectSetting;
extern uint32_t FUN_14006c410(uint32_t archetype);

bool FUN_140071c00(const EffectSetting* setting)
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xd0);
    return FUN_14006c410(archetype) == 4;
}
}   // namespace f4m_140071c00

// @f4 0x140071c20
namespace f4m_140071c20 {
// Always false (a trivial override).
bool FUN_140071c20()
{
    return false;
}
}   // namespace f4m_140071c20

// @f4 0x140071c30
namespace f4m_140071c30 {
bool FUN_140071c30(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0xd0) == 5;
}
}   // namespace f4m_140071c30

// @f4 0x140071c40
namespace f4m_140071c40 {
struct Node { uint64_t data; Node* next; };

int FUN_140071C40(Node* p)
{
    int n = 0;
    while (p) {
        if (p->data) ++n;
        p = p->next;
    }
    return n;
}
}   // namespace f4m_140071c40

// @f4 0x140071c60
namespace f4m_140071c60 {
// Does nothing (an empty override or callback).
void FUN_140071c60()
{
}
}   // namespace f4m_140071c60

// @f4 0x140071c70
namespace f4m_140071c70 {
// Does nothing (an empty override or callback).
void FUN_140071c70()
{
}
}   // namespace f4m_140071c70

// @f4 0x140071c80
namespace f4m_140071c80 {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectSetting_SoundPairArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace f4m_140071c80

// @f4 0x140071e80
namespace f4m_140071e80 {
void FUN_140071e80(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140071e80

// @f4 0x140071ee0
namespace f4m_140071ee0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140071ee0(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    FUN_140071ee0(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_140071ee0
