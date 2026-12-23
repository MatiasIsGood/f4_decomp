// src/f4staging/f4blk_1419c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419c0010
namespace f4m_1419c0010 {
struct Hit_1419c0010
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint16_t unk2c;
    uint16_t unk2e;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint32_t unk40;
    uint16_t unk44;
    uint16_t unk46;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t unk50;
    uint64_t unk58;
};

struct hknpAllHitsCollector_1419c0010
{
    void* vptr;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 filter;
    Hit_1419c0010* hits;
    uint32_t size;
    uint32_t capacity;
};

struct Allocator_1419c0010
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t byteCount);
};

extern __m128 DAT_143828670;
extern uint8_t DAT_142c4cec8[];
extern uint8_t DAT_14382a4d0[];

void FUN_141a6c890(void* arg1, void* arg2, void* arg3, hknpAllHitsCollector_1419c0010* collector);

static inline Allocator_1419c0010* GlobalAllocator_1419c0010()
{
    return reinterpret_cast<Allocator_1419c0010*>(DAT_14382a4d0);
}

void FUN_1419c0010(void* arg1, void* arg2, void* arg3)
{
    hknpAllHitsCollector_1419c0010 collector;
    Hit_1419c0010 hits[10];
    void** vptrSlot = &collector.vptr;

    collector.hits = hits;
    collector.capacity = 0x8000000a;
    collector.unk08 = 0;
    *vptrSlot = DAT_142c4cec8;

    const __m128 zero = _mm_setzero_ps();
    Hit_1419c0010* current = hits;
    int count = 9;
    do {
        --count;
        current->unk58 = 0;
        current->unk00 = zero;
        current->unk10 = zero;
        current->unk20 = 0x7f7fffee;
        current->unk28 = 0x7fffffff;
        current->unk30 = 0xffffffff;
        current->unk2c = 0xffff;
        current->unk34 = 0;
        current->unk38 = 0;
        current->unk40 = 0x7fffffff;
        current->unk48 = 0xffffffff;
        current->unk44 = 0xffff;
        current->unk4c = 0;
        current->unk50 = 0;
        ++current;
    } while (count >= 0);

    collector.filter = DAT_143828670;
    collector.size = 0;
    FUN_141a6c890(arg1, arg2, arg3, &collector);

    uint32_t capacity = collector.capacity;
    *vptrSlot = DAT_142c4cec8;
    collector.size = 0;
    collector.filter = DAT_143828670;

    if ((int)capacity >= 0)
        GlobalAllocator_1419c0010()->Free(collector.hits, (capacity & 0x3fffffff) * 96);
}
}   // namespace f4m_1419c0010

