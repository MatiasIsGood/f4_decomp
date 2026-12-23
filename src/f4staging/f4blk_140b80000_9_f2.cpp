// src/f4staging/f4blk_140b80000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b89070
namespace f4m_140b89070 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
    bool operator==(const NiPoint3& p) const { return x == p.x && y == p.y && z == p.z; }
};
struct LocalMapBounds { NiPoint3 topLeft, topRight, bottomLeft; };
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
};
class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis() throw();
    long refCount;
    char nodeData[0x60-0xc];
    NiPoint3 translation;
};
struct NodePtr {
    NiNode* ptr;
    NodePtr() : ptr(0) {}
    ~NodePtr() throw() { NiNode* p = ptr; if (p && !_InterlockedDecrement(&p->refCount)) p->DeleteThis(); }
};
struct NiCamera {
    char cameraData[0x80];
    NiPoint3 up;
    float upW;
    NiPoint3 right;
    float rightW;
    NiPoint3 translate;
    char viewData[0x160-0xac];
    NiFrustum frustum;
};
class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetRotation();
    virtual void SetPosition();
    virtual void Update() throw();
    char stateData[0x50];
    NiCamera* camera;
};
class LocalMapRenderer {
public:
    char rendererData[0x1a0];
    TESCamera camera;
    ~LocalMapRenderer() throw();
    static void operator delete(void*) throw();
};
class NiTexture;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();
inline void LocalMapRenderer::operator delete(void* p) throw() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
}
extern void* FUN_140b88680() throw();
extern void FUN_140b8c1b0(void*, const LocalMapBounds&) throw();
extern NiTexture* FUN_1401dd040(LocalMapRenderer*, bool) throw();
extern bool FUN_14082e7c0(TESCamera*, NodePtr&) throw();
extern void* FUN_140b885e0() throw();
struct RenderedEvent {};
extern void FUN_140b8c4b0(void*, const RenderedEvent&) throw();
extern int DAT_1437812f8;
extern NiPoint3 DAT_145a67ef0, DAT_145a67f00, DAT_145a67f10;
extern const NiPoint3 DAT_145c08da0;
extern LocalMapRenderer* DAT_145a67eb8;
namespace nsPipboy_LocalMap {
// src: PC_PDB_2019 0x140b89070
void RenderCompanionLocalMap() throw()
{
    if (DAT_1437812f8 > 0) --DAT_1437812f8;
    if (!DAT_1437812f8) {
        DAT_1437812f8 = -1;
        LocalMapBounds bounds = { DAT_145a67ef0, DAT_145a67f00, DAT_145a67f10 };
        FUN_140b8c1b0(FUN_140b88680(), bounds);
    }
    if (DAT_145a67eb8 && DAT_1437812f8 == -1) {
        FUN_1401dd040(DAT_145a67eb8, false);
        NodePtr spcameraRoot;
        if (FUN_14082e7c0(&DAT_145a67eb8->camera, spcameraRoot)) {
            if (spcameraRoot.ptr->translation == DAT_145c08da0)
                DAT_145a67eb8->camera.Update();
            NiCamera* camera = DAT_145a67eb8->camera.camera;
            NiFrustum currFrustum = camera->frustum;
            NiPoint3 right = camera->right;
            NiPoint3 center = camera->translate;
            NiPoint3 up = camera->up;
            DAT_145a67ef0 = center + right * currFrustum.left + up * currFrustum.top;
            DAT_145a67f00 = center + right * currFrustum.right + up * currFrustum.top;
            DAT_145a67f10 = center + right * currFrustum.left + up * currFrustum.bottom;
        }
        FUN_140b8c4b0(FUN_140b885e0(), RenderedEvent());
        delete DAT_145a67eb8;
        DAT_145a67eb8 = 0;
        DAT_1437812f8 = 2;
    }
}
}
}   // namespace f4m_140b89070
