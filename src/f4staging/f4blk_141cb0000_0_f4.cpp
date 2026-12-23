// src/f4staging/f4blk_141cb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141cb0360
namespace f4m_141cb0360 {
extern int64_t * DAT_145c08f08;
extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void FUN_141cb0360(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;

    MemoryContextScope ctx0(0x2a);
    v3 = DAT_145c08f08;
    (*(void (**)(int64_t *, int64_t))(*v3 + 0xf8))(v3,*a1);
    a1 = (int64_t *)*a1;
    v3 = (int64_t *)*a2;
    if (v3 != a1) {
        if (a1 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(a1 + 1));
        }
        *a2 = (int64_t)a1;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    return;
}
}   // namespace f4m_141cb0360

// @f4 0x141cb0410
namespace f4m_141cb0410 {
extern int64_t * DAT_145c08f08;
extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void FUN_141cb0410(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = DAT_145c08f08;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*a1 + 200));
    v3 = (int64_t *)*a2;
    v4 = *(int64_t **)(*a1 + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *a2 = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace f4m_141cb0410

// @f4 0x141cb04d0
namespace f4m_141cb04d0 {
extern int64_t * DAT_145c08f08;
extern __declspec(thread) uint32_t DAT_146a8c9c0;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void FUN_141cb04d0(int64_t *a1,int64_t *a2)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = DAT_145c08f08;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*a1 + 200));
    v3 = (int64_t *)*a2;
    v4 = *(int64_t **)(*a1 + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *a2 = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace f4m_141cb04d0

// @f4 0x141cb0aa0
namespace f4m_141cb0aa0 {
// src: PC_PDB_2019 0x141cb0aa0

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject) {
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

class NiTexture : public NiRefObject {};

class lambda_renderer_141cb0aa0
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0();
    virtual void CreateTexture(NiTexture* apTexture);   // +0xf8
};

extern "C" lambda_renderer_141cb0aa0* DAT_145c08f08;

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        enum RequestAction { kNone = 0, kCreate = 1 };
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    struct EntryBase
    {
        char pad00[0x20];
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T data;   // +0x20
    };

    template <class E>
    struct RHandleType
    {
        E* pEntry;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiTexture> > EntryType;
        template <class F>
        bool DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate);
    };
}

namespace BSTextureDB { struct DBTraits; }

struct lambda_141cb0aa0
{
    NiTexture* operator()() const
    {
        DAT_145c08f08->CreateTexture(pTexture);
        return pTexture;
    }
    NiTexture* pTexture;
};

template <class Traits>
template <class F>
bool BSResource::EntryDB<Traits>::DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == EntryDBBaseUtil::kCreate) {
        NiPointer<NiTexture> spData;
        {
            MemoryContextScope kScope(0x2a);
            spData = arCreate();
        }
        arHandle.pEntry->data = spData;
        EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}

template bool BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<lambda_141cb0aa0>(const RHandleType<EntryType>&, const lambda_141cb0aa0&);
}   // namespace f4m_141cb0aa0

// @f4 0x141cb0ba0
namespace f4m_141cb0ba0 {
// src: PC_PDB_2019 0x141cb0ba0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_b977ca9ad0805a0c8373a66c37715ab1> >
// (the lambda's operator() is FUN_141cb04d0; the decorated name carries the lambda's hash, so FUN_ names stand in)

struct NiTextureRef
{
    virtual ~NiTextureRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                _InterlockedIncrement(&arOther.m_pObject->m_uiRefCount);
            m_pObject = arOther.m_pObject;
            if (pOld)
            {
                long lCount = _InterlockedExchangeAdd(&pOld->m_uiRefCount, -1) - 1;
                if (lCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase;
    enum RequestAction { RA_NONE = 0, RA_CREATE = 1 };
    struct EntryDBBaseUtil
    {
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };
    struct TextureEntry
    {
        uint8_t pad_00[0x20];
        NiPointer<NiTextureRef> data;   // 0x20
    };
    struct TextureHandle
    {
        TextureEntry* pEntry;
    };
}

struct TextureCreateLambda
{
    void* pCapture;
    // Q14: the lambda's operator() lives in the original unit, where the compiler sees that it only writes through
    // arData; the checker binds callees only by name, so it is declared here and noalias stands in for that knowledge.
    __declspec(noalias) void FUN_141cb04d0(NiPointer<NiTextureRef>& arData) const;
    __forceinline void operator()(NiPointer<NiTextureRef>& arData) const { FUN_141cb04d0(arData); }
};

struct TextureEntryDB
{
    bool FUN_141cb0ba0(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate);
};

bool TextureEntryDB::FUN_141cb0ba0(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction((BSResource::EntryBase*)arHandle.pEntry) == BSResource::RA_CREATE)
    {
        NiPointer<NiTextureRef> data;
        arCreate(data);
        arHandle.pEntry->data = data;
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase*)arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141cb0ba0
