// src/f4staging/f4blk_141730000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14173a860
namespace f4m_14173a860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern unsigned DAT_145b02960;
extern void* DAT_142dc2f38[];extern void* DAT_142c4a7c0[];
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;
struct Array{void* data;int count,capacity;void Clear(int stride){count=0;if(capacity>=0)DAT_14382a4d0.Free(data,(capacity&0x3fffffff)*stride);data=0;capacity=0x80000000u;}};
struct Ref {virtual void Delete(unsigned);virtual void v1();virtual void v2();virtual void Release();union{long refs;struct{unsigned short count,flags;};};void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}};
inline void Reset(Ref*& p){if(p)p->Drop();p=0;}
struct Pool {virtual void v0();virtual void v1();virtual void Free(void*,unsigned);};struct TLS {void* fields[11];Pool* pool;};
inline void PoolFree(void* p,unsigned bytes){((TLS*)TlsGetValue(DAT_145b02960))->pool->Free(p,bytes);}
extern Heap DAT_14382a4c8;
struct TypedRef:Ref {char fields10[0x32];unsigned char kind;};
struct Entry{void* unknown;TypedRef* target;};struct Entries{Entry** data;int count,capacity;};
struct MapPair{long long key;Ref* value;};
struct Map{MapPair* data;int count,last;int Next(int i){for(;i<=last;++i){if(data[i].key!=-1)break;}return i;}void FUN_1416dc710(Heap*);void FUN_1416dc570();void Destroy(){FUN_1416dc710(&DAT_14382a4d0);FUN_1416dc570();PoolFree(this,16);}};
struct Object;
struct LocalPair{Ref* object;void* value;};
struct LocalArray{LocalPair* data;int count,capacity;LocalArray():data(0),count(0),capacity(0x80000000u){}void Clear(){count=0;if(capacity>=0)DAT_14382a4c8.Free(data,(capacity&0x3fffffff)*16);}};
struct Owner{void FUN_1418821c0(Object*,unsigned,LocalArray*);};
void FUN_1418e1750(void*,Owner*);
struct Object{
void** vtable;
char pad8[136];
Array a90;
Map* pa0;
Array aa8;
void* pb8;
Ref* pc0;
Ref* pc8;
Ref* pd0;
Owner* pd8;
Entries* pe0;
Ref* pe8;
Ref* pf0;
Ref* pf8;
Ref* p100;
Ref* p108;
Ref* p110;
Map* p118;
Map* p120;
Array a128;
char pad138[16];
Array a148;
Array a158;
Array a168;
Array a178;
Array a188;
Array a198;
void FUN_14173cd20(void*);
void FUN_14173cdb0(void*);
void FUN_14173ce40(void*);
void FUN_14173ced0(void*);
void FUN_14173cb70(void*);
void FUN_14173de90(void*);
void FUN_141741bd0();void FUN_14173ffc0();void FUN_1418a4df0();void FUN_14173a860();};
void Object::FUN_14173a860(){
 vtable=DAT_142dc2f38;
 if(pe0&&!p118){__int64 n=pe0->count;for(__int64 i=0;i<n;++i){TypedRef* p=pe0->data[i]->target;if(p->kind==2)p->Drop();}}
 if(pc0){Reset(pc0);if(pd8){LocalArray local;pd8->FUN_1418821c0(this,8,&local);for(__int64 i=0,n=local.count;i<n;++i)local.data[i].object->Delete(0);local.Clear();void* result;FUN_1418e1750(&result,pd8);}}
 if(pb8)PoolFree(pb8,8);
 FUN_14173cd20(0);FUN_14173cdb0(0);FUN_14173ce40(0);FUN_14173ced0(0);FUN_14173cb70(0);FUN_14173de90(0);FUN_141741bd0();
 if(p110)p110->Drop();
 if(!p118&&pa0)pa0->Destroy();pa0=0;
 if(p118)p118->Destroy();
 if(p120){for(__int64 i=p120->Next(0);(int)i<=p120->last;i=p120->Next((int)i+1))p120->data[(int)i].value->Drop();if(p120)p120->Destroy();}
 FUN_14173ffc0();
 a198.Clear(4);a188.Clear(4);a178.Clear(4);a168.Clear(8);a158.Clear(8);a148.Clear(2);a128.Clear(8);
 Reset(p108);Reset(p100);Reset(pf8);Reset(pf0);Reset(pe8);Reset(pd0);Reset(pc8);Reset(pc0);
 aa8.Clear(4);a90.Clear(2);FUN_1418a4df0();
}
}   // namespace f4m_14173a860
