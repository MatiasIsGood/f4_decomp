// src/f4staging/f4blk_140f90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f9b060
namespace f4m_140f9b060 {
void FUN_140f92b90(void*, void*, void*);

void FUN_140f9b060(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140f92b90(apArg2, apArg3, apArg3);
}
}   // namespace f4m_140f9b060

// @f4 0x140f9b080
namespace f4m_140f9b080 {
void* FUN_140f9b080(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140f9b080

// @f4 0x140f9b090
namespace f4m_140f9b090 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f9b090(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140f9b090

// @f4 0x140f9b0c0
namespace f4m_140f9b0c0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140f9b0c0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140f9b0c0

// @f4 0x140f9b0f0
namespace f4m_140f9b0f0 {
extern "C" {

void FUN_140006a20(void* a1, void* a2, uint32_t a3);

extern void* DAT_1438ccfd0;

}

// Owner of the lookup key used by the handler dispatch.
struct RequestKey {
    uint32_t key;
};

// Holds the value handed to the handler when it is present.
struct RequestValue {
    void* value;
};

// Dispatches a request to the registered handler table when a value is present.
// Always reports that it did not handle the request itself.
bool FUN_140f9b0f0(RequestKey* self, RequestValue* arg) {
    void* value = arg->value;
    if (value != nullptr) {
        FUN_140006a20((uint8_t*)DAT_1438ccfd0 + 0x200, value, self->key);
    }
    return false;
}
}   // namespace f4m_140f9b0f0

// @f4 0x140f9b170
namespace f4m_140f9b170 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9b170(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9b170

// @f4 0x140f9b200
namespace f4m_140f9b200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9b200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f9b200

// @f4 0x140f9b250
namespace f4m_140f9b250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9b250(ManagedObject* const& object)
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
}   // namespace f4m_140f9b250

// @f4 0x140f9b2d0
namespace f4m_140f9b2d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f9b2d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f9b2d0

// @f4 0x140f9b2f0
namespace f4m_140f9b2f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f9b2f0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f9b2f0

// @f4 0x140f9b360
namespace f4m_140f9b360 {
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
int FUN_140f9b360(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f9b360

// @f4 0x140f9b3a0
namespace f4m_140f9b3a0 {
void FUN_1400115b0(void* apArg1);

int FUN_140f9b3a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140f9b3a0

// @f4 0x140f9b3e0
namespace f4m_140f9b3e0 {
struct Form_140f9b3e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f9b3e0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140f9b3e0** form);

struct Functor_140f9b3e0
{
    const uint8_t* formType;
    Collector_140f9b3e0** collector;

    uint32_t operator()(Form_140f9b3e0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140f9b3e0(Functor_140f9b3e0* self, Form_140f9b3e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f9b3e0

// @f4 0x140f9b4b0
namespace f4m_140f9b4b0 {
extern void* DAT_145ad6900;
extern const void* const DAT_142d51998[];
void FUN_141739890(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSDirectAtModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSDirectAtModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d51998;
    DAT_145ad6900 = nullptr;
    FUN_141739890(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f9b4b0

// @f4 0x140f9b590
namespace f4m_140f9b590 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9b590(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9b590

// @f4 0x140f9b5e0
namespace f4m_140f9b5e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9b5e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f9b5e0

// @f4 0x140f9b630
namespace f4m_140f9b630 {
class BSPassByTargetTriggerModifierInterface;

extern BSPassByTargetTriggerModifierInterface* DAT_145ad6908;
extern const void* DAT_142d51ad8[];

struct BSIPassByTargetTriggerModifierSingleton
{
    const void* const* vtable;  // 00
};

BSIPassByTargetTriggerModifierSingleton* FUN_1417398d0(BSIPassByTargetTriggerModifierSingleton* self);

template <class T>
struct BSTSingletonSDM
{
    void Register() { DAT_145ad6908 = static_cast<T*>(this); }
};

class BSPassByTargetTriggerModifierInterface :
    public BSIPassByTargetTriggerModifierSingleton,
    public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface>
{
public:
    BSPassByTargetTriggerModifierInterface* FUN_140f9b630();
};

// Constructs the interface: base singleton, registers the instance, then installs the vtable.
BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface::FUN_140f9b630()
{
    FUN_1417398d0(this);
    Register();
    vtable = DAT_142d51ad8;
    return this;
}
}   // namespace f4m_140f9b630

// @f4 0x140f9b6b0
namespace f4m_140f9b6b0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class PassByHandleRefObject {
public:
    virtual ~PassByHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PassByReference {
    uint8_t unk00[0x20];
    PassByHandleRefObject handleRef;  // 20
};

extern PassByReference* DAT_145aa4388;  // the player's reference

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct PassByReferencePointer {
    PassByReference* object;

    PassByReferencePointer() : object(0) {}
    ~PassByReferencePointer()
    {
        if (object) {
            PassByHandleRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from this function: a form whose type byte (+0x1A) is 0x41
struct PassByForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function
struct PassByObjectData {
    uint8_t unk000[0x380];
    PassByForm* form;  // 380
};

// src: reasoned layout from this function
struct PassByTriggerObject {
    uint8_t unk00[0x30];
    PassByObjectData* data;  // 30
};

// src: reasoned layout from this function
struct PassByTriggerOwner {
    uint8_t unk00[0x80];
    PassByTriggerObject* object;  // 80
};

// src: reasoned layout from this function: the trigger arguments (an owner, and the object that passed by)
struct PassByTriggerArguments {
    PassByTriggerOwner* owner;    // 00
    PassByTriggerObject* object;  // 08
};

bool FUN_140e0f3d0(PassByForm* form, PassByReferencePointer& reference) throw();  // the reference the form stands for

class BSPassByTargetTriggerModifierInterface;

// src: RTTI (slot 1 of BSPassByTargetTriggerModifierInterface's vtable); the function's name is not known. True
// unless the passing object (or else the owner's) is backed by a type-0x41 form whose reference is the player.
bool FUN_140f9b6b0(BSPassByTargetTriggerModifierInterface* modifier, PassByTriggerArguments* arguments)
{
    bool result = true;
    PassByTriggerObject* object = arguments->object ? arguments->object : arguments->owner->object;
    if (object && object->data) {
        PassByForm* form = object->data->form;
        form = form->formType == 0x41 ? form : 0;
        if (form) {
            PassByReferencePointer reference;
            if (FUN_140e0f3d0(form, reference)) {
                result = reference.object != DAT_145aa4388;
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9b6b0

// @f4 0x140f9b750
namespace f4m_140f9b750 {
// Callees and data bound by address in the shared symbol map.
void  FUN_141249d70(void* context, void* out, bool flag);
extern void* DAT_1458ceb28;
extern __m128 DAT_142c49380;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct OutVec {
    float x;
    float y;
    float z;
    int   unused;
};

struct TriggerNode {
    char     pad0[0x1a];
    uint8_t  kind;
    char     pad1[0xd0 - 0x1b];
    float    bounds[4];
};

struct MidNode {
    char         pad0[0x30];
    MidNode*     child;
    char         pad1[0x380 - 0x38];
    TriggerNode* trigger;
};

struct Owner {
    char     pad0[0x30];
    MidNode* child;
};

struct IndirectRef {
    char     pad0[0x80];
    Owner*   owner;
};

struct SourceRef {
    IndirectRef* direct;
    Owner*       indirect;
};

// BSPassByTargetTriggerModifierInterface, virtual function slot 2.  src: RTTI
void FUN_140f9b750(void* self, SourceRef* source, __m128* result, OutVec* out)
{
    TriggerNode* found = 0;
    Vec3 tmp;
    FUN_141249d70(DAT_1458ceb28, &tmp, true);

    out->unused = 0;
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;

    Owner* owner = source->indirect ? source->indirect : source->direct->owner;
    if (!owner)
        return;
    MidNode* node = owner->child;
    if (!node)
        return;
    TriggerNode* trigger = node->trigger;
    found = trigger->kind == 0x41 ? trigger : 0;
    if (!found)
        return;

    __m128 v = _mm_load_ps(found->bounds);
    _mm_store_ps((float*)result, _mm_and_ps(v, DAT_142c49380));
}
}   // namespace f4m_140f9b750

// @f4 0x140f9b800
namespace f4m_140f9b800 {
class hkVector4f
{
public:
	__m128 m_quad;
};

class IMovementState
{
public:
	virtual ~IMovementState();

	void GetDirectionVector(NiPoint3& arDirection, bool abIncludePitch) const;
};

enum
{
	FORM_TYPE_ACHR = 0x41
};

// Stand-in for TESObjectREFR and the other bases that precede IMovementState in Actor.
class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	char pad08[0x1a - 0x8];
	uint8_t formType;
	char pad1b[0x128 - 0x1b];
};

class Actor : public TESObjectREFR, public IMovementState
{
};

class BShkbAnimationGraph
{
public:
	char pad00[0x380];
	TESObjectREFR* pHolder;
};

class hkbBehaviorGraph
{
public:
	char pad00[0x30];
	BShkbAnimationGraph* m_userData;
};

class hkbCharacter
{
public:
	char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
};

class BSPassByTargetTriggerModifierInterface
{
public:
	virtual void GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection);
};

// src: PC_PDB_2019 0x140f9b800
void BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection)
{
	hkbBehaviorGraph* pGraph = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
	if (!pGraph)
		return;
	BShkbAnimationGraph* pAnimGraph = pGraph->m_userData;
	if (!pAnimGraph)
		return;
	TESObjectREFR* pHolder = pAnimGraph->pHolder;
	Actor* pActor = pHolder->formType == FORM_TYPE_ACHR ? static_cast<Actor*>(pHolder) : 0;
	if (pActor)
	{
		NiPoint3 directionVec;
		pActor->GetDirectionVector(directionVec, false);
		arMovementDirection.m_quad.m128_f32[3] = 0.0f;
		arMovementDirection.m_quad.m128_f32[0] = directionVec.x;
		arMovementDirection.m_quad.m128_f32[1] = directionVec.y;
		arMovementDirection.m_quad.m128_f32[2] = directionVec.z;
	}
}
}   // namespace f4m_140f9b800

// @f4 0x140f9b8e0
namespace f4m_140f9b8e0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9b8e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9b8e0

// @f4 0x140f9b960
namespace f4m_140f9b960 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9b960(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9b960

// @f4 0x140f9b9f0
namespace f4m_140f9b9f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9b9f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f9b9f0

// @f4 0x140f9ba40
namespace f4m_140f9ba40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9ba40(ManagedObject* const& object)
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
}   // namespace f4m_140f9ba40

// @f4 0x140f9bac0
namespace f4m_140f9bac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f9bac0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f9bac0

// @f4 0x140f9bae0
namespace f4m_140f9bae0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f9bae0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f9bae0

// @f4 0x140f9bbb0
namespace f4m_140f9bbb0 {
extern void* DAT_145ad6908;
extern const void* const DAT_142d51ad8[];
void FUN_1417398f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSPassByTargetTriggerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSPassByTargetTriggerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d51ad8;
    DAT_145ad6908 = nullptr;
    FUN_1417398f0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140f9bbb0

// @f4 0x140f9bc80
namespace f4m_140f9bc80 {
class BSRagdollContactListenerModifierInterface;

extern BSRagdollContactListenerModifierInterface* DAT_1459d6e08;
extern const void* DAT_142d51c18[];

class BSIRagdollContactListenerModifierSingleton {
public:
    const void* const* vtable;

    BSIRagdollContactListenerModifierSingleton* FUN_1417399a0();
};

struct SingletonRegistration {
    void Register();
};

// Class names: src: RTTI (vtables stored by this constructor and its base constructor).
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton,
                                                  public SingletonRegistration {
public:
    BSRagdollContactListenerModifierInterface* FUN_140f9bc80();
};

// Publishes the object that owns this registration as the singleton instance.
inline void SingletonRegistration::Register()
{
    DAT_1459d6e08 = static_cast<BSRagdollContactListenerModifierInterface*>(this);
}

// Constructs the interface: base part, singleton registration, then the vtable.
BSRagdollContactListenerModifierInterface* BSRagdollContactListenerModifierInterface::FUN_140f9bc80()
{
    FUN_1417399a0();
    Register();
    vtable = DAT_142d51c18;
    return this;
}
}   // namespace f4m_140f9bc80

// @f4 0x140f9bd00
namespace f4m_140f9bd00 {
// src: PC_PDB_2019 0x140f9bd00
// static void BSRagdollContactListenerModifierInterface::KillSDM()
// (Game/AI/Animation/BSRagdollContactListenerModifierInterface.cpp): forgets the modifier singleton, destroys the
// instance in its static buffer, and clears the contact listener data.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            T* items = (T*)this->GetBuffer();
            unsigned int count = this->size;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Per-contact listener data (anonymous namespace in the original; destructor FUN_140f9ef50).
struct ContactListenerData140f9bd00
{
    ~ContactListenerData140f9bd00() { FUN_140f9ef50(); }
    void FUN_140f9ef50();

    char data[0x58];
};

extern BSTSmallArray<ContactListenerData140f9bd00, 20> DAT_1437b1e70;   // ContactListenerDataA

// src: PC_PDB_2019 (BSIRagdollContactListenerModifierSingleton)
class BSIRagdollContactListenerModifierSingleton
{
public:
    virtual ~BSIRagdollContactListenerModifierSingleton();
};

extern BSIRagdollContactListenerModifierSingleton* DAT_145b06918;   // the registered modifier

class BSRagdollContactListenerModifierInterface;
extern BSRagdollContactListenerModifierInterface* DAT_1459d6e08;      // pinstanceS

// src: PC_PDB_2019 (BSRagdollContactListenerModifierInterface)
class BSRagdollContactListenerModifierInterface : public BSIRagdollContactListenerModifierSingleton
{
public:
    static void KillSDM();

    void* pSingletonSDM;   // 08 (BSTSingletonSDM part)
};

void BSRagdollContactListenerModifierInterface::KillSDM()
{
    DAT_145b06918 = 0;
    if (DAT_1459d6e08) {
        DAT_1459d6e08->~BSRagdollContactListenerModifierInterface();
        DAT_1459d6e08 = 0;
    }
    DAT_1437b1e70.Clear(true);
}
}   // namespace f4m_140f9bd00

// @f4 0x140f9bdb0
namespace f4m_140f9bdb0 {
// Does nothing (an empty override or callback).
void FUN_140f9bdb0()
{
}
}   // namespace f4m_140f9bdb0

// @f4 0x140f9bdc0
namespace f4m_140f9bdc0 {
// Types the shared headers do not carry yet.  src: PC_PDB_2019 (class names and layouts).

class NiAVObject;
class bhkPhysicsSystem;

// The arena the ragdoll set's nodes come from.  src: PC_PDB_2019
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* m_pScrap;
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
public:
    void* Allocate(unsigned int auiSize) const;
    void Deallocate(void* apBlock) const;
};

// One node of the set's tree: six subtree links, the six entries they bound (the seventh holds the upper key)
// and the entry count.  src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>::Entry, node stride 0x80)
struct RagdollSetNode {
    RagdollSetNode* m_apSubtree[6];
    bhkPhysicsSystem* m_apEntry[7];
    unsigned int m_uiEntryCount;
    unsigned int m_uiDepth;
    RagdollSetNode* m_pNextNode;
    void* m_pSpare;
};

// The physics systems whose ragdoll is still referenced by something else than the object being released.
// src: PC_PDB_2019 (BSTScrapSet<bhkPhysicsSystem*>)
class BSTScrapSet {
public:
    BSTScrapSet() : m_uiSize(0), m_uiUnits(6), m_pRoot(0), m_pNodes(0) {
        RagdollSetNode* pNewNode = static_cast<RagdollSetNode*>(m_alloc.Allocate(sizeof(RagdollSetNode)));
        pNewNode->m_uiEntryCount = 0;
        pNewNode->m_apEntry[0] = 0;
        m_pRoot = pNewNode;
    }

    bool Contains(bhkPhysicsSystem* apSystem) const;
    void Add(bhkPhysicsSystem* apSystem);

    BSTObjectArenaScrapAlloc m_alloc;
    unsigned int m_uiSize;
    unsigned int m_uiUnits;
    RagdollSetNode* m_pRoot;
    RagdollSetNode* m_pNodes;
};

// One registered contact listener.  src: PC_PDB_2019 (element stride 0x58)
struct ContactListenerData {
    bhkPhysicsSystem* pPhysicsSystem;
    NiAVObject* pObject;
};

// Helpers of this translation unit that the shared map does not bind yet.
bool FUN_140f9e390(NiAVObject* apObject, void* apFunctor);
bool FUN_140f9d570(void* apArray, void* apPredicate, bool abMoveUp);
void FUN_140f9eb10(void* apSet);

// Visitor that files one ragdoll physics system into the set being released.
struct CollectPhysicsSystem {
    void operator()(bhkPhysicsSystem* apSystem) const { pSet->Add(apSystem); }

    BSTScrapSet* pSet;
};

// Predicate that drops the listener entries of the released object whose physics system has not been collected.
struct RemoveReleasedListener {
    bool operator()(ContactListenerData& arData) const {
        if (arData.pObject != pObject)
            return false;
        if (pSet->Contains(arData.pPhysicsSystem))
            return false;
        *pReleased = true;
        return true;
    }

    bool* pReleased;
    BSTScrapSet* pSet;
    NiAVObject* pObject;
};

class BSRagdollContactListenerModifierInterface {
public:
    static bool ReleaseRagdoll(NiAVObject* ap3d);
};

extern char DAT_1437b1e70;
extern BSSpinLock DAT_145ad6af0;

// src: PC_PDB_2019 0x140f9bdc0
bool BSRagdollContactListenerModifierInterface::ReleaseRagdoll(NiAVObject* ap3d)
{
    bool releasedRagdoll = false;

    // Collect every ragdoll physics system the object still has.
    BSTScrapSet physicsSystemSet;
    CollectPhysicsSystem collectSystem;
    collectSystem.pSet = &physicsSystemSet;
    FUN_140f9e390(ap3d, &collectSystem);

    // The object itself leaves the listener list; its ragdoll is released once no collected system survives.
    bool bReleasedRagdoll;
    {
        DAT_145ad6af0.Lock();
        RemoveReleasedListener removeListener;
        removeListener.pReleased = &releasedRagdoll;
        removeListener.pSet = &physicsSystemSet;
        removeListener.pObject = ap3d;
        FUN_140f9d570(&DAT_1437b1e70, &removeListener, false);
        bReleasedRagdoll = releasedRagdoll;
        DAT_145ad6af0.Unlock();
    }

    FUN_140f9eb10(&physicsSystemSet);
    return bReleasedRagdoll;
}
}   // namespace f4m_140f9bdc0
