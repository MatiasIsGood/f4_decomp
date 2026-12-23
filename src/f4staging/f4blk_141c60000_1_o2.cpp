// src/f4staging/f4blk_141c60000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141c61080
namespace f4m_141c61080 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bde8;

class BSPSysHavokUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysHavokUpdateModifier::GetRTTI() const
{
    return &DAT_145c0bde8;
}
}   // namespace f4m_141c61080

// @f4 0x141c61090
namespace f4m_141c61090 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    void* unk60;
};

void* FUN_141c61090(C* self)
{
    return self->unk60;
}
}   // namespace f4m_141c61090

// @f4 0x141c610a0
namespace f4m_141c610a0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_141c610a0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141c610a0

// @f4 0x141c610b0
namespace f4m_141c610b0 {
struct Self141c610b0 {
    void* f000; int f008;
    float value;
};

// src: reasoned - float accessor at offset 0xc
float FUN_141c610b0(Self141c610b0* self)
{
    return self->value;
}
}   // namespace f4m_141c610b0

// @f4 0x141c610c0
namespace f4m_141c610c0 {
void* FUN_141c610c0(void* value)
{
    return value;
}
}   // namespace f4m_141c610c0

// @f4 0x141c610d0
namespace f4m_141c610d0 {
// FUN_141c610d0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c610d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c610d0 {
    uint64_t unk00;  // 00

    void FUN_141c610d0(Inner_141c610d0* a_object);
};

void Object_141c610d0::FUN_141c610d0(Inner_141c610d0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c610d0

// @f4 0x141c610f0
namespace f4m_141c610f0 {
struct Self141c610f0 {
    void* f000; void* f008; int f010;
    float value;
};

// src: reasoned - float accessor at offset 0x14
void FUN_141c610f0(Self141c610f0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c610f0

// @f4 0x141c61230
namespace f4m_141c61230 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c61230
{
    explicit ScopedMemoryContext_141c61230(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c61230() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;
class NiObject;

// neutral stand-in: NiParticleSystem (ctor 0x141c57f20)
class __declspec(align(16)) NiParticleSystem_FUN_141c57f20
{
public:
    NiParticleSystem_FUN_141c57f20() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0x10, true);
    }

    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void FUN_141c56f90(NiParticleSystem_FUN_141c57f20* clone, NiCloningProcess& cloning) throw();   // CopyMembers

    char data[0x1a0 - 8];
};

class NiMeshParticleSystem : public NiParticleSystem_FUN_141c57f20
{
public:
    NiMeshParticleSystem() throw() : m_fTime(0.0f), m_bUpdateControllers(true) {}
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    float m_fTime;                  // 0x1a0
    bool m_bUpdateControllers;      // 0x1a4
};

// src: PC_PDB_2019 0x141c61230
NiObject* NiMeshParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c61230 context(0x3e);
    NiMeshParticleSystem* pClone = new NiMeshParticleSystem;
    FUN_141c56f90(pClone, kCloning);
    pClone->m_fTime = m_fTime;
    pClone->m_bUpdateControllers = m_bUpdateControllers;
    return (NiObject*)pClone;
}
}   // namespace f4m_141c61230

// @f4 0x141c61330
namespace f4m_141c61330 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x1a0];
	unsigned int u1a0;
	unsigned char u1a4;
};

struct Arg1
{
	char pad00[0x1a0];
	unsigned int u1a0;
	unsigned char u1a4;
};

void FUN_141c56f90();

void FUN_141c61330(Object* apThis, Arg1* apArg1)
{
	FUN_141c56f90();
	apArg1->u1a0 = apThis->u1a0;
	unsigned char v0 = apThis->u1a4;
	apArg1->u1a4 = (unsigned char)v0;
}
}   // namespace f4m_141c61330

// @f4 0x141c61370
namespace f4m_141c61370 {
void FUN_141c571a0();

void FUN_141c61370(void)
{
    FUN_141c571a0();
    return;
}
}   // namespace f4m_141c61370

