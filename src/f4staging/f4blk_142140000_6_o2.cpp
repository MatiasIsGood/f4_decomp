// src/f4staging/f4blk_142140000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1421460c0
namespace f4m_1421460c0 {
// src: PC_PDB_2019 0x1421460c0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,
// Scaleform::Render::D3D1x::ShaderInterface>::ShaderHAL(ThreadCommandQueue*)

extern "C" {
extern char DAT_142ebbc70[];
void FUN_142330420(void* self, void* queue);
void FUN_14233a970(void* self, void* owner);
}

namespace Scaleform {
namespace Render {
class ThreadCommandQueue {};
namespace D3D1x {
struct PoolOwner {};
struct VertexFormat {};
struct ShaderPair { uint64_t words[5]; };
}
}
}

typedef uint64_t U64;

// src: PC_PDB_2019 0x1421460c0
void* FUN_1421460c0(void* self, Scaleform::Render::ThreadCommandQueue* commandQueue)
{
    char* const base = (char*)self;
    FUN_142330420(self, commandQueue);
    *(void**)base = (void*)DAT_142ebbc70;

    Scaleform::Render::D3D1x::ShaderPair* const shader =
        (Scaleform::Render::D3D1x::ShaderPair*)(base + 0x330);
    shader->words[0] = 0;
    shader->words[1] = 0;
    shader->words[2] = 0;
    shader->words[3] = 0;
    shader->words[4] = 0;

    FUN_14233a970(base + 0x358, base + 0x30);

    unsigned char* const pb = (unsigned char*)(base + 0x38608);
    *pb = 0;
    memset(base + 0x385e8, *pb, 32);
    memset(base + 0x385c8, 0, 24);
    *(unsigned char*)(base + 0x385e0) = 0;

    *(void**)(base + 0x38610) = self;
    *(U64*)(base + 0x38618) = 0;
    *(U64*)(base + 0x38620) = 0;
    *(U64*)(base + 0x38628) = 0;
    *(U64*)(base + 0x38630) = 0;
    *(U64*)(base + 0x38638) = 0;
    *(U64*)(base + 0x38640) = 0;
    *(U64*)(base + 0x38648) = 0;
    *(U64*)(base + 0x38650) = 0;

    memset(base + 0x38658, 0, 48);
    return self;
}
}   // namespace f4m_1421460c0

// @f4 0x142146240
namespace f4m_142146240 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    Object3* m8; // +0x8
    Object4* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
};

void FUN_14210ebf0(void*, Object*);

void* FUN_142146240(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        FUN_14210ebf0(apArg2->m0, apArg2);
    }
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1();
    }
    apArg1->m8 = apArg2->m8;
    if (apArg2->m10 != 0)
    {
        apArg2->m10->vf1();
    }
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    return apArg1;
}
}   // namespace f4m_142146240

// @f4 0x142146310
namespace f4m_142146310 {
extern "C" void* FUN_14211c340(void*);
extern "C" void FUN_14000a800(void*, size_t, int, void* (*)(void*));

namespace Scaleform { namespace Render {
template<class T> struct Point { T x, y; Point() : x(0), y(0) {} };
struct Color {
    unsigned char Blue, Green, Red, Alpha;
    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        Red = r; Green = g; Blue = b; Alpha = a;
    }
};
struct BlurFilterParams {
    unsigned int Mode, Passes;
    float BlurX, BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
    BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(), Strength(1.0f) {
        FUN_14000a800(Colors, sizeof(Color), 2, FUN_14211c340);
        Colors[0].SetRGBA(0,0,0,255);
        Colors[1].SetRGBA(0,0,0,0);
    }
};
struct BlurFilterState {
    int MaxTexOps, Passes;
    bool Prims, UsesOriginal;
    BlurFilterParams PassParams[3];
    float SizeX, SizeY;
    int Samples, Quads, SamplesPerQuad;
    const BlurFilterParams* CurPass;
    int BoxTCs, BaseTCs, TotalTCs, VertexAttrs;
    BlurFilterState(int maxTex);
};

// src: PC_PDB_2019 0x142146310
BlurFilterState::BlurFilterState(int maxTex)
    : MaxTexOps(maxTex), Passes(0), Prims(false), UsesOriginal(false) {}
}}
}   // namespace f4m_142146310

