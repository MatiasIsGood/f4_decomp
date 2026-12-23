// src/f4staging/f4blk_140880000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"

// @f4 0x1408841a0
namespace f4m_1408841a0 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_140886900(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus an 8-byte header.
uint32_t FUN_1408841a0(SizedSource* source)
{
    return ((FUN_140886900(source)->size + 3) & ~3u) + 8;
}
}   // namespace f4m_1408841a0

// @f4 0x1408841c0
namespace f4m_1408841c0 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* FUN_140886900();

extern "C" uint32_t FUN_1408841c0()
{
    UnkStruct_140886900* ptr = FUN_140886900();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_1408841c0

// @f4 0x140884220
namespace f4m_140884220 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct CountedRefHolder {
    CountedRefObject* object;
};

CountedRefObject* FUN_14108b310(void* owner);  // the owner's object

// src: reasoned name (one instance of a getter-into-NiPointer template). Stores the owner's object into the
// counted reference, taking a reference to it and dropping the old one.
void FUN_140884220(void* owner, CountedRefHolder* result)
{
    CountedRefObject* object = FUN_14108b310(owner);
    CountedRefObject* old = result->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        result->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace f4m_140884220

// @f4 0x140884280
namespace f4m_140884280 {
struct CombatFactoryRegistration
{
    const void* vtable;
};
struct FactoryEntry
{
    uint32_t key;
    CombatFactoryRegistration* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const FactoryEntry* chainEnd;
    FactoryEntry inlineEntries[512];
    FactoryEntry* entries;
};

struct FactoryManager
{
    const void* vtable;
    FactoryTable table;
};

struct FactoryKeyPolicy {};

extern const char DAT_142d0c7b8;
extern const char DAT_142d0c7f8;
extern uint32_t DAT_145a5c870;
extern uint32_t DAT_145a5c874;

uint32_t FUN_14108a550(const char* name);
FactoryManager* FUN_140879650();
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14085b100(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* key, CombatFactoryRegistration* const* creator, const FactoryKeyPolicy* policy);
void FUN_14087a680(FactoryTable* table);

__forceinline void RegisterCreator(CombatFactoryRegistration* registration, const uint32_t& key,
                            CombatFactoryRegistration* registrationCreator)
{
    uint32_t keyEntry = key;
    uint32_t hash;
    CombatFactoryRegistration* creator = registrationCreator;
    registration->vtable = &DAT_142d0c7b8;
    FactoryTable* table = &FUN_140879650()->table;
    FUN_141b107a0(&hash, key, 0);
    const uint32_t creatorHash = hash;
    FactoryKeyPolicy policy;
    if (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy))
    {
        do
        {
            FUN_14087a680(table);
        } while (!FUN_14085b100(table, table->entries, creatorHash, &keyEntry, &creator, &policy));
    }
}

CombatFactoryRegistration* FUN_140884280(CombatFactoryRegistration* registration)
{
    uint32_t key;
    if (!(DAT_145a5c874 & 1))
    {
        DAT_145a5c874 |= 1;
        key = FUN_14108a550("CombatMovementRequestFollowActor");
        DAT_145a5c870 = key;
    }
    else
    {
        key = DAT_145a5c870;
    }

    RegisterCreator(registration, key, registration);
    registration->vtable = &DAT_142d0c7f8;
    return registration;
}
}   // namespace f4m_140884280

// @f4 0x140884370
namespace f4m_140884370 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMovementRequestFollowActor;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMovementRequestFollowActor, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMovementRequestFollowActor, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_140884370

// @f4 0x1408843c0
namespace f4m_1408843c0 {
// Registers the CombatMovementRequestFollowActor creator with the combat
// object factory on construction.  src: RTTI (AutoRegisterFactory vftable)

extern "C" char DAT_142d0c7b8[];

extern "C" void* FUN_140879650(void* self);
extern "C" void FUN_14087d810(void* manager, void* key, void** creatorOut);

void* CombatMovementRequestFollowActorFactoryAutoRegisterCtor(void* self, void* key)
{
    *(void**)self = &DAT_142d0c7b8;
    void* local = self;
    void* manager = FUN_140879650(self);
    FUN_14087d810((void*)((uintptr_t)manager + 8), key, &local);
    return self;
}
}   // namespace f4m_1408843c0

// @f4 0x140884430
namespace f4m_140884430 {
void FUN_140884800(void* apThis);

void* FUN_140884430(void* apThis)
{
	FUN_140884800(apThis);
	return apThis;
}
}   // namespace f4m_140884430

// @f4 0x140884450
namespace f4m_140884450 {
void FUN_140884480(char* part);  // sets up the part

// src: reasoned name. An object with a set-up part at +1 and a kind at +4.
struct KindedPart {
    char unk00[4];
    uint32_t kind;  // 04
};

// src: reasoned name (a constructor, written out). Sets up the part, makes the kind 3 and returns the object.
KindedPart* FUN_140884450(KindedPart* object)
{
    FUN_140884480(reinterpret_cast<char*>(object) + 1);
    object->kind = 3;
    return object;
}
}   // namespace f4m_140884450

// @f4 0x140884480
namespace f4m_140884480 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a5c878;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_140885c90();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_140884480(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_140885c90;
    FUN_14087a350(context->manager->target, DAT_145a5c878, &request);
    return object;
}
}   // namespace f4m_140884480