// @f4 0x141c61380
namespace f4m_141c61380 {
void FUN_141c57220();

void FUN_141c61380(void)
{
    FUN_141c57220();
    return;
}
}   // namespace f4m_141c61380

// @f4 0x141c61390
namespace f4m_141c61390 {
void FUN_141c57430();

void FUN_141c61390(void)
{
    FUN_141c57430();
    return;
}
}   // namespace f4m_141c61390

// @f4 0x141c613a0
namespace f4m_141c613a0 {
void FUN_141c57490();

void FUN_141c613a0(void)
{
    FUN_141c57490();
    return;
}
}   // namespace f4m_141c613a0

// @f4 0x141c613b0
namespace f4m_141c613b0 {
void FUN_141c57540();

void FUN_141c613b0(void)
{
    FUN_141c57540();
    return;
}
}   // namespace f4m_141c613b0

// @f4 0x141c61480
namespace f4m_141c61480 {
struct FUN_141c61480_Data;

struct FUN_141c61480_System {
    void** vtable;
    uint8_t base[0x198];
    uint32_t count;
    uint8_t enabled;
};

void* FUN_141b0efd0(void* pool, size_t size, size_t alignment, int flags);
void FUN_141b0f450(void* pool, void* flag);
FUN_141c61480_Data* FUN_141c66800(void* memory, uint16_t first, uint8_t second, uint8_t third, uint32_t fourth, uint32_t fifth, uint8_t sixth);
void FUN_141c577b0(FUN_141c61480_System* system, FUN_141c61480_Data* data, uint8_t flag);

extern void* DAT_142e26768[];
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Constructor: builds the particle data block from the arguments, attaches it and installs the mesh particle system vtable.
FUN_141c61480_System* FUN_141c61480(FUN_141c61480_System* system, uint16_t first, uint8_t second, uint8_t third, uint8_t flag, uint32_t fourth, uint32_t fifth, uint8_t sixth)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe0, 0, 0);
    FUN_141c61480_Data* data = memory ? FUN_141c66800(memory, first, second, third, fourth, fifth, sixth) : 0;
    FUN_141c577b0(system, data, flag);
    system->count = 0;
    system->enabled = 1;
    system->vtable = DAT_142e26768;
    return system;
}
}   // namespace f4m_141c61480

// @f4 0x141c61560
namespace f4m_141c61560 {
struct NiRTTI
{
    const char* m_name;
    const NiRTTI* m_base;
};
extern const NiRTTI DAT_145c0bf58;

class NiUpdateData
{
public:
    float m_time;
    void* m_updateContext;
    union {
        unsigned int m_flags;
        struct {
            unsigned int m_updateControllers : 1;
            unsigned int m_skipParticleUpdate : 1;
            unsigned int m_otherFlags : 14;
            unsigned int m_particleUpdateDeferred : 1;
        };
    };
};

class NiTimeController
{
    struct Virtuals
    {
        void* beforeGetRTTI[2];
        const NiRTTI* (*GetRTTI)(const NiTimeController*);
        void* beforeUpdate[39];
        void (*Update)(NiTimeController*, NiUpdateData&);
    };
    const Virtuals* m_virtuals;
    unsigned char controllerState[0x38];

public:
    NiTimeController* m_next;
    const NiRTTI* GetRTTI() const { return m_virtuals->GetRTTI(this); }
    void Update(NiUpdateData& data) { m_virtuals->Update(this, data); }
};

class NiProperty
{
    struct Virtuals
    {
        void* beforeUpdateControllers[41];
        void (*UpdateControllers)(NiProperty*, NiUpdateData&);
    };
    const Virtuals* m_virtuals;
    unsigned char namedObjectState[0x10];

public:
    NiTimeController* m_controllers;
    void UpdateControllers(NiUpdateData& data) { m_virtuals->UpdateControllers(this, data); }
};

class NiMeshParticleSystem
{
    struct Virtuals
    {
        void* beforeUpdateWorldBound[51];
        void (*UpdateWorldBound)(NiMeshParticleSystem*);
        void (*UpdateWorldData)(NiMeshParticleSystem*, NiUpdateData*);
    };

