// src/f4staging/f4blk_141c30000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cfloat>

// @f4 0x141c36310
namespace f4m_141c36310 {
// src: checked FO4 clone template; target RTTI identifies NiBSplineColorInterpolator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c55eb0{virtual ~Ctor_FUN_141c55eb0();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_FUN_141c55eb0(void*,void*);void FUN_141c558f0(Ctor_FUN_141c55eb0*,Clone*);};struct Color{float r,g,b,a;Color(float v):r(v),g(v),b(v),a(v){}Color& operator=(const Color& c){r=c.r;g=c.g;b=c.b;a=c.a;return *this;}};
struct NiBSplineColorInterpolator:Ctor_FUN_141c55eb0{Color color;unsigned handle;NiBSplineColorInterpolator():Ctor_FUN_141c55eb0(0,0),color(0.f),handle(0xffff){}virtual ~NiBSplineColorInterpolator();NiBSplineColorInterpolator* FUN_141c36310(Clone&);};
NiBSplineColorInterpolator* NiBSplineColorInterpolator::FUN_141c36310(Clone& clone){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBSplineColorInterpolator),0,false);NiBSplineColorInterpolator* result=memory?new(memory)NiBSplineColorInterpolator:0;FUN_141c558f0(result,&clone);result->color=color;result->handle=handle;return result;}
}   // namespace f4m_141c36310

// @f4 0x141c365a0
namespace f4m_141c365a0 {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiObject {
public:
    virtual ~NiObject();
    void* pUnknown08;
};

class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineInterpolator : public NiObject {
protected:
    NiBSplineInterpolator(NiBSplineData* apData, NiBSplineBasisData* apBasisData);
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
};

class NiColorA {
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineColorInterpolator() : NiBSplineInterpolator(0, 0), m_kColorACPHandle(0xFFFF) {}
    virtual ~NiBSplineColorInterpolator();
    static NiObject* CreateObject();

    NiColorA m_kColorAValue;
    unsigned int m_kColorACPHandle;
    unsigned int m_kBasisHandle;
};

// src: PC_PDB_2019 0x141c365a0
NiObject* NiBSplineColorInterpolator::CreateObject() {
    ScopedMemoryContext kContext(0x74);
    void* pMem = MemoryManager::GetSingleton().Allocate(sizeof(NiBSplineColorInterpolator), 0, false);
    return pMem ? new (pMem) NiBSplineColorInterpolator : 0;
}
}   // namespace f4m_141c365a0

// @f4 0x141c36ab0
namespace f4m_141c36ab0 {
extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int DAT_146a8c9c0;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = current; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiBSplineData;
class NiBSplineBasisData;
class NiBSplineColorInterpolator : public NiObject {
public:
    NiBSplineColorInterpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplineColorInterpolator* clone, NiCloningProcess& process);
    unsigned char baseState[72-sizeof(NiObject)];
};
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator {
public:
    NiBSplineCompColorInterpolator() : NiBSplineColorInterpolator(nullptr, 0xffff, nullptr) { 
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompColorInterpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompColorInterpolator) == 80, "class layout");
// src: PC_PDB_2019 0x141c36ab0
NiObject* NiBSplineCompColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompColorInterpolator* clone = new NiBSplineCompColorInterpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
}   // namespace f4m_141c36ab0
