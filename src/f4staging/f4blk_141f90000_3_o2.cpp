// src/f4staging/f4blk_141f90000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f93090
namespace f4m_141f93090 {
extern const hkUint32 DAT_142dbe8c0[256];

struct hknpShapeKeyPath {
    hkUint32 m_key;
    int m_size;

    void appendSubKey(hkUint32 subKey, int numBits)
    {
        const int total = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - total)) - 1) | (m_key & DAT_142dbe8c0[m_size]);
        m_size += numBits;
    }
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    hkUint32 m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpCollisionQueryCollector;

struct hknpCollisionQuery {
    uint8_t pad[0x18];
    hkUint8 m_levelOfDetail;
    uint8_t pad2[0x30];
};

struct hknpRayCastQuery {
    hknpCollisionQuery base;
    uint8_t m_ray[0x30];
    hkUint32 m_flags;
    uint8_t pad[0x0c];
};

struct hknpQueryFilterData;

struct hknpShape {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

struct hknpLodShape {
    uint8_t pad[0x12];
    hkUint8 m_numShapeKeyBits;
    uint8_t pad1[0x60 - 0x13];
    int m_numLevelsOfDetail;
    uint8_t pad2[168 - 100];
    const hknpShape* m_shapes[8];

    // src: PC_PDB_2019 0x141f93090
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
};

void hknpLodShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const
{
    int lod = m_numLevelsOfDetail - 1;
    if ((int)query.base.m_levelOfDetail < lod)
        lod = query.base.m_levelOfDetail;

    hknpShapeKeyPath targetChildShapeKeyPath = targetShapeInfo.m_shapeKeyPath;
    targetChildShapeKeyPath.appendSubKey(lod, m_numShapeKeyBits);

    hknpShapeQueryInfo targetLodShapeInfo = targetShapeInfo;
    targetLodShapeInfo.m_shapeKeyMask = 0;
    targetLodShapeInfo.m_shapeIsScaled = targetShapeInfo.m_shapeIsScaled;
    targetLodShapeInfo.m_shapeScaleMode = targetShapeInfo.m_shapeScaleMode;
    targetLodShapeInfo.m_shapeConvexRadius = targetShapeInfo.m_shapeConvexRadius;
    targetLodShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;

    m_shapes[lod]->castRayImpl(queryContext, query, targetShapeFilterData, targetLodShapeInfo, collector);
}
}   // namespace f4m_141f93090

// @f4 0x141f931d0
namespace f4m_141f931d0 {
struct IndexedObject_141f931d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0(void* arg, void* range, void* extra);
};

struct Container_141f931d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t count;
    uint32_t unk64;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    IndexedObject_141f931d0* items[1];
};

struct Range_141f931d0 {
    uint64_t unk00;
    uint64_t unk08;
    int32_t limit;
};

void* FUN_141f931d0(Container_141f931d0* container, void* result, Range_141f931d0* range, void* extra)
{
    int32_t index = (int32_t)container->count - 1;
    if (range->limit < index)
        index = range->limit;

    IndexedObject_141f931d0* item = container->items[index];
    item->unke0(result, range, extra);
    return result;
}
}   // namespace f4m_141f931d0

