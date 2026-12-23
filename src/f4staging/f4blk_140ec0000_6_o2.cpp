// src/f4staging/f4blk_140ec0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include <atomic>

// @f4 0x140ec6040
namespace f4m_140ec6040 {
class MemoryManager;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TeleportPath;
void FUN_140ec6040(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
class MemoryManager {
    friend void FUN_140ec6040(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESForm {
public:
    void SetTemporary();
};
class TESObjectREFR {
public:
    bool BuildPathToTarget(TESObjectREFR *, TeleportPath *, bool, bool);
};
class TESWorldSpace {
public:
    TESObjectCELL * GetPersistentCell() const;
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_1459d6f20;
extern uint8_t * DAT_145aa4388;
uint8_t * FUN_14000a8a0(uint8_t *, uint8_t *);
bool FUN_14000ab60(uint8_t *, uint8_t *);

uint64_t FUN_1403eb590(uint8_t *);

uint64_t FUN_140ec2880();
void FUN_140ee5bf0(uint8_t *, uint8_t *);

// Drops one reference of a reference-counted object and deletes it when none are left.
static __forceinline void DecRefCount(uint8_t *obj)
{
    if ((_InterlockedExchangeAdd((long *)(obj + 8), -1) - 1U & 0x3ff) == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)obj + 8))(obj);
    }
}

void FUN_140ec6040(uint32_t *a1,uint8_t *a2, uint8_t *a3, uint64_t *a4)
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    uint8_t *v5;
    uint8_t *self;
    uint8_t *this_00;
    bool v6;
    uint32_t home_8;
    uint64_t home_10;
    uint8_t *s38 [2];

    s38[0] = (uint8_t *)0x0;
    FUN_14000ab60(a3,(uint8_t *)s38);
    this_00 = s38[0];
    v6 = false;
    if (s38[0] == (uint8_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x110, 0x10, true)));
        if (v2 != (uint8_t *)0x0) {
            v3 = (uint8_t *)FUN_1403eb590(v2);
            if (v3 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 0x28));
                this_00 = v3;
                s38[0] = v3;
            }
        }
        v4 = FUN_14000a8a0((uint8_t *)(&home_10),(uint8_t *)this_00);
        *(uint32_t *)a3 = *(uint32_t *)v4;
        (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)this_00 + 0x550))(this_00,DAT_1459d6f20);
        ((TESForm *)(this_00))->SetTemporary();
    }
    *(uint32_t *)(this_00 + 0xd0) = *a1;
    *(uint32_t *)(this_00 + 0xd4) = a1[1];
    *(uint32_t *)(this_00 + 0xd8) = a1[2];
    if (a2 != (uint8_t *)0x0) {
        if (a2[0x1a] == (uint8_t)0x3f) {
            *(uint8_t **)(this_00 + 0xb8) = a2;
            v6 = true;
        }
        else if (a2[0x1a] == (uint8_t)0x4a) {
            v5 = ((uint8_t *)(((TESWorldSpace *)(a2))->GetPersistentCell()));
            if (v5 != (uint8_t *)0x0) {
                *(uint8_t **)(this_00 + 0xb8) = v5;
            }
        }
    }
    ((TESObjectREFR *)(DAT_145aa4388))->BuildPathToTarget((TESObjectREFR *)((uint8_t *)this_00), (TeleportPath *)((uint8_t *)*a4), false, v6);
    self = (uint8_t *)FUN_140ec2880();
    FUN_140ee5bf0(self,(uint8_t *)(&home_8));
    if (this_00 > 0) {
        DecRefCount(this_00 + 0x20);
    }
    return;
}
}   // namespace f4m_140ec6040

// @f4 0x140ec61d0
namespace f4m_140ec61d0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1459d75c8;
unsigned char FUN_1403fb640(unsigned __int64, Arg1*, unsigned __int64);
void FUN_140e1c0b0(unsigned __int64, unsigned __int64, Arg1*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int FUN_140ec61d0(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = FUN_1403fb640(apThis->u0, apArg1, apArg1->u10);
	if ((unsigned char)r0)
	{
	FUN_140e1c0b0(DAT_1459d75c8, apThis->u0, apArg1, 1, apArg1->u10, 0xffffffff, 1, 0, 1, 0, 0);
	}
	return 1;
}
}   // namespace f4m_140ec61d0

