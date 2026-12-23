// src/f4staging/f4blk_141c30000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141c322f0
namespace f4m_141c322f0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c322f0
class NiCloningProcess;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void CopyMembers(NiBlendInterpolator*,NiCloningProcess&);protected:NiBlendInterpolator();};class NiPoint3{public:float x,y,z;NiPoint3(const NiPoint3&o):x(o.x),y(o.y),z(o.z){}};extern NiPoint3 DAT_14384aa60;class NiBlendPoint3Interpolator:public NiBlendInterpolator{public:NiPoint3 m_kPoint3Value;bool m_bValidValue;NiBlendPoint3Interpolator():m_kPoint3Value(DAT_14384aa60),m_bValidValue(false){}virtual ~NiBlendPoint3Interpolator();virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiBlendPoint3Interpolator::CreateClone(NiCloningProcess&kCloning){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBlendPoint3Interpolator),0,false);NiBlendPoint3Interpolator*result=memory?new(memory)NiBlendPoint3Interpolator:0;CopyMembers(result,kCloning);result->m_kPoint3Value=m_kPoint3Value;result->m_bValidValue=m_bValidValue;return result;}
}   // namespace f4m_141c322f0

// @f4 0x141c32570
namespace f4m_141c32570 {
class MemoryManager;
class NiBlendPoint3Interpolator;
class NiObject;
class MemoryManager {
    friend class NiBlendPoint3Interpolator;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class NiBlendPoint3Interpolator {
public:
    static NiObject * CreateObject();
};

extern uint8_t DAT_142e1fd88;
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint8_t FUN_141c2aaa0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c32570
NiObject * NiBlendPoint3Interpolator::CreateObject()
{
    uint8_t *self;
    bool v3;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x74);
    if (v3) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x58, 0, false)));
    if (self != (uint8_t *)0x0) {
        FUN_141c2aaa0(self);
        *(uint8_t ***)self = (uint8_t **)(&DAT_142e1fd88);
        *(float *)(self + 0x48) = DAT_14384aa60;
        *(float *)(self + 0x4c) = DAT_14384aa64;
        *(float *)(self + 0x50) = DAT_14384aa68;
        self[0x54] = (uint8_t)0x0;
    }
    return (NiObject *)((uint8_t *)self);
}
}   // namespace f4m_141c32570

// @f4 0x141c32dc0
namespace f4m_141c32dc0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x141c32dc0
class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiBlendInterpolator:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;protected:NiBlendInterpolator();};class NiQuaternion{public:float w,x,y,z;};extern NiQuaternion DAT_145c0aa48;class NiBlendQuaternionInterpolator:public NiBlendInterpolator{public:NiQuaternion m_kQuaternionValue;NiBlendQuaternionInterpolator():m_kQuaternionValue(DAT_145c0aa48){}virtual ~NiBlendQuaternionInterpolator();static NiObject*CreateObject();};
NiObject* NiBlendQuaternionInterpolator::CreateObject(){Tag tag(0x74);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiBlendQuaternionInterpolator),0,false);return memory?new(memory)NiBlendQuaternionInterpolator:0;}
}   // namespace f4m_141c32dc0