// @f4 0x142146590
namespace f4m_142146590 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38680];
    void* m38688; // +0x38688
    void* m38690; // +0x38690
    void* m38698; // +0x38698
    void* m386a0; // +0x386a0
    unsigned char m386a8; // +0x386a8
    uint8_t pad386a9[0x21f];
    unsigned char m388c8; // +0x388c8
    uint8_t pad388c9[0xef];
    void* m389b8; // +0x389b8
    int m389c0; // +0x389c0
    uint8_t pad389c4[0x1e4];
    int m38ba8; // +0x38ba8
};

extern unsigned char DAT_142ebbf70[];
extern void* DAT_146577eb0;
void FUN_1421460c0(void*, void*, void*);
void FUN_142146e10(void*);
void FUN_142336d10(void*, void*, void*);

void* FUN_142146590(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_1421460c0(apArg1, apArg2, apArg3);
    apArg1->m0 = DAT_142ebbf70;
    apArg1->m38688 = 0;
    apArg1->m38690 = 0;
    apArg1->m38698 = 0;
    apArg1->m386a0 = 0;
    FUN_142336d10(&apArg1->m386a8, DAT_146577eb0, apArg3);
    FUN_142146e10(&apArg1->m388c8);
    apArg1->m389b8 = 0;
    apArg1->m38ba8 = 0;
    apArg1->m389c0 = 5;
    return apArg1;
}
}   // namespace f4m_142146590

