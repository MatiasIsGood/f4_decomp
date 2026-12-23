// src/f4staging/f4blk_141bc0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141bc43c0
namespace f4m_141bc43c0 {
// src: checked FO4 clone template; target RTTI identifies NiIntegersExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void FUN_141b963c0(Ctor_FUN_141b965e0*,Clone*);};struct NiIntegersExtraData:Ctor_FUN_141b965e0{unsigned count;int* data;NiIntegersExtraData(){data=0;count=0;}virtual ~NiIntegersExtraData();void FUN_141bc44a0(NiIntegersExtraData*,Clone*);NiIntegersExtraData* FUN_141bc43c0(Clone&);};
NiIntegersExtraData* NiIntegersExtraData::FUN_141bc43c0(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiIntegersExtraData),0,false);NiIntegersExtraData* result=memory?new(memory)NiIntegersExtraData:0;FUN_141bc44a0(result,&clone);return result;}
}   // namespace f4m_141bc43c0

// @f4 0x141bc4f90
namespace f4m_141bc4f90 {
// src: checked FO4 clone template; target RTTI identifies BSSegmentedTriShape. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct __declspec(align(16)) Ctor_FUN_141bca4a0{virtual ~Ctor_FUN_141bca4a0();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;Ctor_FUN_141bca4a0();void FUN_141bc9d70(Ctor_FUN_141bca4a0*,Clone*);};struct Ctor_FUN_141b9c4b0{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;Ctor_FUN_141b9c4b0();void FUN_141b9bcb0(Ctor_FUN_141b9c4b0*,Clone*);};struct BSSegmentedTriShape:Ctor_FUN_141bca4a0{Ctor_FUN_141b9c4b0 member;BSSegmentedTriShape(){}virtual ~BSSegmentedTriShape();BSSegmentedTriShape* FUN_141bc4f90(Clone&);};
BSSegmentedTriShape* BSSegmentedTriShape::FUN_141bc4f90(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(BSSegmentedTriShape),16,true);BSSegmentedTriShape* result=memory?new(memory)BSSegmentedTriShape:0;FUN_141bc9d70(result,&clone);result->member.FUN_141b9bcb0(&result->member,&clone);return result;}
}   // namespace f4m_141bc4f90
