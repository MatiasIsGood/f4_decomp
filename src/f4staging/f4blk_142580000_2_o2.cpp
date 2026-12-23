// src/f4staging/f4blk_142580000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x142582250
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582250 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b7b8[];
extern void* DAT_14303b7f0[];
extern const char DAT_14303b7f8[];
extern void* DAT_14303b780[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_1425844a0();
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
        vtbl = DAT_14303b7b8;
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

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142582250 CallbackBind_t;
typedef BSPlatform::Fn_142582250 Fn_t;
extern BSPlatform::AsyncOp_142582250 FUN_1425e3c80(const BSPlatform::BaseCallback_142582250& cb);

namespace BSPlatform {

struct AccountMgr_142582250 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142582250* pPlatform;
    AccountMgr_142582250* pAccountMgr;
    uint64_t GetCategoriesListAsync(Fn_t aCallback);
};

// Submits GetCategoriesListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142582250
uint64_t BSModsManager::GetCategoriesListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_142582250 op = FUN_1425e3c80(CallbackBind_t(this, (void(*)())FUN_1425844a0));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142582250* pReq = new BSAsyncRequest_142582250(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b7f8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142582250
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582490
namespace f4m_142582490 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

struct CreationString_142582490
{
    char* data;
    uint16_t length, capacity;

    ~CreationString_142582490() throw()
    {
        char* p = data;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
            data = 0;
        }
    }
};

struct StringList_142582490 : public BSTArrayHeapAllocator
{
    BSTArrayBase elements;
};

struct Record_142582490
{
    uint8_t* info;                  // 0x00
    char pad[0x18];
    StringList_142582490 strings;   // 0x20
};

void FUN_14256f970(const StringList_142582490* source, StringList_142582490* destination);

int FUN_142582490(Record_142582490* self, StringList_142582490* list)
{
    int result = 0;
    CreationString_142582490* items = (CreationString_142582490*)list->data;
    if (items)
    {
        uint32_t count = list->elements.size;
        if (count)
        {
            uint64_t n = count;
            CreationString_142582490* e = items;
            do {
                e->~CreationString_142582490();
                ++e;
            } while (--n != 0);
        }
        list->Deallocate();
        list->elements.size = 0;
    }
    if (self->info && self->info[0xa])
        FUN_14256f970(&self->strings, list);
    else
        result = 6;
    return result;
}
}   // namespace f4m_142582490

// @f4 0x1425826c0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425826c0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b858[];
extern void* DAT_14303b7f0[];
extern const char DAT_14303b888[];
extern void* DAT_14303b820[];
}
extern bool FUN_1425b28d0(const void* acctMgr, bool flag);
extern void FUN_142583400();
extern void FUN_142584660();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_1425826c0;

struct AsyncOp_1425826c0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425826c0() {}
    AsyncOp_1425826c0(const AsyncOp_1425826c0& o) { FUN_1425ada40(this, (void*)&o); }
    ~AsyncOp_1425826c0() { FUN_142597100(this); }
};

struct CallbackSub_1425826c0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425826c0() : m00(0), m08(0) {}
};

struct BaseCallback_1425826c0 {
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
    CallbackSub_1425826c0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425826c0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425826c0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    ~BaseCallback_1425826c0() { vtbl = DAT_143038348; }
};

