// src/f4staging/f4blk_141c30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include <cfloat>
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x141c370d0
namespace f4m_141c370d0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

class MemoryManager
{
protected:
    static void __cdecl UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool aAligned);

    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class NiCloningProcess;
class NiBSplineData;
class NiBSplineBasisData;

class NiObject : public NiRefObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiBSplineFloatInterpolator : public NiObject
{
public:
    NiBSplineFloatInterpolator(NiBSplineData* pkData, unsigned int uiFloatCP, NiBSplineBasisData* pkBasisData);
    void CopyMembers(NiBSplineFloatInterpolator* pkDest, NiCloningProcess& kCloning);

    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    NiBSplineCompFloatInterpolator()
        : NiBSplineFloatInterpolator(0, 0xFFFF, 0)
    {
        for (unsigned int i = 0; i < 2; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiBSplineCompFloatInterpolator* pkDest, NiCloningProcess& kCloning)
    {
        NiBSplineFloatInterpolator::CopyMembers(pkDest, kCloning);
        pkDest->m_afCompScalars[0] = m_afCompScalars[0];
        pkDest->m_afCompScalars[1] = m_afCompScalars[1];
    }

    float m_afCompScalars[2];
};

// src: PC_PDB_2019 0x141c370d0
NiObject* NiBSplineCompFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AllocContext context;
    context.Enter(0x74);
    NiBSplineCompFloatInterpolator* pkClone = new NiBSplineCompFloatInterpolator();
    CopyMembers(pkClone, kCloning);
    context.Leave();
    return pkClone;
}
}   // namespace f4m_141c370d0

// @f4 0x141c37330
namespace f4m_141c37330 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern __declspec(thread) unsigned int DAT_146a8c9c0;
class MemoryManager {
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980,&DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t size,unsigned int alignment,bool aligned);
protected:
    static void UpdateInitState(char*,unsigned int*);
};
class ScopedMemoryContext {
public:
    ScopedMemoryContext(unsigned int value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0=value; }
    ~ScopedMemoryContext() { DAT_146a8c9c0=saved; }
    unsigned int saved;
};
class NiObject { public: virtual ~NiObject(); uint64_t refCount; };
class NiInterpolator : public NiObject { public: float lastTime; };
class NiBSplineData;
class NiBSplineBasisData;
class NiBSplineInterpolator : public NiInterpolator {
public:
    float startTime,endTime;
    NiBSplineData* splineData;
    NiBSplineBasisData* basisData;
};
class NiBSplineFloatInterpolator : public NiBSplineInterpolator {
public:
    NiBSplineFloatInterpolator(NiBSplineData*,unsigned int,NiBSplineBasisData*);
    float floatValue;
    unsigned int floatHandle;
};
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator {
public:
    NiBSplineCompFloatInterpolator() : NiBSplineFloatInterpolator(0,0xffff,0) {
        for (unsigned int i=0; i<2; ++i) m_afCompScalars[i]=FLT_MAX;
    }
    static NiObject* CreateObject();
    float m_afCompScalars[2];
};
// src: PC_PDB_2019 0x141c37330
NiObject* NiBSplineCompFloatInterpolator::CreateObject() {
    ScopedMemoryContext context(0x74);
    void* storage=MemoryManager::GetInstance()->Allocate(sizeof(NiBSplineCompFloatInterpolator),0,false);
    return storage ? new(storage) NiBSplineCompFloatInterpolator : 0;
}
}   // namespace f4m_141c37330

// @f4 0x141c376a0
namespace f4m_141c376a0 {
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
class NiBSplinePoint3Interpolator : public NiObject {
public:
    NiBSplinePoint3Interpolator(NiBSplineData*, unsigned int, NiBSplineBasisData*);
public:
    void CopyMembers(NiBSplinePoint3Interpolator* clone, NiCloningProcess& process);
    unsigned char baseState[64-sizeof(NiObject)];
};
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator {
public:
    NiBSplineCompPoint3Interpolator() : NiBSplinePoint3Interpolator(nullptr, 0xffff, nullptr) { 
        for (int i = 0; i < 2; ++i) {
            m_afCompScalars[i] = FLT_MAX;
        }
     }
    virtual ~NiBSplineCompPoint3Interpolator();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_afCompScalars[2];
};
static_assert(sizeof(NiBSplineCompPoint3Interpolator) == 72, "class layout");
// src: PC_PDB_2019 0x141c376a0
NiObject* NiBSplineCompPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(116);
    NiBSplineCompPoint3Interpolator* clone = new NiBSplineCompPoint3Interpolator;
    CopyMembers(clone,kCloning);
    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    return clone;
}
}   // namespace f4m_141c376a0