// @f4 0x1419c0380
namespace f4m_1419c0380 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1419c0380 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419c0380
template <>
void hkRefPtr<Obj_1419c0380>::setAndDontIncrementRefCount(Obj_1419c0380* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1419c0380

// @f4 0x1419c0410
namespace f4m_1419c0410 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int DAT_145b02960;
extern unsigned char DAT_142de9c58[];
void FUN_141a6b7d0(void*, void*, void*);
void* FUN_141a71380(void*, void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* FUN_1419c0410(Object* apArg1, void* apArg2, Object2* apArg3)
{
    FUN_141a6b7d0(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142de9c58;
    apArg1->m50 = 0;
    apArg3->m64 = 1;
    Object3* result2 = (Object3*)TlsGetValue(DAT_145b02960);
    void* result3 = result2->m58->vf1(0x80);
    void* value5 = 0;
    if (result3 != 0)
    {
        void* result4 = FUN_141a71380(result3, apArg3);
        value5 = result4;
    }
    if (apArg1->m50 != 0 && (void*)apArg1->m50 != (void*)value5)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = value5;
    return apArg1;
}
}   // namespace f4m_1419c0410

// @f4 0x1419c04d0
namespace f4m_1419c04d0 {
// src: PC_PDB_2019 0x1419c04d0
struct hkbContext { int m_x; };
struct hkbGeneratorOutput { int m_x; };
struct hkVector4f { float m_x; };
struct hkBinaryReal { unsigned int m_value; };
void FUN_141a6b830(void*, hkbContext const&, hkbGeneratorOutput const&,
    hkVector4f const&, hkBinaryReal, float, hkVector4f&);

void FUN_1419c04d0(void* self, hkbContext const& ctx,
    hkbGeneratorOutput const& out, hkVector4f const& vec,
    hkBinaryReal br, float n, hkVector4f& result)
{
    FUN_141a6b830(self, ctx, out, vec, br, n, result);
}
}   // namespace f4m_1419c04d0

// @f4 0x1419c0510
namespace f4m_1419c0510 {
// src: PC_PDB_2019 0x1419c0510

class hkVector4f;

// Havok's scalar float broadcast over four lanes.
class hkSimdFloat32
{
public:
    __m128 m_real;

    hkSimdFloat32() : m_real(_mm_setzero_ps()) {}
    explicit hkSimdFloat32(float const& x) : m_real(_mm_shuffle_ps(_mm_load_ss(&x), _mm_load_ss(&x), 0)) {}
};

class hkBool
{
public:
    bool m_bool;
    hkBool(bool b) : m_bool(b) {}
};

class hknpCharacterRigidBody
{
public:
    void setLinearVelocity(hkVector4f const& newVelocity, hkSimdFloat32 const& timestep, hkBool active);
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;
    T* operator->() const { return m_pntr; }
};

class hkbnpCharacterRigidBodyController
{
public:
    virtual void integrate(hkVector4f const& newVelocity, float timestep);

private:
    char m_base[0x48];
    hkRefPtr<hknpCharacterRigidBody> m_characterRigidBody;
};

void hkbnpCharacterRigidBodyController::integrate(hkVector4f const& newVelocity, float timestep)
{
    hkSimdFloat32 simdTimeStep(timestep);
    m_characterRigidBody->setLinearVelocity(newVelocity, simdTimeStep, hkBool(true));
}
}   // namespace f4m_1419c0510

// @f4 0x1419c0550
namespace f4m_1419c0550 {
// Stand-in declaration of the owning class; only the target function is needed.
class hkbnpCharacterRigidBodyController
{
public:
    virtual bool isIntegratedWithPhysics() const;
};

// src: PC_PDB_2019 0x1419c0550
bool hkbnpCharacterRigidBodyController::isIntegratedWithPhysics() const
{
    return true;
}
}   // namespace f4m_1419c0550

// @f4 0x1419c0560
namespace f4m_1419c0560 {
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId { int m_serialAndIndex; };

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBody
{
    char pad00[0x30];
    hkVector4f m_position;      // 0x30
    char pad40[0x50];
};

class hknpWorld
{
public:
    char pad00[0x20];
    hknpBody* m_bodies;         // 0x20
    char pad28[0x668];
    hknpThreadSafetyCheck m_check;  // 0x690

    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_check));
        return m_bodies[id.m_serialAndIndex];
    }
};

class hknpCharacterRigidBody
{
public:
    char pad00[0x10];
    int m_bodyId;               // 0x10
    int pad14;
    hknpWorld* m_world;         // 0x18? see below
};

struct RigidBodyRef
{
    char pad00[0x10];
    hknpBodyId m_bodyId;        // 0x10
    char pad14[0xc];
    hknpWorld* m_world;         // 0x20
};

class hkbnpCharacterController
{
public:
    virtual ~hkbnpCharacterController();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    char pad08[0x48];
};

class hkbnpCharacterRigidBodyController : public hkbnpCharacterController
{
public:
    virtual void getPosition(hkVector4f& positionOut) const;
    RigidBodyRef* m_characterRigidBody;     // 0x50
    char pad58[8];
};

// src: PC_PDB_2019 0x1419c0560
void hkbnpCharacterRigidBodyController::getPosition(hkVector4f& positionOut) const
{
    const hknpBody& body = m_characterRigidBody->m_world->getBody(m_characterRigidBody->m_bodyId);
    positionOut = body.m_position;
}
}   // namespace f4m_1419c0560

