// src/f4staging/f4blk_1424e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x1424e01c0
namespace f4m_1424e01c0 {
extern "C" void* FUN_1424acdf0(void* self);
extern "C" void FUN_1407578e0(void* a, void* b);
extern "C" void* FUN_1424acde0(void* self);
extern "C" void* FUN_140776520(void* self);
extern "C" void FUN_1403b1a00(void* self, void** a, void** b);
extern "C" void FUN_14074a3e0(void* self, uint32_t a);
extern "C" void* FUN_140153690(void* self, uint32_t a);
extern "C" void FUN_140153710(void* self, void* file);
extern "C" void FUN_14250ee20(void* self, void* a);
extern "C" void* DAT_1458d0af8;

struct Cls_1424e01c0 {
    uint8_t unk00[0x28];
    uint8_t unk28[0x08];
};

struct RefCounted_1424e01c0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" void FUN_1424e01c0(Cls_1424e01c0* self, void* arg)
{
    void* r14 = FUN_1424acdf0(&self->unk28);
    FUN_1407578e0(DAT_1458d0af8, r14);
    uint32_t ebp = *reinterpret_cast<uint32_t*>(r14);
    void* rax = FUN_1424acde0(&self->unk28);
    void* rcx = *reinterpret_cast<void**>(rax);
    void* r = FUN_140776520(rcx);
    if (r != nullptr) {
        void* slot1 = arg;
        if (arg != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1424e01c0*>(arg)->refCount);
        }
        void* slot0 = self;
        if (self != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1424e01c0*>(self)->refCount);
        }
        FUN_1403b1a00(r, &slot0, &slot1);
        void* p0 = slot0;
        if (p0 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1424e01c0*>(p0)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p0);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p0, 1);
            }
        }
        void* p1 = slot1;
        if (p1 != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1424e01c0*>(p1)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p1);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p1, 1);
            }
        }
    }
    FUN_14074a3e0(self, 0);
    FUN_14074a3e0(arg, ebp);
    void* file = FUN_140153690(self, 0xFFFFFFFFU);
    FUN_140153710(arg, file);
    void* edx;
    if (arg != nullptr) {
        edx = reinterpret_cast<uint8_t*>(arg) + 0x28;
    } else {
        edx = nullptr;
    }
    FUN_14250ee20(r14, edx);
}
}   // namespace f4m_1424e01c0

// @f4 0x1424e0590
namespace f4m_1424e0590 {
struct Shape;
struct Transform;

// Output of the separation query.
struct SeparationResult
{
    uint64_t feature;
    float distance;  // 0x08
    float pad0c;
};

void FUN_1424ca620(const Shape* from, const Shape* to, const Transform* transform, SeparationResult* result);

// Returns false when the first shape is separated from both others along the query direction.
bool FUN_1424e0590(const Shape* shape, const Shape* first, const Shape* second, const Transform* transform)
{
    bool overlaps = true;
    SeparationResult result;
    FUN_1424ca620(first, shape, transform, &result);
    if (result.distance > 0.0f)
    {
        FUN_1424ca620(shape, second, transform, &result);
        if (result.distance > 0.0f)
            overlaps = false;
    }
    return overlaps;
}
}   // namespace f4m_1424e0590

// @f4 0x1424e0820
namespace f4m_1424e0820 {
struct NavmeshInfo
{
    char m_pad0[0xF8];
    float fHeight;
};

struct NavmeshBuild
{
    char m_pad0[0xA8];
    NavmeshInfo** pNavmeshes;
    uint32_t uCapacity;
    char m_pad1[0x4];
    uint32_t uCount;
};

struct Cursor
{
    NavmeshInfo** pCur;
};

float FUN_1424e0820(NavmeshBuild** ppBuild)
{
    NavmeshBuild* pBuild = *ppBuild;
    float fMaxHeight = -FLT_MAX;
    NavmeshInfo** pEnd = 0;
    Cursor cur = { 0 };
    if (pBuild->uCount)
        cur.pCur = pBuild->pNavmeshes;
    if (pBuild->uCount)
        pEnd = pBuild->pNavmeshes + pBuild->uCount;
    for (; cur.pCur != pEnd; ++cur.pCur)
    {
        if ((*cur.pCur)->fHeight > fMaxHeight)
            fMaxHeight = (*cur.pCur)->fHeight;
    }
    return fMaxHeight;
}
}   // namespace f4m_1424e0820

// @f4 0x1424e0d70
namespace f4m_1424e0d70 {
// a portal between two navmeshes, collected by DynamicNavmesh::BuildThread::ConnectExternalPortals
struct ValidPortalLink
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float sortKey;   // +0x30
    uint32_t unk34;
};

// sorts the links by falling key
int FUN_1424e0d70(const ValidPortalLink& a, const ValidPortalLink& b)
{
    if (a.sortKey > b.sortKey)
        return -1;
    return b.sortKey > a.sortKey ? 1 : 0;
}
}   // namespace f4m_1424e0d70

// @f4 0x1424e0e60
namespace f4m_1424e0e60 {
struct Request_1424e0e60 {
    void* object;
    uint16_t first;
    uint16_t unused0A[3];
    uint32_t second;
    uint32_t unused14;
    void* third;
    uint16_t fourth;
    uint16_t unused22[3];
    uint32_t fifth;
};

void FUN_1424ad350(void* object, uint16_t first, uint32_t second, void* third, uint16_t fourth, uint32_t fifth);

// Unpacks the request record into the arguments of FUN_1424ad350.
void FUN_1424e0e60(const Request_1424e0e60* request)
{
    FUN_1424ad350(request->object, request->first, request->second, request->third, request->fourth, request->fifth);
}
}   // namespace f4m_1424e0e60
