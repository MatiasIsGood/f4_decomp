// src/f4staging/f4blk_141c70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c79410
namespace f4m_141c79410 {
// src: checked FO4 clone template; target RTTI identifies NiPSysSphereEmitter. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141c7f930{virtual ~Ctor_FUN_141c7f930();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_FUN_141c7f930();void FUN_141c7f600(Ctor_FUN_141c7f930*,Clone*);};struct NiPSysSphereEmitter:Ctor_FUN_141c7f930{float radius;NiPSysSphereEmitter():radius(0){}virtual ~NiPSysSphereEmitter();NiPSysSphereEmitter* FUN_141c79410(Clone&);};NiPSysSphereEmitter* NiPSysSphereEmitter::FUN_141c79410(Clone& clone){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiPSysSphereEmitter),0,false);NiPSysSphereEmitter* result=memory?new(memory)NiPSysSphereEmitter:0;FUN_141c7f600(result,&clone);result->radius=radius;return result;}
}   // namespace f4m_141c79410

// @f4 0x141c79630
namespace f4m_141c79630 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysSphereEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysSphereEmitter() : field078(0.0f) {}
    static NiObject* CreateObject();

    float field078;  // src: reasoned (+0x78)
    uint32_t unk07c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c79630
NiObject* NiPSysSphereEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysSphereEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysSphereEmitter;
    }
    return 0;
}
}   // namespace f4m_141c79630

// @f4 0x141c79ad0
namespace f4m_141c79ad0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c79ad0
class NiCloningProcess;class NiPSysSpawnModifier;class NiAVObject;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiPSysCollider:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void CopyMembers(NiPSysCollider*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiTransform{public:float matrix[3][4];NiPoint3 translation;float scale;};class NiPSysSphericalCollider:public NiPSysCollider{public:NiAVObject*m_pkColliderObj;float m_fRadius,m_fScaledRadius,m_fRadiusSq;NiPoint3 m_kPosition;NiTransform m_kLastColliderTransform,m_kLastPSysTransform;NiPSysSphericalCollider(float,bool,bool,NiPSysSpawnModifier*,NiAVObject*,float);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiPSysSphericalCollider::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3e);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiPSysSphericalCollider),0,false);NiPSysSphericalCollider*result=memory?new(memory)NiPSysSphericalCollider(1.f,false,false,0,0,1.f):0;CopyMembers(result,kCloning);result->m_fRadius=m_fRadius;return result;}
}   // namespace f4m_141c79ad0
