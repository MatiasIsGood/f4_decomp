// src/f4staging/f4blk_1427d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427da240
namespace f4m_1427da240 {
extern __declspec(thread) unsigned DAT_146a8c9c0;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(DAT_146a8c9c0){DAT_146a8c9c0=t;}~Tag(){DAT_146a8c9c0=old;}};struct Texture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;Texture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void FUN_1428cd910();~Texture(){FUN_1428cd910();}void FUN_1428cd920(unsigned);};struct Shader{virtual void v0();virtual void Render(void*,void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void FUN_1428cf2d0(unsigned,Texture*,int);};struct Owner{void* field0;void* field8;void* field10;void* field18;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void FUN_1427da240(Shader*,unsigned,unsigned,void*);};void Owner::FUN_1427da240(Shader* shader,unsigned source,unsigned dest,void* args){Tag tag(0x1f);Texture a;Texture b;a.FUN_1428cd920(source);b.FUN_1428cd920(dest);if(shader){shader->FUN_1428cf2d0(0,&b,0);shader->FUN_1428cf2d0(1,&a,0);void** geom;if(force)geom=&forcedGeometry;else if(shader->alternate&&DAT_143850cd7)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->FUN_1428cf2d0(0,0,0);shader->FUN_1428cf2d0(1,0,0);}}
}   // namespace f4m_1427da240

// @f4 0x1427da3b0
namespace f4m_1427da3b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(DAT_146a8c9c0){DAT_146a8c9c0=t;}~Tag(){DAT_146a8c9c0=old;}};struct ImageSpaceTexture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;ImageSpaceTexture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void FUN_1428cd910();~ImageSpaceTexture(){FUN_1428cd910();}void FUN_1428cd920(unsigned);void FUN_1428cd980(void*);};struct ImageSpaceEffect{virtual void v0();virtual void Render(void*,class ImageSpaceEffectParam*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void FUN_1428cf2d0(unsigned,ImageSpaceTexture*,int);};struct ImageSpaceManager{void* field0;void* field8;void* field10;ImageSpaceEffect** effects;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void RenderEffect(ImageSpaceEffect*,int,int,int,ImageSpaceEffectParam*);};// src: PC_PDB_2019 0x1427da3b0
void ImageSpaceManager::RenderEffect(ImageSpaceEffect*shader,int source1,int source2,int dest,ImageSpaceEffectParam*args){Tag tag(0x1f);ImageSpaceTexture a;ImageSpaceTexture b;ImageSpaceTexture c;a.FUN_1428cd920(source1);b.FUN_1428cd920(source2);c.FUN_1428cd920(dest);if(shader){shader->FUN_1428cf2d0(0,&c,0);shader->FUN_1428cf2d0(1,&a,0);shader->FUN_1428cf2d0(2,&b,0);void**geom;if(force)geom=&forcedGeometry;else if(shader->alternate)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->FUN_1428cf2d0(0,0,0);shader->FUN_1428cf2d0(1,0,0);shader->FUN_1428cf2d0(2,0,0);}}
}   // namespace f4m_1427da3b0

// @f4 0x1427da5c0
namespace f4m_1427da5c0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;extern unsigned char DAT_143850cd7;struct Tag{unsigned old;Tag(unsigned t):old(DAT_146a8c9c0){DAT_146a8c9c0=t;}~Tag(){DAT_146a8c9c0=old;}};struct Texture{bool flag;void* data;__int64 field10;int field18;unsigned field1c,field20;bool field24;Texture():flag(false),data(0),field10(-1),field18(-1),field1c(0),field20(0),field24(false){}void FUN_1428cd910();~Texture(){FUN_1428cd910();}void FUN_1428cd920(unsigned);void FUN_1428cd980(void*);};struct Shader{virtual void v0();virtual void Render(void*,void*);void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void FUN_1428cf2d0(unsigned,Texture*,int);};struct Owner{void* field0;void* field8;void* field10;Shader** effects;void* field20;void* geometry;void* field30;void* alternateGeometry;void* forcedGeometry;bool force;void FUN_1427da5c0(unsigned,void*,void*,unsigned,void*);};// src: PC_PDB_2019 0x1427da5c0
void Owner::FUN_1427da5c0(unsigned effect,void* source1,void* source2,unsigned dest,void* args){Tag tag(0x1f);Shader* shader=effects[effect];Texture a;Texture b;Texture c;a.FUN_1428cd980(source1);b.FUN_1428cd980(source2);c.FUN_1428cd920(dest);if(shader){shader->FUN_1428cf2d0(0,&c,0);shader->FUN_1428cf2d0(1,&a,0);shader->FUN_1428cf2d0(2,&b,0);void** geom;if(force)geom=&forcedGeometry;else if(shader->alternate&&DAT_143850cd7)geom=&alternateGeometry;else geom=&geometry;shader->Render(*geom,args);shader->FUN_1428cf2d0(0,0,0);shader->FUN_1428cf2d0(1,0,0);shader->FUN_1428cf2d0(2,0,0);}}
}   // namespace f4m_1427da5c0

