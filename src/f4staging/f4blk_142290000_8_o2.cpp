// src/f4staging/f4blk_142290000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142298060
namespace f4m_142298060 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_142298060(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        FUN_14210ec90(apArg1->m18);
    }
    apArg1->m18 = apArg2;
}
}   // namespace f4m_142298060

// @f4 0x1422980a0
namespace f4m_1422980a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_1421e6400(Object*);
void FUN_1423f0df0(void*, void*);
void FUN_1423f2a90(void*);

void FUN_1422980a0(Object* apArg1, void* apArg2)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2);
        if (result != 0)
        {
            FUN_14210ebf0(result);
            FUN_1423f0df0(result, apArg2);
            void* result4 = FUN_1421e6400(apArg1);
            FUN_1423f2a90(result4);
            FUN_14210ec90(result);
        }
    }
}
}   // namespace f4m_1422980a0

// @f4 0x142298120
namespace f4m_142298120 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*, void*);
};

void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_1421e6400(Object*);
void FUN_1423f1450(void*, void*, void*);
void FUN_1423f2a90(void*);

void FUN_142298120(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2, apArg3);
        if (result != 0)
        {
            FUN_14210ebf0(result);
            FUN_1423f1450(result, apArg2, apArg3);
            void* result4 = FUN_1421e6400(apArg1);
            FUN_1423f2a90(result4);
            FUN_14210ec90(result);
        }
    }
}
}   // namespace f4m_142298120

// @f4 0x1422981b0
namespace f4m_1422981b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    Object2* me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0xd8];
    Object3* md8; // +0xd8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void* vf7(void*);
};

void FUN_14210ebf0(void*);
void FUN_14210ec90(void*);
void* FUN_1421e6400(Object*);
void FUN_1423f0ca0(void*, void*);
void FUN_1423f2a90(void*);

void FUN_1422981b0(Object* apArg1, void* apArg2)
{
    if (apArg1->me0->md8 != 0)
    {
        void* result = apArg1->me0->md8->vf7(apArg2);
        if (result != 0)
        {
            FUN_14210ebf0(result);
            FUN_1423f0ca0(result, apArg2);
            void* result4 = FUN_1421e6400(apArg1);
            FUN_1423f2a90(result4);
            FUN_14210ec90(result);
        }
    }
}
}   // namespace f4m_1422981b0

// @f4 0x142298240
namespace f4m_142298240 {
extern void FUN_14227ffa0(uint64_t);

void FUN_142298240(int64_t argument1)
{
  FUN_14227ffa0((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0xe0) + 0x10)));
  *(uint32_t *)(argument1 + 0xfc) = *(uint32_t *)(argument1 + 0xfc) | 0x10000;
  return;
}
}   // namespace f4m_142298240

// @f4 0x142298280
namespace f4m_142298280 {
extern void FUN_142280090(uint64_t);

void FUN_142298280(int64_t argument1)
{
  FUN_142280090((uint64_t)(*(uint64_t *)(*(int64_t *)(argument1 + 0xe0) + 0x10)));
  *(uint32_t *)(argument1 + 0xfc) = *(uint32_t *)(argument1 + 0xfc) | 0x10000;
  return;
}
}   // namespace f4m_142298280

// @f4 0x1422982b0
namespace f4m_1422982b0 {
namespace Scaleform {
namespace Render {
class TreeNode {};
class TreeText : public TreeNode { public: void NotifyLayoutChanged(); };
}
namespace GFx {
class DisplayObjectBase {
public:
    Render::TreeNode* GetRenderNode() const;
};
class TextField : public DisplayObjectBase {
public:
    void SetDirtyFlag();
    Render::TreeText* GetRenderNode() const { return static_cast<Render::TreeText*>(DisplayObjectBase::GetRenderNode()); }
};
}}

// src: PC_PDB_2019 0x1422982b0
void Scaleform::GFx::TextField::SetDirtyFlag() {
    GetRenderNode()->NotifyLayoutChanged();
}
}   // namespace f4m_1422982b0

// @f4 0x1422982d0
namespace f4m_1422982d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xe0];
    unsigned char me0; // +0xe0
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    float m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    unsigned char m4c; // +0x4c
};

struct Object3
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    float m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    unsigned char m4c; // +0x4c
};

unsigned char FUN_142290ac0(void*, void*);

bool FUN_1422982d0(Object* apArg1, Object2* apArg2)
{
    if ((FUN_142290ac0(&apArg1->me0, apArg2)) != 0)
    {
        return false;
    }
    Object3* sub = (Object3*)&apArg1->me0;
    sub->m10 = apArg2->m10;
    sub->m14 = apArg2->m14;
    sub->m18 = apArg2->m18;
    sub->m1c = apArg2->m1c;
    sub->m20 = apArg2->m20;
    sub->m24 = apArg2->m24;
    sub->m28 = apArg2->m28;
    float value2 = apArg2->m30;
    sub->m2c = apArg2->m2c;
    sub->m30 = value2;
    sub->m34 = apArg2->m34;
    sub->m38 = apArg2->m38;
    sub->m3c = apArg2->m3c;
    sub->m40 = apArg2->m40;
    sub->m44 = apArg2->m44;
    sub->m48 = apArg2->m48;
    sub->m4c = apArg2->m4c;
    return true;
}
}   // namespace f4m_1422982d0

