// src/f4staging/f4blk_1401c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1401c4110
namespace f4m_1401c4110 {
// src: RTTI
class NiAVObject;
class Object_1401c6f90;

int FUN_1401c6f90(Object_1401c6f90*,void*);

// src: PC_PDB_2019 0x1401c4110
enum BIPED_OBJECT
{
    BIPED_OBJECT_FIRST_1401c4110 = 0
};

struct BipedObjects_1401c4110
{
    uint8_t data[3872];
};

struct Handle_1401c4110
{
    Handle_1401c4110(const Handle_1401c4110& other)
        : value(other.value)
    {
    }

    uint32_t value;
};

struct Functor_1401c4110
{
    Functor_1401c4110(BIPED_OBJECT object, BipedObjects_1401c4110* objects, Handle_1401c4110 handle)
        : eObject(object), pObjects(objects), actorHandle(handle)
    {
    }

    BIPED_OBJECT eObject;
    BipedObjects_1401c4110* pObjects;
    Handle_1401c4110 actorHandle;
};

// src: PC_PDB_2019 0x1401c4110
class BipedAnim
{
protected:
    void AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject);

    uint8_t base[16];
    BipedObjects_1401c4110 object;
    BipedObjects_1401c4110 bufferedObjects;
    Handle_1401c4110 hActorRef;
};

// src: PC_PDB_2019 0x1401c4110
void BipedAnim::AdjustSkinComplexion(NiAVObject* apObj, BIPED_OBJECT aeBipedObject)
{
    Functor_1401c4110 adjustSkinComplexionFunctor(aeBipedObject, &object, hActorRef);
    FUN_1401c6f90(reinterpret_cast<Object_1401c6f90*>(apObj), &adjustSkinComplexionFunctor);
}
}   // namespace f4m_1401c4110

// @f4 0x1401c46f0
namespace f4m_1401c46f0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1401c46f0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1401c46f0

// @f4 0x1401c4720
namespace f4m_1401c4720 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1401c4720(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1401c4720

// @f4 0x1401c4740
namespace f4m_1401c4740 {
struct FixedString
{
    const char* entry;
};

struct ScratchBuffer
{
    char* data;
};

extern size_t DAT_1436d9928;

void FUN_141b41d70(FixedString* destination, const FixedString* source);
const char* FUN_141b41fe0(const FixedString* text);
uint32_t FUN_141b42170(const FixedString* text);
void FUN_141b41e70(FixedString* text, const char* replacement);
void FUN_141b0ecc0(ScratchBuffer* buffer, size_t size, size_t alignment);
void FUN_141b0ed40(ScratchBuffer* buffer);
const char* FUN_140053f30(const char* text, const char* substring);

FixedString* FUN_1401c4740(FixedString* result, const FixedString* name)
{
    FUN_141b41d70(result, name);
    const char* marker = FUN_140053f30(FUN_141b41fe0(name), "_faceBones");
    if (marker)
    {
        const size_t markerOffset = marker - FUN_141b41fe0(name);
        const uint32_t bufferSize = FUN_141b42170(name) + 1;
        ScratchBuffer scratch;
        FUN_141b0ecc0(&scratch, bufferSize, 8);
        char* buffer = scratch.data;
        memcpy_s(buffer, bufferSize, FUN_141b41fe0(name), bufferSize);

        const size_t suffixOffset = markerOffset + DAT_1436d9928;
        memmove_s(buffer + markerOffset, bufferSize - markerOffset,
                  buffer + suffixOffset, bufferSize - suffixOffset);
        FUN_141b41e70(result, buffer);
        FUN_141b0ed40(&scratch);
    }
    return result;
}
}   // namespace f4m_1401c4740

// @f4 0x1401c4820
namespace f4m_1401c4820 {
// FUN_1401c4820: starts a recursive walk of a scene object's tree (FUN_1401c6ea0) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int FUN_1401c6ea0(void* object, const WalkVisitor& visitor);   // the recursive walk

int FUN_1401c4820(void* object)
{
    return FUN_1401c6ea0(object, WalkVisitor());
}
}   // namespace f4m_1401c4820

// @f4 0x1401c48f0
namespace f4m_1401c48f0 {
struct Pair1401c48f0 {
    void* first;    // 00
    void* second;   // 08
};
void FUN_1401c6d20(void* b, const Pair1401c48f0* pair);

void FUN_1401c48f0(void* a, void* b, void* c)
{
    Pair1401c48f0 pair;
    pair.first = a;
    pair.second = c;
    FUN_1401c6d20(b, &pair);
}
}   // namespace f4m_1401c48f0

// @f4 0x1401c4940
namespace f4m_1401c4940 {
uint64_t FUN_1405b2380(uint64_t, uint64_t, uint32_t, uint32_t);

uint32_t FUN_1401c4940(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 0;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x140);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_1405b2380(value1, value2, 0, 0);
    return 0;
}
}   // namespace f4m_1401c4940

