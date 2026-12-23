// src/f4staging/f4blk_1425c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include "BSTArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include <utility>

// @f4 0x1425c6430
namespace f4m_1425c6430 {
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void* DAT_143048bf8;

void FUN_141b0f450(char* apBuffer, uint32_t* apInitState);

static inline void* AllocateGameMemory(uint64_t auiSize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(auiSize, 0, false);
}

static inline void DeallocateGameMemory(void* apMemory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Deallocate(apMemory, false);
}

template <class T>
class DynamicMemoryManagementPol
{
};

template <class CharT, int Size, template <class> class MemPol>
class BSStringT
{
public:
    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t pad0c;

    ~BSStringT()
    {
        if (pData)
        {
            DeallocateGameMemory(pData);
            pData = 0;
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Release()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData)
        {
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }

    template <class U, class UAlloc>
    bool CopyTo(BSTArray<U, UAlloc>& arDest) const;
};

namespace BSPlatform
{
enum BNetResult
{
    kSuccess = 0,
    kError = 2,
    kDefault = 4,
    kNotInitialized = 6
};

class BSBethesdaPlatform
{
public:
    uint64_t unk00;
    uint16_t unk08;
    bool bInitialized;

private:
    BNetResult FlushRequest(uint64_t auiRequestID);

    friend class BSCreationClubManager;
};

class BSBNetAccountManager;

struct CategoriesCapture
{
    BNetResult& rResult;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& rCategoriesOut;

    CategoriesCapture(
        BNetResult& arResult,
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut)
        : rResult(arResult)
        , rCategoriesOut(arCategoriesOut)
    {
    }
};

struct CategoriesCallbackImpl
{
    void* pVtable;
    CategoriesCapture capture;
    uint64_t unk18;

    CategoriesCallbackImpl(const CategoriesCapture& arCapture)
        : pVtable(&DAT_143048bf8)
        , capture(arCapture)
    {
    }
};

struct CallbackBase
{
    uint64_t space0;
    uint64_t space1;
    uint64_t space2;
    CategoriesCallbackImpl* pImpl;

    ~CallbackBase();

    static CategoriesCallbackImpl* AllocImpl(const CategoriesCapture& arCapture)
    {
        void* pMem = AllocateGameMemory(sizeof(CategoriesCallbackImpl));
        if (!pMem)
            std::_Xbad_alloc();
        return ::new (pMem) CategoriesCallbackImpl(arCapture);
    }

    void Reset(const CategoriesCapture& arCapture)
    {
        pImpl = AllocImpl(arCapture);
    }
};

struct CategoriesCallback : public CallbackBase
{
    CategoriesCallback(const CategoriesCapture& arCapture)
    {
        Reset(arCapture);
    }

    CategoriesCallback(const CategoriesCallback&);
};

class BSCreationClubManager
{
public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;

    BNetResult GetCategoriesList(
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
        bool abUseCacheIfAvailable);
};
}

uint64_t FUN_1425c65c0(
    BSPlatform::BSCreationClubManager* apManager,
    BSPlatform::CategoriesCallback aCallback);

// src: PC_PDB_2019 0x1425c6430
BSPlatform::BNetResult BSPlatform::BSCreationClubManager::GetCategoriesList(
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut,
    bool abUseCacheIfAvailable)
{
    BNetResult eresult = kDefault;
    BSStringT<char, -1, DynamicMemoryManagementPol>* pData =
        static_cast<BSStringT<char, -1, DynamicMemoryManagementPol>*>(arCategoriesOut.data);
    BNetResult eReturn = kSuccess;
    if (pData)
    {
        uint32_t uiCount = arCategoriesOut.size;
        for (uint32_t i = 0; i < uiCount; ++i)
            pData[i].~BSStringT();
        arCategoriesOut.Deallocate();
        arCategoriesOut.size = 0;
    }

    if (pParent && pParent->bInitialized)
    {
        if (CachedCategories.size != 0 && abUseCacheIfAvailable)
        {
            CachedCategories.CopyTo(arCategoriesOut);
        }
        else
        {
            uint64_t uiRequest = FUN_1425c65c0(this, CategoriesCapture(eresult, arCategoriesOut));
            if (uiRequest != static_cast<uint64_t>(-1))
            {
                pParent->FlushRequest(uiRequest);
                eReturn = eresult;
            }
            else
            {
                eReturn = kError;
            }
        }
    }
    else
    {
        eReturn = kNotInitialized;
    }
    return eReturn;
}
}   // namespace f4m_1425c6430

// @f4 0x1425c65c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c65c0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_1430486c8[];
extern void* DAT_14303b7f0[];
extern void* DAT_14303b780[];
}
extern void FUN_1425c93c0();
extern void FUN_141b0f450(void* mgr, uint32_t* state);
extern void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool aligned);
extern void FUN_1425ada40(void* dstOp, void* srcOp);
extern void FUN_141b41ca0(void* str);
extern bool FUN_142576fb0(void* platform, uint64_t reqId, void* req);
extern void FUN_1425c31e0(uint64_t reqId, const char* name);
extern void FUN_142597100(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_142582250;

struct AsyncOp_142582250 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142582250() {}
    AsyncOp_142582250(const AsyncOp_142582250& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_142582250() { FUN_142597100(this); }
};

struct CallbackSub_142582250 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142582250() : m00(0), m08(0) {}
};

