// src/f4staging/f4blk_141630000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <string.h>

// @f4 0x1416330f0
namespace f4m_1416330f0 {
void FUN_141b41d70(void*, void*);

void* FUN_1416330f0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1416330f0

// @f4 0x141633120
namespace f4m_141633120 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* FUN_141633120(void* self) {
    FUN_141b41ca0(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_141633120

// @f4 0x141633160
namespace f4m_141633160 {
// src: reasoned
struct Wrapper_141633160
{
    Wrapper_141633160(void* target);

    void* target; // 0x00
};

void FUN_1416e6880(Wrapper_141633160* wrapper); // registers the wrapper

// Constructor.
Wrapper_141633160::Wrapper_141633160(void* t) : target(t)
{
    FUN_1416e6880(this);
}
}   // namespace f4m_141633160

// @f4 0x141633230
namespace f4m_141633230 {
struct ContextSlot;
ContextSlot* FUN_141b13830(ContextSlot* slot);
struct ContextSlot {
    void* context;
    ContextSlot() { FUN_141b13830(this); }
};

struct Bucket {
    ContextSlot slot;
    void* head;
    void** tail;
    uintptr_t first, second, third, fourth;
    uint32_t count;

    Bucket() : head(0), tail(&head), first(0), second(0), third(0), fourth(0), count(0) {}
};

struct BucketSet {
    Bucket bucket0;
    Bucket bucket1;
    Bucket bucket2;
    Bucket bucket3;
    Bucket bucket4;
    Bucket bucket5;
    Bucket bucket6;
    Bucket bucket7;
    Bucket bucket8;
    Bucket bucket9;
    Bucket bucket10;
    Bucket bucket11;
    Bucket bucket12;
    Bucket bucket13;
    Bucket bucket14;
    Bucket bucket15;
    Bucket bucket16;
    Bucket bucket17;
    BucketSet();
};

// src: initializes eighteen 64-byte buckets with a context, an empty list and zero counters.
BucketSet::BucketSet() {}
}   // namespace f4m_141633230

// @f4 0x1416335b0
namespace f4m_1416335b0 {
extern "C" const void* DAT_142dbf138[];
extern "C" void FUN_141b10fd0(void* allocator);
extern "C" void FUN_141b10d00(void* base);

struct GraphArray { BSTArrayHeapAllocator allocator; BSTArrayBase elements; };
union GraphLock {
    BSSpinLock lock;
    struct { unsigned owningThread; volatile unsigned lockCount; };
    volatile unsigned __int64 pair;
};
struct GraphPhysicsStepListener {
    const void* vftable;
    void* pDeferredReleaseColObjs;
    unsigned uiCurrIndex;
    void* graphsToUpdate[30];
    GraphArray graphOverflow;
    GraphLock addGraphLock;
    GraphArray deferredMoves;
};

// GraphPhysicsStepListener constructor.  src: PDB 1.10.155
GraphPhysicsStepListener* FUN_1416335b0(GraphPhysicsStepListener* self)
{
    self->vftable = DAT_142dbf138;
    self->pDeferredReleaseColObjs = nullptr;
    self->uiCurrIndex = 0;

    for (unsigned i = 0; i < 30; ++i) {
        self->graphsToUpdate[i] = nullptr;
    }

    GraphArray* overflow = &self->graphOverflow;
    FUN_141b10fd0(overflow);
    FUN_141b10d00(&overflow->elements);
    self->addGraphLock.lock.owningThread = 0;
    self->addGraphLock.lockCount = 0;
    (void)self->addGraphLock.pair;
    FUN_141b10fd0(&self->deferredMoves);
    FUN_141b10d00(&self->deferredMoves.elements);
    return self;
}
}   // namespace f4m_1416335b0

// @f4 0x141633980
namespace f4m_141633980 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141633980 {
    // Takes a reference.
    hkRefPtr_141633980(const hkRefPtr_141633980& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue_141633980 {
    hkRefPtrWithValue_141633980(const hkRefPtrWithValue_141633980& other);

    hkRefPtr_141633980 object;
    uint16_t value;
};

// src: reasoned (copy constructor: takes a reference, copies the value)
hkRefPtrWithValue_141633980::hkRefPtrWithValue_141633980(const hkRefPtrWithValue_141633980& other) : object(other.object), value(other.value)
{
}
}   // namespace f4m_141633980

// @f4 0x1416339d0
namespace f4m_1416339d0 {
void* FUN_1416339d0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1416339d0

// @f4 0x1416339e0
namespace f4m_1416339e0 {
class Shared_1416339e0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };
    char pad0c[0x60 - 0xc];
    uint32_t id;                // 0x60
};

static inline void AddRef_1416339e0(Shared_1416339e0* p)
{
    if (p && p->extra)
    {
        long old, desired;
        do
        {
            old = p->state;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->state, desired, old) != old);
    }
}
static inline void Release_1416339e0(Shared_1416339e0* q)
{
    if (q && q->extra)
    {
        long old, desired;
        do
        {
            old = q->state;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&q->state, desired, old) != old);
        if ((desired & 0xffff) == 0)
            q->Destroy();
    }
}
struct Ref_1416339e0
{
    Shared_1416339e0* ptr;
};
struct Ptr_1416339e0
{
    Shared_1416339e0* ptr;
    Ptr_1416339e0& operator=(const Ref_1416339e0& src) { AddRef_1416339e0(src.ptr); ptr = src.ptr; return *this; }
};
struct Handle_1416339e0
{
    Ptr_1416339e0 object;       // 0x00
    void* extra;                // 0x08
    uint32_t id;                // 0x10