    const Virtuals& GetVirtuals() const { return **reinterpret_cast<const Virtuals* const*>(this); }
    void UpdateWorldBound() { GetVirtuals().UpdateWorldBound(this); }
    void UpdateWorldData(NiUpdateData* data) { GetVirtuals().UpdateWorldData(this, data); }

    unsigned char namedObjectState[0x10];
    NiTimeController* m_controllers;
    unsigned char geometryState[0x110];
    NiProperty* m_alphaProperty;
    NiProperty* m_shaderProperty;
    unsigned char particleSystemState[0x60];
    float m_lastUpdateTime;
    bool m_lastUpdateControllers;

public:
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
};

// src: PC_PDB_2019 0x141c61560
void NiMeshParticleSystem::UpdateDownwardPass(NiUpdateData& data, unsigned int)
{
    const unsigned int flags = data.m_flags;
    if (static_cast<unsigned char>(flags >> 1) & 1) {
        data.m_flags = flags | (1u << 16);
        return;
    }

    NiTimeController* deferred = nullptr;
    if ((*reinterpret_cast<const unsigned char*>(&data.m_flags) & 1) != 0) {
        if (m_shaderProperty && m_shaderProperty->m_controllers)
            m_shaderProperty->UpdateControllers(data);
        if (m_alphaProperty && m_alphaProperty->m_controllers)
            m_alphaProperty->UpdateControllers(data);

        for (NiTimeController* controller = m_controllers; controller; controller = controller->m_next) {
            const NiRTTI* type = controller->GetRTTI();
            if (type) {
                do {
                    if (type == &DAT_145c0bf58) {
                        deferred = controller;
                        break;
                    }
                    type = type->m_base;
                } while (type);
                if (type)
                    continue;
            }
            controller->Update(data);
        }

        UpdateWorldData(&data);
        if (deferred)
            deferred->Update(data);
    } else {
        UpdateWorldData(&data);
    }

    UpdateWorldBound();
    m_lastUpdateTime = data.m_time;
    m_lastUpdateControllers = data.m_updateControllers;
}
}   // namespace f4m_141c61560

// @f4 0x141c616a0
namespace f4m_141c616a0 {
uint64_t FUN_141c57cb0(uint64_t, uint64_t, uint64_t, uint32_t);

uint32_t FUN_141c616a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 1)) & 1) == 0)) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x10) = (value1 | (1u << 16));
        return (value1 >> 1);
    }
    FUN_141c57cb0(arg1, arg2, arg3, value1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1a0) = value3;
    return value3;
}
}   // namespace f4m_141c616a0

// @f4 0x141c616f0
namespace f4m_141c616f0 {
struct ParticleOperation {
    uint32_t count;
    char base[0xc];
    uint32_t flags;

    bool UsesExistingMesh() const { return (flags >> 1) & 1; }
};

struct MeshParticleSystem {
    char base[0x1a0];
    uint32_t meshCount;
};

extern void FUN_141c57d40(MeshParticleSystem*, ParticleOperation*, void*);

void FUN_141c616f0(MeshParticleSystem* system, ParticleOperation* operation, void* context)
{
    if (operation->UsesExistingMesh()) {
        operation->flags |= 1u << 16;
        return;
    }

    FUN_141c57d40(system, operation, context);
    system->meshCount = operation->count;
}
}   // namespace f4m_141c616f0

// @f4 0x141c61740
namespace f4m_141c61740 {
struct Object;
struct Type1_160;
class Type2_b0;

struct Object
{
	char pad00[0x160];
	Type1_160* p160;
};

struct Type1_160
{
	char pad00[0xb0];
	Type2_b0* pb0;
};

class Type2_b0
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
};