// @f4 0x1419c05d0
namespace f4m_1419c05d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

void FUN_141a724e0(void*);

void FUN_1419c05d0(Object* apArg1)
{
    FUN_141a724e0(apArg1->m50);
}
}   // namespace f4m_1419c05d0

// @f4 0x1419c05e0
namespace f4m_1419c05e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object3* m20; // +0x20
};

struct Object3
{
    char pad0[0x20];
    void* __restrict m20; // +0x20
    bool pad28[0xb8];
    void* me0; // +0xe0
    uint8_t pade8[0x5a8];
    unsigned char m690; // +0x690
};

struct Object4
{
    uint8_t pad0[0x68];
    int m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x40];
    __m128 m40; // +0x40
};

struct Object6
{
    __m128 m0; // +0x0
};


void FUN_1414b2500(void*) throw();
void FUN_1414b2640(void*);

__m128 FUN_1419c05e0(Object* apArg1, Object6* apArg2)
{
    Object3* value2;
    value2 = apArg1->m50->m20;
    Object2* value;
    value = (&apArg1->m50)[0];
    auto t2 = apArg1->m50->m10;
    FUN_1414b2500(&apArg1->m50->m20->m690);
    __int64 value3;
    value3 = (__int64)t2;
    Object4* value4;
    auto t3 = (uint8_t*)value2->m20;
    value4 = (Object4*)(t3 + (144 * value3));
    FUN_1414b2640(&value2->m690);
    Object3* value5 = (&value->m20)[0];
    auto t1 = value4->m68;
    FUN_1414b2500(&value->m20->m690);
    Object5* value7 = (Object5*)(((uint8_t*)value5->me0) + (((__int64)t1) << 7));
    FUN_1414b2640(&value5->m690);
    __m128 hoist0 = value7->m40;
    (&apArg2->m0)[0] = hoist0;
    return hoist0;
}
}   // namespace f4m_1419c05e0

// @f4 0x1419c0690
namespace f4m_1419c0690 {
extern float DAT_142c48d60;

struct SubObject0600_1419c0690
{
    uint8_t unk00;                 
    uint8_t enabled;               
    uint16_t unk02;                
    uint32_t unk04;                
    uint64_t unk08;                
};

struct Params0600_1419c0690
{
    uint32_t unk00;                
    uint32_t unk04;                
    float scale;                   
    float invScale;                
};

struct VirtualTarget0600_1419c0690
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28(Params0600_1419c0690* params, SubObject0600_1419c0690* sub) = 0;
};

struct Context0600_1419c0690
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    SubObject0600_1419c0690 sub20;                
    __m128 vector30;                    
    uint64_t unk40;                     
    uint64_t unk48;                     
    VirtualTarget0600_1419c0690* target50;        
};

bool FUN_1419c0690(Context0600_1419c0690* context, uint32_t unused, float scale, __m128* output)
{
    VirtualTarget0600_1419c0690* target = context->target50;
    Params0600_1419c0690 params;
    params.scale = scale;
    params.invScale = DAT_142c48d60 / scale;
    target->unk28(&params, &context->sub20);

    bool enabled = context->sub20.enabled != 0;
    if (enabled)
        *output = context->vector30;
    return enabled;
}
}   // namespace f4m_1419c0690

// @f4 0x1419c06f0
namespace f4m_1419c06f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* FUN_1419c06f0(Object* apArg1)
{
    return apArg1->m50->m20;
}
}   // namespace f4m_1419c06f0

// @f4 0x1419c0700
namespace f4m_1419c0700 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
};


void* FUN_1419c0700(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m50->m10;
    return apArg2;
}
}   // namespace f4m_1419c0700

// @f4 0x1419c0710
namespace f4m_1419c0710 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* FUN_1419c0710(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1419c0710

// @f4 0x1419c0720
namespace f4m_1419c0720 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1419c0720 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1419c0720();
};

hkRefPtr_1419c0720::~hkRefPtr_1419c0720() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1419c0720

