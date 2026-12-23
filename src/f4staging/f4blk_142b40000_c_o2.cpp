// src/f4staging/f4blk_142b40000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <windows.h>

// @f4 0x142b4c260
namespace f4m_142b4c260 {
struct GlobalObject;
extern GlobalObject DAT_146723380;
void FUN_1428dd920(GlobalObject* object);
void FUN_142c097c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b4c260()
{
    FUN_1428dd920(&DAT_146723380);
    return FUN_142936bcc(FUN_142c097c0);
}
}   // namespace f4m_142b4c260

// @f4 0x142b4c410
namespace f4m_142b4c410 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_1467232e0;
extern float DAT_1467232e4;
extern float DAT_1467232e8;

void FUN_142b4c410()
{
    DAT_1467232e0 = DAT_145c08da0;
    DAT_1467232e4 = DAT_145c08da4;
    DAT_1467232e8 = DAT_145c08da8;
}
}   // namespace f4m_142b4c410

// @f4 0x142b4c450
namespace f4m_142b4c450 {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DAT_1467236a0;

extern "C" void FUN_14064ac40(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void FUN_142936bcc(void(__cdecl* pfn)(void));    // atexit
extern "C" void FUN_142c098d0();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void InitializerForK1stPersonCullingGroup()
    {
        BSCullingGroup& group = DAT_1467236a0;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            FUN_14064ac40(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        FUN_142936bcc(FUN_142c098d0);
    }
}
}   // namespace f4m_142b4c450

// @f4 0x142b4c570
namespace f4m_142b4c570 {
extern unsigned char DAT_1467239b0[];
extern unsigned char DAT_1467239c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09920();

void FUN_142b4c570()
{
    FUN_141b10fd0(DAT_1467239b0);
    FUN_141b10d00(DAT_1467239c0);
    FUN_142936bcc(FUN_142c09920);
}
}   // namespace f4m_142b4c570

// @f4 0x142b4c5a0
namespace f4m_142b4c5a0 {
extern unsigned char DAT_146723980[];
extern unsigned char DAT_146723990[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c099a0();

void FUN_142b4c5a0()
{
    FUN_141b10fd0(DAT_146723980);
    FUN_141b10d00(DAT_146723990);
    FUN_142936bcc(FUN_142c099a0);
}
}   // namespace f4m_142b4c5a0

// @f4 0x142b4c5d0
namespace f4m_142b4c5d0 {
extern unsigned char DAT_146723998[];
extern unsigned char DAT_1467239a8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09a20();

void FUN_142b4c5d0()
{
    FUN_141b10fd0(DAT_146723998);
    FUN_141b10d00(DAT_1467239a8);
    FUN_142936bcc(FUN_142c09a20);
}
}   // namespace f4m_142b4c5d0

// @f4 0x142b4c600
namespace f4m_142b4c600 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c600

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DAT_1467233c0;

extern "C" void FUN_14064ac40(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void FUN_142936bcc(void(__cdecl* pfn)(void));    // atexit
extern "C" void FUN_142c09aa0();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void FUN_142b4c600()
    {
        BSCullingGroup& group = DAT_1467233c0;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            FUN_14064ac40(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        FUN_142936bcc(FUN_142c09aa0);
    }
}
}   // namespace f4m_142b4c600

// @f4 0x142b4c720
namespace f4m_142b4c720 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c720

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DAT_146723530;

extern "C" void FUN_14064ac40(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void FUN_142936bcc(void(__cdecl* pfn)(void));    // atexit
extern "C" void FUN_142c09af0();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void FUN_142b4c720()
    {
        BSCullingGroup& group = DAT_146723530;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; remaining >= 0; --remaining)
        {
            FUN_14064ac40(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        group.kP2GeomCuller.ppTail = &group.kP2GeomCuller.pHead;
        group.kP2GeomCuller.pCurr = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        FUN_142936bcc(FUN_142c09af0);
    }
}
}   // namespace f4m_142b4c720

// @f4 0x142b4c840
namespace f4m_142b4c840 {
extern unsigned char DAT_1467233a8[];
extern unsigned char DAT_1467233b8[];
void FUN_141b10d00(void*);
void FUN_141b114f0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09b40();

void FUN_142b4c840()
{
    FUN_141b114f0(DAT_1467233a8);
    FUN_141b10d00(DAT_1467233b8);
    FUN_142936bcc(FUN_142c09b40);
}
}   // namespace f4m_142b4c840

// @f4 0x142b4c870
namespace f4m_142b4c870 {
// DrawWorld::`dynamic initializer for 'k1stPersonCullingGroup''
// src: PC_PDB_2019 0x142b4c450

namespace DirectX
{
    struct __declspec(align(16)) XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };
}

struct CullingJob_SubGroup;
struct BSCuller;
struct BSCompoundFrustum;
struct NiCamera;

// Arena of culling records, page based.
struct BSTObjectArena  // src: PDB 1.10.155
{
    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct BSCullingGroup  // src: PDB 1.10.155
{
    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena kP1SubGroupA;
    BSTObjectArena kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

extern "C" BSCullingGroup DAT_146723810;

extern "C" void FUN_14064ac40(DirectX::XMFLOAT4A* planes);  // DirectX::XMFLOAT4A::XMFLOAT4A
extern "C" void FUN_142936bcc(void(__cdecl* pfn)(void));    // atexit
extern "C" void FUN_142c09bf0();                            // dynamic atexit destructor for the group

namespace DrawWorld
{
    void FUN_142b4c870()
    {
        BSCullingGroup& group = DAT_146723810;
        DirectX::XMFLOAT4A* pPlane = group.pCullingPlanes;

        for (int remaining = 5; 0 <= remaining; --remaining)
        {
            FUN_14064ac40(pPlane);
            ++pPlane;
        }

        // Every culling arena starts out empty with its tail pointing at its own head.
        group.kP1SubGroupA.ppTail = &group.kP1SubGroupA.pHead;
        group.kP1SubGroupA.pHead = nullptr;
        group.kP1SubGroupA.pCurr = nullptr;
        group.kP1SubGroupA.pAvail = nullptr;
        group.kP1SubGroupA.pCurrAddPos = nullptr;
        group.kP1SubGroupA.pCurrHeadPos = nullptr;
        group.kP1SubGroupA.Size = 0;
        group.kNodeCuller.ppTail = &group.kNodeCuller.pHead;
        group.kNodeCuller.pHead = nullptr;
        group.kNodeCuller.pCurr = nullptr;
        group.kNodeCuller.pAvail = nullptr;
        group.kNodeCuller.pCurrAddPos = nullptr;
        group.kNodeCuller.pCurrHeadPos = nullptr;
        group.kNodeCuller.Size = 0;
        group.pCurN = nullptr;
        group.kP1GeomCuller.pHead = nullptr;
        group.kP1GeomCuller.ppTail = &group.kP1GeomCuller.pHead;
        group.kP1GeomCuller.pCurr = nullptr;
        group.kP1GeomCuller.pAvail = nullptr;
        group.kP1GeomCuller.pCurrAddPos = nullptr;
        group.kP1GeomCuller.pCurrHeadPos = nullptr;
        group.kP1GeomCuller.Size = 0;
        group.pCurP1 = nullptr;
        group.kP2GeomCuller.pHead = nullptr;
        (&group.kP2GeomCuller.ppTail)[0] = &group.kP2GeomCuller.pHead;
        (&group.kP2GeomCuller.pCurr)[0] = nullptr;
        group.kP2GeomCuller.pAvail = nullptr;
        group.kP2GeomCuller.pCurrAddPos = nullptr;
        group.kP2GeomCuller.pCurrHeadPos = nullptr;
        group.kP2GeomCuller.Size = 0;
        group.pCurP2 = nullptr;
        group.pCompoundFrustum = nullptr;
        group.pCamera = nullptr;
        group.bUseExistingVis = false;
        group.bCallFadeNodeOnVisible = false;
        group.bIgnorePrecull = false;
        FUN_142936bcc(FUN_142c09bf0);
    }
}
}   // namespace f4m_142b4c870

// @f4 0x142b4c990
namespace f4m_142b4c990 {
void FUN_142936bcc(void (*)());
void FUN_142c09c40();

void FUN_142b4c990()
{
    FUN_142936bcc(FUN_142c09c40);
}
}   // namespace f4m_142b4c990

// @f4 0x142b4c9a0
namespace f4m_142b4c9a0 {
void FUN_142936bcc(void (*)());
void FUN_142c09c60();

void FUN_142b4c9a0()
{
    FUN_142936bcc(FUN_142c09c60);
}
}   // namespace f4m_142b4c9a0

// @f4 0x142b4c9b0
namespace f4m_142b4c9b0 {
void FUN_142936bcc(void (*)());
void FUN_142c09c80();

void FUN_142b4c9b0()
{
    FUN_142936bcc(FUN_142c09c80);
}
}   // namespace f4m_142b4c9b0

// @f4 0x142b4c9c0
namespace f4m_142b4c9c0 {
void FUN_142936bcc(void (*)());
void FUN_142c09ca0();

void FUN_142b4c9c0()
{
    FUN_142936bcc(FUN_142c09ca0);
}
}   // namespace f4m_142b4c9c0

// @f4 0x142b4c9d0
namespace f4m_142b4c9d0 {
void FUN_142936bcc(void (*)());
void FUN_142c09cc0();

void FUN_142b4c9d0()
{
    FUN_142936bcc(FUN_142c09cc0);
}
}   // namespace f4m_142b4c9d0

// @f4 0x142b4c9e0
namespace f4m_142b4c9e0 {
void FUN_142936bcc(void (*)());
void FUN_142c09ce0();

void FUN_142b4c9e0()
{
    FUN_142936bcc(FUN_142c09ce0);
}
}   // namespace f4m_142b4c9e0

// @f4 0x142b4c9f0
namespace f4m_142b4c9f0 {
void FUN_142936bcc(void (*)());
void FUN_142c09d00();

void FUN_142b4c9f0()
{
    FUN_142936bcc(FUN_142c09d00);
}
}   // namespace f4m_142b4c9f0

// @f4 0x142b4ca00
namespace f4m_142b4ca00 {
void FUN_142936bcc(void (*)());
void FUN_142c09d20();

void FUN_142b4ca00()
{
    FUN_142936bcc(FUN_142c09d20);
}
}   // namespace f4m_142b4ca00

// @f4 0x142b4ca10
namespace f4m_142b4ca10 {
void FUN_142936bcc(void (*)());
void FUN_142c09d40();

void FUN_142b4ca10()
{
    FUN_142936bcc(FUN_142c09d40);
}
}   // namespace f4m_142b4ca10

// @f4 0x142b4ca90
namespace f4m_142b4ca90 {
void FUN_142936bcc(void (*)());
void FUN_142c09da0();

void FUN_142b4ca90()
{
    FUN_142936bcc(FUN_142c09da0);
}
}   // namespace f4m_142b4ca90

// @f4 0x142b4cb10
namespace f4m_142b4cb10 {
extern unsigned char DAT_146723a80[];
extern unsigned char DAT_146723a90[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09e10();

void FUN_142b4cb10()
{
    FUN_141b10fd0(DAT_146723a80);
    FUN_141b10d00(DAT_146723a90);
    FUN_142936bcc(FUN_142c09e10);
}
}   // namespace f4m_142b4cb10

// @f4 0x142b4cb40
namespace f4m_142b4cb40 {
extern unsigned char DAT_146723b48[];
extern unsigned char DAT_146723b58[];
extern unsigned char DAT_146723b60[];
extern unsigned char DAT_146723b70[];
extern void* DAT_146723b78;
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(int, int, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09e70();

void FUN_142b4cb40()
{
    FUN_141b10fd0(DAT_146723b48);
    FUN_141b10d00(DAT_146723b58);
    FUN_141b10fd0(DAT_146723b60);
    FUN_141b10d00(DAT_146723b70);
    DAT_146723b78 = CreateEventA(0, 0, 0, 0);
    FUN_142936bcc(FUN_142c09e70);
}
}   // namespace f4m_142b4cb40

// @f4 0x142b4cba0
namespace f4m_142b4cba0 {
extern char DAT_146723ab0[];
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_142c09f20(void);

// src: PC_PDB_2019 0x142b4cba0
namespace BSMTAManager {

// One JobData record's tail: the event handle that follows the two arrays.
typedef struct {
    char prefix[0x58];
    HANDLE event;       // +0x58 within the record
} JobEventSlot;

void dynamic_initializer_for_JobDataA() {
    int i = 2;
    char* job = DAT_146723ab0 - 0x38;
    do {
        FUN_141b10fd0(job + 0x28);
        FUN_141b10d00(job + 0x38);
        FUN_141b10fd0(job + 0x40);
        FUN_141b10d00(job + 0x50);
        ((JobEventSlot*)job)->event = CreateEventA(NULL, 0, 0, NULL);
        job += 0x38;
    } while (--i >= 0);
    atexit(FUN_142c09f20);
}
}
}   // namespace f4m_142b4cba0

// @f4 0x142b4cc10
namespace f4m_142b4cc10 {
class BSFixedString;

extern BSFixedString DAT_146723a58;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c09fd0();

// src: The initializer's string literal supplies the name.
void InitializeMTAFixedString()
{
    FUN_141b41d40(&DAT_146723a58, "MTA");
    FUN_142936bcc(FUN_142c09fd0);
}
}   // namespace f4m_142b4cc10

// @f4 0x142b4cc40
namespace f4m_142b4cc40 {
extern unsigned char DAT_146723a68[];
extern unsigned char DAT_146723a78[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c09fe0();

void FUN_142b4cc40()
{
    FUN_141b10fd0(DAT_146723a68);
    FUN_141b10d00(DAT_146723a78);
    FUN_142936bcc(FUN_142c09fe0);
}
}   // namespace f4m_142b4cc40

// @f4 0x142b4cf70
namespace f4m_142b4cf70 {
// src: reasoned name (thin registration thunk: forwards the address of a
// callback object/function to a registrar)
void FUN_142936bcc(void (*callback)());
void FUN_142c0a210();

void FUN_142b4cf70()
{
    FUN_142936bcc(FUN_142c0a210);
}
}   // namespace f4m_142b4cf70

// @f4 0x142b4cf80
namespace f4m_142b4cf80 {
void FUN_142936bcc(void (*)());
void FUN_142c0a230();

void FUN_142b4cf80()
{
    FUN_142936bcc(FUN_142c0a230);
}
}   // namespace f4m_142b4cf80

// @f4 0x142b4cf90
namespace f4m_142b4cf90 {
void FUN_142936bcc(void (*)());
void FUN_142c0a260();

void FUN_142b4cf90()
{
    FUN_142936bcc(FUN_142c0a260);
}
}   // namespace f4m_142b4cf90
