// src/f4staging/f4blk_141af0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141afaf40
namespace f4m_141afaf40 {
// src: checked FO4 clone template; target reference-counted object creation and assignment. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned DAT_146a8c9c0;struct Tag{unsigned old;Tag(unsigned v):old(DAT_146a8c9c0){DAT_146a8c9c0=v;}~Tag(){DAT_146a8c9c0=old;}};extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Ctor_FUN_141af5b10{virtual ~Ctor_FUN_141af5b10();long refs;unsigned fieldC;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;void* f78;void* f80;void* f88;void* f90;void* f98;void* fa0;void* fa8;void* fb0;void* fb8;void* fc0;void* fc8;void* fd0;void* fd8;Ctor_FUN_141af5b10();bool FUN_141af5f40(void*);};
struct Object{void* f0;void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;Ctor_FUN_141af5b10* item;void* f70;void* f78;void* f80;void* f88;void* f90;unsigned flags;void FUN_141aeeaf0(unsigned);void FUN_141afaf40();};
void Object::FUN_141afaf40(){Tag tag(0x2f);flags|=1;if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(Ctor_FUN_141af5b10),0,false);Ctor_FUN_141af5b10* next=memory?new(memory)Ctor_FUN_141af5b10:0;Ctor_FUN_141af5b10*old=item;if(next!=old){if(next)_InterlockedIncrement(&next->refs);item=next;if(old&&_InterlockedDecrement(&old->refs)==0)delete old;}FUN_141aeeaf0(item->FUN_141af5f40(&f48));}
}   // namespace f4m_141afaf40