// @f4 0x1419c0780
namespace f4m_1419c0780 {
struct Object;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void FUN_141a6b810(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1419c0780(Object* apArg1)
{
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = 0;
    FUN_141a6b810(apArg1);
}
}   // namespace f4m_1419c0780

// @f4 0x1419c07e0
namespace f4m_1419c07e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419c07e0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419c07e0

// @f4 0x1419c0810
namespace f4m_1419c0810 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419c0810(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419c0810

// @f4 0x1419c0880
namespace f4m_1419c0880 {
// src: PC_PDB_2019 0x1419c0880
// hkbnpCharacterRigidBodyController::`scalar deleting destructor'(unsigned int)
//
// Deletes the controller: releases the character rigid body it holds, runs the base destructor and,
// when the low bit of the flags asks for it, gives the object's memory back to the heap allocator of
// the threading memory router.

// Havok's memory router keeps its heap allocator in a thread-local router.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int DAT_145b02960;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// A Havok object that carries a 16-bit reference count under its memory size.
// The dword at +8 packs both halves: the count is the low half.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };

    char m_routerPad[0x44];
};

// The rigid body the controller drives; releasing the reference asks the object to delete itself.
class hknpCharacterRigidBody
{
public:
    virtual ~hknpCharacterRigidBody();
    virtual const void* getClassType() const;   // +0x08
    virtual int getReferenceCount() const;      // +0x10
    virtual void deleteThis();                  // +0x18

    union
    {
        uint32_t m_referenceCountWord;          // +0x08
        struct
        {
            uint16_t m_referenceCount;          // low half: the count
            uint16_t m_memSizeAndFlags;         // high half: zero for objects that are not counted
        };
    };
};

template <class T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkbnpCharacterController : public hkReferencedObject
{
public:
    virtual ~hkbnpCharacterController();
};

// src: PC_PDB_2019 (hkbnpCharacterController plus the character rigid body reference; 96 bytes)
class hkbnpCharacterRigidBodyController : public hkbnpCharacterController
{
    friend void* FUN_1419c0880(hkbnpCharacterRigidBodyController* self, unsigned int flags);

public:
    hkRefPtr<hknpCharacterRigidBody> m_characterRigidBody;   // +0x50
    char m_tailPad[8];
};

void* FUN_1419c0880(hkbnpCharacterRigidBodyController* self, unsigned int flags)
{
    hknpCharacterRigidBody* body = self->m_characterRigidBody.m_pntr;
    if (body != 0 && body->m_memSizeAndFlags != 0)
    {
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = body->m_referenceCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange((long*)&body->m_referenceCountWord,
                                           (long)newValue, (long)oldValue) != (long)oldValue);
        if ((newValue & 0xFFFF) == 0)
            body->deleteThis();
    }
    self->m_characterRigidBody.m_pntr = 0;
    self->hkbnpCharacterController::~hkbnpCharacterController();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbnpCharacterRigidBodyController);
        unsigned short recorded = self->m_memSizeAndFlags;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_1419c0880

// @f4 0x1419c0940
namespace f4m_1419c0940 {
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
};

struct hknpBodyId
{
	int m_serialAndIndex;   // 00
	int value() const { return m_serialAndIndex; }
};

struct hknpMotionId
{
	int m_value;   // 00
	int value() const { return m_value; }
};

class hknpReadAccessScope
{
	public:
		hknpReadAccessScope( hknpThreadSafetyCheck& arCheck ) : m_check( arCheck ) { m_check.acquireReadAccess(); }
		~hknpReadAccessScope() { m_check.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
	public:
		uint8_t unk00[0x68];         // 00
		hknpMotionId m_motionId;     // 68
		uint8_t unk6c[0x24];         // 6c
};

class hknpMotion
{
	public:
		uint8_t unk00[0x40];         // 00
		hkVector4f m_linearVelocity; // 40
		uint8_t unk50[0x30];         // 50
};

class hknpWorld
{
	public:
		const hknpBody& getBody( hknpBodyId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_bodies[aId.value()];
		}
		const hknpMotion& getMotion( hknpMotionId aId ) const
		{
			hknpReadAccessScope scope( m_threadSafetyCheck );
			return m_motions[aId.value()];
		}