void FUN_141c61740(Object* apThis)
{
	apThis->p160->pb0->V57();
}
}   // namespace f4m_141c61740

// @f4 0x141c61760
namespace f4m_141c61760 {
uint64_t FUN_141c57de0(uint64_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback141c61760_3a)(uint64_t, uint64_t, uint8_t, uint64_t);

uint64_t FUN_141c61760(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141c57de0(arg1, arg2, 1);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1 + 0x160);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value321 + 0xb0);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value391);
    (*reinterpret_cast<const MemberCallback141c61760_3a*>(value521 + 0x178))(value391, arg2, 1, arg4);
    *reinterpret_cast<uint8_t*>(arg4) = 0;
    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value321 + 0xb0);
    *reinterpret_cast<uint64_t*>(value671 + 0x108) = (*reinterpret_cast<const uint64_t*>(value671 + 0x108) & 0xffffffffffffffefULL);
    return value671;
}
}   // namespace f4m_141c61760

// @f4 0x141c617d0
namespace f4m_141c617d0 {
struct Object
{
	void** pVtable;
	char pad08[0x198];
	unsigned int u1a0;
	unsigned char u1a4;
};
extern void* DAT_142e26768[];
void FUN_141c57f20(Object* apThis);

Object* FUN_141c617d0(Object* apThis)
{
	FUN_141c57f20(apThis);
	apThis->pVtable = DAT_142e26768;
	apThis->u1a0 = 0;
	apThis->u1a4 = 1;
	return apThis;
}
}   // namespace f4m_141c617d0

// @f4 0x141c61810
namespace f4m_141c61810 {
class NiUpdateData;

struct Float3
{
    float x, y, z;
};

class NiParticleSystem
{
public:
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    char padHead[0x68];
public:
    int    m_n0;
    Float3 m_v1;
    int    m_n1;
    Float3 m_v2;
    int    m_n2;
    Float3 m_v3;
    int    m_n3;
    int    m_n4;
    int    m_n5;
    float  m_f10;
private:
    char padTail[0xb0];
};

class MeshTarget
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03();
    virtual void slot04(); virtual void slot05(); virtual void slot06(); virtual void slot07();
    virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
    virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    char padHead[0x28];
public:
    int    m_n0;
    Float3 m_v1;
    int    m_n1;
    Float3 m_v2;
    int    m_n2;
    Float3 m_v3;
    int    m_n3;
    int    m_n4;
    int    m_n5;
    float  m_f10;
};

class MeshHolder
{
private:
    char padHead[0xb0];
public:
    MeshTarget* m_pkMesh;
};

class NiMeshParticleSystem : public NiParticleSystem
{
protected:
    // src: PC_PDB_2019 0x141c61810
    virtual void UpdateWorldData(NiUpdateData* apData);

private:
    MeshHolder* m_pkHolder;
    char padMid[0x40];
    float m_fTime;
    bool  m_bUpdateControllers;
    char padEnd[0xb];
};

void NiMeshParticleSystem::UpdateWorldData(NiUpdateData* apData)
{
    NiParticleSystem::UpdateWorldData(apData);

    MeshHolder* pkHolder = m_pkHolder;
    MeshTarget* pkMesh = pkHolder->m_pkMesh;

    {
        const int n0 = m_n0;
        const float z1 = m_v1.z * 1.0f;
        const float y1 = m_v1.y * 1.0f;
        const float x1 = m_v1.x * 1.0f;

        pkMesh->m_n0 = n0;
        pkMesh->m_v1.x = x1 * 1.0f;
        pkMesh->m_v1.y = y1 * 1.0f;
        pkMesh->m_v1.z = z1 * 1.0f;
    }

    {
        const int n1 = m_n1;
        const float x2 = m_v2.x * 1.0f;
        const float y2 = m_v2.y * 1.0f;
        const float z2 = m_v2.z * 1.0f;

        pkMesh->m_n1 = n1;
        pkMesh->m_v2.x = x2 * 1.0f;
        pkMesh->m_v2.y = y2 * 1.0f;
        pkMesh->m_v2.z = z2 * 1.0f;
    }

    {
        const int n2 = m_n2;
        const float x3 = m_v3.x * 1.0f;
        const float y3 = m_v3.y * 1.0f;
        const float z3 = m_v3.z * 1.0f;

        pkMesh->m_n2 = n2;
        pkMesh->m_v3.x = x3 * 1.0f;
        pkMesh->m_v3.y = y3 * 1.0f;
        pkMesh->m_v3.z = z3 * 1.0f;
    }

    pkMesh->m_n3 = m_n3;
    pkMesh->m_n4 = m_n4;
    pkMesh->m_n5 = m_n5;
    _mm_store_ss(&pkMesh->m_f10, _mm_and_ps(_mm_load_ss(&m_f10),
        _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));

    pkHolder->m_pkMesh->UpdateWorldData(apData);
}
}   // namespace f4m_141c61810