// @f4 0x1427da780
namespace f4m_1427da780 {
// src: FNV ImageSpaceTexture two-texture render lifecycle; target wrapper fields, geometry flags, TLS tag and Render ABI independently adapted.
extern __declspec(thread) unsigned DAT_146a8c9c0;extern bool DAT_143850cd7;
struct TagScope{unsigned old;TagScope(unsigned tag):old(DAT_146a8c9c0){DAT_146a8c9c0=tag;}~TagScope(){DAT_146a8c9c0=old;}};
struct Texture{bool active;void* texture;int index,field14,field18;unsigned field1c,field20;bool field24;Texture():active(false),texture(0),index(-1),field14(-1),field18(-1),field1c(0),field20(0),field24(false){}void FUN_1428cd910();~Texture(){FUN_1428cd910();}void FUN_1428cd980(void*);void FUN_1428cd920(unsigned);};
struct Shader{virtual void slot0();virtual void Render(void*,void*);
void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;bool alternate;void FUN_1428cf2d0(unsigned,Texture*,unsigned);};
struct Owner{
void* field0;void* field8;void* field10;void* field18;void* field20;void* geometry;void* field30;void* specialGeometry;void* alternateGeometry;bool alternate;void FUN_1427da780(Shader*,void*,unsigned,void*);};
void Owner::FUN_1427da780(Shader* shader,void* source,unsigned destination,void* argument){TagScope tag(0x1f);Texture src;Texture dst;src.FUN_1428cd980(source);dst.FUN_1428cd920(destination);if(shader){shader->FUN_1428cf2d0(0,&dst,0);shader->FUN_1428cf2d0(1,&src,0);void** selected;if(alternate)selected=&alternateGeometry;else if(shader->alternate && DAT_143850cd7)selected=&specialGeometry;else selected=&geometry;shader->Render(*selected,argument);shader->FUN_1428cf2d0(0,0,0);shader->FUN_1428cf2d0(1,0,0);}}
}   // namespace f4m_1427da780

// @f4 0x1427da9b0
namespace f4m_1427da9b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void* vf11();
};

struct Object3
{
    int m0;
    unsigned short m4;
    unsigned short m6;
    unsigned short m8;
    unsigned short ma;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
unsigned short FUN_1403aa990(float);
Object3* FUN_141bc3430(void*);
void FUN_141bc3490(void*);

struct TLSGuard {
    uint32_t old;
    TLSGuard(uint32_t v) throw() { old = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~TLSGuard() throw() { DAT_146a8c9c0 = old; }
};

void FUN_1427da9b0(Object* apArg1)
{
    TLSGuard guard(0x1f);
    void* result = apArg1->m38->vf11();
    Object3* result2 = FUN_141bc3430(result);
    result2->m0 = 0;
    result2->m4 = 0;
    unsigned short result3 = FUN_1403aa990(DAT_143850cbc * 2.0f);
    result2->m6 = result3;
    unsigned short result4 = FUN_1403aa990(DAT_143850cb8 * 2.0f);
    result2->ma = 0;
    result2->m8 = result4;
    FUN_141bc3490(result);
}
}   // namespace f4m_1427da9b0
