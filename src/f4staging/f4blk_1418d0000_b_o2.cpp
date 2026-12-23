// src/f4staging/f4blk_1418d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418db030
namespace f4m_1418db030 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418db030(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418db030

// @f4 0x1418db0a0
namespace f4m_1418db0a0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_1418db0a0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_1418db0a0

// @f4 0x1418db200
namespace f4m_1418db200 {
extern uint8_t DAT_142dd1d00[];
void FUN_14005de80();

uint64_t * FUN_1418db200(uint64_t *argument1)

{
  FUN_14005de80();
  *argument1 = (uint64_t)DAT_142dd1d00;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  *(uint32_t *)(argument1 + 0x11) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x8c) = 0x80000000;
  return argument1;
}
}   // namespace f4m_1418db200

// @f4 0x1418db250
namespace f4m_1418db250 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1414db6a0(ConstructedObject* object);

extern const char DAT_142dd1d00;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1418db250(ConstructedObject* object)
{
    FUN_1414db6a0(object);
    object->vtable = &DAT_142dd1d00;
    return object;
}
}   // namespace f4m_1418db250

// @f4 0x1418db280
namespace f4m_1418db280 {
// src: PC_PDB_2019 0x1418db280
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void DeleteThis();mutable PackedReferenceCount count;void Add()const{if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}};
class hkaSkeleton:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;int countBones;};
class hknpPhysicsSystemData:public hkReferencedObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70; hknpPhysicsSystemData();};
template<class T>class hkRefPtr{public:T*p;hkRefPtr(T*value){if(value)value->Add();p=value;}};
extern unsigned char DAT_14382a4d0;void FUN_1414d7140(unsigned*,void*,void*,int,int);
template<class T>class hkArray{public:T*data;int size,capacity;hkArray():data(0),size(0),capacity((int)0x80000000){}void SetSize(int n){int cap=capacity&0x3fffffff;if(cap<n){unsigned result;FUN_1414d7140(&result,&DAT_14382a4d0,this,n<2*cap?2*cap:n,sizeof(T));}size=n;}};
class hknpRagdollData:public hknpPhysicsSystemData{public:hkRefPtr<const hkaSkeleton>m_skeleton;hkArray<int>m_boneToBodyMap;hknpRagdollData(const hknpPhysicsSystemData*,const hkaSkeleton*);void copyPhysicsSystemData(const hknpPhysicsSystemData*);};
hknpRagdollData::hknpRagdollData(const hknpPhysicsSystemData*system,const hkaSkeleton*skeleton):hknpPhysicsSystemData(),m_skeleton(skeleton),m_boneToBodyMap(){copyPhysicsSystemData(system);m_boneToBodyMap.SetSize(m_skeleton.p->countBones);for(int i=0;i<m_skeleton.p->countBones;++i)m_boneToBodyMap.data[i]=i;}
}   // namespace f4m_1418db280

// @f4 0x1418db390
namespace f4m_1418db390 {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap DAT_14382a4d0;
extern void* DAT_142dd1d00[];
struct Ref{void* vtable;union Count{long raw;struct{unsigned short references,size;} words;}count;void AddReference(){if(count.words.size){long expected,desired;do{expected=count.raw;desired=(expected&~0xffff)|((expected+1)&0xffff);}while(_InterlockedCompareExchange(&count.raw,desired,expected)!=expected);}}};
struct Array{int* data;int count,capacity;void Init(){data=0;count=0;capacity=0x80000000u;}};
struct Object{void* vtable;
void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;Ref* ref;Array array;void FUN_14005de80(void*);void FUN_1418db4d0(void*);Object* FUN_1418db390(void*,Ref*,const Array&);};
Object* Object::FUN_1418db390(void* context,Ref* r,const Array& rhs){FUN_14005de80(context);vtable=DAT_142dd1d00;if(r)r->AddReference();ref=r;array.Init();FUN_1418db4d0(context);
 if((array.capacity&0x3fffffff)<rhs.count){if(array.capacity>=0)DAT_14382a4d0.Free(array.data,(array.capacity&0x3fffffff)*4);int bytes=rhs.count*4;array.data=(int*)DAT_14382a4d0.Allocate(&bytes);array.capacity=bytes/4;}
 int n=rhs.count;array.count=n;int* d=array.data;int* s=rhs.data;for(int i=0;i<n;++i)d[i]=s[i];return this;
}
}   // namespace f4m_1418db390

// @f4 0x1418dbee0
namespace f4m_1418dbee0 {
// src: PC_PDB_2019 (hknpRagdollData), 144 bytes
class hknpRagdollData {
public:
    virtual void checkConsistency() const;
};

// The base ragdoll data has no consistency checks of its own.
// src: PC_PDB_2019 0x1418dbee0
void hknpRagdollData::checkConsistency() const
{
}
}   // namespace f4m_1418dbee0
