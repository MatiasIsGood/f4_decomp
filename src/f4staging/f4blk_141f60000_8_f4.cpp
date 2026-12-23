// src/f4staging/f4blk_141f60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f68130
namespace f4m_141f68130 {
class hkbNodeInfo;
class hkbNode {
public:
    virtual ~hkbNode();
    unsigned char bindableState[40];
    uint64_t m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
protected: hkbNode(const hkbNode&);
};
class hkbModifier : public hkbNode {
public:
    hkbModifier(const hkbModifier& m):hkbNode(m),m_enable(m.m_enable){}
    virtual ~hkbModifier();
    hkBool m_enable;
};
class __declspec(novtable) hkbStateListener : public hkReferencedObject {};
class hkbGenerator;
class BSIStateManagerModifier : public hkbModifier {
public:
    struct BSiStateData { hkbGenerator* m_pStateMachine;int m_StateID,m_iStateToSetAs; };
    class BSIStateManagerStateListener : public hkbStateListener {
    public:
        BSIStateManagerStateListener():m_pStateManager(0){}
        virtual ~BSIStateManagerStateListener();
        BSIStateManagerModifier* m_pStateManager;
    };
    virtual ~BSIStateManagerModifier();
    int m_iStateVar;
    hkArray<BSiStateData,hkContainerHeapAllocator> m_stateData;
    BSIStateManagerStateListener m_myStateListener;
protected:
    BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy);
};
// src: PC_PDB_2019 0x141f68130
BSIStateManagerModifier::BSIStateManagerModifier(const BSIStateManagerModifier& arToCopy):hkbModifier(arToCopy),m_iStateVar(arToCopy.m_iStateVar),m_stateData() {
    m_myStateListener.m_pStateManager=this;
    m_stateData=arToCopy.m_stateData;
    m_userData|=3;
}

}   // namespace f4m_141f68130

// @f4 0x141f68ec0
namespace f4m_141f68ec0 {
// src: PC_PDB_2019 0x141f68ec0
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T* value;hkRefPtr(){}hkRefPtr(const hkRefPtr&other):value(0){T*next=other.value;if(next)next->AddReference();if(value)value->RemoveReference();value=next;}hkRefPtr&operator=(const hkRefPtr&other){T*next=other.value;if(next)next->AddReference();if(value)value->RemoveReference();value=next;return*this;}};
class hkbNode{public:virtual ~hkbNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;protected:hkbNode(const hkbNode&);};
class hkbModifier:public hkbNode{public:bool enable;hkbModifier(const hkbModifier&other):hkbNode(other),enable(other.enable){}virtual ~hkbModifier();};
class hkbEventProperty{public:int id;hkRefPtr<hkReferencedObject>payload;};template<class T>class hkArray{public:T*data;int count;unsigned capacity;void Init(){data=0;count=0;capacity=0x80000000;}};class BSLimbCycleModifier:public hkbModifier{public:hkRefPtr<hkReferencedObject>m_limbBoneIndexA;hkbEventProperty m_EventCycleLeft,m_EventCycleRight,m_EventCycleReset;hkArray<hkArray<short> >m_boneChainIndexA;short m_iFrontIndex;virtual ~BSLimbCycleModifier();BSLimbCycleModifier(const BSLimbCycleModifier&);};
BSLimbCycleModifier::BSLimbCycleModifier(const BSLimbCycleModifier&arCopy):hkbModifier(arCopy){if(arCopy.m_limbBoneIndexA.value)arCopy.m_limbBoneIndexA.value->AddReference();m_limbBoneIndexA.value=arCopy.m_limbBoneIndexA.value;
m_EventCycleLeft.id=arCopy.m_EventCycleLeft.id;m_EventCycleLeft.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleLeft.payload.value;if(next)next->AddReference();if(m_EventCycleLeft.payload.value)m_EventCycleLeft.payload.value->RemoveReference();m_EventCycleLeft.payload.value=next;}
m_EventCycleRight.id=arCopy.m_EventCycleRight.id;m_EventCycleRight.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleRight.payload.value;if(next)next->AddReference();if(m_EventCycleRight.payload.value)m_EventCycleRight.payload.value->RemoveReference();m_EventCycleRight.payload.value=next;}
m_EventCycleReset.id=arCopy.m_EventCycleReset.id;m_EventCycleReset.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleReset.payload.value;if(next)next->AddReference();if(m_EventCycleReset.payload.value)m_EventCycleReset.payload.value->RemoveReference();m_EventCycleReset.payload.value=next;}
m_boneChainIndexA.Init();m_iFrontIndex=arCopy.m_iFrontIndex;}
}   // namespace f4m_141f68ec0
