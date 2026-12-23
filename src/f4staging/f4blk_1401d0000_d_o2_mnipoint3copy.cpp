// src/f4staging/f4blk_1401d0000_d_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x1401ddc10
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1401ddc10 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct NiNode;
struct TES;
struct TESObjectCELL;
struct GridCellArray;

struct NiNode
{
    void** vtbl;             // +0x0
    long refCount;           // +0x8
    uint8_t pad0c[0x24];
    NiTransform m_kLocal;    // +0x30
    uint8_t pad70[0x4c];
    float m_fBoundRadius;    // +0xbc
    uint8_t padc0[0x48];
    uint64_t m_uiFlags;      // +0x108
};

struct TESObjectCELL
{
    uint8_t pad0[0x44];
    uint8_t flags;           // +0x44
};

struct GridCellArray
{
    uint8_t pad0[0x10];
    uint32_t count;          // +0x10
};

struct TES
{
    uint8_t pad0[0x18];
    GridCellArray* grid;     // +0x18
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell; // +0x58
};

struct BuildOverlayFunctor
{
    NiNode* pparent;                // +0x0
    unsigned short ussampleDensity; // +0x8
    NiPoint3 minExtent;             // +0xc
    NiPoint3 maxExtent;             // +0x18
};

struct NiUpdateData
{
    float fTime;                    // +0x0
    void* pCamera;                  // +0x8
    uint32_t Flags;                 // +0x10
    uint32_t RenderObjects;         // +0x14
    uint32_t FadeNodeDepth;         // +0x18
};

struct LocalMapRenderer
{
    uint8_t pad0[0x1d8];
    NiPoint3 CameraMaxExtent;    // +0x1d8
    NiPoint3 CameraMinExtent;    // +0x1e4
    uint8_t pad1f0[0xb8];
    NiNode* spFogOfWarOverlay;   // +0x2a8
};

extern void* DAT_145aa4288;
void* FUN_1400f5350(void*);
void** FUN_1401d2d00(void*, uint32_t, uint32_t);
__declspec(noalias) int FUN_1401dfa20(BuildOverlayFunctor*, TESObjectCELL*);
NiNode* FUN_141b98920(void*, int);
void* FUN_141ba3be0(void*, void*);

void FUN_1401ddc10(LocalMapRenderer* apThis)
{
    if (apThis->spFogOfWarOverlay != 0)
        return;

    void* mem = MemoryManager::Instance().Allocate(0x140, 0x10, true);
    NiNode* node = mem != 0 ? (NiNode*)FUN_141b98920(mem, 0) : 0;
    NiNode* old = apThis->spFogOfWarOverlay;
    if (old != node)
    {
        if (node != 0)
            _InterlockedIncrement(&node->refCount);
        apThis->spFogOfWarOverlay = node;
        if (old != 0)
        {
            unsigned int count = (unsigned int)_InterlockedDecrement(&old->refCount);
            if (count == 0)
                ((void (*)(NiNode*))old->vtbl[1])(old);
        }
    }

    NiNode* overlay = apThis->spFogOfWarOverlay;
    overlay->m_uiFlags |= 0x800;
    overlay->m_fBoundRadius = 1.0f;

    TES* tes = (TES*)DAT_145aa4288;
    TESObjectCELL* cell = tes->currentCell;
    bool hasCell = cell != 0;
    BuildOverlayFunctor builder;
    builder.pparent = apThis->spFogOfWarOverlay;
    builder.ussampleDensity = hasCell ? 0x20 : 0x10;
    if (hasCell)
    {
        builder.minExtent = apThis->CameraMinExtent;
        builder.maxExtent = apThis->CameraMaxExtent;
    }
    if (cell != 0)
    {
        FUN_1401dfa20(&builder, cell);
    }
    else
    {
        GridCellArray* grid = tes->grid;
        int keep = 1;
        for (uint32_t y = 0; y < grid->count; ++y)
        {
            if (keep != 1)
                break;
            for (uint32_t x = 0; x < grid->count; ++x)
            {
                if (keep != 1)
                    break;
                TESObjectCELL* gridCell = *(TESObjectCELL**)FUN_1401d2d00(grid, y, x);
                if (gridCell != 0 && gridCell->flags == 8)
                    keep = FUN_1401dfa20(&builder, gridCell);
            }
        }
        if (keep == 1)
        {
            TESObjectCELL* sky = (TESObjectCELL*)FUN_1400f5350(tes);
            if (sky != 0 && sky->flags == 8)
                FUN_1401dfa20(&builder, sky);
        }
    }

    NiPoint3 translate = apThis->spFogOfWarOverlay->m_kLocal.m_Translate;
    translate.z = (apThis->CameraMinExtent.z + apThis->CameraMaxExtent.z) * 0.5f;
    apThis->spFogOfWarOverlay->m_kLocal.m_Translate = translate;

    NiUpdateData upd = { 0.0f, 0, 0, 0, 0 };
    FUN_141ba3be0(apThis->spFogOfWarOverlay, &upd);
}
}   // namespace f4m_1401ddc10
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
