// src/f4staging/f4blk_141f70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f741a0
namespace f4m_141f741a0 {
// src: PC_PDB_2019 0x141f741a0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class HavokReference{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
class hkaSkeleton:public HavokReference{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*referencePose;};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value=0):p(value){if(p)p->Add();}hkRefPtr(const hkRefPtr&other){if(other.p)other.p->Add();p=other.p;}~hkRefPtr(){if(p)p->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*f10;void*f18;hkRefPtr<hkaSkeleton>m_skeleton;};class hkbCharacter{public:void*f0;void*f8;void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hkbCharacterSetup*m_setup;};
class hkbContext{public:hkbCharacter*m_character;};class hkbGeneratorOutput;class BSReverseSpineTwistModifier;
void FUN_14200dfa0(BSReverseSpineTwistModifier*,hkbGeneratorOutput*,void*);
class BSReverseSpineTwistModifier{public:virtual void modify(const hkbContext&,hkbGeneratorOutput&);};
void BSReverseSpineTwistModifier::modify(const hkbContext&context,hkbGeneratorOutput&inOut){hkaSkeleton*skeleton=(context.m_character&&context.m_character->m_setup?context.m_character->m_setup->m_skeleton:hkRefPtr<hkaSkeleton>()).p;if(skeleton)FUN_14200dfa0(this,&inOut,skeleton->referencePose);}
}   // namespace f4m_141f741a0
