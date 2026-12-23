// src/f4staging/f4blk_141c60000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x141c6a660
namespace f4m_141c6a660 {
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
    kPSysModifier = 0x3e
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

class NiCloningProcess;
class NiAVObject;

class NiPSysModifier : public NiObject
{
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiPSysModifier();

private:
    char modifierState[32];
};

extern const float DAT_1438487a0;
extern const float DAT_1438487a4;
extern const float DAT_1438487a8;

struct NiPoint3
{
    NiPoint3() : x(DAT_1438487a0), y(DAT_1438487a4), z(DAT_1438487a8) {}
    float x, y, z;
};

class NiPSysBombModifier : public NiPSysModifier
{
public:
    NiPSysBombModifier()
        : m_pkBombObj(nullptr),
          m_kBombAxis(),
          m_fDecay(0.0f),
          m_fDeltaV(0.0f),
          m_eDecayType(0),
          m_eSymmType(0)
    {
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiPSysBombModifier* clone, NiCloningProcess& kCloning)
    {
        NiPSysModifier::CopyMembers(clone, kCloning);
        clone->m_kBombAxis = m_kBombAxis;
        clone->m_fDecay = m_fDecay;
        clone->m_fDeltaV = m_fDeltaV;
        clone->m_eDecayType = m_eDecayType;
        clone->m_eSymmType = m_eSymmType;
    }

private:
    NiAVObject* m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    int m_eDecayType;
    int m_eSymmType;
};

// src: PC_PDB_2019 0x141c6a660
NiObject* NiPSysBombModifier::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kPSysModifier);
    NiPSysBombModifier* clone = new NiPSysBombModifier;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace f4m_141c6a660

// @f4 0x141c6aa80
namespace f4m_141c6aa80 {
// The calling thread's current allocation context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

// Switches the thread's allocation context for as long as it lives.
struct AllocationContextScope {
    AllocationContextScope(uint32_t auiContext) : m_uiSaved(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~AllocationContextScope() { DAT_146a8c9c0 = m_uiSaved; }

    uint32_t m_uiSaved;
};

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& kOther) : x(kOther.x), y(kOther.y), z(kOther.z) {}

    float x;
    float y;
    float z;
};

// The unit vector along x.
extern const NiPoint3 DAT_1438487a0;

class NiAVObject;

// The base of the engine's scene objects.
class __declspec(novtable) NiObject {
public:
    virtual ~NiObject();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    unsigned m_uiRefCount;
};

// The base of the particle modifiers.
class __declspec(novtable) NiPSysModifier : public NiObject {
protected:
    NiPSysModifier();

public:
    virtual ~NiPSysModifier();

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// Pushes particles away from an object.
class NiPSysBombModifier : public NiPSysModifier {
public:
    enum DecayType {
        NONE,
        LINEAR,
        EXPONENTIAL
    };
    enum SymmType {
        SPHERICAL,
        CYLINDRICAL,
        PLANAR
    };

    NiPSysBombModifier()
        : m_pkBombObj(0), m_kBombAxis(DAT_1438487a0), m_fDecay(0.0f), m_fDeltaV(0.0f), m_eDecayType(NONE), m_eSymmType(SPHERICAL)
    {
    }
    virtual ~NiPSysBombModifier();

    static NiObject* CreateObject();

    NiAVObject* m_pkBombObj;
    NiPoint3 m_kBombAxis;
    float m_fDecay;
    float m_fDeltaV;
    DecayType m_eDecayType;
    SymmType m_eSymmType;
};

// src: PC_PDB_2019 0x141c6aa80
NiObject* NiPSysBombModifier::CreateObject()
{
    AllocationContextScope kScope(0x3E);
    return new NiPSysBombModifier;
}
}   // namespace f4m_141c6aa80
