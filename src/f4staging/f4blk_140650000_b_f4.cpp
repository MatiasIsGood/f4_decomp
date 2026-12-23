// src/f4staging/f4blk_140650000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14065b8d0
namespace f4m_14065b8d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_14065b8d0
{
    explicit ScopedMemoryContext_14065b8d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14065b8d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }
inline long AtomicIncrement(volatile long* v) { long count = _InterlockedIncrement(v); return count; }

class NiCamera;

class BSGeometry
{
public:
    virtual ~BSGeometry();
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void SetFlag(bool abFlag);    // 0x168
};

class BSTriShape : public BSGeometry
{
};

class BSShaderAccumulator
{
public:
    virtual ~BSShaderAccumulator();
    virtual void DeleteThis() throw();
    void DoSunOcclusionQueury(BSGeometry* apGeometry, unsigned int aiTestNumber, NiCamera* apCamera);
    volatile long refCount;           // 0x08
};

struct NiPointer_BSShaderAccumulator
{
    BSShaderAccumulator* ptr;
    NiPointer_BSShaderAccumulator& operator=(BSShaderAccumulator* p)
    {
        BSShaderAccumulator* old = ptr;
        if (old != p)
        {
            if (p)
                AtomicIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

class SkyObject
{
public:
    virtual ~SkyObject();
    char pad08[0x10 - 0x8];
};

class Sun : public SkyObject
{
public:
    void CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera);

    char pad10[0x28 - 0x10];
    BSTriShape* spSunQuery;                     // 0x28
    char pad30[0x4c - 0x30];
    bool bDoOcclusionTests;                     // 0x4c
    char pad4d[0x50 - 0x4d];
    NiPointer_BSShaderAccumulator spSunAccumulator;   // 0x50
};

// src: PC_PDB_2019 0x14065b8d0
void Sun::CalculateSunGlare(unsigned int aiTestNumber, BSShaderAccumulator* apAccumulator, NiCamera* apCamera)
{
    ScopedMemoryContext_14065b8d0 context(0x5a);
    if (spSunQuery && bDoOcclusionTests && apAccumulator)
    {
        spSunAccumulator = apAccumulator;
        BSTriShape* query = spSunQuery;
        query->SetFlag(false);
        apAccumulator->DoSunOcclusionQueury(query, aiTestNumber, apCamera);
        query->SetFlag(true);
    }
}
}   // namespace f4m_14065b8d0