struct BaseCallback_142582250 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_142582250 s1;
    uint8_t pad48[0x200];
    CallbackSub_142582250 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_142582250()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_142582250() { vtbl = DAT_143038348; }
};

struct MidCallback_142582250 : public BaseCallback_142582250 {
    ~MidCallback_142582250() {
        vtbl = DAT_14303b780;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_142582250 : public MidCallback_142582250 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142582250(void* obj, void (*handler)()) : MidCallback_142582250() {
        vtbl = DAT_1430486c8;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142582250 {
    const char* pData;
    BSFixedString_142582250() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_142582250 {
    void* vtbl;
    AsyncOp_142582250 kOp;
    int64_t iTimestamp;
    BSFixedString_142582250 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142582250(const AsyncOp_142582250& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142582250() {}
};

struct BSAsyncRequest_142582250 : public BSAsyncRequestBase_142582250 {
    Fn_142582250 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142582250&& SetVtbl(Fn_142582250&& arCb) { vtbl = DAT_14303b7f0; return std::move(arCb); }
    BSAsyncRequest_142582250(const AsyncOp_142582250& arOp, Fn_142582250&& arCb)
        : BSAsyncRequestBase_142582250(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142582250 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind_142582250 CallbackBind_t;
typedef BSPlatform::Fn_142582250 Fn_t;
extern BSPlatform::AsyncOp_142582250 FUN_1425e4030(const BSPlatform::BaseCallback_142582250& cb);

namespace BSPlatform {

struct AccountMgr_142582250 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142582250* pPlatform;
    AccountMgr_142582250* pAccountMgr;
    uint64_t GetCategoriesListAsync_1425c65c0(Fn_t aCallback);
};

uint64_t BSModsManager::GetCategoriesListAsync_1425c65c0(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_142582250 op = FUN_1425e4030(CallbackBind_t(this, (void(*)())FUN_1425c93c0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142582250* pReq = new BSAsyncRequest_142582250(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, "bnet::Ugc::ListCreationClubCategories");
        }
    }
    return uiReqId;
}

}
}   // namespace f4m_1425c65c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425c6800
namespace f4m_1425c6800 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager
{
public:
    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitState);
    friend class DynamicMemoryManagementPol;
};

class DynamicMemoryManagementPol
{
public:
    void Free(void* apMem)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, false);
    }
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pData)
        {
            Free(pData);
            pData = 0;
        }
    }

    CharT* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint32_t uiPad;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (data)
        {
            if (size)
            {
                T* items = static_cast<T*>(data);
                uint64_t count = size;
                do
                {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arTarget) const;
};

namespace BSPlatform
{

enum BNetResult
{
    BNET_RESULT_OK = 0,
    BNET_RESULT_FAILED = 6
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint8_t unk00[0x0a];
    uint8_t bInitialized;
};

class BSCreationClubManager
{
public:
    BNetResult GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const;

private:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};

// src: PC_PDB_2019 0x1425c6800
BNetResult BSCreationClubManager::GetCategoriesListCached(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arCategoriesOut) const
{
    arCategoriesOut.Clear();

    BNetResult eResult = BNET_RESULT_OK;
    if (!pParent || pParent->bInitialized == 0)
    {
        eResult = BNET_RESULT_FAILED;
    }
    else
    {
        CachedCategories.CopyTo(arCategoriesOut);
    }
    return eResult;
}

}
}   // namespace f4m_1425c6800