// @f4 0x141f93230
namespace f4m_141f93230 {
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

void FUN_141f93230(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f93230

// @f4 0x141f932a0
namespace f4m_141f932a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f92b50(void* self);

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

hkObj* target_141f932a0(hkObj* self, uint32_t flags) {
    FUN_141f92b50(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f932a0

// @f4 0x141f93370
namespace f4m_141f93370 {
struct Object;

struct Object
{
    unsigned short m0;
    uint8_t pad2[0x6];
    unsigned char m8[8];
};

Object* FUN_141f93370(Object* apArg1)
{
    apArg1->m0 = 1;
    apArg1->m8[0] = 0;
    apArg1->m8[1] = 0;
    apArg1->m8[2] = 0;
    apArg1->m8[3] = 0;
    apArg1->m8[4] = 0;
    apArg1->m8[5] = 0;
    apArg1->m8[6] = 0;
    apArg1->m8[7] = 0;
    return apArg1;
}
}   // namespace f4m_141f93370

// @f4 0x141f93390
namespace f4m_141f93390 {
struct Target_141f93390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(uint8_t flag, void* out);
};

struct Holder_141f93390 {
    uint32_t unk00;
    uint32_t unk04;
    Target_141f93390* target;
};

void FUN_141f93390(Holder_141f93390* holder, Target_141f93390* target, uint8_t flag)
{
    holder->target = target;
    uint32_t out[2];
    target->unk90(flag, out);
    holder->unk04 = out[1];
}
}   // namespace f4m_141f93390

// @f4 0x141f933d0
namespace f4m_141f933d0 {
struct Holder_141f93390;
struct Target_141f93390;

extern uint64_t DAT_142ea98e8[];

struct ConstraintSub141f933d0_141f933d0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
};

struct MalleableConstraint141f933d0_141f933d0
{
    uint64_t* vtable;                
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    ConstraintSub141f933d0_141f933d0 sub;      
    uint8_t flag;                    
    float value;                     
};

void FUN_1419c8a50(void* self, void* arg2);
void FUN_141f93370(ConstraintSub141f933d0_141f933d0* sub);
void FUN_141f93390(Holder_141f93390*, Target_141f93390*, uint8_t);

MalleableConstraint141f933d0_141f933d0* FUN_141f933d0(MalleableConstraint141f933d0_141f933d0* self, void* arg2, bool flag)
{
    bool savedFlag = flag;
    FUN_1419c8a50(self, arg2);
    self->vtable = DAT_142ea98e8;
    FUN_141f93370(&self->sub);
    (&self->flag)[0] = savedFlag;
    self->value = 0.01f;
    FUN_141f93390(reinterpret_cast<Holder_141f93390*>(&self->sub), reinterpret_cast<Target_141f93390*>(self), savedFlag);
    return self;
}
}   // namespace f4m_141f933d0

// @f4 0x141f93490
namespace f4m_141f93490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea98e8[];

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

void* FUN_141f93490(Object* apArg1)
{
    apArg1->m0 = DAT_142ea98e8;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f93490

// @f4 0x141f93510
namespace f4m_141f93510 {
struct Record_141f93510 { unsigned int prefix[15]; float value; };
void FUN_141f93510(Record_141f93510* record, float value) { record->value = value; }
}   // namespace f4m_141f93510

// @f4 0x141f93520
namespace f4m_141f93520 {
class hkpWrappedConstraintData {
    int unk00[8];
};

class hknpBridgeConstraintAtom {
    int unk00[6];
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    float getStrength() const;

private:
    hknpBridgeConstraintAtom m_atom;
    int m_wantsRuntime;
    float m_strength;
};

// src: PC_PDB_2019 0x141f93520
float hknpMalleableConstraintData::getStrength() const {
    return m_strength;
}
}   // namespace f4m_141f93520

// @f4 0x141f93530
namespace f4m_141f93530 {
// hknpMalleableConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier (hknpConstraintDataTypes enum value).
// src: PC_PDB_2019 0x141f93530
int FUN_141f93530()
{
    return 13;
}
}   // namespace f4m_141f93530

// @f4 0x141f93540
namespace f4m_141f93540 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};


void* FUN_141f93540(Object* apArg1, Object3* apArg2)
{
    apArg1->m18->vf5(apArg2);
    apArg2->m10 = &apArg1->m20;
    apArg2->m18 = 0x18;
    return &apArg1->m20;
}
}   // namespace f4m_141f93540

// @f4 0x141f93580
namespace f4m_141f93580 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* FUN_141f93580(Object* apArg1, void* apArg2)
{
    apArg1->m18->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_141f93580

// @f4 0x141f935b0
namespace f4m_141f935b0 {
// src: PC_PDB_2019 0x141f935b0

// A one-byte boolean the engine passes by value.
class hkBool
{
public:
    char m_bool;  // 0x00
};

// The constraint data interface; only the runtime-info slot this forwarder reaches is described.
class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;  // 0x00
        int m_numSolverResults;       // 0x04
    };

    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;  // 0x90
};

// The wrapper keeps the constraint data it stands for.
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    unsigned char m_unk010[0x10];        // 0x08
    hkpConstraintData* m_constraintData;  // 0x18
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

void hknpMalleableConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}
}   // namespace f4m_141f935b0

