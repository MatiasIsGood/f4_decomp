// src/f4staging/f4blk_140dc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140dc7050
namespace f4m_140dc7050 {
char* FUN_14008a430(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc7050(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg1 + 0x18));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x8));
    char* result4 = FUN_14008a430(value2);
    if (value3 == result4) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<char**>(value6) = arg1;
        return 0;
    }
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *reinterpret_cast<uint32_t*>(value5) += 1;
    return 1;
}
}   // namespace f4m_140dc7050

// @f4 0x140dc70f0
namespace f4m_140dc70f0 {
void FUN_140078140(void*, void*);

int FUN_140dc70f0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140078140(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_140dc70f0

// @f4 0x140dc7120
namespace f4m_140dc7120 {
void FUN_140078140(void*);

int FUN_140dc7120(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_140078140(apArg1);
    }
    return 1;
}
}   // namespace f4m_140dc7120

// @f4 0x140dc7150
namespace f4m_140dc7150 {
void FUN_140078140(void*, void*);

int FUN_140dc7150(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140078140(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_140dc7150

// @f4 0x140dc7180
namespace f4m_140dc7180 {
void FUN_140078140(void*);

int FUN_140dc7180(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_140078140(apArg1);
    }
    return 1;
}
}   // namespace f4m_140dc7180

// @f4 0x140dc71b0
namespace f4m_140dc71b0 {
void FUN_140078340(void*, unsigned char);

int FUN_140dc71b0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_140078340(apArg2, 1);
    }
    return 1;
}
}   // namespace f4m_140dc71b0

// @f4 0x140dc71e0
namespace f4m_140dc71e0 {
void FUN_140078340(void*, unsigned char);

int FUN_140dc71e0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_140078340(apArg1, 1);
    }
    return 1;
}
}   // namespace f4m_140dc71e0

// @f4 0x140dc7230
namespace f4m_140dc7230 {
extern "C" void FUN_140dfd140(void* self, void* a, uint32_t b, uint32_t c);

struct Cls_140dc7230 {
    void* vtable;
    void* unk08;
};

struct Cls_140dc7230_arg {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[0x4];
    void* unk20;
};

extern "C" uint32_t FUN_140dc7230(Cls_140dc7230* self, Cls_140dc7230_arg* arg)
{
    void* vtable = *reinterpret_cast<void**>(self->vtable);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0xe0);
    void* other = arg->unk20;
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(other) + 0x10) == target) {
        void* obj = self->unk08;
        uint32_t count = arg->unk18;
        void* vf = *reinterpret_cast<void**>(obj);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vf) + 0x510))(obj);
        FUN_140dfd140(self->unk08, result, count, 0);
    }
    return 1;
}
}   // namespace f4m_140dc7230

// @f4 0x140dc72b0
namespace f4m_140dc72b0 {
struct SharedObject
{
    virtual void DeleteThis(int32_t flags);
    volatile long references;
};

struct ObjectHandle
{
    void* object;
    SharedObject* shared;
};

struct TargetData
{
    uint8_t unk00[0x68];
    void* anchor;
};

struct TargetSource
{
    uint8_t unk00[0x200];
    void* anchor;
};

struct TargetContext
{
    TargetSource* source;
    TargetData* data;
    uint64_t extra;
};

struct Handler
{
    void** owner;
    void* unk08;

    int32_t FUN_140dc72b0(TargetContext* context);
};

extern void* DAT_1459d75c8;

void FUN_1402f7b50(ObjectHandle* handle, void* object, void* unused);
void FUN_140e1bcd0(void* manager, void* target, ObjectHandle* handle, void* unused, int32_t mode, uint64_t extra,
    bool flagA, bool flagB, bool flagC, bool flagD, bool flagE);

int32_t Handler::FUN_140dc72b0(TargetContext* context)
{
    void* anchor = context->data ? context->data->anchor : context->source->anchor;
    void* expected = *owner;
    if (anchor == expected)
    {
        ObjectHandle handle;
        FUN_1402f7b50(&handle, expected, 0);
        FUN_140e1bcd0(DAT_1459d75c8, unk08, &handle, 0, 1, context->extra, false, false, true, false, false);
        SharedObject* shared = handle.shared;
        if (shared && !_InterlockedDecrement(&shared->references))
            shared->DeleteThis(1);
    }
    return 1;
}
}   // namespace f4m_140dc72b0

