// src/f4staging/f4blk_1417c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1417c10f0
namespace f4m_1417c10f0 {
class hkpConstraintData : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual void UnmodeledVirtual14();
    virtual void UnmodeledVirtual15();
    virtual void UnmodeledVirtual16();
    virtual void UnmodeledVirtual17();
    virtual void UnmodeledVirtual18();
    virtual void UnmodeledVirtual19();
    virtual void UnmodeledVirtual20();
    virtual void UnmodeledVirtual21();
    virtual void UnmodeledVirtual22();
    virtual void UnmodeledVirtual23();
    virtual void UnmodeledVirtual24();
    virtual void UnmodeledVirtual25();
    virtual hkpConstraintData* clone() const;
    hkUlong m_userData;
};
class hkpBallAndSocketConstraintData : public hkpConstraintData {};
class hkpFixedConstraintData : public hkpConstraintData {};
class hkpDeformableFixedConstraintData : public hkpConstraintData {};
class hkpHingeConstraintData : public hkpConstraintData {};
class hkpStiffSpringConstraintData : public hkpConstraintData {};
class hkpWheelConstraintData : public hkpConstraintData {};
class hkpPointToPlaneConstraintData : public hkpConstraintData {};
class hkpPulleyConstraintData : public hkpConstraintData {};
class hkpHingeLimitsData : public hkpConstraintData {};
class hkpRagdollLimitsData : public hkpConstraintData {};
class hkpConstraintMotor : public hkReferencedObject {};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xd0);
    }
};
class hkpPrismaticConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getMotor() const {
        return *reinterpret_cast<hkpConstraintMotor* const*>(reinterpret_cast<const char*>(this)+0xc0);
    }
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    hkpConstraintMotor* getPlaneMotor() const;
};
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void UnmodeledVirtual04();
    virtual void UnmodeledVirtual05();
    virtual void UnmodeledVirtual06();
    virtual void UnmodeledVirtual07();
    virtual void UnmodeledVirtual08();
    virtual void UnmodeledVirtual09();
    virtual void UnmodeledVirtual10();
    virtual void UnmodeledVirtual11();
    virtual void UnmodeledVirtual12();
    virtual void UnmodeledVirtual13();
    virtual hkpParametricCurve* clone() const;
};
class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpParametricCurve* getPath() const {
        return *reinterpret_cast<hkpParametricCurve* const*>(reinterpret_cast<const char*>(this)+0x40);
    }
    void setPath(hkpParametricCurve* curve);
};
extern hkpBallAndSocketConstraintData* FUN_1417c1320(const hkpBallAndSocketConstraintData* data);
extern hkpFixedConstraintData* FUN_1417c1390(const hkpFixedConstraintData* data);
extern hkpDeformableFixedConstraintData* FUN_1417c1400(const hkpDeformableFixedConstraintData* data);
extern hkpHingeConstraintData* FUN_1417c1470(const hkpHingeConstraintData* data);
extern hkpStiffSpringConstraintData* FUN_1417c14e0(const hkpStiffSpringConstraintData* data);
extern hkpWheelConstraintData* FUN_1417c1550(const hkpWheelConstraintData* data);
extern hkpPointToPlaneConstraintData* FUN_1417c15c0(const hkpPointToPlaneConstraintData* data);
extern hkpPulleyConstraintData* FUN_1417c1630(const hkpPulleyConstraintData* data);
template<class T> T* hkpConstraintDataUtils_copyAtoms(const T* data);
extern hkpRagdollLimitsData* FUN_1417c1710(const hkpRagdollLimitsData* data);
extern hkpLimitedHingeConstraintData* FUN_1417c1780(const hkpLimitedHingeConstraintData*);
extern hkpPointToPathConstraintData* FUN_1417c17f0(const hkpPointToPathConstraintData*);
extern hkpPrismaticConstraintData* FUN_1417c1860(const hkpPrismaticConstraintData*);
extern hkpRagdollConstraintData* FUN_1417c18d0(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* FUN_141930300(const hkpRagdollConstraintData*);
extern hkpConstraintMotor* FUN_1419302d0(const hkpRagdollConstraintData*);
namespace hkpConstraintDataUtils {
    hkpConstraintData* deepClone(const hkpConstraintData* data);
}
// src: PC_PDB_2019 0x1417c10f0
hkpConstraintData* hkpConstraintDataUtils::deepClone(const hkpConstraintData* data) {
    switch (data->getType()) {
    case 0: return FUN_1417c1320(static_cast<const hkpBallAndSocketConstraintData*>(data));
    case 23: return FUN_1417c1390(static_cast<const hkpFixedConstraintData*>(data));
    case 24: return FUN_1417c1400(static_cast<const hkpDeformableFixedConstraintData*>(data));
    case 1: return FUN_1417c1470(static_cast<const hkpHingeConstraintData*>(data));
    case 8: return FUN_1417c14e0(static_cast<const hkpStiffSpringConstraintData*>(data));
    case 9: return FUN_1417c1550(static_cast<const hkpWheelConstraintData*>(data));
    case 14: return FUN_1417c15c0(static_cast<const hkpPointToPlaneConstraintData*>(data));
    case 15: return FUN_1417c1630(static_cast<const hkpPulleyConstraintData*>(data));
    case 18: return hkpConstraintDataUtils_copyAtoms(static_cast<const hkpHingeLimitsData*>(data));
    case 19: return FUN_1417c1710(static_cast<const hkpRagdollLimitsData*>(data));
    case 2: {
        hkpLimitedHingeConstraintData* result=FUN_1417c1780(static_cast<const hkpLimitedHingeConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 3: {
        const hkpPointToPathConstraintData* original=static_cast<const hkpPointToPathConstraintData*>(data);
        hkpPointToPathConstraintData* result=FUN_1417c17f0(original);
        hkpParametricCurve* path=original->getPath();
        hkpParametricCurve* temporary=path->clone();
        result->setPath(path);
        temporary->removeReference();
        return result;
    }
    case 6: {
        hkpPrismaticConstraintData* result=FUN_1417c1860(static_cast<const hkpPrismaticConstraintData*>(data));
        if (result->getMotor()) result->getMotor()->addReference();
        return result;
    }
    case 7: {
        hkpRagdollConstraintData* result=FUN_1417c18d0(static_cast<const hkpRagdollConstraintData*>(data));
        if (result->getPlaneMotor()) result->getPlaneMotor()->addReference();
        if (FUN_141930300(result)) FUN_141930300(result)->addReference();
        if (FUN_1419302d0(result)) FUN_1419302d0(result)->addReference();
        return result;
    }
    case 12:
    case 13:
        return data->clone();
    default:
        return 0;
    }
}

}   // namespace f4m_1417c10f0

// @f4 0x1417c1320
namespace f4m_1417c1320 {
extern uint32_t DAT_145b02960;

void* FUN_14192d360(void* memory);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct TlsBlock_1417c1320 {
    char unk00[0x58];
    void** allocatorVtable;     
};

struct Allocator_1417c1320 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct SourceObject_1417c1320 {
    char unk00[0x20];
    char data[0x50];            
};

struct ResultObject_1417c1320 {
    char unk00[0x20];
    char data[0x50];            
};

ResultObject_1417c1320* FUN_1417c1320(SourceObject_1417c1320* source)
{
    TlsBlock_1417c1320* tls = (TlsBlock_1417c1320*)TlsGetValue(DAT_145b02960);
    Allocator_1417c1320* allocator = (Allocator_1417c1320*)tls->allocatorVtable;
    void* memory = allocator->unk08(0x70);

    ResultObject_1417c1320* result;
    if (memory != 0)
        result = (ResultObject_1417c1320*)FUN_14192d360(memory);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0x50);
    return result;
}
}   // namespace f4m_1417c1320

// @f4 0x1417c1390
namespace f4m_1417c1390 {
extern uint32_t DAT_145b02960;

void* FUN_14192b430(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct TlsAllocator_1417c1390 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsContext_1417c1390 {
    char unk00[0x58];
    TlsAllocator_1417c1390* allocator;  
};

struct Source_1417c1390 {
    char unk00[0x20];
    char data[0xc0];                    
};

struct Result_1417c1390 {
    char unk00[0x20];
    char data[0xc0];                    
};

Result_1417c1390* FUN_1417c1390(Source_1417c1390* source)
{
    TlsContext_1417c1390* context = (TlsContext_1417c1390*)TlsGetValue(DAT_145b02960);
    void* raw = context->allocator->unk08(0xe0);

    Result_1417c1390* result;
    if (raw != 0)
        result = (Result_1417c1390*)FUN_14192b430(raw);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0xc0);
    return result;
}
}   // namespace f4m_1417c1390

// @f4 0x1417c1400
namespace f4m_1417c1400 {
extern uint32_t DAT_145b02960;

void* FUN_14192baa0(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct Allocator_1417c1400 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c1400 {
    char unk00[0x58];
    Allocator_1417c1400* allocator;
};

struct Source_1417c1400 {
    char unk00[0x20];
    char data[0x150];
};

struct Result_1417c1400 {
    char unk00[0x20];
    char data[0x150];
};

Result_1417c1400* FUN_1417c1400(Source_1417c1400* source)
{
    TlsBlock_1417c1400* tls = (TlsBlock_1417c1400*)TlsGetValue(DAT_145b02960);
    void* allocated = tls->allocator->unk08(0x170);

    Result_1417c1400* result;
    if (allocated != 0)
        result = (Result_1417c1400*)FUN_14192baa0(allocated);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0x150);
    return result;
}
}   // namespace f4m_1417c1400

// @f4 0x1417c1470
namespace f4m_1417c1470 {
extern uint32_t DAT_145b02960;

void* FUN_14192e760(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct TlsAllocator_1417c1470 {
    virtual void* unk00();
    virtual void* Allocate(size_t size);
};

struct TlsContext_1417c1470 {
    char unk00[0x58];
    TlsAllocator_1417c1470* allocator;  
};

struct Source_1417c1470 {
    char unk00[0x20];
    char data[0xc0];                    
};

struct Result_1417c1470 {
    char unk00[0x20];
    char data[0xc0];                    
};

Result_1417c1470* FUN_1417c1470(Source_1417c1470* source)
{
    TlsContext_1417c1470* context = (TlsContext_1417c1470*)TlsGetValue(DAT_145b02960);
    void* raw = context->allocator->Allocate(0xe0);

    Result_1417c1470* result;
    if (raw != 0)
        result = (Result_1417c1470*)FUN_14192e760(raw);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0xc0);
    return result;
}
}   // namespace f4m_1417c1470

// @f4 0x1417c14e0
namespace f4m_1417c14e0 {
extern uint32_t DAT_145b02960;

void* FUN_14192d150(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct Allocator_1417c14e0 {
    virtual void* unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c14e0 {
    char unk00[0x58];
    Allocator_1417c14e0* allocator;   
};

struct Source_1417c14e0 {
    char unk00[0x20];
    char data[0x4c];                  
};

struct Result_1417c14e0 {
    char unk00[0x20];
    char data[0x4c];                  
};

Result_1417c14e0* FUN_1417c14e0(Source_1417c14e0* source)
{
    TlsBlock_1417c14e0* tls = (TlsBlock_1417c14e0*)TlsGetValue(DAT_145b02960);
    void* mem = tls->allocator->unk08(0x70);

    Result_1417c14e0* result;
    if (mem != 0)
        result = (Result_1417c14e0*)FUN_14192d150(mem);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0x4c);
    return result;
}
}   // namespace f4m_1417c14e0

// @f4 0x1417c1550
namespace f4m_1417c1550 {
extern uint32_t DAT_145b02960;

void* FUN_14192da40(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct Allocator_1417c1550 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData_1417c1550 {
    char unk00[0x58];
    Allocator_1417c1550* allocator;
};

struct Source_1417c1550 {
    char unk00[0x20];
    char data[0x150];
};

struct Result_1417c1550 {
    char unk00[0x20];
    char data[0x150];
};

Result_1417c1550* FUN_1417c1550(Source_1417c1550* source)
{
    TlsData_1417c1550* tls = (TlsData_1417c1550*)TlsGetValue(DAT_145b02960);
    void* allocated = tls->allocator->unk08(0x190);

    Result_1417c1550* result;
    if (allocated != 0)
        result = (Result_1417c1550*)FUN_14192da40(allocated);
    else
        result = 0;

    FUN_1416550a0(result->data, source->data, 0x150);
    return result;
}
}   // namespace f4m_1417c1550

// @f4 0x1417c15c0
namespace f4m_1417c15c0 {
extern uint32_t DAT_145b02960;
void* FUN_141930810(void* ptr);
void FUN_1416550a0(void*,const void*,size_t);

struct TlsSlotContainer_1417c15c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* slot58;
};

struct Allocator_1417c15c0 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

void* FUN_1417c15c0(void* source)
{
    void* tls = TlsGetValue(DAT_145b02960);
    TlsSlotContainer_1417c15c0* container = (TlsSlotContainer_1417c15c0*)tls;
    Allocator_1417c15c0* allocator = (Allocator_1417c15c0*)container->slot58;
    void* block = allocator->unk08(0xc0);
    void* result = block ? FUN_141930810(block) : 0;
    FUN_1416550a0((char*)result + 0x20, (const void*)((char*)source + 0x20), 0xa0);
    return result;
}
}   // namespace f4m_1417c15c0

// @f4 0x1417c1630
namespace f4m_1417c1630 {
extern uint32_t DAT_145b02960;

void* FUN_141930db0(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct TlsSlot_1417c1630 {
    char unk00[0x58];
    void* allocator;           
};

struct Allocator_1417c1630 {
    void** vtbl;               
};

struct Node_1417c1630 {
    char unk00[0x20];
    char payload[0x70];        
};

Node_1417c1630* FUN_1417c1630(char* source)
{
    TlsSlot_1417c1630* tls = static_cast<TlsSlot_1417c1630*>(TlsGetValue(DAT_145b02960));
    Allocator_1417c1630* allocator = static_cast<Allocator_1417c1630*>(tls->allocator);

    void* memory = reinterpret_cast<void* (*)(void*, size_t)>(allocator->vtbl[1])(allocator, 0x90);

    Node_1417c1630* node;
    if (memory != 0)
        node = static_cast<Node_1417c1630*>(FUN_141930db0(memory));
    else
        node = 0;

    FUN_1416550a0(node->payload, source + 0x20, 0x70);
    return node;
}
}   // namespace f4m_1417c1630

// @f4 0x1417c1710
namespace f4m_1417c1710 {
extern uint32_t DAT_145b02960;

void* FUN_14192c350(void* object);
void FUN_1416550a0(void*,const void*,size_t);

struct AllocatorVtbl_1417c1710 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsSlot_1417c1710 {
    char unk00[0x58];
    AllocatorVtbl_1417c1710* vtbl;       
};

struct SourceObject_1417c1710 {
    char unk00[0x20];
    char payload[0xd0];        
};

struct ResultObject_1417c1710 {
    char unk00[0x20];
    char payload[0xd0];        
};

ResultObject_1417c1710* FUN_1417c1710(SourceObject_1417c1710* source)
{
    TlsSlot_1417c1710* tls = (TlsSlot_1417c1710*)TlsGetValue(DAT_145b02960);
    AllocatorVtbl_1417c1710* vtbl = tls->vtbl;
    void* mem = ((AllocatorVtbl_1417c1710*)vtbl)->unk08(0xf0);

    ResultObject_1417c1710* result;
    while (mem != 0) {
        result = (ResultObject_1417c1710*)FUN_14192c350(mem);
        break;
    }
    if (mem == 0)
        result = 0;

    FUN_1416550a0(result->payload, (const void*)source->payload, 0xd0);
    return result;
}
}   // namespace f4m_1417c1710

// @f4 0x1417c1780
namespace f4m_1417c1780 {
extern uint32_t DAT_145b02960;

void* FUN_14192a700(void* object);
void FUN_1416550a0(void* dest, const void* src, size_t size);

struct TlsBlock_1417c1780 {
    char unk00[0x58];
    void** unk58;
};

struct Allocator_1417c1780 {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct Result_1417c1780 {
    char unk00[0x20];
    char data[0x108];
};

Result_1417c1780* FUN_1417c1780(void* source)
{
    TlsBlock_1417c1780* tls = (TlsBlock_1417c1780*)TlsGetValue(DAT_145b02960);
    Allocator_1417c1780* allocator = (Allocator_1417c1780*)tls->unk58;
    void* raw = allocator->unk08(0x130);

    Result_1417c1780* result;
    if (raw != 0)
        result = (Result_1417c1780*)FUN_14192a700(raw);
    else
        result = 0;

    FUN_1416550a0(result->data, (char*)source + 0x20, 0x108);
    return result;
}
}   // namespace f4m_1417c1780

// @f4 0x1417c17f0
namespace f4m_1417c17f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

extern int DAT_145b02960;
void* FUN_1416550a0(void*, void*, int);
Object4* FUN_141930fb0(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object4* FUN_1417c17f0(Object3* apArg1)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02960);
    void* result2 = result->m58->vf1(0xd0);
    Object4* value5;
    if (result2 != 0)
    {
        Object4* result3 = (Object4*)FUN_141930fb0(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    FUN_1416550a0(&value5->m20, &apArg1->m20, 0x20);
    return value5;
}
}   // namespace f4m_1417c17f0

// @f4 0x1417c1860
namespace f4m_1417c1860 {
extern uint32_t DAT_145b02960;

struct Object_1417c1860 {
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    uint8_t data[0xf8];                 
};

struct AllocProvider_1417c1860 {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct ThreadData_1417c1860 {
    void* unk00;                        
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    void* unk20;                        
    void* unk28;                        
    void* unk30;                        
    void* unk38;                        
    void* unk40;                        
    void* unk48;                        
    void* unk50;                        
    AllocProvider_1417c1860* provider;  
};

Object_1417c1860* FUN_14192f020(void* allocation);
void FUN_1416550a0(void*,const void*,size_t);

Object_1417c1860* FUN_1417c1860(Object_1417c1860* arg)
{
    ThreadData_1417c1860* threadData = (ThreadData_1417c1860*)TlsGetValue(DAT_145b02960);
    void* allocation = threadData->provider->unk08(0x120);

    Object_1417c1860* result;
    if (allocation != 0)
        result = (Object_1417c1860*)FUN_14192f020(allocation);
    else
        result = 0;

    FUN_1416550a0(&result->data, (const void*)&arg->data, 0xf8);
    return result;
}
}   // namespace f4m_1417c1860

// @f4 0x1417c18d0
namespace f4m_1417c18d0 {
extern uint32_t DAT_145b02960;

void* FUN_14192fa20(void* object);
void FUN_1416550a0(void*,const void*,size_t);

struct Allocator_1417c18d0 {
    virtual void unk00();
    virtual void* unk08(size_t size);
};

struct TlsBlock_1417c18d0 {
    char unk00[0x58];
    Allocator_1417c18d0* allocator;   
};

void* FUN_1417c18d0(void* source)
{
    TlsBlock_1417c18d0* tls = (TlsBlock_1417c18d0*)TlsGetValue(DAT_145b02960);
    void* raw = tls->allocator->unk08(0x1a0);

    void* result;
    if (raw != 0)
        result = FUN_14192fa20(raw);
    else
        result = 0;

    FUN_1416550a0((char*)result + 0x20, (const void*)((char*)source + 0x20), 0x180);
    return result;
}
}   // namespace f4m_1417c18d0

// @f4 0x1417c1930
namespace f4m_1417c1930 {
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

void FUN_1417c1930(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1930

// @f4 0x1417c1960
namespace f4m_1417c1960 {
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

void FUN_1417c1960(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1960

// @f4 0x1417c1990
namespace f4m_1417c1990 {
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

void FUN_1417c1990(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1990

// @f4 0x1417c19c0
namespace f4m_1417c19c0 {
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

void FUN_1417c19c0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c19c0

// @f4 0x1417c19f0
namespace f4m_1417c19f0 {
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

void FUN_1417c19f0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c19f0

// @f4 0x1417c1a20
namespace f4m_1417c1a20 {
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

void FUN_1417c1a20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a20

// @f4 0x1417c1a50
namespace f4m_1417c1a50 {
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

void FUN_1417c1a50(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a50

// @f4 0x1417c1a80
namespace f4m_1417c1a80 {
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

void FUN_1417c1a80(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1a80

// @f4 0x1417c1ab0
namespace f4m_1417c1ab0 {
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

void FUN_1417c1ab0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1ab0

// @f4 0x1417c1ae0
namespace f4m_1417c1ae0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkpPulleyConstraintData {
public:
    static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x1417c1ae0
void* hkpPulleyConstraintData::operator new(size_t nbytes) {
    hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
    return router->m_heap->blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_1417c1ae0

// @f4 0x1417c1b10
namespace f4m_1417c1b10 {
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

void FUN_1417c1b10(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b10

// @f4 0x1417c1b40
namespace f4m_1417c1b40 {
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

void FUN_1417c1b40(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b40

// @f4 0x1417c1b70
namespace f4m_1417c1b70 {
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

void FUN_1417c1b70(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1b70

// @f4 0x1417c1ba0
namespace f4m_1417c1ba0 {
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

void FUN_1417c1ba0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417c1ba0

// @f4 0x1417c1bd0
namespace f4m_1417c1bd0 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    int mdc; // +0xdc
    int me0; // +0xe0
    int me4; // +0xe4
    void* me8; // +0xe8
    void* mf0; // +0xf0
    int mf8; // +0xf8
    int mfc; // +0xfc
    int m100; // +0x100
    int m104; // +0x104
};



Object2* FUN_1417c1bd0(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m94 = apArg2->m94;
    apArg1->m98 = apArg2->m98;
    apArg1->m9c = apArg2->m9c;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->mcc = apArg2->mcc;
    apArg1->md0 = apArg2->md0;
    apArg1->md4 = apArg2->md4;
    apArg1->md8 = apArg2->md8;
    apArg1->mdc = apArg2->mdc;
    apArg1->me0 = apArg2->me0;
    apArg1->me4 = apArg2->me4;
    apArg1->me8 = apArg2->me8;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf8 = apArg2->mf8;
    apArg1->mfc = apArg2->mfc;
    apArg1->m100 = apArg2->m100;
    apArg1->m104 = apArg2->m104;
    return apArg1;
}
}   // namespace f4m_1417c1bd0

// @f4 0x1417c1d50
namespace f4m_1417c1d50 {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};

struct Object2
{
    unsigned short m0; // +0x0
    uint8_t pad2[0xe];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    int mb0; // +0xb0
    int mb4; // +0xb4
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    int me8; // +0xe8
    int mec; // +0xec
    int mf0; // +0xf0
    int mf4; // +0xf4
};



Object2* FUN_1417c1d50(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m10 = apArg2->m10;
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    apArg1->m80 = apArg2->m80;
    apArg1->m90 = apArg2->m90;
    apArg1->m98 = apArg2->m98;
    apArg1->ma0 = apArg2->ma0;
    apArg1->ma8 = apArg2->ma8;
    apArg1->mac = apArg2->mac;
    apArg1->mb0 = apArg2->mb0;
    apArg1->mb4 = apArg2->mb4;
    apArg1->mb8 = apArg2->mb8;
    apArg1->mc0 = apArg2->mc0;
    apArg1->mc8 = apArg2->mc8;
    apArg1->md0 = apArg2->md0;
    apArg1->md8 = apArg2->md8;
    apArg1->me0 = apArg2->me0;
    apArg1->me8 = apArg2->me8;
    apArg1->mec = apArg2->mec;
    apArg1->mf0 = apArg2->mf0;
    apArg1->mf4 = apArg2->mf4;
    return apArg1;
}
}   // namespace f4m_1417c1d50

// @f4 0x1417c1e80
namespace f4m_1417c1e80 {
// The game's name for this row is hkpRagdollConstraintData::Atoms::operator= (src: PDB 1.10.155).
uint16_t * FUN_1417c1e80(uint16_t *argument1,uint16_t *argument2)
{
  *argument1 = *argument2;
  *(__m128 *)(argument1 + 8) = *(__m128 *)(argument2 + 8);
  *(__m128 *)(argument1 + 0x10) = *(__m128 *)(argument2 + 0x10);
  *(__m128 *)(argument1 + 0x18) = *(__m128 *)(argument2 + 0x18);
  *(__m128 *)(argument1 + 0x20) = *(__m128 *)(argument2 + 0x20);
  *(__m128 *)(argument1 + 0x28) = *(__m128 *)(argument2 + 0x28);
  *(__m128 *)(argument1 + 0x30) = *(__m128 *)(argument2 + 0x30);
  *(__m128 *)(argument1 + 0x38) = *(__m128 *)(argument2 + 0x38);
  *(__m128 *)(argument1 + 0x40) = *(__m128 *)(argument2 + 0x40);
  *(uint32_t *)(argument1 + 0x48) = *(uint32_t *)(argument2 + 0x48);
  *(uint32_t *)(argument1 + 0x4a) = *(uint32_t *)(argument2 + 0x4a);
  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);
  *(uint32_t *)(argument1 + 0x4e) = *(uint32_t *)(argument2 + 0x4e);
  argument1[0x50] = argument2[0x50];
  *(uint8_t *)(argument1 + 0x51) = *(uint8_t *)(argument2 + 0x51);
  argument1[0x52] = argument2[0x52];
  argument1[0x53] = argument2[0x53];
  *(__m128 *)(argument1 + 0x58) = *(__m128 *)(argument2 + 0x58);
  *(__m128 *)(argument1 + 0x60) = *(__m128 *)(argument2 + 0x60);
  *(__m128 *)(argument1 + 0x68) = *(__m128 *)(argument2 + 0x68);
  *(uint64_t *)(argument1 + 0x70) = *(uint64_t *)(argument2 + 0x70);
  *(uint64_t *)(argument1 + 0x74) = *(uint64_t *)(argument2 + 0x74);
  *(uint64_t *)(argument1 + 0x78) = *(uint64_t *)(argument2 + 0x78);
  *(uint32_t *)(argument1 + 0x80) = *(uint32_t *)(argument2 + 0x80);
  *(uint32_t *)(argument1 + 0x82) = *(uint32_t *)(argument2 + 0x82);
  *(uint32_t *)(argument1 + 0x84) = *(uint32_t *)(argument2 + 0x84);
  *(uint32_t *)(argument1 + 0x86) = *(uint32_t *)(argument2 + 0x86);
  *(uint32_t *)(argument1 + 0x88) = *(uint32_t *)(argument2 + 0x88);
  *(uint32_t *)(argument1 + 0x8a) = *(uint32_t *)(argument2 + 0x8a);
  *(uint32_t *)(argument1 + 0x8c) = *(uint32_t *)(argument2 + 0x8c);
  *(uint32_t *)(argument1 + 0x8e) = *(uint32_t *)(argument2 + 0x8e);
  *(uint32_t *)(argument1 + 0x90) = *(uint32_t *)(argument2 + 0x90);
  *(uint32_t *)(argument1 + 0x92) = *(uint32_t *)(argument2 + 0x92);
  *(uint32_t *)(argument1 + 0x94) = *(uint32_t *)(argument2 + 0x94);
  *(uint32_t *)(argument1 + 0x96) = *(uint32_t *)(argument2 + 0x96);
  *(uint32_t *)(argument1 + 0x98) = *(uint32_t *)(argument2 + 0x98);
  *(uint32_t *)(argument1 + 0x9a) = *(uint32_t *)(argument2 + 0x9a);
  *(uint32_t *)(argument1 + 0x9c) = *(uint32_t *)(argument2 + 0x9c);
  *(uint32_t *)(argument1 + 0x9e) = *(uint32_t *)(argument2 + 0x9e);
  *(uint32_t *)(argument1 + 0xa0) = *(uint32_t *)(argument2 + 0xa0);
  *(uint32_t *)(argument1 + 0xa2) = *(uint32_t *)(argument2 + 0xa2);
  *(uint32_t *)(argument1 + 0xa4) = *(uint32_t *)(argument2 + 0xa4);
  *(uint32_t *)(argument1 + 0xa6) = *(uint32_t *)(argument2 + 0xa6);
  *(uint32_t *)(argument1 + 0xa8) = *(uint32_t *)(argument2 + 0xa8);
  *(uint32_t *)(argument1 + 0xaa) = *(uint32_t *)(argument2 + 0xaa);
  *(uint32_t *)(argument1 + 0xac) = *(uint32_t *)(argument2 + 0xac);
  *(uint32_t *)(argument1 + 0xae) = *(uint32_t *)(argument2 + 0xae);
  *(uint32_t *)(argument1 + 0xb0) = *(uint32_t *)(argument2 + 0xb0);
  *(uint32_t *)(argument1 + 0xb2) = *(uint32_t *)(argument2 + 0xb2);
  *(uint32_t *)(argument1 + 0xb4) = *(uint32_t *)(argument2 + 0xb4);
  *(uint32_t *)(argument1 + 0xb6) = *(uint32_t *)(argument2 + 0xb6);
  *(uint32_t *)(argument1 + 0xb8) = *(uint32_t *)(argument2 + 0xb8);
  *(uint32_t *)(argument1 + 0xba) = *(uint32_t *)(argument2 + 0xba);
  *(uint32_t *)(argument1 + 0xbc) = *(uint32_t *)(argument2 + 0xbc);
  *(uint32_t *)(argument1 + 0xbe) = *(uint32_t *)(argument2 + 0xbe);
  return argument1;
}
}   // namespace f4m_1417c1e80
