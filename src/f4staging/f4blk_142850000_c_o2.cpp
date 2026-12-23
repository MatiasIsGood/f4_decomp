// src/f4staging/f4blk_142850000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x14285c3c0
namespace f4m_14285c3c0 {
struct ListNode_14285c3c0 {
    ListNode_14285c3c0* prev;
    ListNode_14285c3c0* next;
};

struct ListOwner_14285c3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    ListNode_14285c3c0* head;
    ListNode_14285c3c0* tail;
    uint32_t count;
    uint32_t unkD4;
    ListNode_14285c3c0* newNode;
    BSSpinLock lock;
    uint64_t unkE8;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t mode);

void FUN_14285c3c0(ListOwner_14285c3c0* owner)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, 0);

    ListNode_14285c3c0* node = owner->newNode;
    node->next = 0;
    node->prev = owner->head;

    if (owner->head != 0)
        owner->head->next = node;
    else
        owner->tail = node;

    ++owner->count;
    owner->head = node;
    owner->unkE8 = (uint64_t)node;

    if (lock != 0) {
        uint32_t previous = lock->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_14285c3c0

// @f4 0x14285c460
namespace f4m_14285c460 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14285c460
{
    explicit BSAutoLock_14285c460(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14285c460() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Table_14285c460
{
    void FUN_14285eff0(void* key, void* owner) throw();
};

struct Owner_14285c460
{
    void FUN_14285c460();

    char pad00[0xc0];
    Table_14285c460 table;          // 0xc0
    char padc1[0xe0 - 0xc1];
    BSSpinLock lock;                // 0xe0
    char pade8[8];                  // 0xe8
};

void Owner_14285c460::FUN_14285c460()
{
    BSAutoLock_14285c460 guard(&lock);
    table.FUN_14285eff0(pade8, this);
}
}   // namespace f4m_14285c460

// @f4 0x14285c740
namespace f4m_14285c740 {
class NiCamera {
  public:
    NiPoint3 GetAxis(int i) const {
        const NiPoint4 &axis = m_kWorld.m_Rotate.m_pEntry[i];
        NiPoint3 point = {axis.v.x, axis.v.y, axis.v.z};
        return point;
    }

    char objectData[0x70];
    NiTransform m_kWorld;
};

class NiFrustum {
  public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

namespace DirectX {
struct XMMATRIX {
    __m128 rows[4];

    __m128 transform(const __m128 &row) const {
        // Pair the Y and W products, then X and Z, before the final sum.
        return _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), rows[1]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xff), rows[3])),
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row, row, 0x00), rows[0]),
                       _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), rows[2])));
    }
};

inline XMMATRIX operator*(const XMMATRIX &a, const XMMATRIX &b) {
    XMMATRIX result = {{
        b.transform(a.rows[0]), b.transform(a.rows[1]),
        b.transform(a.rows[2]), b.transform(a.rows[3])
    }};
    return result;
}

struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
} // namespace DirectX

using DirectX::XMMATRIX;

class BSLight {
  public:
    void ComputeProjection(DirectX::XMFLOAT4X4A &, const NiCamera *, const NiFrustum &, bool) const;
};

namespace BSGraphics {
class State {
  public:
    void CalculateCameraViewProj(DirectX::XMMATRIX &, DirectX::XMMATRIX &, DirectX::XMMATRIX &,
                                 const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiFrustum &) const;
};
} // namespace BSGraphics

extern BSGraphics::State DAT_146541ef0;
extern const __m128 DAT_143098280, DAT_143098290, DAT_142c5aed0, DAT_1430957d0;