// @f4 0x142146630
namespace f4m_142146630 {
extern uint8_t DAT_142d274a0;
extern uint8_t DAT_142ebbb90;
void FUN_14210ebf0(uint8_t *);

// Scaleform RefCountImplCore head: vtable and an atomic count.
struct RefCountHead {
    const void *vtable;
    volatile int32_t refCount;
};

// Four-component rectangle; assignment goes through a by-value setter.
struct Rect4 {
    uint32_t x1, y1, x2, y2;
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect4 &operator=(const Rect4 &r) { Set(r.x1, r.y1, r.x2, r.y2); return *this; }
};

uint8_t * FUN_142146630(uint8_t *self,uint8_t *a1)
{
    RefCountHead *head = (RefCountHead *)self;
    head->vtable = &DAT_142d274a0;
    head->refCount = 1;
    head->vtable = &DAT_142ebbb90;
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(a1 + 0x1c);
    *(uint32_t *)(self + 0x20) = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x24) = *(uint32_t *)(a1 + 0x24);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint32_t *)(self + 0x3c) = *(uint32_t *)(a1 + 0x3c);
    *(uint32_t *)(self + 0x40) = *(uint32_t *)(a1 + 0x40);
    *(uint32_t *)(self + 0x44) = *(uint32_t *)(a1 + 0x44);
    *(uint32_t *)(self + 0x48) = *(uint32_t *)(a1 + 0x48);
    *(uint32_t *)(self + 0x4c) = *(uint32_t *)(a1 + 0x4c);
    *(uint32_t *)(self + 0x50) = *(uint32_t *)(a1 + 0x50);
    *(uint32_t *)(self + 0x54) = *(uint32_t *)(a1 + 0x54);
    *(uint32_t *)(self + 0x58) = *(uint32_t *)(a1 + 0x58);
    *(uint32_t *)(self + 0x5c) = *(uint32_t *)(a1 + 0x5c);
    *(uint32_t *)(self + 0x60) = *(uint32_t *)(a1 + 0x60);
    *(uint32_t *)(self + 100) = *(uint32_t *)(a1 + 100);
    *(uint32_t *)(self + 0x68) = *(uint32_t *)(a1 + 0x68);
    *(uint32_t *)(self + 0x6c) = *(uint32_t *)(a1 + 0x6c);
    *(uint32_t *)(self + 0x70) = *(uint32_t *)(a1 + 0x70);
    *(uint32_t *)(self + 0x74) = *(uint32_t *)(a1 + 0x74);
    *(uint32_t *)(self + 0x78) = *(uint32_t *)(a1 + 0x78);
    *(uint32_t *)(self + 0x7c) = *(uint32_t *)(a1 + 0x7c);
    *(uint32_t *)(self + 0x80) = *(uint32_t *)(a1 + 0x80);
    *(uint32_t *)(self + 0x84) = *(uint32_t *)(a1 + 0x84);
    *(uint32_t *)(self + 0x88) = *(uint32_t *)(a1 + 0x88);
    *(uint32_t *)(self + 0x8c) = *(uint32_t *)(a1 + 0x8c);
    *(uint32_t *)(self + 0x90) = *(uint32_t *)(a1 + 0x90);
    *(uint32_t *)(self + 0x94) = *(uint32_t *)(a1 + 0x94);
    *(uint32_t *)(self + 0x98) = *(uint32_t *)(a1 + 0x98);
    *(uint32_t *)(self + 0x9c) = *(uint32_t *)(a1 + 0x9c);
    *(uint32_t *)(self + 0xa0) = *(uint32_t *)(a1 + 0xa0);
    *(uint32_t *)(self + 0xa4) = *(uint32_t *)(a1 + 0xa4);
    *(uint32_t *)(self + 0xa8) = *(uint32_t *)(a1 + 0xa8);
    *(uint32_t *)(self + 0xac) = *(uint32_t *)(a1 + 0xac);
    *(uint32_t *)(self + 0xb0) = *(uint32_t *)(a1 + 0xb0);
    *(uint32_t *)(self + 0xb4) = *(uint32_t *)(a1 + 0xb4);
    *(uint32_t *)(self + 0xb8) = *(uint32_t *)(a1 + 0xb8);
    *(uint32_t *)(self + 0xbc) = *(uint32_t *)(a1 + 0xbc);
    *(uint32_t *)(self + 0xc0) = *(uint32_t *)(a1 + 0xc0);
    *(uint32_t *)(self + 0xc4) = *(uint32_t *)(a1 + 0xc4);
    *(uint32_t *)(self + 200) = *(uint32_t *)(a1 + 200);
    *(uint32_t *)(self + 0xcc) = *(uint32_t *)(a1 + 0xcc);
    *(uint32_t *)(self + 0xd0) = *(uint32_t *)(a1 + 0xd0);
    *(uint32_t *)(self + 0xd4) = *(uint32_t *)(a1 + 0xd4);
    *(uint32_t *)(self + 0xd8) = *(uint32_t *)(a1 + 0xd8);
    *(uint32_t *)(self + 0xdc) = *(uint32_t *)(a1 + 0xdc);
    *(uint32_t *)(self + 0xe0) = *(uint32_t *)(a1 + 0xe0);
    *(uint32_t *)(self + 0xe4) = *(uint32_t *)(a1 + 0xe4);
    *(uint32_t *)(self + 0xe8) = *(uint32_t *)(a1 + 0xe8);
    *(uint32_t *)(self + 0xec) = *(uint32_t *)(a1 + 0xec);
    *(uint32_t *)(self + 0xf0) = *(uint32_t *)(a1 + 0xf0);
    *(uint32_t *)(self + 0xf4) = *(uint32_t *)(a1 + 0xf4);
    *(uint32_t *)(self + 0xf8) = *(uint32_t *)(a1 + 0xf8);
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(a1 + 0xfc);
    *(uint32_t *)(self + 0x100) = *(uint32_t *)(a1 + 0x100);
    *(uint32_t *)(self + 0x104) = *(uint32_t *)(a1 + 0x104);
    *(uint32_t *)(self + 0x108) = *(uint32_t *)(a1 + 0x108);
    *(uint32_t *)(self + 0x10c) = *(uint32_t *)(a1 + 0x10c);
    *(uint32_t *)(self + 0x110) = *(uint32_t *)(a1 + 0x110);
    *(uint32_t *)(self + 0x114) = *(uint32_t *)(a1 + 0x114);
    *(uint32_t *)(self + 0x118) = *(uint32_t *)(a1 + 0x118);
    *(uint32_t *)(self + 0x11c) = *(uint32_t *)(a1 + 0x11c);
    *(uint32_t *)(self + 0x120) = *(uint32_t *)(a1 + 0x120);
    *(uint32_t *)(self + 0x124) = *(uint32_t *)(a1 + 0x124);
    *(uint32_t *)(self + 0x128) = *(uint32_t *)(a1 + 0x128);
    *(uint32_t *)(self + 300) = *(uint32_t *)(a1 + 300);
    *(uint32_t *)(self + 0x130) = *(uint32_t *)(a1 + 0x130);
    *(uint32_t *)(self + 0x134) = *(uint32_t *)(a1 + 0x134);
    *(uint32_t *)(self + 0x138) = *(uint32_t *)(a1 + 0x138);
    *(uint32_t *)(self + 0x13c) = *(uint32_t *)(a1 + 0x13c);
    *(uint32_t *)(self + 0x140) = *(uint32_t *)(a1 + 0x140);
    *(uint32_t *)(self + 0x144) = *(uint32_t *)(a1 + 0x144);
    *(uint32_t *)(self + 0x148) = *(uint32_t *)(a1 + 0x148);
    *(uint32_t *)(self + 0x14c) = *(uint32_t *)(a1 + 0x14c);
    *(uint32_t *)(self + 0x150) = *(uint32_t *)(a1 + 0x150);
    *(uint32_t *)(self + 0x154) = *(uint32_t *)(a1 + 0x154);
    *(uint32_t *)(self + 0x158) = *(uint32_t *)(a1 + 0x158);
    *(uint32_t *)(self + 0x15c) = *(uint32_t *)(a1 + 0x15c);
    *(uint32_t *)(self + 0x160) = *(uint32_t *)(a1 + 0x160);
    *(uint32_t *)(self + 0x164) = *(uint32_t *)(a1 + 0x164);
    *(uint32_t *)(self + 0x168) = *(uint32_t *)(a1 + 0x168);
    *(uint32_t *)(self + 0x16c) = *(uint32_t *)(a1 + 0x16c);
    *(uint32_t *)(self + 0x170) = *(uint32_t *)(a1 + 0x170);
    *(uint32_t *)(self + 0x174) = *(uint32_t *)(a1 + 0x174);
    *(uint32_t *)(self + 0x178) = *(uint32_t *)(a1 + 0x178);
    *(uint32_t *)(self + 0x17c) = *(uint32_t *)(a1 + 0x17c);
    *(uint32_t *)(self + 0x180) = *(uint32_t *)(a1 + 0x180);
    *(uint32_t *)(self + 0x184) = *(uint32_t *)(a1 + 0x184);
    *(uint32_t *)(self + 0x188) = *(uint32_t *)(a1 + 0x188);
    *(uint32_t *)(self + 0x18c) = *(uint32_t *)(a1 + 0x18c);
    *(uint32_t *)(self + 400) = *(uint32_t *)(a1 + 400);
    *(uint32_t *)(self + 0x194) = *(uint32_t *)(a1 + 0x194);
    *(uint32_t *)(self + 0x198) = *(uint32_t *)(a1 + 0x198);
    *(uint32_t *)(self + 0x19c) = *(uint32_t *)(a1 + 0x19c);
    *(uint32_t *)(self + 0x1a0) = *(uint32_t *)(a1 + 0x1a0);
    *(uint32_t *)(self + 0x1a4) = *(uint32_t *)(a1 + 0x1a4);
    *(uint32_t *)(self + 0x1a8) = *(uint32_t *)(a1 + 0x1a8);
    *(uint32_t *)(self + 0x1ac) = *(uint32_t *)(a1 + 0x1ac);
    *(uint32_t *)(self + 0x1b0) = *(uint32_t *)(a1 + 0x1b0);
    *(uint32_t *)(self + 0x1b4) = *(uint32_t *)(a1 + 0x1b4);
    *(uint32_t *)(self + 0x1b8) = *(uint32_t *)(a1 + 0x1b8);
    *(uint32_t *)(self + 0x1bc) = *(uint32_t *)(a1 + 0x1bc);
    *(Rect4 *)(self + 0x1c0) = *(Rect4 *)(a1 + 0x1c0);
    *(Rect4 *)(self + 0x1d0) = *(Rect4 *)(a1 + 0x1d0);
    *(uint32_t *)(self + 0x1e0) = *(uint32_t *)(a1 + 0x1e0);
    *(uint32_t *)(self + 0x1e4) = *(uint32_t *)(a1 + 0x1e4);
    *(uint32_t *)(self + 0x1e8) = *(uint32_t *)(a1 + 0x1e8);
    *(uint32_t *)(self + 0x1ec) = *(uint32_t *)(a1 + 0x1ec);
    *(uint32_t *)(self + 0x1f0) = *(uint32_t *)(a1 + 0x1f0);
    *(uint32_t *)(self + 500) = *(uint32_t *)(a1 + 500);
    *(uint32_t *)(self + 0x1f8) = *(uint32_t *)(a1 + 0x1f8);
    *(uint32_t *)(self + 0x1fc) = *(uint32_t *)(a1 + 0x1fc);
    *(uint32_t *)(self + 0x200) = *(uint32_t *)(a1 + 0x200);
    *(uint32_t *)(self + 0x204) = *(uint32_t *)(a1 + 0x204);
    *(uint32_t *)(self + 0x208) = *(uint32_t *)(a1 + 0x208);
    *(uint32_t *)(self + 0x20c) = *(uint32_t *)(a1 + 0x20c);
    *(uint32_t *)(self + 0x210) = *(uint32_t *)(a1 + 0x210);
    *(uint32_t *)(self + 0x214) = *(uint32_t *)(a1 + 0x214);
    *(uint32_t *)(self + 0x218) = *(uint32_t *)(a1 + 0x218);
    *(uint32_t *)(self + 0x21c) = *(uint32_t *)(a1 + 0x21c);
    *(uint32_t *)(self + 0x220) = *(uint32_t *)(a1 + 0x220);
    *(uint32_t *)(self + 0x224) = *(uint32_t *)(a1 + 0x224);
    *(uint32_t *)(self + 0x228) = *(uint32_t *)(a1 + 0x228);
    *(uint32_t *)(self + 0x22c) = *(uint32_t *)(a1 + 0x22c);
    *(uint32_t *)(self + 0x230) = *(uint32_t *)(a1 + 0x230);
    *(uint32_t *)(self + 0x234) = *(uint32_t *)(a1 + 0x234);
    *(uint32_t *)(self + 0x238) = *(uint32_t *)(a1 + 0x238);
    *(uint32_t *)(self + 0x23c) = *(uint32_t *)(a1 + 0x23c);
    *(uint32_t *)(self + 0x240) = *(uint32_t *)(a1 + 0x240);
    *(uint32_t *)(self + 0x244) = *(uint32_t *)(a1 + 0x244);
    *(uint32_t *)(self + 0x248) = *(uint32_t *)(a1 + 0x248);
    *(uint32_t *)(self + 0x24c) = *(uint32_t *)(a1 + 0x24c);
    *(uint32_t *)(self + 0x250) = *(uint32_t *)(a1 + 0x250);
    *(uint32_t *)(self + 0x254) = *(uint32_t *)(a1 + 0x254);
    *(uint32_t *)(self + 600) = *(uint32_t *)(a1 + 600);
    *(uint32_t *)(self + 0x25c) = *(uint32_t *)(a1 + 0x25c);
    *(uint32_t *)(self + 0x260) = *(uint32_t *)(a1 + 0x260);
    *(uint32_t *)(self + 0x264) = *(uint32_t *)(a1 + 0x264);
    *(uint32_t *)(self + 0x268) = *(uint32_t *)(a1 + 0x268);
    *(uint32_t *)(self + 0x26c) = *(uint32_t *)(a1 + 0x26c);
    *(uint32_t *)(self + 0x270) = *(uint32_t *)(a1 + 0x270);
    *(uint32_t *)(self + 0x274) = *(uint32_t *)(a1 + 0x274);
    *(uint32_t *)(self + 0x278) = *(uint32_t *)(a1 + 0x278);
    *(uint32_t *)(self + 0x27c) = *(uint32_t *)(a1 + 0x27c);
    self[0x280] = a1[0x280];
    self[0x281] = a1[0x281];
    *(uint32_t *)(self + 0x284) = *(uint32_t *)(a1 + 0x284);
    if (*(uint8_t **)(a1 + 0x288) != 0) {
        FUN_14210ebf0(*(uint8_t **)(a1 + 0x288));
    }
    *(uint64_t *)(self + 0x288) = *(uint64_t *)(a1 + 0x288);
    *(uint64_t *)(self + 0x290) = *(uint64_t *)(a1 + 0x290);
    *(uint32_t *)(self + 0x2a0) = *(uint32_t *)(a1 + 0x2a0);
    *(uint32_t *)(self + 0x2a4) = *(uint32_t *)(a1 + 0x2a4);
    *(uint32_t *)(self + 0x2a8) = *(uint32_t *)(a1 + 0x2a8);
    *(uint32_t *)(self + 0x2ac) = *(uint32_t *)(a1 + 0x2ac);
    *(uint32_t *)(self + 0x2b0) = *(uint32_t *)(a1 + 0x2b0);
    *(uint32_t *)(self + 0x2b4) = *(uint32_t *)(a1 + 0x2b4);
    *(uint32_t *)(self + 0x2b8) = *(uint32_t *)(a1 + 0x2b8);
    *(uint32_t *)(self + 700) = *(uint32_t *)(a1 + 700);
    return self;
}
}   // namespace f4m_142146630

