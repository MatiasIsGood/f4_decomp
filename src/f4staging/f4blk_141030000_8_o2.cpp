// src/f4staging/f4blk_141030000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x141038010
namespace f4m_141038010 {
struct InitializedOwner141038010 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141038010* FUN_141038010(InitializedOwner141038010* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141038010

// @f4 0x141038040
namespace f4m_141038040 {
struct InitializedOwner141038040 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141038040* FUN_141038040(InitializedOwner141038040* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141038040

// @f4 0x141038070
namespace f4m_141038070 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ClusterMember, BSScrapArrayAllocator>
class ClusterMemberScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ClusterMemberScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ClusterMemberScrapBSTArray* ClusterMemberScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 32  /* sizeof(ClusterMember) */);
    return this;
}
}   // namespace f4m_141038070

// @f4 0x1410380e0
namespace f4m_1410380e0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1410380e0(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1410380e0

// @f4 0x141038100
namespace f4m_141038100 {
extern const void* const DAT_142c49db8[];
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    FUN_141b10d50(entries, callback, count, 0x18);
    return fields;
}
}   // namespace f4m_141038100

// @f4 0x141038170
namespace f4m_141038170 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141038170: construct the array allocator and base, then return it.
void* FUN_141038170(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141038170

// @f4 0x141038190
namespace f4m_141038190 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141038190: construct the array allocator and base, then return it.
void* FUN_141038190(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141038190

// @f4 0x1410381b0
namespace f4m_1410381b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410381b0: construct the array allocator and base, then return it.
void* FUN_1410381b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410381b0

// @f4 0x1410381d0
namespace f4m_1410381d0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410381d0: construct the array allocator and base, then return it.
void* FUN_1410381d0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410381d0

// @f4 0x1410382a0
namespace f4m_1410382a0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1410382a0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1410382a0

// @f4 0x1410382e0
namespace f4m_1410382e0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1410382e0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1410382e0

// @f4 0x1410383a0
namespace f4m_1410383a0 {
#pragma pack(push, 4)

// The default sub-object.  src: reasoned name
extern "C" char DAT_1437b84a4[];

// Initialises the object from the source.  src: reasoned name
extern "C" void FUN_141034140(void* aSource, void* aSelf);

// The object being constructed.  src: reasoned name
struct Self
{
    char pad000[0x0c];
    unsigned long long m_u0c;  // 0x0c
    unsigned int m_u14;        // 0x14
    void* m_p18;               // 0x18
    char pad020[0x08];
    void* m_p28;               // 0x28
};

#pragma pack(pop)

// Initialises the object from the source record.
// src: reasoned name
Self* FUN_1410383a0(Self* self, void* a2)
{
    self->m_u0c = 0;
    self->m_u14 = 0;
    self->m_p18 = DAT_1437b84a4;
    self->m_p28 = NULL;
    FUN_141034140(a2, self);
    return self;
}
}   // namespace f4m_1410383a0

// @f4 0x141038400
namespace f4m_141038400 {
// The global default data block.  src: data in the executable
extern "C" char DAT_1437b84a4[];

// The initialiser.  src: traced callee
extern "C" void FUN_141034140(void* pSource, void* pSelf);

// The object being initialised.  src: reasoned name
struct InitObject {
    uint8_t m_pad000[0xc];
    uint32_t m_uField0c;   // +0x0c
    uint32_t m_uField10;   // +0x10
    uint32_t m_uField14;   // +0x14
    void* m_pField18;      // +0x18
    uint8_t m_pad20[8];
    void* m_pField28;      // +0x28
};

// Initialises the object and forwards to the assigner.  src: reasoned name
InitObject* FUN_141038400(InitObject* self, void* pSource)
{
    self->m_uField0c = 0;
    self->m_uField10 = 0;
    self->m_uField14 = 0;
    self->m_pField18 = DAT_1437b84a4;
    self->m_pField28 = 0;
    FUN_141034140(pSource, self);
    return self;
}
}   // namespace f4m_141038400

// @f4 0x1410384e0
namespace f4m_1410384e0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle {};
class Actor;
template <class T, class U> class BSPointerHandle {};
struct BSTScatterTableDefaultHashPolicy {};
template <class T, class P> class BSTSet {};

// src: RTTI (CombatBlackboardKey base); default constructor is FUN_141001360
class CombatBlackboardKeyBase_FUN_141001360
{
public:
    CombatBlackboardKeyBase_FUN_141001360() throw();
    virtual ~CombatBlackboardKeyBase_FUN_141001360();
};

void* FUN_14088d9d0() throw();
void FUN_141001b70(void* owner, void* key) throw();

template <class T>
class CombatBlackboardKey : public CombatBlackboardKeyBase_FUN_141001360
{
public:
    CombatBlackboardKey() throw();
    virtual ~CombatBlackboardKey() throw() {}
};

typedef CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > Key_1410384e0;

template <class T>
CombatBlackboardKey<T>::CombatBlackboardKey() throw()
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), this);
    DAT_146a8c9c0 = saved;
}

