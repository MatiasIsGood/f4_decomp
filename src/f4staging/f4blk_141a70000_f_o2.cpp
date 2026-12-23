// src/f4staging/f4blk_141a70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141a7f0b0
namespace f4m_141a7f0b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    uint8_t m10;
    uint8_t m10_hi; // +0x10
    uint8_t pad12[0x2];
    int m14; // +0x14
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 DAT_143828480;
extern __m128 DAT_143828650;
extern unsigned char DAT_142e00b28[];

Object* FUN_141a7f0b0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142e00b28;
    apArg1->m10 = 0x1; apArg1->m10_hi = 0x1;
    apArg1->m14 = 0;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = DAT_143828650;
    apArg1->m40 = DAT_143828480;
    (&apArg1->m50)[0] = _mm_setzero_ps();
    apArg1->m60 = DAT_143828650;
    apArg1->m70 = DAT_143828480;
    return apArg1;
}
}   // namespace f4m_141a7f0b0

// @f4 0x141a7f110
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141a7f110 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkbLineDockingTarget141a7f110 {
public:
    virtual void getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam, float timeOffset,
                                    hkQsTransformf &dockedTransform);
    char m_pad[8];
    bool m_active;
    bool m_constrainRotation;
    float m_lineParam;
    hkQsTransformf m_endPointA;
    hkQsTransformf m_endPointB;
};