// @f4 0x140884550
namespace f4m_140884550 {
void FUN_140884800(void* apThis);

void* FUN_140884550(void* apThis)
{
	FUN_140884800(apThis);
	return apThis;
}
}   // namespace f4m_140884550

// @f4 0x140884570
namespace f4m_140884570 {
extern void* DAT_142d0cc28[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_140884570 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void FUN_1410cb900(CombatBehaviorTreeConditionalNodeView_140884570* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc1@VCombatBlackboard@@P81@EBA_NPEBVCombatBlackboardFlag@@@ZPEAV2@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_140884570* FUN_140884570(CombatBehaviorTreeConditionalNodeView_140884570* object, const CopiedWords2* words, bool flag)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0cc28;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->flag = flag;
    return object;
}
}   // namespace f4m_140884570

// @f4 0x1408845c0
namespace f4m_1408845c0 {
extern char DAT_142d0c8f8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408845c0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0c8f8;
    return object;
}
}   // namespace f4m_1408845c0

// @f4 0x1408845f0
namespace f4m_1408845f0 {
extern void* DAT_142d0ca18[];
void FUN_1410cb900(void* apThis);

void** FUN_1408845f0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d0ca18;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1408845f0

// @f4 0x140884630
namespace f4m_140884630 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void FUN_141b41d70(void* self, void* src);
extern "C" void* DAT_142d0cae8;

struct Cls_140884630 {
    void* vtable;
    uint8_t unk08[0x20];
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" Cls_140884630* FUN_140884630(Cls_140884630* self, void* src, uint32_t* priority)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0cae8;
    FUN_141b41d70(&self->unk28, src);
    self->unk30 = *priority;
    return self;
}
}   // namespace f4m_140884630

// @f4 0x140884680
namespace f4m_140884680 {
extern char DAT_142d0cba8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140884680(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0cba8;
    return object;
}
}   // namespace f4m_140884680

// @f4 0x1408846b0
namespace f4m_1408846b0 {
extern char DAT_142d0c9b8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408846b0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0c9b8;
    return object;
}
}   // namespace f4m_1408846b0

// @f4 0x1408846e0
namespace f4m_1408846e0 {
extern char DAT_142d0ca88;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408846e0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0ca88;
    return object;
}
}   // namespace f4m_1408846e0

// @f4 0x140884710
namespace f4m_140884710 {
class CombatBehaviorMovementRequest;
class CombatBehaviorTreeNode;

CombatBehaviorTreeNode* FUN_1410cb900(CombatBehaviorTreeNode* node);

class __declspec(novtable) CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode() {}
};

template <class Behavior>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase() {}
    virtual ~CombatBehaviorTreeNodeObjectBase() {}

    CombatBehaviorTreeNodeObjectBase* FUN_140884710()
    {
        this->CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase();
        return this;
    }
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorMovementRequest>;
}   // namespace f4m_140884710

// @f4 0x140884740
namespace f4m_140884740 {
extern char DAT_142d0c958;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140884740(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0c958;
    return object;
}
}   // namespace f4m_140884740

