// src/f4staging/f4blk_141c70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c7eab0
namespace f4m_141c7eab0 {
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
    kParticle = 0x3e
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
class NiAVObject;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    unsigned char m_padding[0x30 - 0x10];
};

class BSPSysRecycleBoundModifier : public NiPSysModifier
{
public:
    __declspec(nothrow) BSPSysRecycleBoundModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiPoint3 BoundOffset;
    NiPoint3 BoundExtents;
    NiAVObject* spBound;
};

// src: PC_PDB_2019 0x141c7eab0
NiObject* BSPSysRecycleBoundModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSPSysRecycleBoundModifier* clone = new BSPSysRecycleBoundModifier;
    NiPSysModifier::CopyMembers(clone, kCloning);
    clone->BoundOffset.x = BoundOffset.x;
    clone->BoundOffset.y = BoundOffset.y;
    clone->BoundOffset.z = BoundOffset.z;
    clone->BoundExtents.x = BoundExtents.x;
    clone->BoundExtents.y = BoundExtents.y;
    clone->BoundExtents.z = BoundExtents.z;
    return clone;
}
}   // namespace f4m_141c7eab0