// src: PC_PDB_2019 0x14285c740
void BSLight::ComputeProjection(DirectX::XMFLOAT4X4A &aOutProj, const NiCamera *apCamera,
                                const NiFrustum &akFrustum, bool abParabolic) const {
    NiFrustum kfrustum = akFrustum;
    kfrustum.m_fBottom = akFrustum.m_fTop;
    kfrustum.m_fTop = akFrustum.m_fBottom;

    NiPoint3 forward = apCamera->GetAxis(0);
    NiPoint3 up = apCamera->GetAxis(1);
    NiPoint3 right = apCamera->GetAxis(2);
    XMMATRIX kview, kproj, kviewproj;
    DAT_146541ef0.CalculateCameraViewProj(kview, kproj, kviewproj, forward, up, right, kfrustum);
    if (kfrustum.m_bOrtho && !abParabolic) {
        // Map clip-space X and Y into texture coordinates.
        XMMATRIX bias;
        bias.rows[0] = DAT_143098280;
        bias.rows[1] = DAT_143098290;
        bias.rows[2] = DAT_142c5aed0;
        bias.rows[3] = DAT_1430957d0;
        kproj = kproj * bias;
    }

    // The view axes are right, up and forward.
    const NiPoint3 &position = apCamera->m_kWorld.m_Translate;
    const float cameraY = position.y;
    const float forwardY = forward.y;
    const float forwardX = forward.x;
    const float forwardZ = forward.z;
    float tz = forwardY * cameraY;
    tz += forwardX * position.x;
    tz = -(tz + forwardZ * position.z);
    const float tx = -(right.y * position.y + right.x * position.x + right.z * position.z);
    const float ty = -(up.y * position.y + up.x * position.x + up.z * position.z);
    kview.rows[3].m128_f32[0] = tx;
    kview.rows[3].m128_f32[1] = ty;
    kview.rows[3].m128_f32[2] = tz;

    XMMATRIX &result = *reinterpret_cast<XMMATRIX *>(&aOutProj);
    result = kview * kproj;
}
}   // namespace f4m_14285c740

// @f4 0x14285cb80
namespace f4m_14285cb80 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* p;
        iterator(T* ptr = 0) : p(ptr) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t i)
    {
        return static_cast<T*>(this->data)[i];
    }

    uint32_t Find(const T& item) const
    {
        uint32_t idx = ~0u;
        uint32_t n = size;
        for (uint32_t i = 0; i < n && idx == ~0u; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                idx = i;
        }
        return idx;
    }

    void RemoveAt(uint32_t idx)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, idx, idx + 1, size - idx - 1, sizeof(T));
            --size;
        }
    }

    void Remove(const T& item)
    {
        uint32_t idx = Find(item);
        if (idx != ~0u)
            RemoveAt(idx);
    }
};

class BSLight;
class NiNode;

struct Block64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

class BSPortalGraph
{
public:
    Block64 b0;
    uint64_t f40;
    uint64_t f48;
    uint32_t uiCount;
};

class BSMultiBoundNode
{
public:
    // 0x198 = 408 = 6 * 64 (384) + 3 * 8 (24)
    Block64 b0, b1, b2, b3, b4, b5;
    uint64_t f180, f188, f190;
    BSTArray<BSLight*> kLights;
};

class BSPortalSharedNode
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSTArray<BSLight*> kLights;
};

class BSPortal
{
public:
    // 0x140 = 320 = 5 * 64
    Block64 b0, b1, b2, b3, b4;
    BSPortalSharedNode* pSharedNode;
};

class BSLight : public NiRefObject
{
public:
    void RemoveFromPortalGraph();

    // 0x10..0xf0 = 224 bytes = 3 * 64 (192) + 4 * 8 (32)
    Block64 b0, b1, b2;
    uint64_t fD0, fD8, fE0, fE8;
    BSTArray<BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
};

// src: PC_PDB_2019 0x14285cb80
void BSLight::RemoveFromPortalGraph()
{
    if (pPortalGraph->uiCount > 0) {
        for (uint32_t i = 0; i < kMultiboundRooms.size; ++i) {
            BSMultiBoundNode* pRoom = kMultiboundRooms[i];
            if (pRoom && pRoom->kLights.size != 0)
                pRoom->kLights.Remove(this);
        }

        for (BSPortal* pPortal : kPortals) {
            if (pPortal && pPortal->pSharedNode && pPortal->pSharedNode->kLights.size != 0)
                {
                uint32_t idx = pPortal->pSharedNode->kLights.Find(this);
                if (idx != ~0u)
                    pPortal->pSharedNode->kLights.RemoveAt(idx);
            }
        }
    }
}
}   // namespace f4m_14285cb80