template class CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> >;
}   // namespace f4m_1410384e0

// @f4 0x141038550
namespace f4m_141038550 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141001360(ConstructedObject* object);

extern const char DAT_142d5bbe8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141038550(ConstructedObject* object)
{
    FUN_141001360(object);
    object->vtable = &DAT_142d5bbe8;
    return object;
}
}   // namespace f4m_141038550

// @f4 0x141038670
namespace f4m_141038670 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern float DAT_143845850;
unsigned __int64 FUN_141b158f0();

Object* FUN_141038670(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_141b158f0();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
	float v1 = DAT_143845850 * afArg1;
	apThis->u8 = (__int64)(v1);
	return apThis;
}
}   // namespace f4m_141038670

// @f4 0x141038910
namespace f4m_141038910 {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

class Actor
{
public:
    char pad0[0x28];
    uint32_t m_uiRefCount;     // 0x28 (BSHandleRefObject at 0x20)
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ap) throw();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern ActorHandle DAT_1438cce04;    // the null handle

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) throw()
    {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    T* m_pObject;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() throw();
};

class CombatCluster : public NiRefObject
{
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() throw() : iFlags(0) {}
    T iFlags;
};

class CombatActor
{
public:
    CombatActor(Actor* apActor) throw()
        : fWeightedDPS(-1.0f), fCombatStrength(-1.0f)
    {
        if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
            hActor = DAT_1438cce04;
        else
        {
            ActorHandle tmp = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
            hActor = tmp;
        }
    }

    ActorHandle hActor;     // 0x00
    float fWeightedDPS;     // 0x04
    float fCombatStrength;  // 0x08
    CombatFlagsT<int> Flags; // 0x0c
};

class CombatMember : public CombatActor
{
public:
    CombatMember(Actor* apActor);

    NiPointer<CombatCluster> spCluster;     // 0x10
};

// src: PC_PDB_2019 0x141038910
CombatMember::CombatMember(Actor* apActor) : CombatActor(apActor)
{
}
}   // namespace f4m_141038910

// @f4 0x141038a90
namespace f4m_141038a90 {
float FUN_14047e560(uint64_t);

uint64_t FUN_141038a90(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    const float callResult1 = FUN_14047e560(arg3);
    *reinterpret_cast<float*>(arg1 + 0x10) = callResult1;
    return arg1;
}
}   // namespace f4m_141038a90

// @f4 0x141038ac0
namespace f4m_141038ac0 {
uint32_t * FUN_141038ac0(uint32_t *argument1,uint32_t *argument2)



{

  *argument1 = *argument2;

  argument1[1] = argument2[1];

  argument1[2] = argument2[2];

  argument1[3] = argument2[3];

  argument1[4] = argument2[4];

  argument1[5] = argument2[5];

  argument1[6] = argument2[6];

  argument1[7] = argument2[7];

  argument1[8] = argument2[8];

  *(uint64_t *)(argument1 + 10) = *(uint64_t *)(argument2 + 10);

  argument1[0xc] = argument2[0xc];

  argument1[0xd] = argument2[0xd];

  argument1[0xe] = argument2[0xe];

  *(uint64_t *)(argument1 + 0x10) = *(uint64_t *)(argument2 + 0x10);

  argument1[0x12] = argument2[0x12];

  argument1[0x13] = argument2[0x13];

  argument1[0x14] = argument2[0x14];

  *(uint64_t *)(argument1 + 0x16) = *(uint64_t *)(argument2 + 0x16);

  argument1[0x18] = argument2[0x18];

  argument1[0x19] = argument2[0x19];

  argument1[0x1a] = argument2[0x1a];

  *(uint64_t *)(argument1 + 0x1c) = *(uint64_t *)(argument2 + 0x1c);

  argument1[0x1e] = argument2[0x1e];

  argument1[0x1f] = argument2[0x1f];

  argument1[0x20] = argument2[0x20];

  *(uint64_t *)(argument1 + 0x22) = *(uint64_t *)(argument2 + 0x22);

  argument1[0x24] = argument2[0x24];

  argument1[0x25] = argument2[0x25];

  argument1[0x26] = argument2[0x26];

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  argument1[0x2a] = argument2[0x2a];

  argument1[0x2b] = argument2[0x2b];

  argument1[0x2c] = argument2[0x2c];

  argument1[0x2d] = argument2[0x2d];

  argument1[0x2e] = argument2[0x2e];

  argument1[0x2f] = argument2[0x2f];

  argument1[0x30] = argument2[0x30];

  argument1[0x31] = argument2[0x31];

  *(uint16_t *)(argument1 + 0x32) = *(uint16_t *)(argument2 + 0x32);

  return argument1;

}
}   // namespace f4m_141038ac0