struct MidCallback_1425826c0 : public BaseCallback_1425826c0 {
    ~MidCallback_1425826c0() {
        vtbl = DAT_14303b820;
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425826c0 : public MidCallback_1425826c0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425826c0(void* obj, void (*handler)()) : MidCallback_1425826c0() {
        vtbl = DAT_14303b858;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425826c0 {
    const char* pData;
    BSFixedString_1425826c0() { FUN_141b41ca0(this); }
};

struct BSAsyncRequestBase_1425826c0 {
    void* vtbl;
    AsyncOp_1425826c0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425826c0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425826c0(const AsyncOp_1425826c0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425826c0() {}
};

struct BSAsyncRequest_1425826c0 : public BSAsyncRequestBase_1425826c0 {
    Fn_1425826c0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425826c0&& SetVtbl(Fn_1425826c0&& arCb) { vtbl = DAT_14303b7f0; return std::move(arCb); }
    BSAsyncRequest_1425826c0(const AsyncOp_1425826c0& arOp, Fn_1425826c0&& arCb)
        : BSAsyncRequestBase_1425826c0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425826c0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425826c0 CallbackBind_t;
typedef BSPlatform::Fn_1425826c0 Fn_t;
extern BSPlatform::AsyncOp_1425826c0 FUN_1425e3be0(const BSPlatform::BaseCallback_1425826c0& cb);

namespace BSPlatform {

struct AccountMgr_1425826c0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_1425826c0* pPlatform;
    AccountMgr_1425826c0* pAccountMgr;
    uint64_t GetBlacklistAsync(Fn_t aCallback);
};

// Submits GetBlacklistAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425826c0
uint64_t BSModsManager::GetBlacklistAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425826c0 op = FUN_1425e3be0(CallbackBind_t(this, (void(*)())FUN_142584660));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425826c0* pReq = new BSAsyncRequest_1425826c0(op, std::move(aCallback));
            FUN_142576fb0(pPlatform, uiReqId, pReq);
            FUN_1425c31e0(uiReqId, DAT_14303b888);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425826c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425828f0
namespace f4m_1425828f0 {
namespace bnet
{
    enum Platform
    {
        Platform_Unknown = 0
    };

    // A small array with inline storage: the heap block is in use when its two pointers differ.
    struct PlatformArray
    {
        Platform* pHeapBegin;        // 0x00
        Platform* pHeapEnd;          // 0x08
        unsigned long long uiUnk10;  // 0x10
        unsigned long long uiSize;   // 0x18
        Platform kInline[1];         // 0x20

        const Platform* data() const { return pHeapBegin != pHeapEnd ? pHeapBegin : kInline; }
        const Platform* begin() const { return data(); }
        const Platform* end() const { return pHeapBegin != pHeapEnd ? pHeapBegin + uiSize : kInline + uiSize; }
    };

    struct UgcContent
    {
        char cUnk0000[0x20d8];
        PlatformArray kPlatforms;  // 0x20D8
    };
}

namespace BSPlatform
{
    class BSModsManager
    {
    public:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
    };
}

unsigned int FUN_1425de000();

// src: PC_PDB_2019 0x1425828f0
bool BSPlatform::BSModsManager::IsValidForCurrentPlatform(const bnet::UgcContent& arContent)
{
    bool bValid = false;
    for (const bnet::Platform* it = arContent.kPlatforms.begin(), *itEnd = arContent.kPlatforms.end(); it != itEnd; ++it)
    {
        const unsigned int uiPlatform = *it;
        if (uiPlatform == FUN_1425de000())
        {
            bValid = true;
            break;
        }
    }
    return bValid;
}
}   // namespace f4m_1425828f0

// @f4 0x142582990
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582990 {
// src: PC_PDB_2019 0x142582990
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int m_status;
  int m_code;
};

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};

class CreationId {
public:
  const char* c_str() const { return m_alt != m_data ? m_data : m_buffer; }

  const char* m_data;
  uint64_t unk08;
  const char* m_alt;
  uint64_t unk18;
  char m_buffer[0x40];
};

class UgcCreationResult {
public:
  uint64_t unk00;
  CreationId id;
};
}

extern const char DAT_142c4bb83[];

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSModsManager::OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const char*)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result;
      if (arHttpResponseInfo.m_status == 409 && arHttpResponseInfo.m_code == 13002)
        result = static_cast<BNetResult>(0x111);
      else if (arHttpResponseInfo.m_status == 400 && arHttpResponseInfo.m_code == 5001)
        result = static_cast<BNetResult>(0x112);
      else
        result = GetBNetResult(aeErrorCode);
      if (pTypedRequest->callback) {
        if (aspResult.get() && result == BNETRESULT_OK) {
          pTypedRequest->callback(result, aOperationId, aspResult.get()->id.c_str());
        } else {
          pTypedRequest->callback(result, aOperationId, DAT_142c4bb83);
        }
      }
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_142582990
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582ae0
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582ae0 {
// src: PC_PDB_2019 0x142582ae0
#define _VARIADIC_MAX 10

namespace bnet_std {
struct void_t {};
}

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int iStatus;  // 0x00
  int iCode;    // 0x04
};
}

namespace BSPlatform {

enum BNetResult { BNETRESULT_OK = 0, BNETRESULT_UGC_111 = 0x111, BNETRESULT_UGC_112 = 0x112 };

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();

