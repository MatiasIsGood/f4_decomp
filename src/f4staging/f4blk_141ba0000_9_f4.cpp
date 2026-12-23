// src/f4staging/f4blk_141ba0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141ba9df0
namespace f4m_141ba9df0 {
// src: checked FO4 clone template; target RTTI identifies NiStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141b965e0{virtual ~Ctor_FUN_141b965e0();void* field8;void* field10;Ctor_FUN_141b965e0();void FUN_141b963c0(Ctor_FUN_141b965e0*,Clone*);};struct Ctor_FUN_141b41ca0{const char* value;Ctor_FUN_141b41ca0();void FUN_141b41ed0(const Ctor_FUN_141b41ca0*);};struct NiStringExtraData:Ctor_FUN_141b965e0{Ctor_FUN_141b41ca0 value;NiStringExtraData(){}virtual ~NiStringExtraData();NiStringExtraData* FUN_141ba9df0(Clone&);};
NiStringExtraData* NiStringExtraData::FUN_141ba9df0(Clone& clone){Tag tag(0x3c);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiStringExtraData),0,false);NiStringExtraData* result=memory?new(memory)NiStringExtraData:0;FUN_141b963c0(result,&clone);result->value.FUN_141b41ed0(&value);return result;}
}   // namespace f4m_141ba9df0