// @f4 0x1401c49c0
namespace f4m_1401c49c0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0;
    unsigned char m8;
    void* m10;
    uint8_t pad9[0x7];
    Object(const Object& rhs_) { m0 = (&rhs_.m0)[0]; m8 = (&rhs_.m8)[0]; m10 = (&rhs_.m10)[0]; memcpy(pad9, (&rhs_.pad9)[0], sizeof(pad9)); }
    Object() {}
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

__declspec(noalias) void FUN_1401c64b0(void*, void*, unsigned char);

int FUN_1401c49c0(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    StackObj20 tmp;
    tmp.m0 = apArg2;
    StackObj20* arg = &tmp;
    tmp.m8 = &apArg3;
    tmp.m10 = &apArg1->m8;
    tmp.m18 = apArg1->m10;
    void* target = apArg1->m0->m0;
    FUN_1401c64b0(target, arg, apArg3);
    return 1;
}
}   // namespace f4m_1401c49c0

// @f4 0x1401c4a30
namespace f4m_1401c4a30 {
struct Target_1401c4a30
{
    char pad00[0x14];
    uint32_t key;           // 0x14
};

struct Context_1401c4a30
{
    char pad00[0x1e50];
    uint32_t value;         // 0x1e50
};

struct Match_1401c4a30
{
    char pad00[0x28];
    uint32_t key;           // 0x28
    uint8_t kind;           // 0x2c
};

struct Object_1401c4a30;
struct Manager_1401c4a30;

extern char DAT_146542bd8;
extern Manager_1401c4a30* DAT_145ac64f0;

Match_1401c4a30* FUN_141b97a10(Object_1401c4a30* object, void* typeInfo);
void FUN_140d58c80(Manager_1401c4a30* manager, uint32_t* value, Object_1401c4a30* object, uint32_t flag);

struct Visitor_1401c4a30
{
    Target_1401c4a30* target;      // 0x00
    uint8_t* kind;                  // 0x08
    Context_1401c4a30** context;   // 0x10
    uint8_t* flag;                  // 0x18

    int FUN_1401c4a30(Object_1401c4a30* object);
};

int Visitor_1401c4a30::FUN_1401c4a30(Object_1401c4a30* object)
{
    Match_1401c4a30* match = FUN_141b97a10(object, &DAT_146542bd8);
    if (match && match->key == target->key && match->kind == *kind)
    {
        uint32_t value = (*context)->value;
        FUN_140d58c80(DAT_145ac64f0, &value, object, *flag);
    }
    return 1;
}
}   // namespace f4m_1401c4a30

// @f4 0x1401c4ad0
namespace f4m_1401c4ad0 {
class DispatchInterface1401c4ad0_19 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_14280fd90(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t FUN_140ebaca0(uint64_t, uint64_t, uint32_t);
class DispatchInterface1401c4ad0_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_1459d6fd0;
extern uint64_t DAT_145aa4388;

uint32_t FUN_1401c4ad0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (!(arg2 == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult251 = reinterpret_cast<DispatchInterface1401c4ad0_19*>(arg2)->Invoke();
        if (!(callResult251 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value451 = *reinterpret_cast<const uint64_t*>(value391);
            FUN_14280fd90(value451, callResult251);
            const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t value571 = DAT_1459d6fd0;
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value531);
            if (!(value641 != value571)) {
                outputValue1 = callResult251;
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult251)->value);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value821 = DAT_145aa4388;
                const uint8_t value941 = *reinterpret_cast<const uint8_t*>(value781);
                FUN_140ebaca0(value821, reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(value941));
                const uint64_t value1031 = outputValue1;
                if (!(value1031 == 0)) {
                    const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1031)->value));
                    if (!(atomicValue1131 != 0)) {
                        const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value1031);
                        reinterpret_cast<DispatchInterface1401c4ad0_7a*>(value1031)->Invoke();
                    }
                }
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401c4ad0

// @f4 0x1401c4ee0
namespace f4m_1401c4ee0 {
extern "C" void* FUN_141b97a10(void* self, void* arg);
extern "C" void* DAT_146544208;

struct FUN_1401c4ee0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
};

extern "C" bool FUN_1401c4ee0(FUN_1401c4ee0_Struct* self, void* arg)
{
    void* result = FUN_141b97a10(arg, &DAT_146544208);
    uint8_t* flag = self->unk08;
    *flag = (result != nullptr) ? 1 : 0;
    return *self->unk08 != 0;
}
}   // namespace f4m_1401c4ee0

// @f4 0x1401c4f40
namespace f4m_1401c4f40 {
class Arg1;
struct Object;
struct Type2_18;
struct Type3_10;
struct Type4_0;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual unsigned __int64 V4();
};

struct Object
{
	Type4_0* p0;
	unsigned __int64 u8;
	Type3_10* p10;
	Type2_18* p18;
};

struct Type2_18
{
	unsigned char u0;
};

struct Type3_10
{
	unsigned int u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

unsigned __int64 FUN_1401c3a10(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char);

unsigned int FUN_1401c4f40(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V4();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	unsigned __int64 r1 = FUN_1401c3a10(apThis->u8, v0, 0, apThis->p10->u0, (unsigned char)apThis->p18->u0);
	apThis->p0->u0 = r1;
	}
	}
	return 1;
}
}   // namespace f4m_1401c4f40