// @f4 0x141f935d0
namespace f4m_141f935d0 {
struct hkpConstraintAtom;
struct hkpVelocityAccumulator;
struct hkTransformf;
class hkpConstraintInstance;
struct hkpViolatedConstraintArray;
class hkpConstraintRuntime;
class hkpJacobianSchema;

// src: Havok (hkSimdFloat32)
struct __declspec(align(16)) hkSimdFloat32
{
    float m_real[4];
};

// src: PC_PDB_2019 (hkpConstraintQueryStepInfo)
class hkpConstraintQueryStepInfo
{
public:
    float m_substepDeltaTime;               // 00
    float m_microStepDeltaTime;             // 04
    float m_substepInvDeltaTime;            // 08
    float m_frameDeltaTime;                 // 0c
    float m_frameInvDeltaTime;              // 10
    float m_invNumSteps;                    // 14
    float m_invNumStepsTimesMicroSteps;     // 18
    float m_maxConstraintViolationSqrd;     // 1c
    float m_rhsFactor;                      // 20
    float m_virtMassFactor;                 // 24
    float m_frictionRhsFactor;              // 28
};

// src: PC_PDB_2019 (hkpConstraintQueryIn)
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    const hkpVelocityAccumulator* m_bodyA;              // 30
    const hkpVelocityAccumulator* m_bodyB;              // 38
    const hkTransformf* m_transformA;                   // 40
    const hkTransformf* m_transformB;                   // 48
    float m_tau;                                        // 50
    float m_damping;                                    // 54
    hkSimdFloat32 m_maxConstraintViolationSqrdSimd;     // 60
    hkpConstraintInstance* m_constraintInstance;        // 70
    hkpViolatedConstraintArray* m_violatedConstraints;  // 78
    unsigned int m_accumulatorAIndex;                   // 80
    unsigned int m_accumulatorBIndex;                   // 84
    void* m_beginConstraints;                           // 88
};

// src: PC_PDB_2019 (hkpConstraintQueryOut)
class hkpConstraintQueryOut
{
public:
    hkpJacobianSchema* m_jacobianSchemas;           // 00
    hkpConstraintRuntime* m_constraintRuntime;      // 08
    void* m_constraintRuntimeInMainMemory;          // 10
};

// src: Havok (hkpConstraintInfo)
struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;      // 00
    int m_sizeOfSchemas;        // 04
    int m_numSolverResults;     // 08
    int m_numSolverElemTemps;   // 0c
};

// src: Havok (hkpConstraintData)
class hkpConstraintData
{
public:
    // src: Havok (hkpConstraintData::ConstraintInfo)
    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaInfo(0) {}

        hkpConstraintAtom* m_atoms;     // 10
        int m_sizeOfAllAtoms;           // 18
        int m_extraSchemaInfo;          // 1c
    };

    virtual ~hkpConstraintData();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const;

    unsigned int m_memSizeAndRefCount;  // 08
    unsigned __int64 m_userData;        // 10
};

// src: Havok (hkpWrappedConstraintData)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    hkpConstraintData* m_constraintData;    // 18
};

// src: Havok (hknpBridgeConstraintAtom)
struct hknpBridgeConstraintAtom
{
    unsigned short m_type;                  // 00
    void* m_buildJacobianFunc;              // 08
    hkpConstraintData* m_constraintData;    // 10
};

// src: PC_PDB_2019 (hknpMalleableConstraintData)
class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

    hknpBridgeConstraintAtom m_atom;    // 20
    bool m_wantsRuntime;                // 38
    float m_strength;                   // 3c
};

