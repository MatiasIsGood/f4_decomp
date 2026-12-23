// src/f4staging/f4blk_141bd0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bdc900
namespace f4m_141bdc900 {
// Reference: FNV nicollisiontraversals.cpp; target dispatch and point-picking fallback.
struct Vector {float x,y,z;Vector(){}Vector(const Vector& a):x(a.x),y(a.y),z(a.z){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector operator-(const Vector& b)const{return Vector(x-b.x,y-b.y,z-b.z);}Vector operator+(const Vector& b)const{return Vector(x+b.x,y+b.y,z+b.z);}Vector operator*(float s)const{Vector value(*this);value.x*=s;value.y*=s;value.z*=s;return value;}float Dot(const Vector& b)const{return x*b.x+y*b.y+z*b.z;}Vector& operator=(const Vector& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Type {const char* name;const Type* base;};extern const Type DAT_145c0a180;extern bool DAT_145c0a700;
struct Node {virtual void slot0();virtual void slot1();virtual const Type* GetType()const;virtual void slot3();virtual Node* GetReference();virtual void slot5();virtual void slot6();virtual void* GetFallback();virtual void* GetShape();
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int field78;
unsigned int field7c;
unsigned int field80;
unsigned int field84;
unsigned int field88;
unsigned int field8c;
unsigned int field90;
unsigned int field94;
unsigned int field98;
unsigned int field9c;
Vector position;
unsigned int fieldac;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned __int64 flags;bool IsKindOf(const Type* want)const{for(const Type* t=GetType();t;t=t->base){if(t==want)return true;}return false;}};
struct Entry {void* field0;Vector position,normal;float distance;};
struct List {Entry* FUN_141bdf340(Node*);};
struct Context {void* field0;unsigned int mode,fieldc;bool field10,ignoreHidden;unsigned short field12;unsigned int field14;void* field18;List list;};
bool FUN_141be1f50(Node*,const Vector*,const Vector*);
bool FUN_141bddb20(const Vector*,const Vector*,Context*,Node*);
bool FUN_141bddd10(const Vector*,const Vector*,Context*,Node*);
bool FUN_141bdc900(const Vector* origin,const Vector* direction,Context* context,Node* node){
 if(!node)return false;
 if(context->ignoreHidden&&(node->flags&1))return false;
 Node* ref=node->GetReference();if(ref&&(unsigned char)(ref->flags>>44)&1)return false;
 if(!FUN_141be1f50(node,origin,direction)&&(!ref||(!((unsigned char)(ref->flags>>13)&1)&&!ref->GetFallback())))return false;
 if(ref)return FUN_141bddb20(origin,direction,context,node);
 if(node->GetShape())return FUN_141bddd10(origin,direction,context,node);
 if(DAT_145c0a700){if(node->IsKindOf(&DAT_145c0a180)){Vector delta=node->position-*origin;if(direction->Dot(delta)<0.0f)return false;
 Entry* entry=context->list.FUN_141bdf340(node);float length=(float)sqrt(delta.Dot(delta));entry->distance=length;
 if(context->mode==1)entry->position=*origin+*direction*length;
 }}
 return false;
}
}   // namespace f4m_141bdc900
