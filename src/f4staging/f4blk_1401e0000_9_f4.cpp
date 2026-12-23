// src/f4staging/f4blk_1401e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1401e9080
namespace f4m_1401e9080 {
// src: PC_PDB_2019 0x1401e9080
class NiCamera;
class NiVisibleArray;
class NiAccumulator;
class BSShaderAccumulator {
public:
    char pad000[0x558];
    void* pShadowSceneNode;    // 558
    uint32_t uiRenderMode;     // 560
};
class NiAVObject;
struct BSGeometry {
    uint32_t UpdateShaderProperty();
};
class VatsEffectTarget {
public:
    void* pOwner;          // 00
    uint32_t capFlags;     // 08
    uint32_t pad0c;        // 0C
    void* data;            // 10
    char inlineStore[0x18];
    uint32_t count;        // 30
};
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) { pItem[0] = apItem; }
    T& operator*() const { return *pItem[0]; }
    T* operator->() const { return pItem[0]; }
    BSTArrayIterator& operator++()
    {
        ++pItem[0];
        return *this;
    }
    bool operator!=(const BSTArrayIterator& kOther) const { return pItem[0] != kOther.pItem[0]; }

    T* pItem[1];
};

struct TargetArray {
    typedef BSTArrayIterator<VatsEffectTarget*> iterator;
    iterator begin() { return iterator(!base.size ? 0 : (VatsEffectTarget**)alloc.data); }
    iterator end() { return iterator(!base.size ? 0 : (VatsEffectTarget**)alloc.data + base.size); }
    template <class F>
    int ForEach(F& func)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (func(*it) != 1)
                return 0;
        }
        return 1;
    }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
namespace BSGraphics {
enum SetRenderTargetMode { SRM_Zero = 0, SRM_Three = 3, SRM_Fifteen = 15 };
struct RenderTargetManager {
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void AcquireDepthStencil(int);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
    void ReleaseDepthStencil(int);
};
struct Renderer {
    void SetClearColor(float, float, float, float);
    void ClearColor();
    void Flush();
};
struct RenderState {
    uint32_t dirty;
    char pad0[0xa4];
    uint32_t f_a8;
    uint32_t f_ac;
    uint32_t pad1;
    uint32_t f_b4;
    char pad2[8];
    uint32_t f_c0;
};
struct GlobalContext {
    char pad[0x1b70];
    RenderState state;
};
}
struct BSShaderManager { static void SetRenderMode(unsigned int); };
struct BSShaderUtil { static void RenderScene(NiCamera*, BSShaderAccumulator*, bool); };
struct BSShaderProperty {
    enum EShaderPropertyFlag { Flag34 = 0x34, Flag3b = 0x3b, Flag40 = 0x40 };
    static bool SetFlagRecurse(NiAVObject*, EShaderPropertyFlag, bool, bool, EShaderPropertyFlag);
};
class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator*);
    char body[0x1a0 - 8];
};
class VatsEffectControl {
    static uint32_t RestoreOriginalSegments(VatsEffectTarget&);
public:
    static void RenderDebugMask(NiCamera*);
    static void RenderMask(NiCamera*);
};
extern BSSpinLock DAT_1458df5c0;
extern NiCamera* DAT_1458df5b0;
extern BSShaderAccumulator* DAT_1458df5b8;
extern BSGraphics::GlobalContext* DAT_1461ddc68;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::Renderer DAT_1461e0900;
extern bool DAT_1458df4c0;
extern bool DAT_1458df4c1;
extern bool DAT_1458df4c2;
extern bool DAT_1458df4c3;
extern bool DAT_1458df4c4;
extern TargetArray DAT_1458df4c8;
extern TargetArray DAT_1458df510;
extern void* DAT_146721b70;
extern __declspec(thread) BSGraphics::GlobalContext* DAT_146a8cb20;
extern int FUN_1401eac20(void*, VatsEffectTarget**);
extern int FUN_1401ead40(void*, VatsEffectTarget**);
extern void FUN_1401e9df0(NiCamera*, VatsEffectTarget*, BSCullingProcess*);
struct Lambda1 {
    int operator()(VatsEffectTarget*& apTarget) const { return FUN_1401eac20((void*)this, &apTarget); }
    NiCamera** camera;
    BSCullingProcess* culling;
};
struct Lambda2 {
    int operator()(VatsEffectTarget*& apTarget) const { return FUN_1401ead40((void*)this, &apTarget); }
    NiCamera** camera;
    BSCullingProcess* culling;
};
inline BSGraphics::RenderState* GetState()
{
    return DAT_146a8cb20 ? &DAT_146a8cb20->state : &DAT_1461ddc68->state;
}