// src: Havok
void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

// src: PC_PDB_2019 0x141f935d0
void hknpMalleableConstraintData::buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpConstraintQueryIn min = in;
    min.m_virtMassFactor = min.m_virtMassFactor * m_strength;

    ConstraintInfo info;
    m_constraintData->getConstraintInfo(info);
    hknpSolverBuildJacobianFromAtomsNotContact(info.m_atoms, info.m_sizeOfAllAtoms, min, out);
}
}   // namespace f4m_141f935d0

// @f4 0x141f93680
namespace f4m_141f93680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkBool
{
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class __declspec(novtable) hkpConstraintData : public hkReferencedObject
{
public:
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    char pad10[8];                      // 0x10
};

template <class T>
struct hkRefPtr
{
    T* m_pntr;
};

namespace hkpConstraintDataUtils
{
hkpConstraintData* deepClone(const hkpConstraintData* data);
}

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraintData() const;    // 0xc0
    virtual void Slot25();
    virtual hkpWrappedConstraintData* deepClone() const;            // 0xd0

    hkRefPtr<hkpConstraintData> m_constraintData;   // 0x18
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    hknpMalleableConstraintData(hkpConstraintData* constraintData, bool wantsRuntime) throw();
    virtual hkpWrappedConstraintData* deepClone() const;
    float getStrength() const throw();

    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char m_atom[0x18];                  // 0x20
    hkBool m_wantsRuntime;              // 0x38
    float m_strength;                   // 0x3c
};

void FUN_141f93510(hknpMalleableConstraintData* data, float strength) throw();   // setStrength

// src: PC_PDB_2019 0x141f93680
hkpWrappedConstraintData* hknpMalleableConstraintData::deepClone() const
{
    hkpConstraintData* clonedData = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpMalleableConstraintData* clone = new hknpMalleableConstraintData(clonedData, m_wantsRuntime);
    clonedData->removeReference();
    FUN_141f93510(clone, getStrength());
    return clone;
}
}   // namespace f4m_141f93680

