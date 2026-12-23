// src/f4staging/f4blk_1428c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x1428c6b10
namespace f4m_1428c6b10 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kSubTex = 0x3b
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

struct NiColorA
{
    float r, g, b, a;

    NiColorA() : r(0), g(0), b(0), a(0) {}
};

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysSimpleColorModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysSimpleColorModifier()
        : kColor1(), kColor2(), kColor3(),
          fFadeInPct(0), fFadeOutPct(0), fColor1EndPct(0),
          fColor2StartPct(0), fColor2EndPct(0), fColor3StartPct(0),
          bSetupSystem(false) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSPSysSimpleColorModifier* clone, NiCloningProcess& kCloning);

private:
    NiColorA kColor1;
    NiColorA kColor2;
    NiColorA kColor3;
    float fFadeInPct;
    float fFadeOutPct;
    float fColor1EndPct;
    float fColor2StartPct;
    float fColor2EndPct;
    float fColor3StartPct;
    bool bSetupSystem;
    unsigned char m_padding[7];
};

// src: PC_PDB_2019 0x1428c6b10
NiObject* BSPSysSimpleColorModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kSubTex);
    BSPSysSimpleColorModifier* clone = new BSPSysSimpleColorModifier;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_1428c6b10
