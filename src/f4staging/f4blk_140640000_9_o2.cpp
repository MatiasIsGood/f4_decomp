// src/f4staging/f4blk_140640000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140649090
namespace f4m_140649090 {
struct RefCountedObject_140649090 {
    virtual void unk00();
    virtual void unk08();
    long refCount;
};

struct SourceObject_140649090 {
    uint8_t unk00[0xc];
    uint32_t flags;
    uint8_t unk10[0x10];
    RefCountedObject_140649090* child;
};

struct Object_140649090 {
    uint8_t unk00[0x78];
    SourceObject_140649090* source;
};

struct Globals_140649090 {
    uint8_t unk00[0x320];
    RefCountedObject_140649090* current;
};

extern void* DAT_146721b70;

void FUN_140125320(SourceObject_140649090** field, int32_t arg);

void FUN_140649090(Object_140649090* object)
{
    SourceObject_140649090* __restrict source = object->source;
    SourceObject_140649090** field = &object->source;

    if (!source)
        return;
    if ((0x70000000 & source->flags) != 0x30000000)
        return;

    SourceObject_140649090* __restrict current = *field;
    Globals_140649090* globals = (Globals_140649090*)DAT_146721b70;
    RefCountedObject_140649090* previous = globals->current;
    RefCountedObject_140649090* incoming = current->child;

    if (previous != incoming)
    {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        (&globals->current)[0] = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk08();
    }

    return FUN_140125320(field, 0);
}
}   // namespace f4m_140649090

// @f4 0x140649110
namespace f4m_140649110 {
uint64_t FUN_140649290(uint64_t);
uint64_t FUN_141b41ca0(uint64_t);

extern unsigned char DAT_142cbfa48[];
extern float DAT_142c5bf78;
extern float DAT_1459db924;

uint64_t FUN_140649110(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(DAT_142cbfa48);
    FUN_140649290((arg1 + 16));
    FUN_141b41ca0(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
    const float value7 = DAT_142c5bf78;
    *reinterpret_cast<uint32_t*>(arg1 + 0x90) = 0x45800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x94) = 0x3f800000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0x3f800000;
    DAT_1459db924 = value7;
    return arg1;
}
}   // namespace f4m_140649110