// @f4 0x14285cd80
namespace f4m_14285cd80 {
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
    void Set(const NiPoint3& center, float radius) {
        m_kCenter = center;
        m_fRadius = radius;
    }
};
class NiColorA { public: float r, g, b, a; };
class BSGeometry {
public:
    virtual ~BSGeometry();
    virtual void DeleteThis();
    long refCount;
    char sceneState[0x114];
    NiBound kModelBound;
};
class NiLight {
public:
    char lightData[0x150];
    NiBound ModelBound;
    void SetModelBound(const NiBound& bound) { ModelBound.Set(bound.m_kCenter, bound.m_fRadius); }
};
class BSShader;
class BSDFLightShader {
public:
    char shaderState[0x120];
    BSGeometry* spScreenShape;
    BSGeometry* spSphereShape;
    BSGeometry* spHemisphereShape;
    BSGeometry* spBoxShape;
};
extern BSShader* FUN_1427d4dd0(int);
extern void* FUN_140390340(void*, BSGeometry*);
extern bool FUN_141d0b3d0(void*);
extern void FUN_141d0b3b0(void*);
extern BSGeometry* FUN_14281ef00(float, float, float, unsigned short, NiColorA, bool);
extern char DAT_1461e0900[];
extern NiColorA DAT_143848ca0;

class BSLight {
public:
    enum eShape { None, Screen, Sphere, Hemisphere, Custom, Box, Cone };
    char transforms[0xa0];
    float fCenterAndHalfExtents[6];
    NiLight* spLight;
    char geometryLists[0x88];
    BSGeometry* spGeometry;
    char lightFlags[0x2d];
    bool bStencilVolume;
    bool bTemporary;
    eShape kShape;
    void SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                  float afParamHX, float afParamHY, float afParamHZ);
};

// src: PC_PDB_2019 0x14285cd80
void BSLight::SetShape(eShape aShape, float afParamX, float afParamY, float afParamZ,
                       float afParamHX, float afParamHY, float afParamHZ) {
    if (kShape == aShape) return;
    kShape = aShape;
    bStencilVolume = false;
    BSDFLightShader* shader = reinterpret_cast<BSDFLightShader*>(FUN_1427d4dd0(5));
    if (!shader) return;
    switch (kShape) {
    case Screen: FUN_140390340(&spGeometry, shader->spScreenShape); break;
    case Sphere: FUN_140390340(&spGeometry, shader->spSphereShape); break;
    case Hemisphere:
        FUN_140390340(&spGeometry, shader->spHemisphereShape);
        bStencilVolume = true;
        break;
    case Box:
        FUN_140390340(&spGeometry, shader->spBoxShape);
        fCenterAndHalfExtents[0] = afParamX;
        fCenterAndHalfExtents[1] = afParamY;
        fCenterAndHalfExtents[2] = afParamZ;
        fCenterAndHalfExtents[3] = afParamHX;
        fCenterAndHalfExtents[4] = afParamHY;
        fCenterAndHalfExtents[5] = afParamHZ;
        bStencilVolume = true;
        break;
    case Cone:
        if (FUN_141d0b3d0(DAT_1461e0900)) {
            FUN_140390340(&spGeometry, FUN_14281ef00(afParamX, afParamY, afParamZ, 18, DAT_143848ca0, false));
            spLight->SetModelBound(spGeometry->kModelBound);
            FUN_141d0b3b0(DAT_1461e0900);
        }
        bStencilVolume = true;
        break;
    case Custom: break;
    default:
        BSGeometry* previous = spGeometry;
        if (previous) {
            spGeometry = 0;
            if (!_InterlockedDecrement(&previous->refCount)) previous->DeleteThis();
        }
    }
}
}   // namespace f4m_14285cd80