    Handle_1416339e0* FUN_1416339e0(Ref_1416339e0* source, void* extra);
};

Handle_1416339e0* Handle_1416339e0::FUN_1416339e0(Ref_1416339e0* source, void* extraArg)
{
    object = *source;
    extra = extraArg;
    id = object.ptr ? object.ptr->id : 0;
    Release_1416339e0(source->ptr);
    source->ptr = 0;
    return this;
}
}   // namespace f4m_1416339e0

// @f4 0x141633af0
namespace f4m_141633af0 {
extern "C" void FUN_1414b0180(void* self, void* other);

struct FUN_141633af0_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" FUN_141633af0_Struct* FUN_141633af0(FUN_141633af0_Struct* self, FUN_141633af0_Struct* other)
{
    FUN_1414b0180(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace f4m_141633af0

// @f4 0x141633b40
namespace f4m_141633b40 {
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_141633b40 {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" Cls_141633b40* FUN_141633b40(Cls_141633b40* self, Cls_141633b40* src)
{
    self->unk00 = src->unk00;
    FUN_141b41d70(&self->unk08, &src->unk08);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_141633b40

// @f4 0x141633b80
namespace f4m_141633b80 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void FUN_1414a5bd0(Object* apThis);
void FUN_141b41ca0(void* apThis);

Object* FUN_141633b80(Object* apThis)
{
	FUN_1414a5bd0(apThis);
	FUN_141b41ca0(&apThis->k8);
	apThis->u10 = 1;
	return apThis;
}
}   // namespace f4m_141633b80

// @f4 0x141633bd0
namespace f4m_141633bd0 {
struct StateMachineTransitionHeldIdentifier {
    uint64_t value;
};

extern "C" void FUN_1414a5bd0(void* id);
extern "C" void FUN_141b41ca0(void* str);

namespace BShkbUtils
{

struct SavedActiveTransitionInfo {
    SavedActiveTransitionInfo();

    StateMachineTransitionHeldIdentifier SubgraphIdentifier;
    BSFixedString FromStateName;
    StateMachineTransitionHeldIdentifier FromStateIdentifier;
    BSFixedString ToStateName;
    StateMachineTransitionHeldIdentifier ToStateIdentifier;
    BSFixedString StateMachineTransitionHeldName;
    BSFixedString EventName;
    int iToStateID;
    float TimeInTransition;
    short sStateMachineTransitionHeldID;
    unsigned short usTransitionIndex;
    short sFromStateIndex;
    bool bGlobalTransition;
    bool bApplySelfTransition;
};

}

// src: PC_PDB_2019 0x141633bd0
BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo()
{
    FUN_1414a5bd0(&SubgraphIdentifier);
    FUN_141b41ca0(&FromStateName);
    FUN_1414a5bd0(&FromStateIdentifier);
    FUN_141b41ca0(&ToStateName);
    FUN_1414a5bd0(&ToStateIdentifier);
    FUN_141b41ca0(&StateMachineTransitionHeldName);
    FUN_141b41ca0(&EventName);

    iToStateID = -1;
    TimeInTransition = 0.0f;
    sStateMachineTransitionHeldID = -1;
    usTransitionIndex = 0xffff;
    sFromStateIndex = -1;
    bGlobalTransition = false;
    bApplySelfTransition = false;
}
}   // namespace f4m_141633bd0

// @f4 0x141633ca0
namespace f4m_141633ca0 {
// FUN_141633ca0: runs FUN_141b41ca0 on itself and FUN_141b41ca0 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_141633ca0 {
    uint64_t unk00;  // 00

    void FUN_141b41ca0();
};

struct Object_141633ca0 {
    uint64_t unk00;  // 00
    Part_141633ca0 part;  // 08

    void FUN_141b41ca0();
    Object_141633ca0* FUN_141633ca0();
};

Object_141633ca0* Object_141633ca0::FUN_141633ca0()
{
    FUN_141b41ca0();
    part.FUN_141b41ca0();
    return this;
}
}   // namespace f4m_141633ca0

// @f4 0x141633cc0
namespace f4m_141633cc0 {
void FUN_141b41d70(void*, void*);

void* FUN_141633cc0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace f4m_141633cc0

// @f4 0x141633cf0
namespace f4m_141633cf0 {
extern "C" {
    void FUN_141b41ca0(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* FUN_141633cf0(TargetObject* self) {
    FUN_141b41ca0(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace f4m_141633cf0

// @f4 0x141633d30
namespace f4m_141633d30 {
// src: PC_PDB_2019 0x141633d30
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()

extern __m128 DAT_143828650;   // Havok quad constant (0,0,0,1): identity quaternion
extern __m128 DAT_143828480;   // Havok quad constant (1,1,1,1)

struct hkVector4
{
	__m128 m_quad;

	void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
	void setZero() { m_quad = _mm_setzero_ps(); }
};

struct hkQuaternion
{
	hkVector4 m_vec;

	void setIdentity() { m_vec.m_quad = DAT_143828650; }
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;

	void setIdentity()
	{
		m_translation.setZero();
		m_rotation.setIdentity();
		m_scale.m_quad = DAT_143828480;
	}
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float data[4];

		void Set(const hkVector4& v) { memcpy_s(data, sizeof(data), &v, sizeof(v)); }
	};

	struct SavedHavokQuaternionData
	{
		float data[4];

		void Set(const hkQuaternion& q) { memcpy_s(data, sizeof(data), &q, sizeof(q)); }
	};

	struct SavedHavokQsTransformData
	{
		float data[12];

		void Set(const hkQsTransform& t) { memcpy_s(data, sizeof(data), &t, sizeof(t)); }
	};

	struct SavedLookAtModifierBoneData
	{
		SavedLookAtModifierBoneData();

		SavedHavokVectorData CurrentFwdAxisLS;          // 00
		SavedHavokQuaternionData CurrentRotMS;          // 10
		float fCurrentGain;                             // 20
		float fDefaultOffsetFwd;                        // 24
		float fDefaultOffsetVert;                       // 28
		SavedHavokQsTransformData CustomRefTransformMS; // 2C
		SavedHavokQsTransformData CustomRefTransformLS; // 5C
		float fCustomOffsetFwd;                         // 8C
		float fCustomOffsetVert;                        // 90
		SavedHavokQsTransformData CurrentRefTransformMS; // 94
		SavedHavokQsTransformData CurrentRefTransformLS; // C4
		float fCurrentOffsetFwd;                        // F4
		float fCurrentOffsetVert;                       // F8
	};
}

BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()
	: fCurrentGain(0.0f)
	, fDefaultOffsetFwd(0.0f)
	, fDefaultOffsetVert(0.0f)
	, fCustomOffsetFwd(0.0f)
	, fCustomOffsetVert(0.0f)
	, fCurrentOffsetFwd(0.0f)
	, fCurrentOffsetVert(0.0f)
{
	hkVector4 fwd;
	fwd.set(0.0f, 1.0f, 0.0f, 0.0f);
	CurrentFwdAxisLS.Set(fwd);

	hkQuaternion quat;
	quat.setIdentity();
	CurrentRotMS.Set(quat);

	hkQsTransform identity;
	identity.setIdentity();
	CustomRefTransformMS.Set(identity);
	identity.setIdentity();
	CustomRefTransformLS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformMS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformLS.Set(identity);
}
}   // namespace f4m_141633d30

// @f4 0x141633e90
namespace f4m_141633e90 {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void FUN_14162fbb0(void*, void*);

Object* FUN_141633e90(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	FUN_14162fbb0(&apThis->k10, &apArg1->k10);
	FUN_14162fbb0(&apThis->k30, &apArg1->k30);
	return apThis;
}
}   // namespace f4m_141633e90

// @f4 0x141633ef0
namespace f4m_141633ef0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// An array whose block comes from a scrap heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSScrapArray {
    BSScrapArray() { FUN_141b10d00(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace BShkbUtils {
// The look-at settings saved from a behavior graph.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SavedLookAtModifierData {
public:
    SavedLookAtModifierData();

    bool enabled;
    bool lookUp;
    bool lookDown;
    uint32_t bone;
    bool saved;
    BSScrapArray targets;
    BSScrapArray weights;
};

// src: modding community (Buffout 4 PDB)
SavedLookAtModifierData::SavedLookAtModifierData() : enabled(false), lookUp(false), lookDown(false), bone(0), saved(false)
{
}
}
}   // namespace f4m_141633ef0

// @f4 0x141633f50
namespace f4m_141633f50 {
struct Record_141633f50
{
    char pad00[8];
    uint16_t a;                 // 0x08
    uint16_t b;                 // 0x0A
    uint16_t c;                 // 0x0C
};

void* FUN_141b41d70(void* self, const void* src);

Record_141633f50* FUN_141633f50(Record_141633f50* self, const Record_141633f50* src)
{
    FUN_141b41d70(self, src);
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace f4m_141633f50

// @f4 0x141633f90
namespace f4m_141633f90 {
struct Object
{
    uint8_t unknown000[8];
    int16_t unknown008;
    int16_t unknown00a;
    int16_t unknown00c;
};

void FUN_141b41ca0();

Object* FUN_141633f90(Object* object)
{
    FUN_141b41ca0();
    object->unknown008 = -1;
    object->unknown00a = 0;
    object->unknown00c = 0;
    return object;
}
}   // namespace f4m_141633f90

// @f4 0x141633fe0
namespace f4m_141633fe0 {
extern "C" void FUN_141b41d70(void* self, void* other);

struct Cls_141633fe0 {
    uint8_t unk00[8];
    uint64_t field08;
    uint32_t field10;
    uint16_t field14;
    uint16_t field16;
    uint16_t field18;
    uint16_t field1a;
};

extern "C" Cls_141633fe0* FUN_141633fe0(Cls_141633fe0* self, Cls_141633fe0* other)
{
    FUN_141b41d70(self, other);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field14 = other->field14;
    self->field16 = other->field16;
    self->field18 = other->field18;
    self->field1a = other->field1a;
    return self;
}
}   // namespace f4m_141633fe0
