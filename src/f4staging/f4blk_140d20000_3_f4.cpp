// src/f4staging/f4blk_140d20000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x140d23cd0
namespace f4m_140d23cd0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
// src: PC_PDB_2019 0x140d23cd0
class Actor;class MagicItem;class EffectItem;class ActorValueInfo;struct ActorInventoryEvent;class ActiveEffect{public:virtual ~ActiveEffect();void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;};class DualValueModifierEffect:public ActiveEffect{public:void*f98;void*fA0;void*fA8;void*fB0;DualValueModifierEffect(Actor*,MagicItem*,EffectItem*);};template<class T>class BSTEventSink{public:virtual ~BSTEventSink(){}virtual void ProcessEvent(const T*);};class EnhanceWeaponEffect:public DualValueModifierEffect,public BSTEventSink<ActorInventoryEvent>{public:const ActorValueInfo*pSecondaryActorValue;EnhanceWeaponEffect(Actor*c,MagicItem*s,EffectItem*e):DualValueModifierEffect(c,s,e),pSecondaryActorValue(0){}virtual ~EnhanceWeaponEffect();static ActiveEffect*Instantiate(Actor*,MagicItem*,EffectItem*);};
ActiveEffect* EnhanceWeaponEffect::Instantiate(Actor*apCaster,MagicItem*apSpell,EffectItem*apEffect){Tag tag(0x5c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void*memory=DAT_1438cc980.FUN_141b0efd0(sizeof(EnhanceWeaponEffect),0,false);return memory?new(memory)EnhanceWeaponEffect(apCaster,apSpell,apEffect):0;}
}   // namespace f4m_140d23cd0