// @f4 0x141f93740
namespace f4m_141f93740 {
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

void FUN_141f93740(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f93740

// @f4 0x141f93770
namespace f4m_141f93770 {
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

void FUN_141f93770(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f93770

// @f4 0x141f937c0
namespace f4m_141f937c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141f93490(void* self);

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

hkObj* target_141f937c0(hkObj* self, uint32_t flags) {
    FUN_141f93490(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f937c0

// @f4 0x141f93850
namespace f4m_141f93850 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea99c8[];

Object* FUN_141f93850(Object* apArg1)
{
    apArg1->m0 = DAT_142ea99c8;
    return apArg1;
}
}   // namespace f4m_141f93850

// @f4 0x141f93af0
namespace f4m_141f93af0 {
struct Item_141f93af0 {
    uint8_t unk00[0x70];     
    uint64_t flags;          
};

struct Container_141f93af0 {
    uint8_t unk00[0x10];     
    Item_141f93af0** items;  
    int32_t count;           
};

int FUN_141654840(uint64_t key, void* context);

Item_141f93af0* FUN_141f93af0(Container_141f93af0* container, void* context)
{
    for (int index = 0; index < container->count; ++index)
    {
        Item_141f93af0* item = container->items[index];
        uint64_t flags = item->flags & ~1ull;
        int result;
        if (flags != 0)
        {
            if (context == 0)
                continue;
            result = FUN_141654840(flags, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return container->items[index];
    }
    return 0;
}
}   // namespace f4m_141f93af0

// @f4 0x141f93c30
namespace f4m_141f93c30 {
struct Entry_141f93c30
{
    uint8_t unk00[0x40];
    void* data;                     
};

struct Container_141f93c30
{
    uint8_t unk00[0x40];
    Entry_141f93c30* entries;       
};

Container_141f93c30* FUN_141f93e60(void* self, int* index);

void* FUN_141f93c30(void* self, int index)
{
    Container_141f93c30* container = FUN_141f93e60(self, &index);
    if (container != 0)
    {
        long long idx = index;
        return (char*)container->entries + (idx * 3) * 32;
    }
    return 0;
}
}   // namespace f4m_141f93c30

// @f4 0x141f93c70
namespace f4m_141f93c70 {
// src: PC_PDB_2019 0x141f93c70

struct hknpBodyCinfo;

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpPhysicsSceneData
{
public:
    const hknpBodyCinfo* getBodyCinfo(hknpBodyId bodyId) const;

    // Mutable access for the scene builder; the shape data itself is read-only
    // through the const accessor.
    hknpBodyCinfo* accessBodyCinfo(hknpBodyId bodyId);
};

hknpBodyCinfo* hknpPhysicsSceneData::accessBodyCinfo(hknpBodyId bodyId)
{
    return const_cast<hknpBodyCinfo*>(getBodyCinfo(bodyId));
}
}   // namespace f4m_141f93c70

// @f4 0x141f93c90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f93c90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?tryRemoveShape@hknpPhysicsSceneData@@QEAAXPEBVhknpShape@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSceneData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
struct hkAabb16;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkLocalFrame;
class hkRefCountedProperties;
struct hkSignal;
struct hkSlot;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpCdBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpContactSolverType;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpPhysicsSceneData;
class hknpPhysicsSystemData;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpRefWorldCinfo;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSurfaceVelocity;
struct hknpWorldCinfo;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSceneData : public hkReferencedObject
{
public:
	void tryRemoveShape(hknpShape const * shape);
	hkArray<hkRefPtr<hknpPhysicsSystemData>,hkContainerHeapAllocator> m_systemDatas;
	hknpRefWorldCinfo* m_worldCinfo;
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
void hknpPhysicsSceneData::tryRemoveShape(hknpShape const * shape) throw()
{
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        const hknpPhysicsSystemData* sd = m_systemDatas[i];
        const hkArray<hknpBodyCinfo,hkContainerHeapAllocator>& bodyCinfos = sd->m_bodyCinfos;
        for (int j = bodyCinfos.getSize() - 1; j >= 0; j--)
        {
            if (bodyCinfos[j].m_shape == shape)
            {
                return;
            }
        }
    }
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        hknpPhysicsSystemData* sd = m_systemDatas[i];
        int idx = sd->m_referencedObjects.indexOf(hkRefPtr<hkReferencedObject const>(shape));
        if (idx >= 0)
        {
            sd->m_referencedObjects.removeAt(idx);
        }
    }
}
}   // namespace f4m_141f93c90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f93e60
namespace f4m_141f93e60 {
struct Segment_141f93e60 {
    uint8_t unk00[0x48];
    int32_t length;   
};

struct SegmentList_141f93e60 {
    uint8_t unk00[0x10];
    Segment_141f93e60** segments;   
    int32_t count;                  
};

Segment_141f93e60* FUN_141f93e60(SegmentList_141f93e60* list, int32_t* offset)
{
    int64_t count = list->count;
    int32_t target = *offset;
    int32_t base = 0;
    int64_t i = 0;
    if (count > 0) {
        Segment_141f93e60** entry = list->segments;
        do {
            Segment_141f93e60* segment = *entry;
            int32_t relative = target - base;
            int32_t length = segment->length;
            if (relative >= 0 && relative < length) {
                *offset = relative;
                return segment;
            }
            ++i;
            base += length;
            entry = entry + 1;
        } while (i < count);
    }
    return 0;
}
}   // namespace f4m_141f93e60

// @f4 0x141f93f10
namespace f4m_141f93f10 {
// FUN_141f93f10: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void FUN_141f93f10(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::FUN_141f93f10<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141f93f10

// @f4 0x141f93ff0
namespace f4m_141f93ff0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142e91ec0[];
void FUN_1416a3c70(void*);

void* FUN_141f93ff0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e91ec0;
    FUN_1416a3c70(&apArg1->m10);
    return apArg1;
}
}   // namespace f4m_141f93ff0
