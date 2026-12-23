// src/f4staging/f4blk_141ba0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141ba07b0
namespace f4m_141ba07b0 {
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
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCamera = 0x3b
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

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiNode : public NiObject
{
public:
    NiNode(unsigned int);

protected:
    char nodeData[304];
};

class NiCloningProcess;
extern char DAT_143827bd4[];

class BSFlattenedBoneTree : public NiNode
{
public:
    BSFlattenedBoneTree() : NiNode(0)
    {
        iBoneCount = 0;
        iExpandedBoneCount = 0;
        pBoneA = nullptr;
        f348a = 0;
        f348b = 0;
        f356 = 0;
        ((void**)this)[0x168 / 8] = DAT_143827bd4;
        f376 = nullptr;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSFlattenedBoneTree* clone, NiCloningProcess& kCloning);

private:
    int iBoneCount;
    int iExpandedBoneCount;
    void* pBoneA;
    char pad336[12];
    int f348a;
    int f348b;
    int f356;
    void* f360;
    char pad368[8];
    void* f376;
};

// src: PC_PDB_2019 0x141ba07b0
NiObject* BSFlattenedBoneTree::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSFlattenedBoneTree* clone = new BSFlattenedBoneTree;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141ba07b0