// @f4 0x140ec6260
namespace f4m_140ec6260 {
void FUN_140d09aa0(uint64_t, uint64_t, uint64_t);
void FUN_140d0a110(uint64_t, uint32_t);

uint64_t FUN_140ec6260(uint64_t *arg1,uint64_t *arg2,uint32_t *arg3)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;
  
  FUN_140d09aa0((uint64_t)(*(uint64_t *)*arg1), (uint64_t)(*arg2), (uint64_t)(0));
  value1 = *arg3;
  value2 = *(int64_t *)*arg1;
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    FUN_140d0a110((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[1];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    FUN_140d0a110((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[2];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    FUN_140d0a110((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  value2 = *(int64_t *)*arg1;
  value1 = arg3[3];
  value3 = *(int *)(value2 + 0x14) + 4;
  if (value3 > *(uint32_t *)(value2 + 0x10)) {
    FUN_140d0a110((uint64_t)(value2), (uint32_t)(value3));
  }
  *(uint32_t *)((uint64_t)*(uint32_t *)(value2 + 0x14) + *(int64_t *)(value2 + 8)) = value1;
  *(uint32_t *)(value2 + 0x14) = value3;
  return 1;
}
}   // namespace f4m_140ec6260

// @f4 0x140ec6380
namespace f4m_140ec6380 {
extern "C" void FUN_140d09aa0(void* a, void* b, void* c);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Buf_140ec6380 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

struct Holder_140ec6380 {
    Buf_140ec6380* buf;
};

struct Pair_140ec6380 {
    uint32_t first;
    uint32_t second;
};

extern "C" uint32_t FUN_140ec6380(Holder_140ec6380** self, void** arg2, Pair_140ec6380* arg3)
{
    FUN_140d09aa0((*self)->buf, *arg2, nullptr);
    Buf_140ec6380* buf = (*self)->buf;
    uint32_t v0 = arg3->first;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    uint32_t off = buf->size;
    *reinterpret_cast<uint32_t*>(buf->data + off) = v0;
    buf->size = newSize;
    Buf_140ec6380* buf2 = (*self)->buf;
    uint32_t v1 = arg3->second;
    uint32_t newSize2 = buf2->size + 4;
    if (newSize2 > buf2->capacity) {
        FUN_140d0a110(buf2, newSize2);
    }
    uint32_t off2 = buf2->size;
    *reinterpret_cast<uint32_t*>(buf2->data + off2) = v1;
    buf2->size = newSize2;
    return true;
}
}   // namespace f4m_140ec6380

// @f4 0x140ec6440
namespace f4m_140ec6440 {
// BGSSaveGameBuffer has vtable at +0x0, then fields at +0x8, +0x10, +0x14
struct BGSSaveGameBuffer {
    void*       _vtable;        // +0x00
    void*       pBuffer;        // +0x08
    uint32_t    iBufferSize;    // +0x10
    uint32_t    iBufferPosition;// +0x14
};

void FUN_140d09aa0(BGSSaveGameBuffer* buffer, const TESForm* form, int32_t a3); // BGSSaveGameBuffer::SaveFormID
void FUN_140d0a110(BGSSaveGameBuffer* buffer, uint32_t newSize);                // BGSSaveGameBuffer::ExpandBuffer

int64_t FUN_140ec6440(BGSSaveGameBuffer*** buffer, const TESForm** ownerFactionData, int16_t* a3) {
    FUN_140d09aa0(**buffer, *ownerFactionData, 0);
    for (int64_t i = 4; i != 0; --i) {
        BGSSaveGameBuffer* saveBuffer = **buffer;
        int16_t val = *a3;
        uint32_t newPos = saveBuffer->iBufferPosition + 2;
        if (newPos > saveBuffer->iBufferSize) {
            FUN_140d0a110(saveBuffer, newPos);
        }
        ++a3;
        *(int16_t*)((uint8_t*)saveBuffer->pBuffer + saveBuffer->iBufferPosition) = val;
        saveBuffer->iBufferPosition = newPos;
    }
    return 1;
}
}   // namespace f4m_140ec6440

// @f4 0x140ec64f0
namespace f4m_140ec64f0 {
extern "C" void FUN_140d09a20(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Buf_140ec64f0 {
    uint8_t unk00[8];
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

struct Cls_140ec64f0 {
    Buf_140ec64f0** unk00;
};

extern "C" int FUN_140ec64f0(Cls_140ec64f0* self, uint32_t* a, uint32_t* b)
{
    uint32_t edx = *a;
    Buf_140ec64f0* buf = *self->unk00;
    FUN_140d09a20(buf, edx, 0);

    Buf_140ec64f0* buf2 = *self->unk00;
    uint32_t ebp = *b;
    uint32_t edi = buf2->unk14 + 4;
    if (edi > buf2->unk10) {
        FUN_140d0a110(buf2, edi);
    }
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(buf2->data) + buf2->unk14) = ebp;
    buf2->unk14 = edi;

    Buf_140ec64f0* buf3 = *self->unk00;
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 4);
    uint32_t edi2 = buf3->unk14 + 4;
    if (edi2 > buf3->unk10) {
        FUN_140d0a110(buf3, edi2);
    }
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(buf3->data) + buf3->unk14) = xmm6;
    buf3->unk14 = edi2;

    return 1;
}
}   // namespace f4m_140ec64f0

// @f4 0x140ec65c0
namespace f4m_140ec65c0 {
class ByteWriter_140ec65c0
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver_140ec65c0
{
    ByteWriter_140ec65c0* writer;
};

struct Entry_140ec65c0
{
    uint32_t id;
    float value;
};

void FUN_140d09a20(ByteWriter_140ec65c0* writer, uint32_t key, uint32_t flag);
void FUN_140d0a110(ByteWriter_140ec65c0* writer, uint32_t newCapacity);

int FUN_140ec65c0(Saver_140ec65c0** self, const uint32_t* key, const Entry_140ec65c0* entry)
{
    FUN_140d09a20((*self)->writer, *key, 0);

    ByteWriter_140ec65c0* writer = (*self)->writer;
    uint32_t id = entry->id;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(uint32_t*)&writer->data[writer->size] = id;
    writer->size = newSize;

    writer = (*self)->writer;
    float value = entry->value;
    newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace f4m_140ec65c0

// @f4 0x140ec6690
namespace f4m_140ec6690 {
struct HandleRefObject_140ec6690
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08
};

struct Reference_140ec6690
{
    char pad000[0x20];
    HandleRefObject_140ec6690 handleRef;   // 0x20
};

class ByteWriter_140ec6690
{
public:
    char pad00[8];
    uint8_t* data;              // 0x08
    uint32_t capacity;          // 0x10
    uint32_t size;              // 0x14
};

struct Saver_140ec6690
{
    ByteWriter_140ec6690* writer;
};

struct Entry_140ec6690
{
    uint32_t handle;
    float value;
};

struct ReferenceHolder_140ec6690
{
    Reference_140ec6690* pointer;
};

void FUN_14000ab60(uint32_t* handle, Reference_140ec6690** reference);
void FUN_140d09aa0(ByteWriter_140ec6690* writer, Reference_140ec6690* reference, uint32_t flag);
void FUN_140d0a110(ByteWriter_140ec6690* writer, uint32_t newCapacity);

int FUN_140ec6690(Saver_140ec6690** self, const Entry_140ec6690* entry)
{
    uint32_t handle = entry->handle;
    ByteWriter_140ec6690* first = (*self)->writer;
    Reference_140ec6690* found = 0;
    FUN_14000ab60(&handle, &found);
    ReferenceHolder_140ec6690 holder;
    holder.pointer = found;
    FUN_140d09aa0(first, holder.pointer, 0);
    if (holder.pointer)
    {
        HandleRefObject_140ec6690* ref = &holder.pointer->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    ByteWriter_140ec6690* writer = (*self)->writer;
    float value = entry->value;
    uint32_t newSize = writer->size + 4;
    if (newSize > writer->capacity)
        FUN_140d0a110(writer, newSize);
    *(float*)&writer->data[writer->size] = value;
    writer->size = newSize;
    return 1;
}
}   // namespace f4m_140ec6690

// @f4 0x140ec6750
namespace f4m_140ec6750 {
class NegatedResultSource;
bool FUN_1405686b0(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of FUN_1405686b0(second argument) through the third and
// returns 1.
uint32_t FUN_140ec6750(void* owner, NegatedResultSource* source, bool* result)
{
    *result = !FUN_1405686b0(source);
    return 1;
}
}   // namespace f4m_140ec6750

// @f4 0x140ec6780
namespace f4m_140ec6780 {
class NegatedResultSource;
bool FUN_1405686b0(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of FUN_1405686b0 through the second argument and returns 1.
uint32_t FUN_140ec6780(NegatedResultSource* source, bool* result)
{
    *result = !FUN_1405686b0(source, result);
    return 1;
}
}   // namespace f4m_140ec6780

// @f4 0x140ec67e0
namespace f4m_140ec67e0 {
class hkVector4f
{
public:
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

struct ReadAccessGuard_140ec67e0
{
    ReadAccessGuard_140ec67e0(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard_140ec67e0() throw() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpBody
{
public:
    char pad00[0x60];
    hknpBodyId m_id;                // 0x60
    char pad64[0x90 - 0x64];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadAccessGuard_140ec67e0 guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[(int)bodyId.m_serialAndIndex];
    }

    char pad00[0x20];
    hknpBody* m_bodies;             // 0x20
    char pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& velocity);
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

namespace TESHavokUtilities
{
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apObject);
}

class hknpSpringAction
{
public:
    char pad00[0x18];
    hknpBodyId m_bodyIdA;           // 0x18
};

// Captures of the PlayerCharacter.cpp spring-action lambda (by reference).
struct Lambda_140ec67e0
{
    hknpBSWorld*& pWorld;
    const hkVector4f& velocityChange;

    int FUN_140ec67e0(hknpSpringAction* const& arSpringAction) const;
};

// src: PC_PDB_2019 0x140ec67e0 (<lambda_4d5345662a5b0e5d5dff408d36a7a15d>::operator())
int Lambda_140ec67e0::FUN_140ec67e0(hknpSpringAction* const& arSpringAction) const
{
    const hknpBody& body = pWorld->getBody(arSpringAction->m_bodyIdA);
    TESHavokUtilities::SetPlayerGrabThrownObject(bhkNPCollisionObject::Getbhk(body));
    hkVector4f newLinVel;
    newLinVel.setAdd(velocityChange, pWorld->getBodyLinearVelocity(body.m_id));
    pWorld->setBodyLinearVelocity(body.m_id, newLinVel);
    return 1;
}
}   // namespace f4m_140ec67e0

// @f4 0x140ec68b0
namespace f4m_140ec68b0 {
extern "C" float FUN_141d803e0(void* self);

struct Obj_140ec68b0 {
    void** unk00;
    float* unk08;
};

extern "C" int FUN_140ec68b0(Obj_140ec68b0* self, void* arg)
{
    if (arg != nullptr) {
        float f = FUN_141d803e0(arg);
        float* p = self->unk08;
        if (f > *p) {
            *p = f;
            *self->unk00 = arg;
        }
    }
    return 0;
}
}   // namespace f4m_140ec68b0

// @f4 0x140ec6920
namespace f4m_140ec6920 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

int FUN_140023870(__int64, __int64);
int FUN_140da6f10(__int64, __int64);

int FUN_140ec6920(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 value5;
    __int64 ptr4;
    unsigned int value6;
    unsigned int result;
    __int64 ptr5;
    unsigned int value7;
    value2 = (__int64)&ptr;
    value3 = value;
    ptr = 0;
    ptr2 = FUN_140023870(value3, value2);
    ptr3 = ptr;
    if (ptr3 != 0) {
        value4 = *(__int64*)obj;
        value5 = ptr3;
        ptr2 = FUN_140da6f10(value5, value4);
        if ((unsigned char)ptr2 != 0) {
            ptr2 = *(__int64*)((char*)obj + 8);
            *(int*)ptr2 += 1;
            goto done;
        }
    }
    *(unsigned char*)obj2 = 1;
    done:
    if (ptr3 != 0) {
        ptr4 = ptr3 + 32;
        ptr5 = (__int64)(int*)((char*)ptr4 + 8);
        value6 = (int)_InterlockedDecrement((long*)ptr5);
        value7 = value6 & 1023;
        if (value7 == 0) {
            *(__int64*)ptr4;
            ((VObject*)ptr4)->Unk_01();
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_140ec6920

// @f4 0x140ec69b0
namespace f4m_140ec69b0 {
void FUN_140396840(void*, float, int);
void* FUN_14039b5d0();

void FUN_140ec69b0()
{
    FUN_140396840(FUN_14039b5d0(), 1.5f, 0);
}
}   // namespace f4m_140ec69b0

// @f4 0x140ec6b00
namespace f4m_140ec6b00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
    uint8_t padc[0x94];
    float ma0; // +0xa0
    float ma4; // +0xa4
    float ma8; // +0xa8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

int FUN_140ec6b00(Object3* apArg1, Object* apArg2)
{
    Object2* value = apArg2->m20;
    if (value)
    {
        _InterlockedIncrement((long*)&value->m8);
        float f0 = value->ma0;
        float f1 = value->ma4;
        float f2 = value->ma8;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Object4* p = apArg1->m0;
        float d0 = f0 - p->m0;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        float d1 = f1 - p->m4;
        float d2 = f2 - p->m8;
        value->ma0 = d0;
        value->ma4 = d1;
        value->ma8 = d2;
        if (_InterlockedDecrement((long*)&value->m8) == 0)
        {
            value->vf1();
        }
    }
    return 1;
}
}   // namespace f4m_140ec6b00

// @f4 0x140ec6ff0
namespace f4m_140ec6ff0 {
// The shared state pointer.  src: reasoned name
extern "C" void* DAT_1458d0aa8;

// Reports whether the argument carries a live reference.  src: traced callee
extern "C" bool FUN_1403b3870(void* argument);
// Reports whether the shared state owns the given id.  src: traced callee
extern "C" bool FUN_1427afbe0(void* state, uint32_t id);

// The state object; the flag byte sits at +0xe00.  src: reasoned name
struct State {
    uint8_t m_pad00[0xe00];
    uint8_t m_bit0 : 1;
    uint8_t m_bit1 : 1;
    uint8_t m_bit2 : 1;
    uint8_t m_bit3 : 1;
    uint8_t m_bit4 : 1;
    uint8_t m_bit5 : 1;
    uint8_t m_bit6 : 1;
    uint8_t m_bit7 : 1;
};

// The owner: a pointer to the state.  src: reasoned name
struct Owner {
    State* m_state00;  // +0x00
};

// The argument passed by the caller.  src: reasoned name
struct Argument {
    uint8_t m_pad00[0x14];
    uint32_t m_field14;        // +0x14
    uint8_t m_pad18[0xee - 0x18];
    uint16_t m_wordEE;         // +0xee
};

// src: reasoned name — updates and returns the state's third flag.
bool FUN_140ec6ff0(Owner* owner, Argument* argument)
{
    owner->m_state00->m_bit3 = (argument->m_wordEE == 0)
        || (FUN_1403b3870(argument)
            && FUN_1427afbe0(DAT_1458d0aa8, argument->m_field14));

    return owner->m_state00->m_bit3 != 0;
}
}   // namespace f4m_140ec6ff0