		uint8_t unk000[0x20];                            // 000
		hknpBody* m_bodies;                              // 020
		uint8_t unk028[0xb8];                            // 028
		hknpMotion* m_motions;                           // 0e0
		uint8_t unk0e8[0x5a8];                           // 0e8
		mutable hknpThreadSafetyCheck m_threadSafetyCheck; // 690
};

class hknpCharacterRigidBody
{
	public:
		const hkVector4f& getLinearVelocity() const;

		void* vtable;               // 00
		uint8_t unk08[0x8];         // 08
		hknpBodyId m_bodyId;        // 10
		uint8_t unk14[0x4];         // 14
		const void* m_shape;        // 18
		hknpWorld* m_world;         // 20
};

// src: PC_PDB_2019 0x1419c0940
// Q14: hknpReadAccessScope is a guard shaped to reproduce the read-access acquire/release pair around each body/motion lookup.
const hkVector4f& hknpCharacterRigidBody::getLinearVelocity() const
{
	return m_world->getMotion( m_world->getBody( m_bodyId ).m_motionId ).m_linearVelocity;
}
}   // namespace f4m_1419c0940

// @f4 0x1419c09d0
namespace f4m_1419c09d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1414b2500(void*);
void FUN_1414b2640(void*);

void* FUN_1419c09d0(Object* apArg1)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m10;
    FUN_1414b2500(&apArg1->m20->m690);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    FUN_1414b2640(&value->m690);
    return &value3->m30;
}
}   // namespace f4m_1419c09d0

// @f4 0x1419c0a20
namespace f4m_1419c0a20 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj_1419c0a20 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1419c0a20
template <>
void hkRefPtr<Obj_1419c0a20>::setAndDontIncrementRefCount(Obj_1419c0a20* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1419c0a20

// @f4 0x1419c0a90
namespace f4m_1419c0a90 {
extern void* DAT_142de9d00;
extern uint32_t DAT_145b02960;
extern void* (__stdcall* DAT_142c175d0)(uint32_t index);

void* FUN_141a745f0(void* allocator, void* source, int flags);

struct TlsBlock_1419c0a90
{
    char pad00[0x58];
    void* allocator;    
};

struct AllocatorVtable_1419c0a90
{
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct SourceObject_1419c0a90
{
    char pad00[0x18];
    void* unk18;        
};

struct ResultObject_1419c0a90
{
    void* vtable;       
    uint32_t unk08;     
    uint32_t unk0c;
    void* unk10;        
};

ResultObject_1419c0a90* FUN_1419c0a90(ResultObject_1419c0a90* result, SourceObject_1419c0a90* source)
{
    result->vtable = &DAT_142de9d00;
    result->unk08 = 0xffff0001;

    TlsBlock_1419c0a90* tls = (TlsBlock_1419c0a90*)DAT_142c175d0(DAT_145b02960);
    AllocatorVtable_1419c0a90* allocator = (AllocatorVtable_1419c0a90*)tls->allocator;
    void* memory = allocator->unk08(0x48);

    if (memory != 0)
        result->unk10 = FUN_141a745f0(memory, source->unk18, 0);
    else
        result->unk10 = 0;

    return result;
}
}   // namespace f4m_1419c0a90

// @f4 0x1419c0b10
namespace f4m_1419c0b10 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142de9d00[];

void* FUN_1419c0b10(Object* apArg1)
{
    apArg1->m0 = DAT_142de9d00;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c0b10

// @f4 0x1419c0b50
namespace f4m_1419c0b50 {
struct hkbPoweredRagdollControlData;
struct hkbRigidBodyRagdollControlData;
struct hkQsTransformf;

inline float hkMath_clamp(float x, float mi, float ma) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma)));
}

