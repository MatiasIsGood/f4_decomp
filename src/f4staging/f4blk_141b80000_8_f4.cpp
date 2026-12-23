// src/f4staging/f4blk_141b80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <new>

// @f4 0x141b887e0
namespace f4m_141b887e0 {
// src: checked FO4 owned-reference replacement reference. Target worker wait/start flow, count50, constructor and virtual slots recovered independently.
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
struct Owner;struct Request;struct Task{virtual void v0();virtual void Complete(unsigned,void*);};extern const char DAT_142e13df0[];
struct Ctor_FUN_141b8b470{virtual void DeleteThis(unsigned);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;long count;unsigned field54;void* field58;HANDLE handle;Task* task;unsigned field70,token;void* field78;void* field80;void* field88;void* field90;Ctor_FUN_141b8b470(Owner*,Request*,unsigned);void FUN_141b15a30(unsigned,const char*);};
struct Owner{void* field0;void* field8;Ctor_FUN_141b8b470* worker;void* field18;void* field20;unsigned field28;unsigned char field2c;bool enabled;bool FUN_141b887e0(Request*,unsigned);};
bool Owner::FUN_141b887e0(Request* request,unsigned mode){if(worker)WaitForSingleObject(worker->handle,INFINITE);if(enabled){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);void* memory=DAT_1438cc980.FUN_141b0efd0(sizeof(Ctor_FUN_141b8b470),0,false);Ctor_FUN_141b8b470* result=memory?new(memory)Ctor_FUN_141b8b470(this,request,mode):0;Ctor_FUN_141b8b470* old=worker;if(result!=old){if(result)_InterlockedIncrement(&result->count);worker=result;if(old&&_InterlockedExchangeAdd(&old->count,-1)-1==0)old->DeleteThis(1);}Ctor_FUN_141b8b470* p=worker;p->FUN_141b15a30(0x4000,DAT_142e13df0);if(p->token!=0xffffffffu)p->task->Complete(p->token,&p->field78);}return enabled;}
}   // namespace f4m_141b887e0