// @f4 0x142298920
namespace f4m_142298920 {
extern void FUN_14211d2f0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e120(uint64_t, uint64_t);
extern void FUN_1422f6ba0(uint64_t, uint64_t);

void FUN_142298920(uint64_t *argument1,uint64_t argument2)
{
  int value1;

  value1 = (int)FUN_14211e120((uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
  FUN_1422f6ba0((uint64_t)(argument1 + 0x10c), (uint64_t)((int64_t)(value1 + 1)));
  FUN_14211d2f0((uint64_t)(argument1[0x10c]), (uint64_t)(argument2), (uint64_t)(0xffffffffffffffff));
  *argument1 = argument1[0x10c];
  return;
}
}   // namespace f4m_142298920

// @f4 0x1422989a0
namespace f4m_1422989a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_14210ebf0(void*, void*);
void FUN_14210ec90(void*);

void FUN_1422989a0(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2, apArg2);
    }
    if (apArg1->m20 != 0)
    {
        FUN_14210ec90(apArg1->m20);
    }
    apArg1->m20 = apArg2;
}
}   // namespace f4m_1422989a0

// @f4 0x142298a80
namespace f4m_142298a80 {
struct Inner_142298a80
{
    uint8_t unk00[0xa0];
    uint16_t flags;      
};

struct Middle_142298a80
{
    uint8_t unk00[0xd8];
    Inner_142298a80* inner;  
};

struct Outer_142298a80
{
    uint8_t unk00[0xe0];
    Middle_142298a80* middle;  
};

void FUN_142298a80(Outer_142298a80* outer, bool enable)
{
    Inner_142298a80* inner = outer->middle->inner;
    if (inner == 0)
        return;

    if (enable)
        inner->flags |= 0x80;
    else
        inner->flags &= 0xff7f;
}
}   // namespace f4m_142298a80

// @f4 0x142298ac0
namespace f4m_142298ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct TextField
{
    uint8_t unknown000[0xfc];
    uint32_t unknown0fc;
};

} }

void FUN_142298ac0(Scaleform::GFx::TextField* object, bool password)
{
    if (password)
    {
        object->unknown0fc |= 4;
        return;
    }
    object->unknown0fc &= 0xfffffffb;
}
}   // namespace f4m_142298ac0

// @f4 0x142298ae0
namespace f4m_142298ae0 {
namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    enum
    {
        Flags_PasswordMode = 0x10
    };

    void SetPasswordMode();

    char          Unknown000[0x148];
    unsigned char Flags;           // offset 0x148
    unsigned char AlignProps;
    unsigned char FlagsEx;
    unsigned char RTFlags;
};

// src: PC_PDB_2019 0x142298ae0
// DocView::SetPasswordMode: turns on password display (characters shown masked).
void DocView::SetPasswordMode()
{
    Flags |= Flags_PasswordMode;
}

} } }
}   // namespace f4m_142298ae0

// @f4 0x142298ff0
namespace f4m_142298ff0 {
void FUN_14210ecb0(__int64);
void FUN_142298af0(__int64, __int64);

void FUN_142298ff0(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 releasedPtr;
    {
        struct { __int64 q[4]; } rangeData;
        __int64 sourcePtr;
        __int64 copiedPtr;
        __int64 rangeAddress;
        unsigned int hitCount;
        unsigned int overCount;
        sourcePtr = (__int64)(*(__int64*)((char*)((__int64)(a3))));
        *(__int64*)((char*)((__int64)&rangeData)) = (__int64)((__int64)(a1));
        *(__int64*)((char*)((__int64)&rangeData) + 8) = (__int64)((__int64)(a2));
        if (sourcePtr != (__int64)0) {
            *(int*)((char*)(sourcePtr) + 8) += (int)1;
        }
        copiedPtr = (__int64)(*(__int64*)((char*)((__int64)(a3))));
        rangeAddress = (__int64)((__int64)&rangeData);
        *(__int64*)((char*)((__int64)&rangeData) + 16) = (__int64)(copiedPtr);
        hitCount = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 8));
        *(int*)((char*)((__int64)&rangeData) + 24) = (int)(hitCount);
        overCount = (unsigned int)(*(int*)((char*)((__int64)(a3)) + 12));
        *(int*)((char*)((__int64)&rangeData) + 28) = (int)(overCount);
        FUN_142298af0((__int64)((__int64)(a0)), (__int64)(rangeAddress));
        releasedPtr = (__int64)(*(__int64*)((char*)((__int64)&rangeData) + 16));
    }
    if (releasedPtr != (__int64)0) {
        FUN_14210ecb0((__int64)(releasedPtr));
    }
}
}   // namespace f4m_142298ff0