  uint64_t unk08[7];  // 0x08
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;  // 0x40
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                   const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

inline BNetResult GetUGCResult(bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo) {
  if (!aeError)
    return BNETRESULT_OK;
  if (arInfo.iStatus == 409 && arInfo.iCode == 9000)
    return BNETRESULT_UGC_111;
  if (arInfo.iStatus == 400 && arInfo.iCode == 5001)
    return BNETRESULT_UGC_112;
  return GetBNetResult(aeError);
}

void BSModsManager::OnUpdateUGC(uint64_t aOperationId, bnet_std::void_t&& aResult, bnet::BNetError aeErrorCode,
                                const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult eResult = GetUGCResult(aeErrorCode, arHttpResponseInfo);
      if (pTypedRequest->callback)
        pTypedRequest->callback(eResult, aOperationId);
    }
    pParent->DeleteRequest(aOperationId);
  }
}

}
}   // namespace f4m_142582ae0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582bf0
namespace f4m_142582bf0 {
class DynamicMemoryManagementPol;

template <class T, int N, class MemoryPolicy>
class BSStringT
{
public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// Layout only (the BSUserContent constructor and destructor are out of line).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

namespace bnet
{
    enum BNetError : unsigned __int64   // 64-bit: the game passes the full register on
    {
    };

    namespace _impl
    {
        template <class T> class StdAllocator;

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;
        };

        template <int N, bool B1, bool B2, class A>
        class FixedString
        {
        public:
            const char* c_str() const { return kHeap.pEnd != kHeap.pFirst ? kHeap.pFirst : aStorage; }

            HeapText kHeap;
            unsigned __int64 uiSize;
            char aStorage[N];   // inline text, used while no heap block is held
        };
    }

    // Only the leading members up to the one this function reads (layout from BSUserContent::SetContent).
    // Field names and the bool template arguments are guesses; the capacities follow from the offsets.
    class UgcContent
    {
    public:
        _impl::FixedString<16, false, false, _impl::StdAllocator<char> > m_contentId;     // guessed name
        _impl::FixedString<128, false, false, _impl::StdAllocator<char> > m_title;        // guessed name
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_description;  // guessed name
        _impl::FixedString<64, false, false, _impl::StdAllocator<char> > m_currencyId;    // guessed name and capacity
    };

    template <class T>
    class UniquePtr
    {
    public:
        T* operator->() const { return m_ptr; }
        T& operator*() const { return *m_ptr; }
        operator bool() const { return m_ptr != 0; }

        T* m_ptr;
        void (*m_deleter)(T*);
    };

    class HttpResponseInfo
    {
    public:
        int m_status;
        int m_code;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_serverMessage;
        _impl::FixedString<512, false, false, _impl::StdAllocator<char> > m_additionalInformation;
    };
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_RESULT_OK = 0,
        BNET_RESULT_WRONG_CURRENCY = 0x10d   // guessed name
    };

    BNetResult GetBNetResult(bnet::BNetError aeError);

    class BSUserContent
    {
    public:
        BSUserContent();
        ~BSUserContent();
        void SetContent(const bnet::UgcContent& arContent);

