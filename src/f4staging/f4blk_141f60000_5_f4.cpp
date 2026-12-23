// src/f4staging/f4blk_141f60000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f65340
namespace f4m_141f65340 {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};
struct RefPtr { Ref* ptr;RefPtr(Ref* p=0):ptr(p){if(ptr)ptr->Add();}RefPtr(const RefPtr& p){if(p.ptr)p.ptr->Add();ptr=p.ptr;}~RefPtr(){if(ptr)ptr->Drop();} };
struct Lifo {unsigned long long unk00,unk08;int slabSize;unsigned unk14;char* current;char* end;char* firstNonLifoEnd;
 void* FUN_141506f20(int);void FUN_141507190(void*,int);
 void* alloc(int size){size=(size+127)&~127;char* result=current;char* next=result+size;if(size>slabSize||next>end)return FUN_141506f20(size);current=next;return result;}
 void free(void* data,int size){size=(size+127)&~127;int aligned=(size+15)&~15;if(size<=slabSize&&(char*)data+aligned==current&&firstNonLifoEnd!=data)current=(char*)data;else FUN_141507190(data,aligned);}
};
extern unsigned DAT_145b02960;extern void* (__stdcall* DAT_142c175d0)(unsigned);

struct Transform {__m128 translation,rotation,scale;};
struct Skeleton:Ref {unsigned long long unk10,unk18,unk20,unk28;int boneCount;unsigned unk34;unsigned long long unk38,unk40,unk48,unk50,unk58;int floatCount;};
struct Setup{unsigned long long unk00,unk08,unk10,unk18;RefPtr skeleton;RefPtr GetSkeleton(){return skeleton;}};
struct Character{unsigned long long unk00;unsigned long long unk08;unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70; Setup* setup;};struct hkbContext{Character* character;};
struct Tracks{unsigned unk00;int type;unsigned long long unk08,unk10,unk18,unk20,unk28;short unk30,count,offset,unk36;unsigned unk38;unsigned char flags;unsigned char unk3d,unk3e,unk3f;unsigned long long unk40,unk48;unsigned unk50;short modelOffset,unk56;float weight;
 int size()const{return type>2&&!(flags&0x10)?count:0;}
 bool valid()const{return type>2&&!(flags&0x10);}
 Transform* local(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+offset);}
 Transform* model(){return reinterpret_cast<Transform*>(reinterpret_cast<char*>(this)+modelOffset);}
};
struct hkbGeneratorOutput{Tracks* tracks;void FUN_1418a6420(Skeleton*,float*,Transform*,int);};
template<class T>struct Array{T* data;int size,capacity;};
struct Pose {Skeleton* skeleton;Array<Transform> local,model;Array<unsigned> flags;bool localValid,modelValid;unsigned short unk3a;unsigned unk3c;Array<float> floats;Array<Transform>& FUN_1418bd7b0();Transform* FUN_1418bdd50(int);void FUN_141729680();};
// src: PC_PDB_2019 0x141f65340
struct BSDirectAtCapturePoseModifier {unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50;int m_capturePoseEventId;bool m_capturePoseOnActivate,m_capturePose;void modify(const hkbContext&,hkbGeneratorOutput&);};
__declspec(nothrow) void BSDirectAtCapturePoseModifier::modify(const hkbContext& context,hkbGeneratorOutput& inOut){
 if(!m_capturePose)return;Skeleton* skeleton=(Skeleton*)(context.character&&context.character->setup?context.character->setup->GetSkeleton():RefPtr()).ptr;
 if(skeleton&&inOut.tracks->valid()){
 // Q14: byte offset of the model pose declared with the buffer locals.
 long long boneBytes=0;int bytes=(((skeleton->boneCount+3)&~3)*25+((skeleton->floatCount+3)&~3))*4;bytes=(bytes+15)&~15;Lifo* alloc=(Lifo*)DAT_142c175d0(DAT_145b02960);bytes=(bytes+127)&~127;char* buffer=alloc->current;char* next=buffer+bytes;if(bytes>alloc->slabSize||next>alloc->end)buffer=(char*)alloc->FUN_141506f20(bytes);else alloc->current=next;
 int bones=skeleton->boneCount;Pose pose;pose.skeleton=skeleton;pose.local.data=(Transform*)buffer;pose.local.size=bones;pose.local.capacity=bones|0x80000000;boneBytes=bones*(long long)sizeof(Transform);pose.model.data=(Transform*)(buffer+boneBytes);pose.model.size=bones;pose.model.capacity=bones|0x80000000;pose.flags.data=(unsigned*)((char*)pose.model.data+boneBytes);pose.flags.size=bones;pose.flags.capacity=bones|0x80000000;pose.localValid=false;pose.modelValid=false;pose.floats.data=(float*)(pose.flags.data+bones);pose.floats.size=skeleton->floatCount;pose.floats.capacity=((pose.floats.size+3)&~3)|0x80000000;
 Transform* local=pose.FUN_1418bd7b0().data;Tracks* tracks=inOut.tracks;Transform* trackLocal=tracks->local();int extra=tracks->valid()?tracks->count+1:0;float* weights=(float*)(trackLocal+tracks->count)+((extra+3)&~3);inOut.FUN_1418a6420(skeleton,weights,local,bones);
 Tracks* captured=inOut.tracks;Transform* dest=captured->model();for(int i=0;i<inOut.tracks->size();++i){Transform* transform=!(pose.flags.data[i]&2)?pose.model.data+i:pose.FUN_1418bdd50(i);dest[i].translation=transform->translation;dest[i].rotation=transform->rotation;dest[i].scale=transform->scale;}captured->weight=1.0f;pose.FUN_141729680();
 alloc=(Lifo*)DAT_142c175d0(DAT_145b02960);int aligned=(bytes+15)&~15;if(bytes<=alloc->slabSize&&buffer+aligned==alloc->current&&alloc->firstNonLifoEnd!=buffer)alloc->current=buffer;else alloc->FUN_141507190(buffer,aligned);
 }m_capturePose=false;
}
}   // namespace f4m_141f65340