// @f4 0x141038c20
namespace f4m_141038c20 {
class TESForm;

extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;

class BGSWorldLocation {
public:
    BGSWorldLocation() {
        Point.x = DAT_145c08da0;
        Point.y = DAT_145c08da4;
        Point.z = DAT_145c08da8;
        pSpace = 0;
    }

    NiPoint3 Point;
    TESForm* pSpace;
};

class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}

    float fTimeStamp;
};

class DetectionLevels {
public:
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}

    short sVisualLevel;
    short sSoundLevel;
};

class CombatActor {
public:
    CombatActor() : hActor(0), Flags(0) {}

    unsigned hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
};

class CombatTarget : public CombatActor {
public:
    CombatTarget();

    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

// src: PC_PDB_2019 0x141038c20
CombatTarget::CombatTarget() : hDetectingMember(0) {}
}   // namespace f4m_141038c20

// @f4 0x141038da0
namespace f4m_141038da0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141038da0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141038da0

// @f4 0x141038db0
namespace f4m_141038db0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141038db0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141038db0

// @f4 0x141038dc0
namespace f4m_141038dc0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_141038dc0(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_141038dc0

// @f4 0x141038de0
namespace f4m_141038de0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141038de0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141038de0

// @f4 0x141038df0
namespace f4m_141038df0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* FUN_141038df0(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_141038df0

// @f4 0x141038e10
namespace f4m_141038e10 {
uint64_t FUN_141038e10(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x600) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(value2) = arg1;
    *reinterpret_cast<uint64_t*>(arg2) = arg1 + 0x600;
    return arg1;
}
}   // namespace f4m_141038e10

// @f4 0x141038e30
namespace f4m_141038e30 {
// Appends the node to the intrusive list whose head/tail link is held in aLink.
// The node's forward link lives at offset 0x200.
void* FUN_141038e30(void* aNode, void** aLink)
{
    void** nodeNext = (void**)((uintptr_t)aNode + 0x200);
    *nodeNext = nullptr;

    void** previousNext = (void**)*aLink;
    *previousNext = aNode;

    *aLink = nodeNext;
    return aNode;
}
}   // namespace f4m_141038e30

// @f4 0x141038e50
namespace f4m_141038e50 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e50(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e50

// @f4 0x141038e60
namespace f4m_141038e60 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e60(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e60

// @f4 0x141038e70
namespace f4m_141038e70 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const DAT_142d096b8[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase_141038e70(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = DAT_142d096b8;
}
}   // namespace f4m_141038e70

// @f4 0x141038e80
namespace f4m_141038e80 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038e80();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038e80()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038e80

// @f4 0x141038eb0
namespace f4m_141038eb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038eb0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038eb0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038eb0

// @f4 0x141038ee0
namespace f4m_141038ee0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038ee0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038ee0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038ee0

// @f4 0x141038f10
namespace f4m_141038f10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038f10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038f10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038f10

// @f4 0x141038f40
namespace f4m_141038f40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038f40();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038f40()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038f40

// @f4 0x141038f70
namespace f4m_141038f70 {
struct CombatSearchDoor;  // CombatSearchDoor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141038f70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchDoorArray::FUN_141038f70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141038f70

// @f4 0x141038fb0
namespace f4m_141038fb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141038fb0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141038fb0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141038fb0

// @f4 0x141038fe0
namespace f4m_141038fe0 {
struct RefBase_141038fe0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_141038fe0 { RefBase_141038fe0* obj; };

struct ScrapArr_141038fe0 {
    Elem_141038fe0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_141038fe0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141038fe0::FUN_141038fe0() {
    Elem_141038fe0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_141038fe0
