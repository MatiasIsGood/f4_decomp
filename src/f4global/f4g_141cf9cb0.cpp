#include "f4_common.h"
#include <intrin.h>
// src: PC_PDB_2019 0x141cf9cb0
extern __declspec(thread) int DAT_146a8c9c0;
struct MemoryCategory{int old;MemoryCategory():old(DAT_146a8c9c0){DAT_146a8c9c0=0x3b;}~MemoryCategory(){DAT_146a8c9c0=old;}};
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void*FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
inline void*operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,16,true);}
class NiCloningProcess;
class NiObject{public:virtual void slot0();unsigned references;unsigned unk0c;void FUN_141b984c0(NiObject*,NiCloningProcess&);};
class BSMasterParticleSystem:public NiObject{public:
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    unsigned short usActiveEmitterObjCount,usMaxEmitterObj,usMaxParticlesPerFrame;bool bDestroyWhenNotInUse;
    BSMasterParticleSystem();virtual NiObject*CreateClone(NiCloningProcess&);
};
NiObject*BSMasterParticleSystem::CreateClone(NiCloningProcess&kCloning){MemoryCategory category;BSMasterParticleSystem*result=new BSMasterParticleSystem;FUN_141b984c0(result,kCloning);result->usMaxEmitterObj=usMaxEmitterObj;return result;}