// @f4 0x141c37cb0
namespace f4m_141c37cb0 {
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
    kAnimationController = 0x74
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
class NiBSplineData;
class NiBSplineBasisData;

class NiBSplineTransformInterpolator : public NiObject
{
public:
    NiBSplineTransformInterpolator(NiBSplineData* data, unsigned int c1, unsigned int c2,
                                   unsigned int c3, NiBSplineBasisData* basis);
    void CopyMembers(NiBSplineTransformInterpolator* clone, NiCloningProcess& kCloning);

private:
    char basePad[32];
    char m_kTransformValue[32];
    unsigned int m_kTransCPHandle;
    unsigned int m_kRotCPHandle;
    unsigned int m_kScaleCPHandle;
    char trailingPad[4];
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    NiBSplineCompTransformInterpolator()
        : NiBSplineTransformInterpolator(nullptr, 0xffff, 0xffff, 0xffff, nullptr)
    {
        for (int i = 0; i < 6; ++i)
            m_afCompScalars[i] = FLT_MAX;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    float m_afCompScalars[6];
};

// src: PC_PDB_2019 0x141c37cb0
NiObject* NiBSplineCompTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);

    NiBSplineCompTransformInterpolator* clone = new NiBSplineCompTransformInterpolator;
    NiBSplineTransformInterpolator::CopyMembers(clone, kCloning);

    clone->m_afCompScalars[0] = m_afCompScalars[0];
    clone->m_afCompScalars[1] = m_afCompScalars[1];
    clone->m_afCompScalars[2] = m_afCompScalars[2];
    clone->m_afCompScalars[3] = m_afCompScalars[3];
    clone->m_afCompScalars[4] = m_afCompScalars[4];
    clone->m_afCompScalars[5] = m_afCompScalars[5];
    return clone;
}
}   // namespace f4m_141c37cb0

// @f4 0x141c37f50
namespace f4m_141c37f50 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
public:
    void* Allocate(size_t size,unsigned int alignment,bool aligned);
    static MemoryManager& GetInstance(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
protected:static void UpdateInitState(char*,unsigned int*);
};
class ScopedMemoryContext {
    unsigned int saved;
public:
    ScopedMemoryContext(unsigned int context):saved(DAT_146a8c9c0){DAT_146a8c9c0=context;}
    ~ScopedMemoryContext(){DAT_146a8c9c0=saved;}
};
class NiObject:public NiRefObject {
public:
    static void* operator new(size_t size){return MemoryManager::GetInstance().Allocate(size,0,false);}
};
class NiInterpolator:public NiObject {public:float m_fLastTime;};
class NiBSplineData;
class NiBSplineBasisData;
template<class T> class NiPointer {T* ptr;};
class NiBSplineInterpolator:public NiInterpolator {
public:
    float m_fStartTime,m_fEndTime;
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};
struct NiQuaternion {float w,x,y,z;};
struct NiQuatTransform {NiPoint3 m_kTranslate;NiQuaternion m_kRotate;float m_fScale;};
class NiBSplineTransformInterpolator:public NiBSplineInterpolator {
public:
    NiQuatTransform m_kTransformValue;
    unsigned int m_kTransCPHandle,m_kRotCPHandle,m_kScaleCPHandle;
    NiBSplineTransformInterpolator(NiBSplineData*,unsigned int,unsigned int,unsigned int,NiBSplineBasisData*);
};
class NiBSplineCompTransformInterpolator:public NiBSplineTransformInterpolator {
public:
    float m_afCompScalars[6];
    NiBSplineCompTransformInterpolator():NiBSplineTransformInterpolator(0,0xffff,0xffff,0xffff,0){for(int i=0;i<6;++i)m_afCompScalars[i]=FLT_MAX;}
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141c37f50
NiObject* NiBSplineCompTransformInterpolator::CreateObject() {
    ScopedMemoryContext context(0x74);
    return new NiBSplineCompTransformInterpolator();
}
}   // namespace f4m_141c37f50