// @f4 0x141c61920
namespace f4m_141c61920 {
uint64_t FUN_141bb0f40();

float FUN_141c61920(uint64_t arg1)
{
    FUN_141bb0f40();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x160);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0xb0);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0xb0);
    const float value5 = *reinterpret_cast<const float*>(value3 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value4;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value3 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(value3 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value9;
    *reinterpret_cast<float*>(arg1 + 0xbc) = value5;
    return value5;
}
}   // namespace f4m_141c61920

// @f4 0x141c61980
namespace f4m_141c61980 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c613c0();

void FUN_141c61980(void)
{
    FUN_141c613c0();
    return;
}
}   // namespace f4m_141c61980

// @f4 0x141c61990
namespace f4m_141c61990 {
// FUN_141c61990: runs FUN_141c58840 on its part at +0x170, then FUN_141bb6ff0 on itself.
// src: reasoned (name unknown)
struct Inner_141c61990 {
    uint64_t unk00;  // 00

    void FUN_141c58840();
};

struct Object_141c61990 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner_141c61990 part;  // 170

    void FUN_141bb6ff0();
    void FUN_141c61990();
};

void Object_141c61990::FUN_141c61990()
{
    part.FUN_141c58840();
    FUN_141bb6ff0();
}
}   // namespace f4m_141c61990

// @f4 0x141c619c0
namespace f4m_141c619c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x170];
    unsigned char m170; // +0x170
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141bb6ff0(void*);
void* FUN_141c58840(void*, int);

