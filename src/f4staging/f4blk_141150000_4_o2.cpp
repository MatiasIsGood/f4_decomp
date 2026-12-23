// src/f4staging/f4blk_141150000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x141154380
namespace f4m_141154380 {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x328];
	unsigned __int64 u328;
};

struct Localm28
{
	char pad00[0x20];
};

unsigned __int64 FUN_14040bcb0(unsigned __int64, void*);
void FUN_1408a1120(unsigned __int64, unsigned __int64, float);

void FUN_141154380(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apThis->u328;
	unsigned __int64 r0 = FUN_14040bcb0(auiArg1, &kLocalm28);
	FUN_1408a1120(v0, r0, 0.0f);
}
}   // namespace f4m_141154380

// @f4 0x1411543c0
namespace f4m_1411543c0 {
extern uint32_t FUN_140d71c70(void);

bool FUN_1411543c0(int64_t argument1)
{
  char value1;
  uint32_t value2;
  uint64_t value3;

  value1 = FUN_140d71c70();
  if (value1 != '\0') {
    value2 = *(uint32_t *)(argument1 + 0x130) >> 0xe & 7;
    value3 = 0;
    if ((value2 == 0) || (value2 == 5)) goto finish;
  }
  value2 = *(uint32_t *)(argument1 + 0x130) & 0x1c000;
  value3 = (uint64_t)value2;
  if (value2 != 0xc000) {
    return 0;
  }
finish:
  return 1;
}
}   // namespace f4m_1411543c0

// @f4 0x141154410
namespace f4m_141154410 {
class DiveBombSaveBuffer;

// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class DiveBombHandleRefObject {
public:
    virtual ~DiveBombHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct DiveBombReference {
    uint8_t unk00[0x20];
    DiveBombHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, filled by the handle lookup)
struct DiveBombReferencePointer {
    DiveBombReference* object;
};

// src: modding community (the reference's handle reference released)
inline void ReleaseDiveBombReference(DiveBombReference* reference) throw()
{
    if (reference) {
        DiveBombHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}

bool FUN_140023740(const uint32_t& handle, DiveBombReferencePointer& reference) throw();     // looks the handle up (modding community: LookupREFRByHandle)
void FUN_140d09aa0(DiveBombSaveBuffer* buffer, void* form, uint32_t flags) throw();   // saves a form as its ID

// src: RTTI (.?AVDiveBombPathController@@); fields from this function
struct DiveBombPathControllerSaveView {
    uint8_t unk00[0x18];
    uint32_t targetHandle;   // 18 (the target's handle)
};

void FUN_1411de7e0(DiveBombPathControllerSaveView* controller, DiveBombSaveBuffer* buffer) throw();  // the base controller's save

// src: RTTI (slot 3 of DiveBombPathController's vtable); the function's name is not known. Saves the base
// controller, then the reference its target handle at +0x18 resolves to.
void FUN_141154410(DiveBombPathControllerSaveView* controller, DiveBombSaveBuffer* buffer)
{
    FUN_1411de7e0(controller, buffer);
    uint32_t handle = controller->targetHandle;
    DiveBombReferencePointer pointer;
    pointer.object = 0;
    FUN_140023740(handle, pointer);
    DiveBombReference* reference = pointer.object;
    FUN_140d09aa0(buffer, reference, 0);
    ReleaseDiveBombReference(reference);
}
}   // namespace f4m_141154410

// @f4 0x141154490
namespace f4m_141154490 {
extern "C" {
    void FUN_1411de820(void* param1);
    void FUN_14001de60(void* param1, void* param2);
}

void FUN_141154490(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rcx;
    void* param_rdi = param_rdx;

    FUN_1411de820(param_rbx);

    void* arg_rdx = (uint8_t*)param_rbx + 0x18;
    void* arg_rcx = param_rdi;

    FUN_14001de60(arg_rcx, arg_rdx);
}
}   // namespace f4m_141154490

// @f4 0x1411544f0
namespace f4m_1411544f0 {
class Actor;
class BSFixedString;
class CombatDisableActionController;
class CombatPath;
class NiAVObject;
class TESObjectREFR;

class NiAVObject {
public:
    std::aligned_storage<0xa0, 8>::type sceneObjectData;
    NiPoint3 worldTranslate;
};

class TESObjectREFR {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingFunctions;
        NiAVObject* (*Get3D)(const TESObjectREFR* reference);
    };