        // Layout from the constructor (0x14256cda0) and SetContent; names unknown.
        bool bUnknown00;            // meaning unknown
        BSString sUnknown08;        // meaning unknown
        BSString sUnknown18;        // meaning unknown
        BSString sUnknown28;        // meaning unknown
        BSString sUnknown38;        // meaning unknown
        BSString sUnknown48;        // meaning unknown
        unsigned int uiUnknown58;   // meaning unknown
        unsigned int uiUnknown5C;   // meaning unknown
        bool bUnknown60;            // meaning unknown
        bool bUnknown61;            // meaning unknown
        bool bUnknown62;            // meaning unknown
        BSString sUnknown68;        // meaning unknown
        unsigned __int64 uiUnknown78;   // meaning unknown
        unsigned int uiUnknown80;   // meaning unknown
        unsigned __int64 uiUnknown88;   // meaning unknown
        unsigned __int64 uiUnknown90;   // meaning unknown
        unsigned __int64 uiUnknown98;   // meaning unknown
        unsigned __int64 uiUnknownA0;   // meaning unknown
        unsigned int uiUnknownA8;   // meaning unknown
        BSString sUnknownB0;        // meaning unknown
        unsigned __int64 uiUnknownC0;   // meaning unknown
        BSTArray<void*> kUnknownC8;     // meaning and element type unknown
        BSTArray<void*> kUnknownE0;     // meaning and element type unknown
        BSTArray<void*> kUnknownF8;     // meaning and element type unknown
        BSTArray<void*> kUnknown110;    // meaning and element type unknown
        BSTArray<void*> kUnknown128;    // meaning and element type unknown
        BSTArray<void*> kUnknown140;    // meaning and element type unknown
    };

    class BSAsyncRequestBase
    {
    public:
        virtual ~BSAsyncRequestBase();

        // From the destructor (0x142593e80): a bnet Observer starts at 0x08 and a BSFixedString sits at 0x30.
        unsigned __int64 uiUnknown08;   // meaning unknown
        unsigned __int64 uiUnknown10;   // meaning unknown
        unsigned __int64 uiUnknown18;   // meaning unknown
        unsigned __int64 uiUnknown20;   // meaning unknown
        unsigned __int64 uiUnknown28;   // meaning unknown
        unsigned __int64 uiUnknown30;   // meaning unknown
        unsigned __int64 uiUnknown38;   // meaning unknown
    };

    // src: RTTI BSAsyncRequest<std::function<...> >
    template <class Callback>
    class BSAsyncRequest : public BSAsyncRequestBase
    {
    public:
        Callback kCallback;   // guessed name
    };

    class BSBethesdaPlatform
    {
    public:
        bool DeleteRequest(unsigned __int64 auiRequestId);

    private:
        friend class BSModsManager;
        BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;
    };

    class BSBNetLogger
    {
    public:
        static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
                                             const bnet::HttpResponseInfo& arHttpResponseInfo);
    };

    class BSBNetAccountManager;

    class BSModsManager
    {
    private:
        void OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                      bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

        BSBethesdaPlatform* pParent;
        BSBNetAccountManager* pAccountManager;
    };
}

const char* FUN_14259f540();   // BSPlatform::GetVirtualCurrencyId (not bound in the symbol map)

namespace BSPlatform
{
    typedef std::function<void (BNetResult, unsigned __int64, const BSUserContent&)> UGCCallback;