void* FUN_141c619c0(Object* apArg1, int apArg2)
{
    FUN_141c58840(&apArg1->m170, apArg2);
    FUN_141bb6ff0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141c619c0

// @f4 0x141c61a40
namespace f4m_141c61a40 {
struct NiRTTI;
extern const NiRTTI DAT_145c0be08;

class NiMeshParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMeshParticleSystem::GetRTTI() const
{
    return &DAT_145c0be08;
}
}   // namespace f4m_141c61a40

// @f4 0x141c61a50
namespace f4m_141c61a50 {
extern int DAT_145c0be24;

void FUN_141c61a90();
void FUN_141c61ee0();
void FUN_141b3fbf0(void (*initialize)(), void (*shutdown)());

// One of the objects that share a reference count over a subsystem's start-up and shut-down routines.
struct SubsystemUser
{
    SubsystemUser* FUN_141c61a50();
};

// Registers the subsystem's routines for the first user only.
SubsystemUser* SubsystemUser::FUN_141c61a50()
{
    if (DAT_145c0be24++ == 0)
        FUN_141b3fbf0(FUN_141c61a90, FUN_141c61ee0);
    return this;
}
}   // namespace f4m_141c61a50

// @f4 0x141c61a90
namespace f4m_141c61a90 {
// Runs once: registers the creation function of every streamable particle system class by its class name.

class NiObject;

typedef NiObject* (*CreateFunction)();

extern bool DAT_145c0be18;

void FUN_141bba390(const char* className, CreateFunction create);
NiObject* DAT_141c61980();
NiObject* DAT_141c670b0();
NiObject* FUN_141c582f0();
NiObject* FUN_141c67d60();
NiObject* FUN_141c68160();
NiObject* DAT_141c699a0();
NiObject* FUN_141c69e40();
NiObject* DAT_141c6a5b0();
NiObject* DAT_141c6b380();
NiObject* DAT_141c6c5c0();
NiObject* DAT_141c6d040();
NiObject* DAT_141c6d730();
NiObject* DAT_141c6df60();
NiObject* DAT_141c627f0();
NiObject* DAT_141c645e0();
NiObject* DAT_141c6eec0();
NiObject* DAT_141c6fa30();
NiObject* FUN_141c5e7b0();
NiObject* DAT_141c700a0();
NiObject* FUN_141c70590();
NiObject* FUN_141c70940();
NiObject* FUN_141c70ce0();
NiObject* FUN_141c71090();
NiObject* FUN_141c71430();
NiObject* FUN_141c717e0();
NiObject* FUN_141c71b90();
NiObject* FUN_141c71f40();
NiObject* FUN_141c722f0();
NiObject* FUN_141c726b0();
NiObject* DAT_141c60350();
NiObject* DAT_141c733e0();
NiObject* FUN_141c73810();
NiObject* DAT_141c73eb0();
NiObject* FUN_141c74240();
NiObject* FUN_141c745f0();
NiObject* FUN_141c749a0();
NiObject* FUN_141c74d50();
NiObject* DAT_141c5aeb0();
NiObject* DAT_141c65e30();
NiObject* FUN_141c750f0();
NiObject* DAT_141c76b40();
NiObject* DAT_141c77030();
NiObject* DAT_141c77b70();
NiObject* DAT_141c77f00();
NiObject* DAT_141c78c30();
NiObject* DAT_141c79380();
NiObject* DAT_141c79a40();
NiObject* DAT_141c7ac20();
NiObject* DAT_141c7ba30();
NiObject* DAT_141c679b0();
NiObject* DAT_141c7cef0();
NiObject* DAT_141c62bd0();
NiObject* DAT_141c7e110();
NiObject* DAT_141c60e60();
NiObject* DAT_141c7f560();
NiObject* DAT_141c5ce80();

void FUN_141c61a90()
{
    if (DAT_145c0be18)
        return;
    DAT_145c0be18 = true;
    FUN_141bba390("NiMeshParticleSystem", DAT_141c61980);
    FUN_141bba390("NiMeshPSysData", DAT_141c670b0);
    FUN_141bba390("NiParticleSystem", FUN_141c582f0);
    FUN_141bba390("NiPSysAirFieldAirFrictionCtlr", FUN_141c67d60);
    FUN_141bba390("NiPSysAirFieldInheritVelocityCtlr", FUN_141c68160);
    FUN_141bba390("NiPSysAirFieldModifier", DAT_141c699a0);
    FUN_141bba390("NiPSysAirFieldSpreadCtlr", FUN_141c69e40);
    FUN_141bba390("NiPSysAgeDeathModifier", DAT_141c6a5b0);
    FUN_141bba390("NiPSysBombModifier", DAT_141c6b380);
    FUN_141bba390("NiPSysBoundUpdateModifier", DAT_141c6c5c0);
    FUN_141bba390("NiPSysBoxEmitter", DAT_141c6d040);
    FUN_141bba390("NiPSysColliderManager", DAT_141c6d730);
    FUN_141bba390("NiPSysColorModifier", DAT_141c6df60);
    FUN_141bba390("NiPSysCylinderEmitter", DAT_141c627f0);
    FUN_141bba390("NiPSysData", DAT_141c645e0);
    FUN_141bba390("NiPSysDragFieldModifier", DAT_141c6eec0);
    FUN_141bba390("NiPSysDragModifier", DAT_141c6fa30);
    FUN_141bba390("NiPSysEmitterCtlr", FUN_141c5e7b0);
    FUN_141bba390("NiPSysEmitterCtlrData", DAT_141c700a0);
    FUN_141bba390("NiPSysEmitterDeclinationCtlr", FUN_141c70590);
    FUN_141bba390("NiPSysEmitterDeclinationVarCtlr", FUN_141c70940);
    FUN_141bba390("NiPSysEmitterInitialRadiusCtlr", FUN_141c70ce0);
    FUN_141bba390("NiPSysEmitterLifeSpanCtlr", FUN_141c71090);
    FUN_141bba390("NiPSysEmitterPlanarAngleCtlr", FUN_141c71430);
    FUN_141bba390("NiPSysEmitterPlanarAngleVarCtlr", FUN_141c717e0);
    FUN_141bba390("NiPSysEmitterSpeedCtlr", FUN_141c71b90);
    FUN_141bba390("NiPSysFieldAttenuationCtlr", FUN_141c71f40);
    FUN_141bba390("NiPSysFieldMagnitudeCtlr", FUN_141c722f0);
    FUN_141bba390("NiPSysFieldMaxDistanceCtlr", FUN_141c726b0);
    FUN_141bba390("NiPSysGravityModifier", DAT_141c60350);
    FUN_141bba390("NiPSysGravityFieldModifier", DAT_141c733e0);
    FUN_141bba390("NiPSysGravityStrengthCtlr", FUN_141c73810);
    FUN_141bba390("NiPSysGrowFadeModifier", DAT_141c73eb0);
    FUN_141bba390("NiPSysInitialRotAngleCtlr", FUN_141c74240);
    FUN_141bba390("NiPSysInitialRotAngleVarCtlr", FUN_141c745f0);
    FUN_141bba390("NiPSysInitialRotSpeedCtlr", FUN_141c749a0);
    FUN_141bba390("NiPSysInitialRotSpeedVarCtlr", FUN_141c74d50);
    FUN_141bba390("NiPSysMeshEmitter", DAT_141c5aeb0);
    FUN_141bba390("NiPSysMeshUpdateModifier", DAT_141c65e30);
    FUN_141bba390("NiPSysModifierActiveCtlr", FUN_141c750f0);
    FUN_141bba390("NiPSysPlanarCollider", DAT_141c76b40);
    FUN_141bba390("NiPSysPositionModifier", DAT_141c77030);
    FUN_141bba390("NiPSysRadialFieldModifier", DAT_141c77b70);
    FUN_141bba390("NiPSysResetOnLoopCtlr", DAT_141c77f00);
    FUN_141bba390("NiPSysRotationModifier", DAT_141c78c30);
    FUN_141bba390("NiPSysSpawnModifier", DAT_141c79380);
    FUN_141bba390("NiPSysSphereEmitter", DAT_141c79a40);
    FUN_141bba390("NiPSysSphericalCollider", DAT_141c7ac20);
    FUN_141bba390("NiPSysTurbulenceFieldModifier", DAT_141c7ba30);
    FUN_141bba390("NiPSysUpdateCtlr", DAT_141c679b0);
    FUN_141bba390("NiPSysVortexFieldModifier", DAT_141c7cef0);
    FUN_141bba390("BSStripParticleSystem", DAT_141c62bd0);
    FUN_141bba390("BSStripPSysData", DAT_141c7e110);
    FUN_141bba390("BSPSysHavokUpdateModifier", DAT_141c60e60);
    FUN_141bba390("BSPSysRecycleBoundModifier", DAT_141c7f560);
    FUN_141bba390("BSPSysInheritVelocityModifier", DAT_141c5ce80);
}
}   // namespace f4m_141c61a90

// @f4 0x141c61ee0
namespace f4m_141c61ee0 {
extern bool DAT_145c0be18;
void FUN_141bba3c0(const char* typeName);

// src: reasoned from the particle class names and the cleared registration flag.
void UnregisterParticleTypes()
{
    if (!DAT_145c0be18)
        return;

    DAT_145c0be18 = false;
    FUN_141bba3c0("NiMeshParticleSystem");
    FUN_141bba3c0("NiMeshPSysData");
    FUN_141bba3c0("NiParticleSystem");
    FUN_141bba3c0("NiPSysAirFieldAirFrictionCtlr");
    FUN_141bba3c0("NiPSysAirFieldInheritVelocityCtlr");
    FUN_141bba3c0("NiPSysAirFieldModifier");
    FUN_141bba3c0("NiPSysAirFieldSpreadCtlr");
    FUN_141bba3c0("NiPSysAgeDeathModifier");
    FUN_141bba3c0("NiPSysBombModifier");
    FUN_141bba3c0("NiPSysBoundUpdateModifier");
    FUN_141bba3c0("NiPSysBoxEmitter");
    FUN_141bba3c0("NiPSysColliderManager");
    FUN_141bba3c0("NiPSysColorModifier");
    FUN_141bba3c0("NiPSysCylinderEmitter");
    FUN_141bba3c0("NiPSysData");
    FUN_141bba3c0("NiPSysDragFieldModifier");
    FUN_141bba3c0("NiPSysDragModifier");
    FUN_141bba3c0("NiPSysEmitterCtlr");
    FUN_141bba3c0("NiPSysEmitterCtlrData");
    FUN_141bba3c0("NiPSysEmitterDeclinationCtlr");
    FUN_141bba3c0("NiPSysEmitterDeclinationVarCtlr");
    FUN_141bba3c0("NiPSysEmitterInitialRadiusCtlr");
    FUN_141bba3c0("NiPSysEmitterLifeSpanCtlr");
    FUN_141bba3c0("NiPSysEmitterPlanarAngleCtlr");
    FUN_141bba3c0("NiPSysEmitterPlanarAngleVarCtlr");
    FUN_141bba3c0("NiPSysEmitterSpeedCtlr");
    FUN_141bba3c0("NiPSysFieldAttenuationCtlr");
    FUN_141bba3c0("NiPSysFieldMagnitudeCtlr");
    FUN_141bba3c0("NiPSysFieldMaxDistanceCtlr");
    FUN_141bba3c0("NiPSysGravityModifier");
    FUN_141bba3c0("NiPSysGravityFieldModifier");
    FUN_141bba3c0("NiPSysGravityStrengthCtlr");
    FUN_141bba3c0("NiPSysGrowFadeModifier");
    FUN_141bba3c0("NiPSysInitialRotAngleCtlr");
    FUN_141bba3c0("NiPSysInitialRotAngleVarCtlr");
    FUN_141bba3c0("NiPSysInitialRotSpeedCtlr");
    FUN_141bba3c0("NiPSysInitialRotSpeedVarCtlr");
    FUN_141bba3c0("NiPSysMeshEmitter");
    FUN_141bba3c0("NiPSysMeshUpdateModifier");
    FUN_141bba3c0("NiPSysModifierActiveCtlr");
    FUN_141bba3c0("NiPSysPlanarCollider");
    FUN_141bba3c0("NiPSysPositionModifier");
    FUN_141bba3c0("NiPSysRadialFieldModifier");
    FUN_141bba3c0("NiPSysResetOnLoopCtlr");
    FUN_141bba3c0("NiPSysRotationModifier");
    FUN_141bba3c0("NiPSysSpawnModifier");
    FUN_141bba3c0("NiPSysSphereEmitter");
    FUN_141bba3c0("NiPSysSphericalCollider");
    FUN_141bba3c0("NiPSysTurbulenceFieldModifier");
    FUN_141bba3c0("NiPSysUpdateCtlr");
    FUN_141bba3c0("NiPSysVortexFieldModifier");
    FUN_141bba3c0("BSPSysHavokUpdateModifier");
    FUN_141bba3c0("BSPSysRecycleBoundModifier");
    FUN_141bba3c0("BSPSysInheritVelocityModifier");
}
}   // namespace f4m_141c61ee0