    const VirtualFunctions* virtualFunctions;
    std::aligned_storage<0xc8, 8>::type referenceData;
    NiPoint3 location;
};

template <class T>
class NiPointer {
public:
    T* pointer;
};

class Actor : public TESObjectREFR {
public:
    bool ReserveFurniture(TESObjectREFR* furniture);
    void ClearFurniture();
};

// src: PC_PDB_2019 0x1411d91a0 (CombatPath::Start).
class CombatPath {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x38, 8>::type precedingFunctions;
        void (*Start)(CombatPath* path);
    };

    const VirtualFunctions* virtualFunctions;
};

// src: PC_PDB_2019 0x14116f990.
class CombatDisableActionController {
public:
    explicit CombatDisableActionController(Actor* actor);

private:
    std::aligned_storage<0x18, 8>::type controllerData;
};

// src: reasoned names for the perch search result and its captured inputs.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct CombatActorContext {
    void* combatController;
    Actor* actor;
};

struct PerchSearchData {
    std::aligned_storage<0x1b0, 8>::type searchData;
    float maxPerchDistance;
};

extern float DAT_145ac7a08;

struct CombatTimer {
    void Start(float seconds)
    {
        const float now = DAT_145ac7a08;
        duration = seconds;
        startTime = now;
    }

    float startTime;
    float duration;
};

class CombatBehaviorPerchAttack {
public:
    NiPointer<CombatPath> landingPath;
    NiPointer<CombatDisableActionController> disableActionController;
    std::aligned_storage<8, 8>::type attackState;
    CombatTimer attackTimer;
};

struct PerchSearch {
    CombatActorContext* targetContext;
    PerchSearchData** searchData;
    CombatBehaviorPerchAttack* behavior;
    CombatActorContext* flightContext;
};

class CombatUtilities {
public:
    static bool CalculateLOS(Actor* viewer, TESObjectREFR* target, const NiPoint3& from,
                             const NiPoint3& to, int collisionFilter);
};

enum LANDING_TYPE { kPerch };

template <class T>
class CombatFlagsT {
public:
    T bits;
};

class CombatPathUtilities {
public:
    static CombatPath* CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                         CombatFlagsT<int64_t> flags);
};

extern const BSFixedString DAT_1458d5008;

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" float FUN_1410b6a90(const TESObjectREFR* target, const TESObjectREFR* perch,
                              const PerchSearchData* searchData);
extern "C" bool FUN_141151f80(const CombatBehaviorPerchAttack* behavior, TESObjectREFR* perch,
                             Actor* target);
extern "C" CombatDisableActionController* FUN_14116f990(CombatDisableActionController* controller,
                                                      Actor* actor);
extern "C" CombatPath* FUN_1411f8710(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                   CombatFlagsT<int64_t> flags);
extern "C" NiAVObject* FUN_141c93980(NiAVObject* root, const BSFixedString& name,
                                    bool searchChildren, bool searchRoot);
extern "C" void FUN_140863fb0(NiPointer<CombatPath>* destination, CombatPath* path);
extern "C" void FUN_140863eb0(NiPointer<CombatDisableActionController>* destination,
                             CombatDisableActionController* controller);