// src: PC_PDB_2019 0x141a7f110
void hkbLineDockingTarget141a7f110::getDockedTransform(const hkQsTransformf &undockedTransform, float blendParam,
                                                      float timeOffset, hkQsTransformf &dockedTransform) {
    if (m_active) {
        hkVector4f line;
        line.setSub(m_endPointB.m_translation, m_endPointA.m_translation);
        if (line.dot<3>(line).getReal() > 0.0f) {
            hkVector4f d;
            d.setSub(undockedTransform.m_translation, m_endPointA.m_translation);
            hkSimdFloat32 t = d.dot<3>(line) / line.dot<3>(line);
            float zero = 0.0f;
            float one = 1.0f;
            float tt = t.getReal();
            m_lineParam = hkMath::clamp(tt, zero, one);
        } else {
            m_lineParam = 0.0f;
        }
        hkSimdFloat32 t;
        t.setFromFloat(m_lineParam);
        dockedTransform.setInterpolate4(m_endPointA, m_endPointB, t);
        if (!m_constrainRotation) {
            dockedTransform.m_rotation = undockedTransform.m_rotation;
        }
    } else {
        dockedTransform = undockedTransform;
    }
}
}   // namespace f4m_141a7f110
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141a7f310
namespace f4m_141a7f310 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a7f310(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a7f310

// @f4 0x141a7f360
namespace f4m_141a7f360 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a7f360(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a7f360

// @f4 0x141a7f3b0
namespace f4m_141a7f3b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a7f3b0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a7f3b0

// @f4 0x141a7f410
namespace f4m_141a7f410 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a7f410(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a7f410

// @f4 0x141a7f470
namespace f4m_141a7f470 {
// src: PC_PDB_2019 0x141a7f470 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkbDockingTarget
{
public:
    hkbDockingTarget() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkbDockingTarget();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xf];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    hkbPlaneDockingTarget(hkVector4f const&);

    hkBool m_active;   // 10 hkBool
    hkVector4f m_plane;   // 20 hkVector4f
};

hkbPlaneDockingTarget::hkbPlaneDockingTarget(hkVector4f const& plane)
    : m_active(), m_plane(*(const __m128*)((const uint8_t*)&plane + 0x0))
{
}
}   // namespace f4m_141a7f470

// @f4 0x141a7f4a0
namespace f4m_141a7f4a0 {
class hkbDockingTarget : public hkReferencedObject
{
};

class hkbPlaneDockingTarget : public hkbDockingTarget
{
public:
    virtual void getDockedTransform(const hkQsTransformf& undockedTransform, float blendParam,
                                    float timeOffset, hkQsTransformf& dockedTransform);

private:
    hkBool m_active;
    hkVector4f m_plane;
};

// src: PC_PDB_2019 0x141a7f4a0
void hkbPlaneDockingTarget::getDockedTransform(const hkQsTransformf& undockedTransform,
                                              float, float, hkQsTransformf& dockedTransform)
{
    dockedTransform = undockedTransform;
    if (m_active)
    {
        hkVector4f& translation = dockedTransform.m_translation;
        hkVector4f projectedComponents;
        projectedComponents.setMul(translation, m_plane);
        hkVector4f normalSquares;
        normalSquares.setMul(m_plane, m_plane);
        const float normalLengthSquared = normalSquares.horizontalAdd<3>().getReal();
        const float projection = projectedComponents.horizontalAdd<3>().getReal();
        const float offset = (m_plane(3) - projection) / normalLengthSquared;
        const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_set1_ps(offset));
        translation.addMul(distance, m_plane);
        translation(3) = 1.0f;
    }
}
}   // namespace f4m_141a7f4a0

// @f4 0x141a7f530
namespace f4m_141a7f530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* FUN_141a7f530(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141a7f530

// @f4 0x141a7f540
namespace f4m_141a7f540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a7f540(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a7f540

// @f4 0x141a7f590
namespace f4m_141a7f590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a7f590(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a7f590

// @f4 0x141a7f5f0
namespace f4m_141a7f5f0 {
class hkaAnimationBinding;
class hkbAnimationBindingWithTriggers:public hkReferencedObject {public:hkRefPtr<hkaAnimationBinding> m_binding;};
class hkbAssetBundle;
class hkbAnimationBindingSet:public hkReferencedObject {public:
 hkArray<hkbAnimationBindingWithTriggers*,hkContainerHeapAllocator> m_bindings;
 hkArray<hkRefPtr<hkbAssetBundle>,hkContainerHeapAllocator> m_assetBundles;
};
class hkbBehaviorQueryUtils {public:static int getLoadedAnimations(hkbAnimationBindingSet const*,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>&);};
// src: PC_PDB_2019 0x141a7f5f0
int hkbBehaviorQueryUtils::getLoadedAnimations(hkbAnimationBindingSet const* abs,hkArray<hkbAnimationBindingWithTriggers const*,hkContainerHeapAllocator>& loadedAnimationsOut){
 int i=0;
 loadedAnimationsOut.clear();
 if(abs){
  loadedAnimationsOut.reserveExactly(abs->m_bindings.getSize());
  for(;i<abs->m_bindings.getSize();++i){
   hkbAnimationBindingWithTriggers const* const* bindings=abs->m_bindings.begin();
   if(bindings[i]->m_binding)loadedAnimationsOut.pushBack(bindings[i]);
  }
  
 }
 return loadedAnimationsOut.getSize();
}
}   // namespace f4m_141a7f5f0

// @f4 0x141a7f6e0
namespace f4m_141a7f6e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
    int m28;
};

extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7140(void*, void*, Object*, int, int);
void* FUN_1414d7200(void*, void*, int);

int FUN_141a7f6e0(Object2* apArg1, Object* apArg2)
{
    __int64 tmp;
    int result = 0;
    apArg2->m8 = 0;
    if (apArg1 != 0)
    {
        if (((int)(apArg2->mc & 0x3fffffff)) < apArg1->m28)
        {
            FUN_1414d7140(&tmp, DAT_14382a4d0, apArg2, apArg1->m28, 8);
        }
        if (apArg1->m28 > 0)
        {
            int cur = 0;
            __int64 cur2 = 0;
            do
            {
                void* value = (*(void**)((uint8_t*)apArg1->m20 + cur2));
                if (value != 0)
                {
                    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
                    {
                        FUN_1414d7200(DAT_14382a4d0, apArg2, 8);
                    }
                    ((void**)apArg2->m0)[(__int64)apArg2->m8] = value;
                    ++apArg2->m8;
                }
                cur = cur + 1;
                cur2 = cur2 + 8;
            } while ((cur) < apArg1->m28);
            result = apArg2->m8;
        }
        else
        {
            result = apArg2->m8;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}
}   // namespace f4m_141a7f6e0

// @f4 0x141a7f7c0
namespace f4m_141a7f7c0 {
struct NodeBehaviorPair {
    void* volatile m_node;
    void* m_behavior;
    NodeBehaviorPair(const NodeBehaviorPair& rhs_) : m_behavior(rhs_.m_behavior) {  }
    NodeBehaviorPair() {}
};

struct NodeInfoArray {
    NodeBehaviorPair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Node {
    uint8_t pad0[0x43];
    uint8_t m43;
    uint8_t pad44[0x43];
    uint64_t m88;
    uint64_t m90;
};

struct BehaviorGraph {
    uint8_t pad0[0xc0];
    void* m_c0;
};

struct OutArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StringMapOperations {};

struct CachedHashMap {
    uint8_t m_data[0x20];
};

extern unsigned char DAT_14382a4d0[];
extern unsigned char DAT_14382a4c8[];

void FUN_1418821c0(void*, void*, int, void*);
void FUN_1417c88c0(void*, StringMapOperations);
void* FUN_1417c8ad0(void*, void*);
__declspec(noalias) void FUN_1417c90b0(void*, void*, void*);
__declspec(noalias) void FUN_1414d7200(void*, OutArray*, int);
void FUN_1417c8ee0(void*, void*, void*);
void FUN_1417c8910(void*);

int FUN_141a7f7c0(BehaviorGraph* behavior, OutArray* out)
{
    int ret_p2;
    out->m_size = 0;
    if (behavior) {
      NodeInfoArray nodeInfos;
      nodeInfos.m_data = 0;
      nodeInfos.m_size = 0;
      (&nodeInfos.m_capacityAndFlags)[0] = 0x80000000;
      FUN_1418821c0(behavior->m_c0, behavior, 0, &nodeInfos);
    
    CachedHashMap assetLoadedMap;
    
    
    
    FUN_1417c88c0(&assetLoadedMap, StringMapOperations());
    
        int i = 0;
        if (i < nodeInfos.m_size)
        {
            do
            {
                Node* node = (Node*)nodeInfos.m_data[i].m_node;
                if ((*(decltype(node->m43)*)((char*)node + 0x43)) == 4) {
                    uint64_t name = node->m88 & 0xfffffffffffffffe;
                    if (name != 0) {
                          unsigned char valid;
                          void* d = FUN_1417c8ad0(&assetLoadedMap, (void *)(name));
                
                          FUN_1417c90b0(&assetLoadedMap, &valid, d);
                          if (valid == 0) {
                              int64_t name2 = (&node->m88)[0] & 0xfffffffffffffffe;
                              if ((&out->m_size)[0] == (out->m_capacityAndFlags & 0x3fffffff)) {
                                  FUN_1414d7200(DAT_14382a4d0, out, 8);
                              }
                              ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                              out->m_size++;
                              FUN_1417c8ee0(&assetLoadedMap, (void *)((&node->m88)[0] & 0xfffffffffffffffe), (void*)1);
                          }
                      } else {
                          uint64_t name = node->m90 & 0xfffffffffffffffe;
                        void* d = FUN_1417c8ad0(&assetLoadedMap, (void *)(name));
                        unsigned char valid;
                        FUN_1417c90b0(&assetLoadedMap, &valid, d);
                        if (valid == 0) {
                            {
                                uint64_t name2 = node->m90 & 0xfffffffffffffffe;
                            if (out->m_size == (out->m_capacityAndFlags & 0x3fffffff)) {
                                FUN_1414d7200(DAT_14382a4d0, out, 8);
                            }
                            ((uint64_t*)out->m_data)[(&out->m_size)[0]] = name2;
                        }
                    (&out->m_size)[0]++;
                            FUN_1417c8ee0(&assetLoadedMap, (void *)(node->m90 & 0xfffffffffffffffe), (void*)1);
                        }
                    }
                }
                i++;
            } while (i < (&nodeInfos.m_size)[0]);
    }
    FUN_1417c8910(&assetLoadedMap);
    nodeInfos.m_size = 0;
    if (nodeInfos.m_capacityAndFlags >= 0) {
        void** vtable = *(void***)DAT_14382a4c8;
        auto t4 = nodeInfos.m_capacityAndFlags;
        ((void (*)(void*, void*, int))vtable[4])(DAT_14382a4c8, nodeInfos.m_data, (t4 & 0x3fffffff) * 16);
    }
    auto t1 = out->m_size;
      { ret_p2 = (uint32_t)(t1); goto exit_p2;
}
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_141a7f7c0

// @f4 0x141a7f9e0
namespace f4m_141a7f9e0 {
struct Object;
struct Object2;
struct Object3;
struct NodeBehaviorPair;
struct Object4;
struct StackObj20;
struct hkStringMapOperations {};

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    uint8_t pad0[0xc0];
    void* mc0;
};

struct Object3
{
    uint8_t pad0[0x43];
    unsigned char m43;
    uint8_t pad44[0x4c];
    void* m90;
};

struct NodeBehaviorPair
{
    void* node;
    void* behavior;
};

struct StackObj20
{
    NodeBehaviorPair* m0;
    int m8;
    int mc;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4c8[];
extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);
void FUN_1417c88c0(void*, hkStringMapOperations);
void FUN_1417c8910(void*);
void* FUN_1417c8ad0(void*, unsigned __int64);
void FUN_1417c8ee0(void*, unsigned __int64, unsigned __int64);
void FUN_1417c90b0(void*, unsigned char*, void*);
void FUN_1418821c0(void*, void*, int, void*);

int FUN_141a7f9e0(Object2* behavior, Object* referencedAnimationsOut)
{
    StackObj20 nodeInfos;
    unsigned char animationNameMap[32];
    unsigned char isValidResult;
    Object3* node;
    unsigned __int64 animationName;
    int i;
    int cap;

    referencedAnimationsOut->m8 = 0;
    if (behavior != 0)
    {
        nodeInfos.m0 = 0;
        nodeInfos.m8 = 0;
        nodeInfos.mc = (int)0x80000000;
        FUN_1418821c0(behavior->mc0, behavior, 0, &nodeInfos);

        FUN_1417c88c0(animationNameMap, hkStringMapOperations());

        for (i = 0; i < nodeInfos.m8; i++)
        {
            node = (Object3*)nodeInfos.m0[i].node;
            if (node->m43 == 4)
            {
                void* found = FUN_1417c8ad0(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe);
                FUN_1417c90b0(animationNameMap, &isValidResult, found);
                if (isValidResult == 0)
                {
                    cap = referencedAnimationsOut->mc & 0x3fffffff;
                    animationName = ((unsigned __int64)node->m90) & 0xfffffffffffffffe;
                    if (referencedAnimationsOut->m8 == cap)
                    {
                        FUN_1414d7200(DAT_14382a4d0, referencedAnimationsOut, 8);
                    }
                    ((void**)referencedAnimationsOut->m0)[referencedAnimationsOut->m8] = (void*)animationName;
                    referencedAnimationsOut->m8 = referencedAnimationsOut->m8 + 1;
                    FUN_1417c8ee0(animationNameMap, ((unsigned __int64)node->m90) & 0xfffffffffffffffe, (unsigned __int64)1);
                }
            }
        }

        FUN_1417c8910(animationNameMap);
        cap = nodeInfos.mc;
        nodeInfos.m8 = 0;
        if (cap >= 0)
        {
            ((Object4*)DAT_14382a4c8)->vf4(nodeInfos.m0, (cap & 0x3fffffff) * 0x10);
        }
    }
    return referencedAnimationsOut->m8;
}
}   // namespace f4m_141a7f9e0

// @f4 0x141a7ffb0
namespace f4m_141a7ffb0 {
// hkbBehaviorQueryUtils::isNodeActive
// src: PC_PDB_2019 0x141a7ffb0

class hkbNode {
public:
    char pad00[0x38];    // 00
    hkStringPtr m_name;  // 38
};

struct hkbNodeInfo {
    void* m_unk00;    // 00
    hkbNode* m_node;  // 08
};

class hkbBehaviorGraph {
public:
    char pad000[0xE0];                    // 000
    hkArray<hkbNodeInfo*>* m_activeNodes; // 0E0
    char pad0E8[0xC2];                    // 0E8
    hkBool m_isActive;                    // 1AA
};

class hkbBehaviorQueryUtils {
public:
    static bool isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName);
};

bool hkbBehaviorQueryUtils::isNodeActive(const hkbBehaviorGraph* behavior, const char* nodeName)
{
    if (behavior != 0 && behavior->m_isActive) {
        const hkArray<hkbNodeInfo*>& activeNodes = *behavior->m_activeNodes;
        for (int i = 0; i < activeNodes.getSize(); ++i) {
            hkbNode* node = activeNodes[i]->m_node;
            if (node->m_name == nodeName) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141a7ffb0
