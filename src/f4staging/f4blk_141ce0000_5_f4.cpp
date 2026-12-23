// src/f4staging/f4blk_141ce0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141ce50f0
namespace f4m_141ce50f0 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;

extern void* DAT_142e32e58[];
struct Base_FUN_141c5e270{void** vtable;char rest[0x78];Base_FUN_141c5e270();};
struct Object_FUN_141ce50f0:Base_FUN_141c5e270 {void* pointer;unsigned short flags;Object_FUN_141ce50f0(){vtable=DAT_142e32e58;pointer=0;flags=0;}static void* operator new(size_t size){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(size,0,false);}void FUN_141c5d050(Object_FUN_141ce50f0*,void*);Object_FUN_141ce50f0* FUN_141ce50f0(void*);};
Object_FUN_141ce50f0* Object_FUN_141ce50f0::FUN_141ce50f0(void* args){Context context(0x3b);Object_FUN_141ce50f0* result=new Object_FUN_141ce50f0;FUN_141c5d050(result,args);result->flags=flags;return result;}
}   // namespace f4m_141ce50f0

// @f4 0x141ce53a0
namespace f4m_141ce53a0 {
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
class NiPSysEmitterCtlr : public NiObject {
protected:
    // NiPSysEmitterCtlr::NiPSysEmitterCtlr  // src: PC_PDB_2019 0x141c5e270
    NiPSysEmitterCtlr();
    uint8_t pad010[0x70];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSPSysMultiTargetEmitterCtlr : public NiPSysEmitterCtlr {
public:
    BSPSysMultiTargetEmitterCtlr() : field080(0), field088(0) {}
    static NiObject* CreateObject();

    void* field080;  // src: reasoned (+0x80)
    uint16_t field088;  // src: reasoned (+0x88)
    uint8_t unk08a;  // src: reasoned (not set by the constructor)
    uint8_t unk08b;  // src: reasoned (not set by the constructor)
    uint32_t unk08c;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141ce53a0
NiObject* BSPSysMultiTargetEmitterCtlr::CreateObject()
{
    MemoryContextScope context(0x3B);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSPSysMultiTargetEmitterCtlr), 0, false);
    if (memory) {
        return new (memory) BSPSysMultiTargetEmitterCtlr;
    }
    return 0;
}
}   // namespace f4m_141ce53a0

// @f4 0x141ce5840
namespace f4m_141ce5840 {
extern unsigned short DAT_14384eea4;extern void* DAT_142c496c8[];
class BSScrapArrayAllocator{public:void* arena;float* data;unsigned capacity;BSScrapArrayAllocator():arena(0),data(0),capacity(0){}void FUN_141b114b0();};
void FUN_141b10d00(BSTArrayBase*);void FUN_141b10fc0(BSTArrayBase*);void FUN_141b10d50(BSTArrayBase*,BSTArrayBase::IAllocatorFunctor&,unsigned,unsigned);
struct ArrayCount:BSTArrayBase{ArrayCount(){FUN_141b10d00(this);}~ArrayCount(){FUN_141b10fc0(this);}void Clear(){size=0;}};
struct Times:BSScrapArrayAllocator,ArrayCount{Times(){}~Times(){if(data){FUN_141b114b0();Clear();}}void Reserve(unsigned n){BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);FUN_141b10d50(this,f,n,4);}void Add(float v){BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);unsigned i=AddUninitialized(f,capacity,4);*reinterpret_cast<void***>(&f)=DAT_142c496c8;new(data+i) float(v);}};
struct System {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void SetCurrent(void*);void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;unsigned f68;float time;void* current;};struct Emitter{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;unsigned short count;unsigned short GetCount()const{return count;}void FUN_141cfa5a0(System*,float,unsigned,float*,unsigned);};struct Controller{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;System* system;void* p60;void* p68;void* p70;void* p78;Emitter* emitter;unsigned short maxCount;void FUN_141ce5840(float,float,float,float,float,float);};
void Controller::FUN_141ce5840(float now,float start,float end,float emitStart,float emitEnd,float rate){
 if(!emitter||!(rate>0)||emitStart>=emitEnd||!(start>emitStart)||end>=emitEnd)return;{float duration=start;if(start>emitEnd)duration=emitEnd;duration-=emitStart;float elapsed=0;if(end>=emitStart)elapsed=end-emitStart;
 if(emitter->GetCount()){unsigned previous=(unsigned)(rate*elapsed);unsigned added=(unsigned)(rate*duration)-previous;if(added){unsigned available=emitter->count;unsigned a=maxCount*added,b=available*added;unsigned total=a<b?a:b;unsigned steps=total/available;if(steps>DAT_14384eea4)steps=DAT_14384eea4;if(!steps)steps=1;float interval=1.0f/rate;Times times;times.Reserve(steps);for(unsigned i=0;i<steps;++i){++previous;times.Add(duration-previous*interval);}System* ps=system;void* saved=ps->current;float savedTime=ps->time;emitter->FUN_141cfa5a0(ps,now,steps,times.data,maxCount);ps->SetCurrent(saved);ps->time=savedTime;}}}}
}   // namespace f4m_141ce5840