// src: PC_PDB_2019 0x1411544f0
BSContainer::ForEachResult FUN_1411544f0(const PerchSearch* search, const NiPointer<TESObjectREFR>& aspPerch)
{
    BSContainer::ForEachResult result;
    {
        if (!aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer))
            goto nextPerch;

        PerchSearchData* searchData = *search->searchData;
        float maxDistance = searchData->maxPerchDistance;
        Actor* target = search->targetContext->actor;
        if (FUN_1410b6a90(target, aspPerch.pointer, searchData) >= maxDistance * maxDistance)
            goto nextPerch;

        target = search->targetContext->actor;
        if (!FUN_141151f80(search->behavior, aspPerch.pointer, target))
            goto nextPerch;

        Actor* actor = search->flightContext->actor;
        if (!actor->ReserveFurniture(aspPerch.pointer))
            goto nextPerch;

        NiAVObject* root = aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer);
        NiAVObject* marker = FUN_141c93980(root, DAT_1458d5008, true, true);
        if (!marker || !CombatUtilities::CalculateLOS(nullptr, search->targetContext->actor,
                                                       marker->worldTranslate,
                                                       search->targetContext->actor->location, -1)) {
            search->flightContext->actor->ClearFurniture();
            goto nextPerch;
        }

        actor = search->flightContext->actor;
        CombatFlagsT<int64_t> landingFlags = {5};
        CombatPath* path = FUN_1411f8710(actor, aspPerch.pointer, kPerch, landingFlags);
        FUN_140863fb0(&search->behavior->landingPath, path);

        CombatPath* landingPath = search->behavior->landingPath.pointer;
        landingPath->virtualFunctions->Start(landingPath);

        CombatDisableActionController* controller =
            static_cast<CombatDisableActionController*>(AllocateDefaultAlignedBytes(sizeof(CombatDisableActionController)));
        if (controller) {
            Actor* controllerActor = search->flightContext->actor;
            controller = FUN_14116f990(controller, controllerActor);
        }
        FUN_140863eb0(&search->behavior->disableActionController, controller);

        result = BSContainer::kStop;
        search->behavior->attackTimer.Start(1.0f);
        goto done;
    }
nextPerch:
    result = BSContainer::kContinue;
done:
    return result;
}
}   // namespace f4m_1411544f0

// @f4 0x141154690
namespace f4m_141154690 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141154690(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141154690

// @f4 0x141154710
namespace f4m_141154710 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141154710(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141154710

// @f4 0x1411547a0
namespace f4m_1411547a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411547a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411547a0

// @f4 0x1411547c0
namespace f4m_1411547c0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* ctx, void* arg);
// Forwards the argument to the global handler.
bool FUN_1411547c0(void* arg)
{
    FUN_140004050(DAT_1438ccfd8, arg);
    return true;
}
}   // namespace f4m_1411547c0

// @f4 0x141154810
namespace f4m_141154810 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141154810(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141154810

// @f4 0x141154860
namespace f4m_141154860 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141154860(ManagedObject* const& object)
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
}   // namespace f4m_141154860