// @f4 0x140dc76e0
namespace f4m_140dc76e0 {
struct Arg1;
struct Type1_0;
struct Localm18;
struct Object;
class Type4_8;

struct Arg1
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Localm18
{
	char pad00[0x8];
	Type4_8* p8;
};

struct Object
{
	unsigned __int64 u0;
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern unsigned __int64 DAT_1459d75c8;
void FUN_1402f7b50(void*, Type1_0*, unsigned int);
void FUN_140e1c0b0(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int FUN_140dc76e0(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	Type1_0* v0 = apArg1->p0;
	unsigned char v1 = apArg1->p0->u1a;
	if ((unsigned char)v1 == 0x22 || (unsigned char)v1 == 0x1d)
	{
	FUN_1402f7b50(&kLocalm18, v0, 0);
	FUN_140e1c0b0(DAT_1459d75c8, apThis->u0, &kLocalm18, 1, apArg1->u10, 0xffffffff, 0, 0, 1, 0, 0);
	Type4_8* v2 = kLocalm18.p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140dc76e0

// @f4 0x140dc77b0
namespace f4m_140dc77b0 {
struct Object;
struct Arg1;
struct Type2_20;
struct Type3_0;
struct Type4_8;
class Type5_10;

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
	Type5_10* p10;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x4];
	Type2_20* p20;
};

struct Type2_20
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	unsigned int u0;
};

class Type5_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual unsigned __int64 V162(Arg1*, unsigned __int64, unsigned int);
};

void FUN_140dfd140(Type5_10*, unsigned __int64, unsigned int, unsigned int);

unsigned int FUN_140dc77b0(Object* apThis, Arg1* apArg1)
{
	Type2_20* v0 = apArg1->p20;
	unsigned __int64 v1 = apThis->p0->u0;
	if (v0->u10 == v1)
	{
	unsigned int v2 = v0->u18 < apThis->p8->u0 ? v0->u18 : apThis->p8->u0;
	v0->u18 = v2;
	apThis->p8->u0 = apThis->p8->u0 - v2;
	unsigned int v3 = apArg1->u18;
	unsigned __int64 r0 = apThis->p10->V162(apArg1, v1, v2);
	FUN_140dfd140(apThis->p10, r0, v3, 0);
	}
	return 1;
}
}   // namespace f4m_140dc77b0

// @f4 0x140dc7830
namespace f4m_140dc7830 {
extern "C" {
    void FUN_140e6f680(void* param_rcx, uint32_t param_edx);
}

int32_t FUN_140dc7830(void* param_rcx, void* param_rdx)
{
    void* param_rcx_ptr = *(void**)((uint8_t*)param_rdx + 0x20);
    FUN_140e6f680(param_rcx_ptr, 0);
    return 1;
}
}   // namespace f4m_140dc7830

// @f4 0x140dc7850
namespace f4m_140dc7850 {
void FUN_140e6f680(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140dc7850(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    FUN_140e6f680(value1, 0);
    return 1;
}
}   // namespace f4m_140dc7850

// @f4 0x140dc7890
namespace f4m_140dc7890 {
struct ActorHandle
{
    uint32_t value;
};

struct ReferencedActor
{
    unsigned char formState[0x28];
    uint32_t handleAndReferenceCount;
};

struct ActorReference
{
    ReferencedActor* actor;
};

struct ActorTracker;

struct TrackedActor
{
    unsigned char actorState[0x300];
    ActorTracker* tracker;
};

extern TrackedActor* DAT_1459d6fd0;
extern ActorHandle DAT_1438cce04;

ActorHandle* FUN_1400229c0(ActorHandle* destination, ReferencedActor* actor);
void FUN_140e78e40(ActorTracker* tracker, const ActorHandle* actor);

uint32_t FUN_140dc7890(const ActorReference* reference, TrackedActor* target)
{
    if (target != DAT_1459d6fd0 && target->tracker)
    {
        ReferencedActor* actor = reference->actor;
        ActorHandle handle;
        if (actor && !(actor->handleAndReferenceCount & 0x3ff))
            handle = DAT_1438cce04;
        else
            FUN_1400229c0(&handle, actor);

        FUN_140e78e40(target->tracker, &handle);
    }
    return 1;
}
}   // namespace f4m_140dc7890

// @f4 0x140dc7900
namespace f4m_140dc7900 {
// The object the first lookup resolves.  src: reasoned name
struct LookupSource;

// The node the second lookup resolves; the kind byte is at +0x44.
// src: reasoned name
struct LookupNode {
    char pad00[0x44];
    uint8_t m_ucType;   // +0x44
};

// The object whose position is looked up: the float pair at +0xd0.
// src: reasoned name
struct PositionOwner {
    char pad00[0xd0];
    float m_fX;   // +0xd0
    float m_fY;   // +0xd4
};

// Resolves the lookup source for the object.  src: reasoned name
extern "C" LookupSource* FUN_14040f290(void* pObject);

// Looks the position up in the source's grid.  src: reasoned name
extern "C" LookupNode* FUN_140493df0(LookupSource* pSource, float* pPosition);

// Reports whether the object's grid node is of kind 8.  src: reasoned name
bool FUN_140dc7900(void* unused, PositionOwner* pObject)
{
    if (pObject == NULL)
        goto fail;

    LookupSource* pSource = FUN_14040f290(pObject);
    if (pSource == NULL)
        goto fail;

    LookupNode* pNode = FUN_140493df0(pSource, &pObject->m_fX);
    if (pNode == NULL)
        goto fail;

    if (pNode->m_ucType != 8)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_140dc7900

// @f4 0x140dc7950
namespace f4m_140dc7950 {
// Record returned by the spatial lookup; only the byte at +0x44 is inspected.
// src: reasoned (staging file, no RTTI available)
struct GridRecord {
    uint8_t unknown_00[0x44];
    uint8_t kind;      // +0x44, compared against 8
};

// Lookup source returned by FUN_14040f290.
struct LookupSource;

// Owner of the position tested by the lookup; the position sits at +0xD0.
// src: reasoned (staging file, no RTTI available)
struct LookupOwner {
    uint8_t unknown_00[0xD0];
    float   positionX;   // +0xD0
    float   positionY;   // +0xD4
};

LookupSource* FUN_14040f290(LookupOwner* owner);
GridRecord* FUN_140493df0(LookupSource* source, float* position);

bool FUN_140dc7950(LookupOwner* self)
{
    if (self != 0) {
        LookupSource* source = FUN_14040f290(self);
        if (source != 0) {
            GridRecord* record = FUN_140493df0(source, &self->positionX);
            if (record != 0 && record->kind == 8)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140dc7950

// @f4 0x140dc79c0
namespace f4m_140dc79c0 {
// Reference-counted base: deleted through the virtual destructor when the count drops to zero.
class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
};

// Reference-counted base whose low 10 count bits are the reference count, the rest handle bits.
class BSHandleRefObject : public NiRefObject {
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// Owning pointer to a reference.
class ObjectRefPtr {
public:
    ObjectRefPtr() : ref(0) {}
    ObjectRefPtr(const ObjectRefPtr& other) : ref(other.ref) { Acquire(other.ref); }
    ~ObjectRefPtr()
    {
        if (ref) {
            BSHandleRefObject* handle = ref;
            if ((_InterlockedDecrement(&handle->refCount) & 0x3ff) == 0) {
                handle->DeleteThis();
            }
        }
    }

    void Acquire(TESObjectREFR* acquired)
    {
        if (acquired) {
            _InterlockedIncrement(&acquired->refCount);
        }
        ref = acquired;
    }

    TESObjectREFR* ref;
};

// Owning pointer to a reference-counted object.
class NiRefObjectPtr {
public:
    NiRefObjectPtr(const NiRefObjectPtr& other);
    ~NiRefObjectPtr()
    {
        NiRefObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            delete released;
        }
    }

    NiRefObject* object;
};

// Owner of the slot the looked-up reference is stored into.
struct RefSlotOwner {
    void* source;
};

bool FUN_140f1ca40(NiRefObject* object, ObjectRefPtr* ref) throw();
void* FUN_140df2810(void* source) throw();

// src: reasoned name; looks up the reference for the object and stores it into the owner's slot.
int RefSlotOwner_StoreReference(RefSlotOwner* owner, NiRefObjectPtr object) throw()
{
    ObjectRefPtr ref;
    if (object.object) {
        if (FUN_140f1ca40(object.object, &ref)) {
            new (FUN_140df2810(owner->source)) ObjectRefPtr(ref);
        }
    }
    return 1;
}
}   // namespace f4m_140dc79c0

// @f4 0x140dc7a90
namespace f4m_140dc7a90 {
struct ActorProcess;
struct LookupSource;
struct LocationData;

// Result of the lookup; its kind byte selects the follow-up.
struct LookupResult
{
    uint8_t headerData[0x44];
    uint8_t kind;  // 0x44
};

// Actor fields used here.
struct BehaviorActor
{
    uint8_t headerData[0xd0];
    LocationData* location;  // 0xd0
    uint8_t actorData[0x228];
    ActorProcess* process;  // 0x300
};

LookupSource* FUN_14040f290(BehaviorActor* actor);
LookupResult* FUN_140493df0(LookupSource* source, LocationData** location);
void FUN_140e73f40(ActorProcess* process, BehaviorActor* actor, LocationData** location, float delay);
void FUN_140e0eaa0(BehaviorActor* actor, bool first, bool second, bool third);
void FUN_140d78330(BehaviorActor* actor, bool first, float delay, bool second, bool third);

// Moves the actor on when its lookup yields a kind-8 result, otherwise resets it; always reports handled.
int FUN_140dc7a90(void* context, BehaviorActor** actorRef)
{
    if (!(*actorRef)->process)
        return 1;

    BehaviorActor* actor = *actorRef;
    if (actor)
    {
        LookupSource* source = FUN_14040f290(actor);
        if (source)
        {
            LookupResult* result = FUN_140493df0(source, &actor->location);
            if (result && result->kind == 8)
            {
                BehaviorActor* current = *actorRef;
                FUN_140e73f40(current->process, current, &current->location, 0.0f);
                return 1;
            }
        }
    }

    FUN_140e0eaa0(*actorRef, true, true, true);
    FUN_140d78330(*actorRef, false, 0.0f, true, false);
    return 1;
}
}   // namespace f4m_140dc7a90

// @f4 0x140dc7b50
namespace f4m_140dc7b50 {
extern unsigned char DAT_143828470[];

void FUN_141d7fb80(void*, void*, void*);

int FUN_140dc7b50(void*, void* object)
{
    FUN_141d7fb80(object, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_140dc7b50

// @f4 0x140dc7b80
namespace f4m_140dc7b80 {
extern unsigned char DAT_143828470[];
void FUN_141d7fb80(void*, void*, void*);

int FUN_140dc7b80(void* apArg1)
{
    FUN_141d7fb80(apArg1, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_140dc7b80

// @f4 0x140dc7bd0
namespace f4m_140dc7bd0 {
void FUN_14055d170(void* target, void* value);

bool FUN_140dc7bd0(void** source, void* target)
{
    FUN_14055d170(target, *source);
    return true;
}
}   // namespace f4m_140dc7bd0

// @f4 0x140dc7e70
namespace f4m_140dc7e70 {
class Actor_140dc7e70;
class AIProcess;
class BGSEquipSlot;
class BipedAnim;
class CombatController;
class TESForm;
class TESObjectCELL;
struct ActorVTable;

class BipedAnim
{
public:
    ~BipedAnim() throw();
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;   // 0x0
};

struct BipedAnimSmartPtr
{
    BipedAnim* pPtr;
};

struct NiMatrix3_140dc7e70
{
    float entries[3][3];
    char alignment[12];
};

struct NiTransform_140dc7e70
{
    NiMatrix3_140dc7e70 rotation;
    NiPoint3 translation;
    float translationPad;
    float scale;
    char alignmentEnd[12];
};

class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void* AsNiNode();
    virtual void* AsSwitchNode();
    virtual void* AsGeometry();
    virtual void* AsBSFadeNode();

    char sceneData[0x60];
    NiTransform_140dc7e70 world;
    char boundsData[0x48];
    uint64_t flags;
};

template <class T>
struct NiPointer
{
    T* object;
};

class NiNode : public NiAVObject
{
public:
    char nodeData[0x18];
    struct
    {
        NiPointer<NiAVObject>* data;
        unsigned short growBy;
        unsigned short size;
    } children;
};

class IntrusiveSharedObject
{
};

class IntrusiveObjectPtr
{
public:
    IntrusiveObjectPtr& operator=(IntrusiveSharedObject* object) throw();

    IntrusiveSharedObject* pObject;
};

class BSHandleRefObject_140dc7e70
{
public:
    virtual ~BSHandleRefObject_140dc7e70();
    virtual void DeleteThis();
    unsigned int refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&refCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int refCount;
    unsigned int pad;
    char instanceData[0x100];
    unsigned int uiFlags;   // 0x110
};

struct InstanceDataPtr
{
    TBO_InstanceData* object;
};

class BGSObjectInstance
{
public:
    TESForm* object;
    InstanceDataPtr instanceData;
};

struct EquippedItem
{
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned int equipIndex;
    char pad[0xC];
};

struct EquippedWeapon : EquippedItem
{
};

class TESObjectWEAP
{
public:
    char weaponBase[0x2A8];
    unsigned int uiFlags;
    char weaponData[0x23];
    unsigned char weaponType;   // 0x2cf
};

struct BSPointerHandle
{
    unsigned int index;
};

class TESObjectREFR_140dc7e70
{
public:
    ActorVTable* vtable;
    char formData[0x18];
    BSHandleRefObject_140dc7e70 handleRefObject;
    char referenceData[0x90];
    NiPoint3 angle;
    float anglePad;
    NiPoint3 location;
    float locationPad;
    TESForm* baseObject;
};

struct ActorVTable
{
    char formVirtuals[0x460];
    NiAVObject* (*Get3D)(Actor_140dc7e70*);
    char referenceVirtuals[0xA0];
    BipedAnimSmartPtr* (*GetBiped)(Actor_140dc7e70*, bool);
    char actorVirtuals[0xF0];
    bool (*IsDead)(Actor_140dc7e70*, bool);
    char inventoryVirtuals[0x150];
    const BSPointerHandle* (*DropObject)(Actor_140dc7e70*, BSPointerHandle*, const BGSObjectInstance*,
        TESObjectCELL*, int, const NiPoint3*, const NiPoint3*);
};

class Actor_140dc7e70 : public TESObjectREFR_140dc7e70
{
public:
    char stateBase[0x48];
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned stateFlags : 11;
    unsigned reanimating : 1;
    unsigned weaponState : 3;
    unsigned restState : 28;
    char actorData[0x1C8];
    AIProcess* currentProcess;
    char processData[0x20];
    CombatController* combatController;
};

struct lambda_419dc0a2f9a4f59d321a950f7c517a09
{
    Actor_140dc7e70* actor;
    IntrusiveObjectPtr* model;
    bool* dying;

    int operator()(const EquippedWeapon& equipped) const;
};

extern "C" {
extern TESObjectREFR_140dc7e70* DAT_145aa4388;

TESObjectWEAP* FUN_140e77e70(AIProcess*);
bool FUN_1403fb640(Actor_140dc7e70*, const BGSObjectInstance*, const BGSEquipSlot*);
bool FUN_140e00b50(Actor_140dc7e70*, unsigned int);
NiNode* FUN_140e70ef0(AIProcess*, Actor_140dc7e70*, const BipedAnimSmartPtr&, unsigned int);
void FUN_141b906a0(const NiMatrix3_140dc7e70*, float*, float*, float*);
void FUN_14000ac90(const BSPointerHandle*, TESObjectREFR_140dc7e70**);
void FUN_14047f0e0(TESObjectREFR_140dc7e70*, TESForm*);
void FUN_140482d70(Actor_140dc7e70*, TESObjectREFR_140dc7e70*);
void FUN_140401970(TESObjectREFR_140dc7e70*, NiAVObject*);
void FUN_140e2c630(AIProcess*, Actor_140dc7e70*, TESForm*, const BGSEquipSlot*);
void FUN_14089db20(CombatController*, Actor_140dc7e70*);
}

// src: PC_PDB_2019 0x140dc7e70
int lambda_419dc0a2f9a4f59d321a950f7c517a09::operator()(const EquippedWeapon& equipped) const
{
    const lambda_419dc0a2f9a4f59d321a950f7c517a09* self = this;
    const EquippedWeapon& equippedWeapon = equipped;

    Actor_140dc7e70* owner = self->actor;
    AIProcess* process = owner->currentProcess;
    TESObjectWEAP* lastBoundWeapon = FUN_140e77e70(process);
    unsigned char boundFlag;
    if (equippedWeapon.item.instanceData.object)
        boundFlag = (unsigned char)((equippedWeapon.item.instanceData.object->uiFlags >> 17) & 1);
    else
        boundFlag = (unsigned char)((reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 17) & 1);
    if (boundFlag)
        return 1;

    unsigned char weaponFlag = (unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->uiFlags >> 19);
    if ((weaponFlag & 1) != 0)
        return 1;

    if ((int)self->actor->weaponState < 3)
        return 1;

    if (!FUN_1403fb640(self->actor, &equippedWeapon.item, equippedWeapon.equipSlot))
        return 1;

    if (lastBoundWeapon == reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object))
        return 1;

    if ((unsigned char)(reinterpret_cast<TESObjectWEAP*>(equippedWeapon.item.object)->weaponType - 10) <= 1
        && !FUN_140e00b50(self->actor, equippedWeapon.equipIndex))
        return 1;

    {
        BipedAnimSmartPtr spBipedAnim;
        BipedAnimSmartPtr* bipedAnimRef = self->actor->vtable->GetBiped(self->actor, false);
        spBipedAnim.pPtr = bipedAnimRef->pPtr;
        if (bipedAnimRef->pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&bipedAnimRef->pPtr->refCount));

        struct WeaponBone { NiNode* bone; };
        WeaponBone weaponBone = { FUN_140e70ef0(self->actor->currentProcess, self->actor, spBipedAnim, equippedWeapon.equipIndex) };
        if (weaponBone.bone)
        {
            NiPoint3 point;
            point.x = weaponBone.bone->world.translation.x;
            point.y = weaponBone.bone->world.translation.y;
            point.z = weaponBone.bone->world.translation.z;

            NiAVObject* weaponChild = weaponBone.bone->children.size <= 0 ? nullptr : weaponBone.bone->children.data[0].object;
            *self->model = reinterpret_cast<IntrusiveSharedObject*>(weaponChild);

            NiPoint3 rotate;
            FUN_141b906a0(&weaponBone.bone->world.rotation, &rotate.x, &rotate.y, &rotate.z);

            BSPointerHandle droppedHandle;
            const BSPointerHandle* handle = self->actor->vtable->DropObject(
                self->actor, &droppedHandle, &equippedWeapon.item, nullptr, 1, &point, &rotate);

            TESObjectREFR_140dc7e70* droppedRef = nullptr;
            FUN_14000ac90(handle, &droppedRef);
            TESObjectREFR_140dc7e70* droppedObject = droppedRef;
            if (droppedObject)
            {
                if (*self->dying)
                    FUN_14047f0e0(droppedObject, DAT_145aa4388->baseObject);

                FUN_140482d70(self->actor, droppedObject);
                FUN_140401970(droppedObject, reinterpret_cast<NiAVObject*>(self->model->pObject));
                FUN_140e2c630(self->actor->currentProcess, self->actor, equippedWeapon.item.object, equippedWeapon.equipSlot);
                droppedObject->handleRefObject.DecRefCount();
            }
        }

        if (self->actor->combatController)
            FUN_14089db20(self->actor->combatController, nullptr);

        BipedAnim* bipedAnim = spBipedAnim.pPtr;
        if (bipedAnim && _InterlockedDecrement(reinterpret_cast<long*>(&bipedAnim->refCount)) == 0)
            delete bipedAnim;
    }

    return 1;
}
}   // namespace f4m_140dc7e70