    // src: PC_PDB_2019 0x142582bf0
    void BSModsManager::OnGetUGC(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcContent>&& aspResult,
                                 bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
    {
        BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
        BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId);
        if (pRequestBase) {
            BSAsyncRequest<UGCCallback>* pRequest = dynamic_cast<BSAsyncRequest<UGCCallback>*>(pRequestBase);
            if (pRequest) {
                BNetResult eResult = GetBNetResult(aeErrorCode);
                BSUserContent userContent;
                if (aspResult && eResult == BNET_RESULT_OK) {
                    if (_stricmp(aspResult->m_currencyId.c_str(), FUN_14259f540()) == 0)
                        userContent.SetContent(*aspResult);
                    else
                        eResult = BNET_RESULT_WRONG_CURRENCY;
                }
                if (pRequest->kCallback)
                    pRequest->kCallback(eResult, aOperationId, userContent);
            }
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_142582bf0

// @f4 0x142582d50
namespace f4m_142582d50 {
namespace BSPlatform
{
    enum BNetResult { kBNetResult_Success = 0 };
}

struct BSAsyncRequestBase_142582d50
{
    virtual ~BSAsyncRequestBase_142582d50();
    unsigned long long requestID, unk10, unk18, unk20, unk28, unk30, unk38;
};

template <class Callback>
struct BSAsyncRequest_142582d50 : BSAsyncRequestBase_142582d50
{
    virtual ~BSAsyncRequest_142582d50();
    Callback callback;
};

typedef BSAsyncRequest_142582d50<std::function<void(BSPlatform::BNetResult, unsigned long long)> > ResultRequest;

extern "C" const unsigned char DAT_1438adda0[];   // source type descriptor
extern "C" const unsigned char DAT_1438ade50[];   // target type descriptor
extern "C" void* FUN_142936c62(void* source, long vfdelta, const void* srctype,
                               const void* targettype, int flags);
extern "C" void FUN_1425c34b0(unsigned long long id, void* response, void* extra);
extern "C" BSAsyncRequestBase_142582d50* FUN_142577070(void* manager, unsigned long long id);
extern "C" BSPlatform::BNetResult FUN_14259c010(void* response);
extern "C" void FUN_142576b30(void* manager, unsigned long long id);

struct RequestOwner_142582d50
{
    void* manager;
};

void FUN_142582d50(RequestOwner_142582d50* a_self, unsigned long long a_id, void* a_unused,
                   void* a_response, void* a_extra)
{
    FUN_1425c34b0(a_id, a_response, a_extra);
    BSAsyncRequestBase_142582d50* base = FUN_142577070(a_self->manager, a_id);
    if (base) {
        ResultRequest* request = (ResultRequest*)FUN_142936c62(base, 0, (const void*)DAT_1438adda0,
                                                              (const void*)DAT_1438ade50, 0);
        if (request) {
            BSPlatform::BNetResult result = FUN_14259c010(a_response);
            if (request->callback) {
                request->callback(result, a_id);
            }
        }
        FUN_142576b30(a_self->manager, a_id);
    }
}
}   // namespace f4m_142582d50

// @f4 0x142582e20
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582e20 {
#define _VARIADIC_MAX 10

namespace bnet
{
enum BNetError : unsigned __int64
{
    Success = 0
};

class HttpResponseInfo;
class IUgcUploader;

class UgcChunkUploadResult
{
public:
    enum Status
    {
        Completed = 0,
        WaitingForNextChunk = 1,
        Cancelled = 2
    };

    Status GetStatus() const { return m_status; }

    BNetError FUN_1425e0430(const unsigned char* apChunk, unsigned __int64 auiChunkSize);

    IUgcUploader* m_uploader;
    Status m_status;
    unsigned __int64 m_lastChunkId;
    unsigned __int64 m_uploadId;
    void* m_uploaderMutex;
};

template <class T>
class UniquePtr
{
public:
    T* get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }

    T* m_ptr;
    void (*m_deleter)(T*);
};
}

namespace BSPlatform
{
enum BNetResult
{
    BNET_SUCCESS = 0,
    BNET_UNKNOWN_ERROR = 4,
    BNET_CANCELLED = 15,
    BNET_CONTENT_BUFFER_ERROR = 0x119
};

class BSBNetAccountManager;
class BSModsManager;
class BSStorage;

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

template <class TFunc>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    TFunc callback;
};

class BSUploadRequest : public BSAsyncRequest<std::function<void __cdecl(BNetResult, unsigned __int64)> >
{
public:
    bool PrepareNextChunk();

    std::unique_ptr<BSStorage, std::default_delete<BSStorage> > upSource;
    unsigned __int64 uiUploadDataSize;
    std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]> > upChunkBuffer;
    unsigned __int64 uiCurrentChunkSize;
    unsigned __int64 uiTotalChunks;
    unsigned __int64 uiTotalBytesUploaded;
    unsigned __int64 uiTotalChunksUploaded;
};

class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 auiRequestId);

private:
    BSAsyncRequestBase* GetRequest(unsigned __int64 auiRequestId) const;