// @f4 0x140649290
namespace f4m_140649290 {
struct OcclusionMapData;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct OcclusionMapData
{
    uint8_t pad0[0x40];
    Object3* m40; // +0x40
    Object5* m48; // +0x48
    uint8_t pad50[0x8];
    void* m58; // +0x58
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x554];
    int m560; // +0x560
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0efd0(void*, int, int, unsigned char);
void* FUN_141b0f450(void*, void*);
Object2* FUN_141bac3f0(void*);
void* FUN_141ccde90(void*, int);
Object4* FUN_14282cc00(void*, int);

void* FUN_140649290(OcclusionMapData* apThis)
{
    apThis->m40 = 0;
    apThis->m48 = 0;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = FUN_141b0efd0(DAT_1438cc980, 0x1a0, 0, 0);
    void* value4;
    if (result2 != 0)
    {
        void* result3 = FUN_141ccde90(result2, 0);
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    apThis->m58 = value4;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result5 = FUN_141b0efd0(DAT_1438cc980, 0x1a0, 0x10, 1);
    Object2* value8;
    if (result5 != 0)
    {
        Object2* result6 = (Object2*)FUN_141bac3f0(result5);
        value8 = result6;
    }
    else
    {
        value8 = 0;
    }
    if ((void*)apThis->m40 != (void*)value8)
    {
        Object3* value10 = apThis->m40;
        if (value8 != 0)
        {
            void* value9 = apThis->m40;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object3*)value9;
        }
        apThis->m40 = (Object3*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result9 = FUN_141b0efd0(DAT_1438cc980, 0x590, 0, 0);
    Object4* value15 = 0;
    if (result9 != 0)
    {
        Object4* result10 = (Object4*)(FUN_14282cc00(result9, 0x63));
        value15 = result10;
    }
    if ((void*)apThis->m48 != (void*)value15)
    {
        Object5* value17 = apThis->m48;
        if (value15 != 0)
        {
            void* value16 = apThis->m48;
            _InterlockedIncrement((long*)&value15->m8);
            value17 = (Object5*)value16;
        }
        apThis->m48 = (Object5*)value15;
        if (value17 != 0)
        {
            if (_InterlockedDecrement((long*)&value17->m8) == 0)
            {
                value17->vf1();
            }
        }
    }
    apThis->m48->m560 = 0xe;
    return apThis;
}
}   // namespace f4m_140649290

// @f4 0x140649400
namespace f4m_140649400 {
struct RefTarget_140649400 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;                    
};

struct Slot58Object_140649400 {
    virtual void unk00() = 0;         
    virtual void unk01() = 0;
    virtual void unk02() = 0;
    virtual void unk03() = 0;
    virtual void unk04() = 0;
    virtual void unk05() = 0;
    virtual void unk06() = 0;
    virtual void unk07() = 0;
    virtual void unk08() = 0;
    virtual void unk09() = 0;
    virtual void unk0a() = 0;
    virtual void unk0b() = 0;
    virtual void unk0c() = 0;
    virtual void unk0d() = 0;
    virtual void unk0e() = 0;
    virtual void unk0f() = 0;
    virtual void unk10() = 0;
    virtual void unk11() = 0;
    virtual void unk12() = 0;
    virtual void unk13() = 0;
    virtual void unk14() = 0;
    virtual void unk15() = 0;
    virtual void unk16() = 0;
    virtual void unk17() = 0;
    virtual void unkc0(int flags) = 0;
};

struct MainObject_140649400 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    RefTarget_140649400* field40;     
    RefTarget_140649400* field48;     
    uint64_t unk50;                   
    Slot58Object_140649400* field58;  
};

void FUN_140649400(MainObject_140649400* object)
{
    Slot58Object_140649400* slot58 = object->field58;
    if (slot58)
        slot58->unkc0(1);

    RefTarget_140649400* first = object->field40;
    if (first) {
        object->field40 = 0;
        long count = _InterlockedDecrement(&first->refCount);
        if (count == 0)
            first->unk08();
    }

    RefTarget_140649400* second = object->field48;
    if (second) {
        long count = _InterlockedDecrement(&second->refCount);
        if (count == 0)
            second->unk08();
    }

    RefTarget_140649400* third = object->field40;
    if (third) {
        long count = _InterlockedDecrement(&third->refCount);
        if (count == 0)
            third->unk08();
    }
}
}   // namespace f4m_140649400

// @f4 0x140649a70
namespace f4m_140649a70 {
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();      // +0x08
    void DecRefCount()
    {
        if (!AtomicDecrement(&m_uiRefCount))
            DeleteThis();
    }
    volatile long m_uiRefCount;     // +0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void DetachChild(NiAVObject* pChild);   // +0x1E8
};

extern NiNode* DAT_145aa4378;

class Precipitation
{
public:
    virtual ~Precipitation();
    void FlushAll();

    char pad08[8];                          // 0x08 (alignment gap before kOcclusionData)
    char kOcclusionData[0x60];              // 0x10
    void* WaterEnvMapName;                  // 0x70
    void* hWaterEnvMapTexture;              // 0x78
    NiPointer<BSGeometry> spCurrentPrecip;  // 0x80
    NiPointer<BSGeometry> spLastPrecip;     // 0x88
    float fLastCubeSize;                    // 0x90
    float fCurrentParticleDensity;          // 0x94
    float fLastParticleDensity;             // 0x98
    float PrevWetness;                      // 0x9c
};

// src: PC_PDB_2019 0x140649a70
void Precipitation::FlushAll()
{
    if (spLastPrecip)
    {
        if (DAT_145aa4378)
            DAT_145aa4378->DetachChild(spLastPrecip);
        spLastPrecip = 0;
    }
    if (spCurrentPrecip)
    {
        if (DAT_145aa4378)
            DAT_145aa4378->DetachChild(spCurrentPrecip);
        spCurrentPrecip = 0;
    }
}
}   // namespace f4m_140649a70
