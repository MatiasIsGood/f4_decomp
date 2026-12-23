// src/f4staging/f4blk_1401b0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1401bbf60
namespace f4m_1401bbf60 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// src: PC_PDB_2019 (NiColorA)
class NiColorA
{
public:
    float r, g, b, a;
};

class BSFadeNode;

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class BGSPrimitiveSphere;

// src: PC_PDB_2019 (BGSPrimitive)
class BGSPrimitive
{
public:
    enum PRIMITIVE_TYPE
    {
        NONE = 0,
        BOX = 1,
        SPHERE = 2
    };

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) throw();

    BGSPrimitive() {}
    virtual ~BGSPrimitive() throw();
    virtual void SetColor(const NiColorA& aColor) throw();

    static BGSPrimitiveSphere* CreateSphere(float afRadius, const NiColorA& aColor) throw();

    PRIMITIVE_TYPE eType;           // 08
    NiPoint3 Radii;                 // 0c
    NiPointer<BSFadeNode> spNode;   // 18
};

// src: PC_PDB_2019 (BGSPrimitiveSphere)
class BGSPrimitiveSphere : public BGSPrimitive
{
public:
    BGSPrimitiveSphere() { eType = SPHERE; }

    void SetRadius(float afRadius)
    {
        eType = SPHERE;
        Radii.x = Radii.y = Radii.z = afRadius;
    }
};

// src: PC_PDB_2019 0x1401bbf60
BGSPrimitiveSphere* BGSPrimitive::CreateSphere(float afRadius, const NiColorA& aColor) throw()
{
    MemoryContextScope scope(0x1d);
    BGSPrimitiveSphere* pSphere = new BGSPrimitiveSphere();
    pSphere->SetRadius(fabsf(afRadius));
    pSphere->SetColor(aColor);
    return pSphere;
}
}   // namespace f4m_1401bbf60
