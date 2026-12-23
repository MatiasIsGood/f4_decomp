// src/f4staging/f4blk_141bc0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x141bcf770
namespace f4m_141bcf770 {
// src: checked FO4 clone template; target RTTI identifies NiAlphaAccumulator. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Clone;struct Ctor_FUN_141bda940{virtual ~Ctor_FUN_141bda940();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;Ctor_FUN_141bda940();void FUN_141bda800(Ctor_FUN_141bda940*,Clone*);};struct NiAlphaAccumulator:Ctor_FUN_141bda940{bool field50,field51,field52;NiAlphaAccumulator():field50(true),field51(false),field52(false){}virtual ~NiAlphaAccumulator();NiAlphaAccumulator* FUN_141bcf770(Clone&);};
NiAlphaAccumulator* NiAlphaAccumulator::FUN_141bcf770(Clone& clone){Tag tag(0x3b);if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(NiAlphaAccumulator),0,false);NiAlphaAccumulator* result=memory?new(memory)NiAlphaAccumulator:0;FUN_141bda800(result,&clone);result->field50=field50;result->field51=field51;return result;}
}   // namespace f4m_141bcf770

// @f4 0x141bcfd80
namespace f4m_141bcfd80 {
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142e19808[];
struct Base_FUN_141b965e0 {void** vtable;char fields[0x10];Base_FUN_141b965e0();};
extern void* FUN_141b3d6c0(size_t);extern int (*DAT_142c18048)(void*,size_t,const void*,size_t);
struct Object:Base_FUN_141b965e0 {void* data;unsigned count;Object(){count=0;vtable=DAT_142e19808;data=0;}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}void FUN_141b963c0(Object*,void*);Object* FUN_141bcfd80(void*);};
Object* Object::FUN_141bcfd80(void* args){Context context(0x3c);Object* result=new Object;FUN_141b963c0(result,args);if(count){result->data=FUN_141b3d6c0(count);DAT_142c18048(result->data,count,data,count);result->count=count;}else{result->count=0;result->data=0;}return result;}
}   // namespace f4m_141bcfd80