void VatsEffectControl::RenderMask(NiCamera* apCamera)
{
    DAT_1458df5c0.Lock();
    NiCamera* pcamera;
    if (DAT_1458df5b0)
        pcamera = DAT_1458df5b0;
    else
        pcamera = apCamera;
    BSGraphics::RenderState* rs = GetState();
    if (rs->f_ac != 0 || rs->f_b4 != 0xff) {
        rs->dirty |= 4;
        rs->f_ac = 0;
        rs->f_b4 = 0xff;
    }
    rs = GetState();
    if (rs->f_a8 != 3) {
        rs->dirty |= 4;
        rs->f_a8 = 3;
    }
    if (DAT_1458df4c4) {
        DAT_14384fd30.SetCurrentRenderTarget(0, 15, BSGraphics::SRM_Zero);
        DAT_1461e0900.ClearColor();
        DAT_1461e0900.Flush();
        DAT_1458df4c4 = false;
    }
    if ((DAT_1458df4c0 || DAT_1458df4c2) && DAT_1458df4c8.base.size > 0) {
        if (!DAT_1458df4c1) {
            DAT_1461e0900.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            DAT_14384fd30.SetCurrentRenderTarget(0, 15, BSGraphics::SRM_Zero);
            DAT_14384fd30.AcquireDepthStencil(4);
            if (!DAT_1458df4c3)
                DAT_14384fd30.SetCurrentDepthStencilTarget(4, BSGraphics::SRM_Zero, 0, false);
            DAT_14384fd30.SetCurrentViewportDefault();
            DAT_1461e0900.Flush();
            BSCullingProcess culler(0);
            culler.SetAccumulator((NiAccumulator*)DAT_1458df5b8);
            DAT_1458df5b8->pShadowSceneNode = DAT_146721b70;
            BSShaderManager::SetRenderMode(0x23);
            DAT_1458df5b8->uiRenderMode = 0x23;
            rs = GetState();
            if (rs->f_c0 != 1) {
                rs->dirty |= 8;
                rs->f_c0 = 1;
            }
            Lambda1 la = { &pcamera, &culler };
            DAT_1458df4c8.ForEach(la);
            for (uint32_t i = 0; i < DAT_1458df510.base.size; ++i)
                FUN_1401e9df0(pcamera, ((VatsEffectTarget**)DAT_1458df510.alloc.data)[i], &culler);
            BSShaderUtil::RenderScene(pcamera, DAT_1458df5b8, true);
            BSShaderManager::SetRenderMode(0x21);
            DAT_1458df5b8->uiRenderMode = 0x21;
            Lambda2 lb = { &pcamera, &culler };
            DAT_1458df4c8.ForEach(lb);
            BSShaderUtil::RenderScene(pcamera, DAT_1458df5b8, true);
            {
                for (VatsEffectTarget* target : DAT_1458df4c8) {
                    for (uint32_t j = 0; j < target->count; ++j) {
                        NiAVObject** objs = (target->capFlags & 0x80000000) ? (NiAVObject**)&target->data : (NiAVObject**)target->data;
                        if (objs[j]) {
                            BSShaderProperty::SetFlagRecurse(objs[j], BSShaderProperty::Flag34, false, false, BSShaderProperty::Flag40);
                            BSShaderProperty::SetFlagRecurse(objs[j], BSShaderProperty::Flag3b, false, false, BSShaderProperty::Flag40);
                            ((BSGeometry*)objs[j])->UpdateShaderProperty();
                            RestoreOriginalSegments(*target);
                        }
                    }
                }
            }
            culler.SetAccumulator(0);
            rs = GetState();
            if (rs->f_c0 != 0) {
                rs->dirty |= 8;
                rs->f_c0 = 0;
            }
            DAT_14384fd30.ReleaseDepthStencil(4);
            DAT_14384fd30.SetCurrentDepthStencilTarget(1, BSGraphics::SRM_Three, 0, false);
            BSShaderManager::SetRenderMode(0);
        } else {
            RenderDebugMask(pcamera);
        }
    }
    DAT_1458df5c0.Unlock();
}
}   // namespace f4m_1401e9080