    friend class BSModsManager;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeErrorCode);

template <class TChar, int IMaxLen, template <class, class> class TMgmt>
class BSStringT;

template <class TChar, class TMaxLen>
class DynamicMemoryManagementPol;

class BSModsManager
{
public:
    BSModsManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);
    ~BSModsManager();

private:
    void OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);

public:
    BSBethesdaPlatform* pParent;
    BSBNetAccountManager* pAccountManager;
    unsigned __int64 uiUploadBufferSize;
    unsigned __int64 uiDownloadBufferSize;
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> CachedCategories;
};
}

// src: PC_PDB_2019 0x142582e20
void BSPlatform::BSModsManager::OnUploadBinaryData(unsigned __int64 aOperationId, bnet::UniquePtr<bnet::UgcChunkUploadResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

    if (BSAsyncRequestBase* pRequestBase = pParent->GetRequest(aOperationId))
    {
        BSUploadRequest* pRequest = dynamic_cast<BSUploadRequest*>(pRequestBase);
        if (aspResult.get() && pRequest)
        {
            if (aeErrorCode == bnet::Success)
            {
                bnet::UgcChunkUploadResult::Status status = aspResult->GetStatus();
                if (status == bnet::UgcChunkUploadResult::WaitingForNextChunk)
                {
                    if (pRequest->PrepareNextChunk())
                    {
                        aspResult->FUN_1425e0430(pRequest->upChunkBuffer.get(), pRequest->uiCurrentChunkSize);
                        return;
                    }
                    if (pRequest->callback)
                        pRequest->callback(BNET_CONTENT_BUFFER_ERROR, aOperationId);
                }
                else
                {
                    BNetResult result = BNET_SUCCESS;
                    if (status != bnet::UgcChunkUploadResult::Completed)
                    {
                        // Q14: test != Cancelled so the cmovne loads BNET_CANCELLED then BNET_UNKNOWN_ERROR
                        result = (status != bnet::UgcChunkUploadResult::Cancelled) ? BNET_UNKNOWN_ERROR : BNET_CANCELLED;
                    }
                    if (pRequest->callback)
                        pRequest->callback(result, aOperationId);
                }
                // Q14: delete in each finishing branch so this stays in r14 and the status callback keeps r8-before-edx order
                pParent->DeleteRequest(aOperationId);
            }
            else
            {
                if (pRequest->callback)
                    pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
                pParent->DeleteRequest(aOperationId);
            }
        }
        else if (pRequest)
        {
            if (pRequest->callback)
                pRequest->callback(GetBNetResult(aeErrorCode), aOperationId);
            pParent->DeleteRequest(aOperationId);
        }
    }
}
}   // namespace f4m_142582e20
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582fb0
namespace f4m_142582fb0 {
extern const char DAT_142c4bb83[];
extern const uint64_t DAT_143049710;

namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
  T *m_ptr;
  void (*m_deleter)(T *);
  T *operator->() const { return m_ptr; }
};
class IDownloader;
namespace _impl {
class SharedMutex;
}
class FileChunk {
public:
  IDownloader *m_fileDownloader;
  _impl::SharedMutex *m_fileDownloaderMutex;
  unsigned char *m_buffer;
  uint64_t m_bytesRead;
  uint64_t m_bytesToRead;
  bool m_chunkRequested;
  bool IsLast() const {
    if (m_bytesToRead == DAT_143049710)
      return m_bytesRead == 0;
    return m_bytesToRead == 0;
  }
};
} // namespace bnet