// @f4 0x142146f10
namespace f4m_142146f10 {
// Scaleform::Render::RenderSync vftable
extern const void* const DAT_142ebba00[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // The game's Render::RenderSync vftable (DAT_142ebba00) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync();

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    // The RenderSync vftable is stored by hand right after the base subobject is built,
    // where the compiler would store the real one (before the members are initialized).
    template <>
    inline RefCountBase<Render::RenderSync, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ebba00;
    }

    namespace Render
    {
        // src: PC_PDB_2019 0x142146f10
        RenderSync::RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false)
        {
        }
    }
}
}   // namespace f4m_142146f10

// @f4 0x142146fa0
namespace f4m_142146fa0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142146fa0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142ebb990[];
extern uint8_t DAT_142ebb9a8[];

struct Vol142146fa0_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t FUN_142146fa0(uint8_t* a0, uint64_t a1, uint32_t a2, uint8_t* a3)
{
    uint32_t t0;
    uint32_t t1;
    *(uint32_t*)(a0 + 0x10) = a2;
    *(uint64_t*)(a0 + 0x18) = a1;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d274a0;
    ((Vol142146fa0_8_uint32_t*)(a0))->f = 1;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ebb990;
    t0 = *(uint32_t*)(a3 + 0x4);
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)(a3);
    ((uint32_t*)(a0 + 0x2c))[0] = t0;
    *(uint64_t*)(a0) = (uint64_t)DAT_142ebb9a8;
    t1 = *(uint32_t*)(a3 + 0x4);
    ((uint32_t*)(a0 + 0x38))[0] = *(uint32_t*)(a3);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x3c) = t1;
    return (uint64_t)a0;
}
}   // namespace f4m_142146fa0