// @f4 0x1401e9a50
namespace f4m_1401e9a50 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    long DecRefCount() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0)
            DeleteThis();
        return remaining;
    }
};

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};

class NiAVObject : public NiRefObject {
};

class BSFixedString;
extern void FUN_141b41e60(BSFixedString*) throw();
class BSFixedString {
    const char* entry;
public:
    ~BSFixedString() { FUN_141b41e60(this); }
};

class SegmentMap;
extern void FUN_1401ec390(SegmentMap*) throw();
class SegmentMap {
    unsigned char tableState[40];
public:
    ~SegmentMap() { FUN_1401ec390(this); }
};

struct NamedSegment {
    unsigned char state[8];
    SegmentMap segment;
    BSFixedString name;
};

extern void FUN_141b10d00(BSTArrayBase*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();
extern bool FUN_141b10d50(BSTArrayBase*, void*, unsigned int, unsigned int) throw();
extern bool FUN_141b10f40(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int) throw();
extern const void* DAT_142c49db8[];
extern const void* DAT_142c4a948[];

struct ArrayFunctor {
    const void** vtable;
    void* allocator;
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    bool operator!=(T* apOther) const { return pItem != apOther; }
    BSTArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    T* pItem;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(unsigned int auiReserve) {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        ArrayFunctor functor = {DAT_142c49db8, static_cast<BSScrapArrayAllocator*>(this)};
        FUN_141b10d50(this, &functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            T* p = static_cast<T*>(data);
            if (size) {
                unsigned __int64 n = size;
                do {
                    p->~T();
                    ++p;
                } while (--n);
            }
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    BSTArrayIterator<T> begin() const {
        T* p = static_cast<T*>(data);
        if (!size)
            p = 0;
        return p;
    }
    T* end() const {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        if (data) {
            unsigned int n = size;
            T* p = static_cast<T*>(data);
            for (unsigned int i = 0; i < n; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
    void SetAllocSize(unsigned int auiNewAllocSize) {
        ArrayFunctor functor = {DAT_142c4a948, static_cast<BSTArrayHeapAllocator*>(this)};
        FUN_141b10f40(this, &functor, capacity, auiNewAllocSize, sizeof(T));
    }
};

class VatsEffectTarget {
public:
    struct GeometrySegmentState {
        NiPointer<NiRefObject> spGeometry;
        NamedSegment segment;
    };

    volatile long refCount;
    char pad008[0x70 - 8];
    BSTArray<GeometrySegmentState> GeometrySegments;
    char pad088[0xa0 - 0x88];
    bool bHighlighted;
};

typedef BSScrapArray<NiPointer<NiAVObject> > SegmentArray;

struct CollectSegmentsFunctor {
    SegmentArray* pTargetSegmentData;
};
extern int FUN_1401eba60(NiAVObject* apObject, CollectSegmentsFunctor& arFunctor);

struct EnableSegmentFunctor {
    VatsEffectTarget* pTarget;
    BSTArray<VatsEffectTarget::GeometrySegmentState>* pSegments;
    unsigned int* puidrawCount;
};
extern int FUN_1401ea3c0(EnableSegmentFunctor* apThis, NiPointer<NiAVObject>& arObject);

class VatsEffectControl {
    static unsigned int EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arCurrentObject);
};

// src: PC_PDB_2019 0x1401e9a50
unsigned int VatsEffectControl::EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arCurrentObject) {
    unsigned int uidrawCount = 0;
    SegmentArray targetSegmentData(4);
    CollectSegmentsFunctor collect = {&targetSegmentData};
    FUN_1401eba60(&arCurrentObject, collect);
    BSTArray<VatsEffectTarget::GeometrySegmentState>& segments = arTarget.GeometrySegments;
    segments.clear();
    if (arTarget.bHighlighted)
        segments.SetAllocSize(targetSegmentData.size);
    EnableSegmentFunctor enable = {&arTarget, &segments, &uidrawCount};
    BSTArrayIterator<NiPointer<NiAVObject> > it = targetSegmentData.begin();
    NiPointer<NiAVObject>* end = targetSegmentData.end();
    for (; it != end; ++it) {
        if (FUN_1401ea3c0(&enable, *it) != 1)
            break;
    }
    return uidrawCount;
}
}   // namespace f4m_1401e9a50