struct hkbRagdollControllerData {
    union {
        const hkbPoweredRagdollControlData* m_poweredControlData;
        const hkbRigidBodyRagdollControlData* m_rigidBodyControlData;
    };
    char m_numControlDatas;
    const int* m_boneIndexToDataIndex;
    const float* m_boneWeights;
    const hkQsTransformf* m_poseLocalSpace;
    const hkQsTransformf* m_worldFromModel;
};

struct hkaSkeleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int m_numBones;
};

struct hknpRagdoll {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    const hkaSkeleton* m_skeleton;
};

template <typename T>
struct hkArrayRef {
    const T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void setUserData(const T* ptr, int size) {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = size | 0x80000000;
    }

    void clearUserData() {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0;
    }
};

class hknpRagdollMotorController {
public:
    virtual ~hknpRagdollMotorController();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void driveToPose();

    uint64_t unk08;
    const hknpRagdoll* m_ragdoll;
    float m_gain;
    uint32_t unk1C;
    hkArrayRef<hkQsTransformf> m_poseLocalSpace;
    hkArrayRef<float> m_boneWeights;
};

class hkbRagdollController {
public:
    virtual ~hkbRagdollController();
    uint64_t unk08;
};

class hkbnpRagdollPoweredConstraintController : public hkbRagdollController {
public:
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void driveToPose(const hkbRagdollControllerData& data, float deltaTime);

protected:
    void updateJointMotors(const hkbPoweredRagdollControlData* controlData, const int* boneIndexToDataIndex, const float* boneWeights);

    hknpRagdollMotorController* m_controller;
};

// src: PC_PDB_2019 0x1419c0b50
void hkbnpRagdollPoweredConstraintController::driveToPose(const hkbRagdollControllerData& data, float deltaTime) {
    (void)deltaTime;
    updateJointMotors(data.m_poweredControlData, data.m_boneIndexToDataIndex, data.m_boneWeights);
    if (data.m_numControlDatas <= 0) {
        m_controller->m_gain = hkMath_clamp(0.0f, 0.0f, 1.0f);
    }

    int numBones = m_controller->m_ragdoll->m_skeleton->m_numBones;
    m_controller->m_poseLocalSpace.setUserData(data.m_poseLocalSpace, numBones);
    m_controller->m_boneWeights.setUserData(data.m_boneWeights, numBones);

    m_controller->driveToPose();

    m_controller->m_poseLocalSpace.clearUserData();
    m_controller->m_boneWeights.clearUserData();
}
}   // namespace f4m_1419c0b50

// @f4 0x1419c0e80
namespace f4m_1419c0e80 {
struct Target_1419c0e80
{
    uint8_t unk00[0x10];
    uint8_t flag;               
    uint8_t unk11[0x1c - 0x11];
    float x;                    
    float y;                    
    float z;                    
    float w;                    
    float v;                    
};

struct Source_1419c0e80
{
    float x;                    
    float y;                    
    float z;                    
    float w;                    
    float v;                    
};

void FUN_1419c0e80(void* unused, Target_1419c0e80* target, const Source_1419c0e80* source, float scale)
{
    if (target != 0 && target->flag == 1)
    {
        target->x = source->x * scale;
        target->y = source->y;
        target->z = source->z;
        target->w = source->w;
        target->v = source->v;
    }
}
}   // namespace f4m_1419c0e80

// @f4 0x1419c0ec0
namespace f4m_1419c0ec0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142de9cd0[];

Object* FUN_1419c0ec0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142de9cd0;
    return apArg1;
}
}   // namespace f4m_1419c0ec0

// @f4 0x1419c0ee0
namespace f4m_1419c0ee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_1419c0ee0(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1419c0ee0

// @f4 0x1419c0ef0
namespace f4m_1419c0ef0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1419c0ef0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1419c0ef0

// @f4 0x1419c0f20
namespace f4m_1419c0f20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419c0f20(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419c0f20

// @f4 0x1419c0f70
namespace f4m_1419c0f70 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1419c0f70(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1419c0f70

// @f4 0x1419c0fd0
namespace f4m_1419c0fd0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419c0fd0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419c0fd0