// @f4 0x140884770
namespace f4m_140884770 {
// src: reasoned name. The part built at +1.
struct BytePart3 {
    char unk[3];
};

void FUN_140884480(BytePart3* part);  // builds the part

// src: reasoned name. A 32-bit value passed as a struct.
struct WordValue {
    uint32_t value;  // 00
};

// src: reasoned name. A byte, a three-byte part and a 32-bit value.
struct PartAndValue {
    char unk00;        // 00
    BytePart3 part;    // 01
    WordValue value;   // 04
};

// src: reasoned name. Builds the part, then stores the value.
PartAndValue* FUN_140884770(PartAndValue* object, WordValue value)
{
    FUN_140884480(&object->part);
    object->value = value;
    return object;
}
}   // namespace f4m_140884770

// @f4 0x1408847a0
namespace f4m_1408847a0 {
extern "C" {
    void FUN_1409b3c00(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_1408847a0(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    FUN_1409b3c00(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_1408847a0

// @f4 0x140884800
namespace f4m_140884800 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* FUN_140886900();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* FUN_140884800(LayoutData8* object)
{
    DataLayout* layout = FUN_140886900();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_140884800

// @f4 0x140884880
namespace f4m_140884880 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140884880(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140884880

// @f4 0x1408848c0
namespace f4m_1408848c0 {
void FUN_140884800(void* object);  // tears the object's contents down

// src: reasoned name. A holder cleared after its contents are torn down.
struct ClearedHolder {
    void* pointer;  // 00
};

// src: reasoned name. Tears the contents down, clears the pointer and returns the holder.
ClearedHolder* FUN_1408848c0(ClearedHolder* holder)
{
    FUN_140884800(holder);
    holder->pointer = 0;
    return holder;
}
}   // namespace f4m_1408848c0

// @f4 0x1408848f0
namespace f4m_1408848f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMovementRequest {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMovementRequest (src: RTTI)
extern const void* const DAT_142d0c818[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "MovementRequest": constructor of CombatBehaviorTreeMovementRequest
CombatBehaviorTreeMovementRequest* ConstructCombatBehaviorTreeMovementRequest(CombatBehaviorTreeMovementRequest* tree)
{
    FUN_1410c9500(tree, "MovementRequest");
    tree->vtable = DAT_142d0c818;
    return tree;
}
}   // namespace f4m_1408848f0

// @f4 0x140884920
namespace f4m_140884920 {
struct CombatObjectRegistration {};

void FUN_140884480(CombatObjectRegistration* registration);

struct CombatActionFactory
{
    bool enabled;
    CombatObjectRegistration registration;
    int32_t actionType;

    CombatActionFactory* FUN_140884920();
};

CombatActionFactory* CombatActionFactory::FUN_140884920()
{
    FUN_140884480(&registration);
    actionType = 3;
    return this;
}
}   // namespace f4m_140884920

// @f4 0x140884a00
namespace f4m_140884a00 {
// Runs every registered field handler on this object: each handler gets the address of its field, found at the
// handler's offset from the start of the object.


class FieldHandler
{
public:
    // Slots 0-3 are not used here and their purpose is not known.
    virtual void FirstFunction();
    virtual void SecondFunction();
    virtual void ThirdFunction();
    virtual void FourthFunction();
    virtual void Handle(void* field);

    unsigned char unknown008[8];
    uint32_t offset;
};

// A BSTArray of handler pointers; a private stand-in until include/ has the BSTArray template.
struct HandlerArray
{
    FieldHandler* operator[](uint32_t index) const { return static_cast<FieldHandler**>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

HandlerArray* FUN_140886900();  // the registered handlers

class HandledObject
{
public:
    void FUN_140884a00();
};

void HandledObject::FUN_140884a00()
{
    HandlerArray* handlers = FUN_140886900();
    if (handlers->items.size != 0)
    {
        for (uint32_t index = 0; index < handlers->items.size; ++index)
        {
            FieldHandler* handler = (*handlers)[index];
            handler->Handle(reinterpret_cast<char*>(this) + handler->offset);
        }
    }
}
}   // namespace f4m_140884a00

// @f4 0x140884a60
namespace f4m_140884a60 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c878;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140884a60(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c878, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140884a60

// @f4 0x140884ac0
namespace f4m_140884ac0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectBack {
    char unk;
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct EventObject1 : public EventObjectFront1, public EventObjectBack {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c878;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140884ac0(EventObjectBack* part)
{
    ThreadState* state = DAT_146a8c8f0;
    EventObject1* object = static_cast<EventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c878, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140884ac0

// @f4 0x140884b20
namespace f4m_140884b20 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_140886900(void* object);

void FUN_140884b20(void* object) {
    PointerArray* children = FUN_140886900(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140884b20

// @f4 0x140884bb0
namespace f4m_140884bb0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_1410cb940(Object* obj);

void FUN_140884bb0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1410cb940(obj);
}
}   // namespace f4m_140884bb0

// @f4 0x140884c20
namespace f4m_140884c20 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c878;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140884c20(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c878, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140884c20

// @f4 0x140884c90
namespace f4m_140884c90 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_140886900(void* object);

void FUN_140884c90(void* object) {
    PointerArray* children = FUN_140886900(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140884c90

// @f4 0x140884cf0
namespace f4m_140884cf0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140884cf0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140884cf0

// @f4 0x140884d30
namespace f4m_140884d30 {
class Counted {
public:
    virtual void V00();
    virtual void DeleteThis();
    int32_t refCount;
};

class Listener {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void Apply(void* target);

    uint64_t unk08;
    uint32_t offset;
};

struct SingletonArray_140886900 {
    Listener** data;
    uint64_t capacity;
    uint32_t size;
};

SingletonArray_140886900* GetSingletonArray_140886900();

class CombatBehaviorContextMovementRequest {
public:
    Counted* owner;
    ~CombatBehaviorContextMovementRequest();
};

// src: PC_PDB_2019 0x140884d30
CombatBehaviorContextMovementRequest::~CombatBehaviorContextMovementRequest()
{
    CombatBehaviorContextMovementRequest* self = this;
    Counted* old = self->owner;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
    SingletonArray_140886900* array = GetSingletonArray_140886900();
    uint32_t count = array->size;
    if (count) {
        uint32_t i = 0;
        while (i < array->size) {
            {
                Listener* l = array->data[i];
                l->Apply((uint8_t*)self + l->offset);
                ++i;
            }
        }
    }
}
}   // namespace f4m_140884d30

// @f4 0x140884dd0
namespace f4m_140884dd0 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5c878;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140884dd0(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5c878, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140884dd0

// @f4 0x140884e40
namespace f4m_140884e40 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedHeldObject {
public:
    virtual ~RefCountedHeldObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. An object that holds a counted reference at +0x18.
struct RefHolder18 {
    char pad00[0x18];               // 00
    RefCountedHeldObject* object;  // 18
};

void FUN_14108a530(RefHolder18* holder);  // the rest of the teardown

// src: reasoned name (one instance of a teardown, written out as a free function). Releases the reference held at
// +0x18, then hands the object on to 0x14108a530.
void FUN_140884e40(RefHolder18* holder)
{
    RefCountedHeldObject* held = holder->object;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeleteThis();
    }
    FUN_14108a530(holder);
}
}   // namespace f4m_140884e40

// @f4 0x140884e80
namespace f4m_140884e80 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140884e80(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140884e80

// @f4 0x140884ef0
namespace f4m_140884ef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140884ef0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884ef0

// @f4 0x140884f40
namespace f4m_140884f40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140884f40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884f40

// @f4 0x140884f90
namespace f4m_140884f90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140884f90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140884f90

// @f4 0x140884fe0
namespace f4m_140884fe0 {
struct MemoryManager140884fe0;
extern MemoryManager140884fe0 DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager140884fe0* pool, int* initFlag);
void FUN_141b0f2e0(MemoryManager140884fe0* pool, void* block, int flags);

class CombatObjectBase;

template <class T> class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual T* Create() = 0;
};

// src: RTTI IBSTCreator<CombatObjectBase> (scalar deleting destructor)
IBSTCreator<CombatObjectBase>* IBSTCreator_CombatObjectBase_ScalarDelete(IBSTCreator<CombatObjectBase>* creator,
                                                                         unsigned int flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140884fe0