// @f4 0x141154940
namespace f4m_141154940 {
struct EntryFilter141154940 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141154940(const EntryFilter141154940* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141154940

// @f4 0x141154980
namespace f4m_141154980 {
void FUN_1400115b0(void* apArg1);

int FUN_141154980(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141154980

// @f4 0x1411549c0
namespace f4m_1411549c0 {
struct Form_1411549c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1411549c0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_1411549c0** form);

struct Functor_1411549c0
{
    const uint8_t* formType;
    Collector_1411549c0** collector;

    uint32_t operator()(Form_1411549c0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_1411549c0(Functor_1411549c0* self, Form_1411549c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1411549c0

// @f4 0x141154a30
namespace f4m_141154a30 {
class Actor;
class ActorState {};
enum FLY_STATE : int;
struct OpEquals;

template <class Object, class Member>
class CombatBehaviorMemberFunc
{
public:
    Member function;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression
{
public:
    Left left;
    Right right;

    CombatBehaviorBinaryExpression(const Left& left, const Right& right)
        : left(left), right(right)
    {}
};

template <class Value>
class CombatBehaviorExpression
{
public:
    Value value;

    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpEquals> >
    operator==(const Right& arValue1);
};

typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyMember;
typedef CombatBehaviorExpression<FlyMember> FlyExpression;
typedef CombatBehaviorBinaryExpression<FlyMember, FLY_STATE, OpEquals> FlyComparison;
typedef CombatBehaviorExpression<FlyComparison> FlyEquality;

// src: PC_PDB_2019 0x141154a30
template <>
template <>
FlyEquality FlyExpression::operator==<FLY_STATE>(const FLY_STATE& arValue1)
{
    return FlyEquality(FlyComparison(value, arValue1));
}
}   // namespace f4m_141154a30

// @f4 0x141154a60
namespace f4m_141154a60 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* FUN_1410c0ca0(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t FUN_141154a60(PartValueOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154a60

// @f4 0x141154aa0
namespace f4m_141154aa0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* FUN_1410c0ca0(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Returns 1 when the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value, else 0.
uint32_t FUN_141154aa0(PartValueOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154aa0

// @f4 0x141154ae0
namespace f4m_141154ae0 {
// Returns the base pointer for the current data.  src: reasoned name
extern "C" void* FUN_1410c0ca0(void* self);

// A callback table: the callback at 0x00 and a signed byte offset at 0x08.  src: reasoned name
struct CallbackSlot {
    bool (*callback)(void* object);  // 0x00
    int32_t offset;                  // 0x08
};

// Invokes the slot's callback on the data at the configured offset.  src: reasoned name
int InvokeAtOffset(CallbackSlot* self)
{
    char* base = (char*)FUN_1410c0ca0(self);
    return self->callback(base + self->offset);
}
}   // namespace f4m_141154ae0

// @f4 0x141154b00
namespace f4m_141154b00 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* FUN_1410c0ca0(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t FUN_141154b00(PartCallbackOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace f4m_141154b00

// @f4 0x141154b40
namespace f4m_141154b40 {
class __multiple_inheritance FUN_141154b40_Target;
typedef bool (FUN_141154b40_Target::*FUN_141154b40_Method)();

struct FUN_141154b40_Call;
FUN_141154b40_Target* FUN_1410c0ca0(FUN_141154b40_Call* call);

// Reasoned: a bound member call; invokes the method on the resolved target.
struct FUN_141154b40_Call
{
    uint32_t FUN_141154b40();

    FUN_141154b40_Method method; // 0x00
};

uint32_t FUN_141154b40_Call::FUN_141154b40()
{
    return (FUN_1410c0ca0(this)->*method)();
}
}   // namespace f4m_141154b40

// @f4 0x141154b60
namespace f4m_141154b60 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: an object holding a test callback first
struct PartCallbackOwner {
    bool (*test)(void* part);   // 00
};

TestedPartObject* FUN_1410c0ca0(PartCallbackOwner* owner);   // finds the object

// src: the function's name is not known. Returns the owner's callback applied to the found object's +0x128 part, or
// to null when there is no object.
uint32_t FUN_141154b60(PartCallbackOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->test(object ? object->part : 0);
}
}   // namespace f4m_141154b60

// @f4 0x141154ba0
namespace f4m_141154ba0 {
struct Dispatcher
{
    uint8_t unknown000[0x128];
    uint8_t unknown128;
};

Dispatcher* FUN_1410c0ca0();

struct Object
{
    void (*callback)(void* argument);
};

void FUN_141154ba0(Object* object)
{
    Dispatcher* dispatcher = FUN_1410c0ca0();
    if (dispatcher != NULL)
        object->callback(&dispatcher->unknown128);
    else
        object->callback(NULL);
}
}   // namespace f4m_141154ba0

// @f4 0x141154be0
namespace f4m_141154be0 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* FUN_1410c0ca0(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool FUN_141154be0(PartValueOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154be0

// @f4 0x141154c20
namespace f4m_141154c20 {
// src: reasoned layout from this function: the found object (the part tested at +0x128)
struct TestedPartObject {
    uint8_t unk000[0x128];
    uint8_t part[8];   // 128
};

// src: reasoned layout from this function: a value callback first, the expected value at +8
struct PartValueOwner {
    int32_t (*value)(void* part);   // 00
    int32_t expected;               // 08
};

TestedPartObject* FUN_1410c0ca0(PartValueOwner* owner);   // finds the object

// src: the function's name is not known. Says whether the owner's callback, for the found object's +0x128 part (or
// null), gives the expected value.
bool FUN_141154c20(PartValueOwner* owner)
{
    TestedPartObject* object = FUN_1410c0ca0(owner);
    return owner->value(object ? object->part : 0) == owner->expected;
}
}   // namespace f4m_141154c20

// @f4 0x141154c60
namespace f4m_141154c60 {
struct Cmp {
    bool (*pred)(void*, void*);
    char left;
    char right;
};

void* FUN_1410c9860(void* p);
void* FUN_1410c97a0(void* p);

bool FUN_141154c60(Cmp* self) {
    void* r = FUN_1410c9860(&self->right);
    void* l = FUN_1410c97a0(&self->left);
    return !self->pred(l, r);
}
}   // namespace f4m_141154c60

// @f4 0x141154ca0
namespace f4m_141154ca0 {
void* FUN_1410c97a0(void* p);
void* FUN_1410c9860(void* p);

typedef void (*Callback_141154ca0)(void* a, void* b);

struct Thunk_141154ca0
{
    Callback_141154ca0 fn;
    uint8_t byte8;
    uint8_t byte9;
};

void FUN_141154ca0(Thunk_141154ca0* self)
{
    void* b = FUN_1410c9860(&self->byte9);
    void* a = FUN_1410c97a0(&self->byte8);
    self->fn(a, b);
}
}   // namespace f4m_141154ca0

// @f4 0x141154ce0
namespace f4m_141154ce0 {
void* FUN_1410c97a0(const void* selector);
void* FUN_1410c9860(const void* selector);

// A negated binary predicate over two selected values.
struct Predicate_141154ce0
{
    bool FUN_141154ce0();

    bool (*test)(void* a, void* b); // 0x00
    uint8_t first;                  // 0x08
    uint8_t second;                 // 0x09
};

bool Predicate_141154ce0::FUN_141154ce0()
{
    return !test(FUN_1410c97a0(&first), FUN_1410c9860(&second));
}
}   // namespace f4m_141154ce0

// @f4 0x141154ee0
namespace f4m_141154ee0 {
// src: the import's mangled name
class MemoryManager
{
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// ??_7?$CombatBehaviorTreeNodeCondition@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
extern void* DAT_142d70308[];

// The condition's expression: an actor-state member function compared with a fly state (16 bytes).
struct FUN_141154ee0_Expression
{
    uint64_t data[2];
};

// src: RTTI (CombatBehaviorTreeNodeCondition<... ActorState::GetFlyState() == FLY_STATE ...>)
struct FUN_141154ee0_ConditionNode
{
    FUN_141154ee0_ConditionNode* FUN_1410cb900(); // CombatBehaviorTreeNode constructor

    FUN_141154ee0_ConditionNode* Construct(const FUN_141154ee0_Expression& e)
    {
        FUN_1410cb900();
        vtable = DAT_142d70308;
        expression = e;
        return this;
    }

    void**                   vtable;     // 0x00
    uint8_t                  unk08[0x20];
    FUN_141154ee0_Expression expression; // 0x28
};

// Reasoned: the tree builder; adding a condition node returns the builder.
struct FUN_141154ee0_Builder
{
    void                   FUN_1410c95a0(void* parent, FUN_141154ee0_ConditionNode* node);
    FUN_141154ee0_Builder* FUN_141154ee0(void* parent, const FUN_141154ee0_Expression& expression);
};

FUN_141154ee0_Builder* FUN_141154ee0_Builder::FUN_141154ee0(void* parent, const FUN_141154ee0_Expression& expression)
{
    void* memory = MemoryManager::GetSingleton().Allocate(sizeof(FUN_141154ee0_ConditionNode), 0, false);
    FUN_141154ee0_ConditionNode* node =
        memory ? static_cast<FUN_141154ee0_ConditionNode*>(memory)->Construct(expression) : NULL;
    FUN_1410c95a0(parent, node);
    return this;
}
}   // namespace f4m_141154ee0