extern uint64_t FUN_1425de0f0(bnet::FileChunk *, unsigned char *, uint64_t);

namespace BSStorageDefs {
enum ErrorCode {};
enum SeekMode {};
} // namespace BSStorageDefs
class BSStorage {
public:
  virtual ~BSStorage();
  virtual uint64_t GetSize() const;
  virtual uint64_t GetPosition() const;
  virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
  virtual BSStorageDefs::ErrorCode Read(uint64_t, unsigned char *) const;
  virtual BSStorageDefs::ErrorCode Write(uint64_t length,
                                         const unsigned char *data);
};

namespace BSPlatform {
enum BNetResult { kSuccess = 0, kWriteFailed = 276 };
BNetResult GetBNetResult(bnet::BNetError);
class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t, bnet::BNetError,
                                       const bnet::HttpResponseInfo &);
};
class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  unsigned char asyncProxy[32];
  int64_t iCreateTime;
  BSFixedString sName;
  unsigned uNameCrc32;
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
  Callback callback;
};
class BSDownloadRequest
    : public BSAsyncRequest<
          std::function<void(BNetResult, uint64_t, const char *)>> {
public:
  std::unique_ptr<unsigned char[]> upBuffer;
  uint64_t uiBufferSize;
  uint64_t uiDownloadSize;
  std::unique_ptr<BSStorage> upStorageOut;
  struct {
    char *pString;
    unsigned short sLen, sMaxLen;
  } sFileName;
  const char *GetFileName() const {
    return sFileName.pString ? sFileName.pString : DAT_142c4bb83;
  }
};
class BSBethesdaPlatform {
  friend class BSModsManager;
  BSAsyncRequestBase *GetRequest(uint64_t) const;

public:
  bool DeleteRequest(uint64_t);
};
class BSModsManager {
  BSBethesdaPlatform *pParent;
  void OnDownloadBinaryData(uint64_t, bnet::UniquePtr<bnet::FileChunk> &&,
                            bnet::BNetError, const bnet::HttpResponseInfo &);
};

// src: PC_PDB_2019 0x142582fb0
void BSModsManager::OnDownloadBinaryData(
    uint64_t aOperationId, bnet::UniquePtr<bnet::FileChunk> &&aspResult,
    bnet::BNetError aeErrorCode,
    const bnet::HttpResponseInfo &arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode,
                                         arHttpResponseInfo);
  BSAsyncRequestBase *base = pParent->GetRequest(aOperationId);
  if (!base)
    return;
  BSDownloadRequest *request = dynamic_cast<BSDownloadRequest *>(base);
  if (!request)
    return;
  if (aeErrorCode == bnet::kSuccess && aspResult.m_ptr &&
      request->upStorageOut) {
    if (request->upStorageOut->Write(aspResult->m_bytesRead,
                                     aspResult->m_buffer) == 0) {
      if (aspResult->IsLast()) {
        request->upStorageOut.reset();
        if (request->callback)
          request->callback(kSuccess, aOperationId, request->GetFileName());
        pParent->DeleteRequest(aOperationId);
      } else {
        FUN_1425de0f0(aspResult.m_ptr, request->upBuffer.get(),
                      request->uiBufferSize);
      }
    } else {
      request->upStorageOut.reset();
      if (request->callback)
        request->callback(kWriteFailed, aOperationId, request->GetFileName());
      pParent->DeleteRequest(aOperationId);
    }
  } else {
    if (request->callback)
      request->callback(GetBNetResult(aeErrorCode), aOperationId,
                        request->GetFileName());
    pParent->DeleteRequest(aOperationId);
  }
}
} // namespace BSPlatform
}   // namespace f4m_142582fb0
