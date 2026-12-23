// src/f4staging/f4blk_1425b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <functional>
#include <new>

// @f4 0x1425b7160
namespace f4m_1425b7160 {
namespace bnet {
enum BNetError : unsigned __int64 { kNoError = 0 };
class HttpResponseInfo;
class User;
}

namespace BSPlatform {

enum BNetResult { kResultOk = 0 };

class BSAsyncRequestBase
{
public:
    virtual ~BSAsyncRequestBase();
    char pad[0x38];
};

template <class F>
class BSAsyncRequest : public BSAsyncRequestBase
{
public:
    F callback;     // 0x58
};

class BSBNetAccountManager;
class BSBethesdaPlatform
{
public:
    bool DeleteRequest(unsigned __int64 aId);
private:
    friend class BSBNetAccountManager;
    BSAsyncRequestBase* GetRequest(unsigned __int64 aId) const;
};

class BSBNetLogger
{
public:
    static void SubmitResponseForLogging(unsigned __int64 aId, bnet::BNetError aeError, const bnet::HttpResponseInfo& arInfo);
};

BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetAccountManager
{
public:
    BSBethesdaPlatform* pParent;
    int iEntitlementsProductId;
    void* upUser;
private:
    void OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo);
};

// src: PC_PDB_2019 0x1425b7160
void BSBNetAccountManager::OnAcceptLegalDocument(unsigned __int64 aOperationId, bool abResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo)
{
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
    if (pRequest)
    {
        BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >* pTyped =
            dynamic_cast<BSAsyncRequest<std::function<void (BNetResult, unsigned __int64)> >*>(pRequest);
        if (pTyped)
        {
            BNetResult result = kResultOk;
            if (!abResult || aeErrorCode)
                result = GetBNetResult(aeErrorCode);
            if (pTyped->callback)
                pTyped->callback(result, aOperationId);
        }
        pParent->DeleteRequest(aOperationId);
    }
}

}
}   // namespace f4m_1425b7160

// @f4 0x1425b7450
namespace f4m_1425b7450 {
void FUN_1425b7450(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7450

// @f4 0x1425b7460
namespace f4m_1425b7460 {
void FUN_1425b7460(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7460

// @f4 0x1425b7470
namespace f4m_1425b7470 {
void FUN_1425b7470(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7470

// @f4 0x1425b7480
namespace f4m_1425b7480 {
void FUN_1425b7480(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7480

// @f4 0x1425b7490
namespace f4m_1425b7490 {
void FUN_1425b7490(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7490

// @f4 0x1425b74a0
namespace f4m_1425b74a0 {
void FUN_1425b74a0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74a0

// @f4 0x1425b74b0
namespace f4m_1425b74b0 {
void FUN_1425b74b0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74b0

// @f4 0x1425b74c0
namespace f4m_1425b74c0 {
void FUN_1425b74c0(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b74c0

// @f4 0x1425b74d0
namespace f4m_1425b74d0 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSLegalDocument;
typedef BSTArray<BSLegalDocument, BSTArrayHeapAllocator> DocumentArray;

class BSBNetAccountManager
{
public:
    void FUN_1425b74d0(BNetResult result, uint64_t requestId, const DocumentArray& documents,
                       BNetResult* resultOut, DocumentArray* documentsOut);
};

// Completion callback bound by BSBNetAccountManager::GetLegalDocumentsList and GetUnacceptedLegalDocumentsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::FUN_1425b74d0(BNetResult result, uint64_t, const DocumentArray& documents,
                                     BNetResult* resultOut, DocumentArray* documentsOut)
{
    if (resultOut)
        *resultOut = result;
    if (documentsOut && result == kBNetResult_Success)
        documents.CopyTo(*documentsOut);
}

}
}   // namespace f4m_1425b74d0

// @f4 0x1425b7500
namespace f4m_1425b7500 {
void FUN_1425b7500(void*, unsigned value, void*, unsigned* result)
{
    if (result)
        *result = value;
}
}   // namespace f4m_1425b7500

// @f4 0x1425b7510
namespace f4m_1425b7510 {
class BSTArrayHeapAllocator;
template <class T, class Allocator>
class BSTArray
{
public:
    template <class OtherT, class OtherAllocator>
    bool CopyTo(BSTArray<OtherT, OtherAllocator>& destination) const;
};

namespace BSPlatform {

enum BNetResult
{
    kBNetResult_Success = 0
};

class BSEntitlement;
typedef BSTArray<BSEntitlement, BSTArrayHeapAllocator> EntitlementArray;

class BSBNetAccountManager
{
public:
    void FUN_1425b7510(BNetResult result, uint64_t requestId, const EntitlementArray& entitlements,
                       BNetResult* resultOut, EntitlementArray* entitlementsOut);
};

// Completion callback bound by BSBNetAccountManager::GetEntitlementsList: hands the result and, on success,
// a copy of the received list to the waiting caller.
void BSBNetAccountManager::FUN_1425b7510(BNetResult result, uint64_t, const EntitlementArray& entitlements,
                                     BNetResult* resultOut, EntitlementArray* entitlementsOut)
{
    if (resultOut)
        *resultOut = result;
    if (entitlementsOut && result == kBNetResult_Success)
        entitlements.CopyTo(*entitlementsOut);
}

}
}   // namespace f4m_1425b7510

// @f4 0x1425b7560
namespace f4m_1425b7560 {
void FUN_140044040(void *callback, void *argument, uint32_t mode);

void FUN_1425b7560(void *object, uint32_t value, void *unused,
                   void *firstArgument, void *secondArgument) {
  uint32_t *stored = *static_cast<uint32_t **>(object);
  *stored = value;
  if (value == 0) {
    FUN_140044040(*reinterpret_cast<void **>(static_cast<char *>(object) + 8),
                  firstArgument, 0);
    FUN_140044040(
        *reinterpret_cast<void **>(static_cast<char *>(object) + 0x10),
        secondArgument, 0);
  }
}
}   // namespace f4m_1425b7560

// @f4 0x1425b7b30
namespace f4m_1425b7b30 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern char DAT_143046088[];
}
void FUN_141b0f450(void* cbuffer, unsigned int* fence);
void* FUN_141b0efd0(void* cbuffer, unsigned long long size, unsigned int align, bool flag);

struct Lambda { void* f[3]; };
struct FuncImpl { void* vtbl; void* f[3]; };
struct FuncBase {
    ~FuncBase();

    char pad[0x18];
    FuncImpl* impl;
};

struct FuncClass : FuncBase {
    __forceinline FuncClass(Lambda&& func);
};

// src: PC_PDB_2019 0x1425b7b30
FuncClass::FuncClass(Lambda&& func)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FuncImpl* impl = (FuncImpl*)FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false);
    if (!impl)
        std::_Xbad_alloc();
    impl->vtbl = &DAT_143046088;
    impl->f[0] = func.f[0];
    impl->f[1] = func.f[1];
    impl->f[2] = func.f[2];
    this->impl = impl;
}

FuncClass* FUN_1425b7b30(FuncClass* self, Lambda&& func)
{
    self->FuncClass::FuncClass(static_cast<Lambda&&>(func));
    return self;
}
}   // namespace f4m_1425b7b30

// @f4 0x1425b7c70
namespace f4m_1425b7c70 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
};

extern void* DAT_143045aa8[];
void FUN_1425bc3f0(void*, unsigned __int64);

Object* FUN_1425b7c70(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	apThis->u8 = (unsigned int)auiArg1;
	apThis->pVtable = DAT_143045aa8;
	FUN_1425bc3f0(&apThis->k10, auiArg2);
	return apThis;
}
}   // namespace f4m_1425b7c70

// @f4 0x1425b7fe0
namespace f4m_1425b7fe0 {
typedef void (*Callback)(void* apA, int aiB, void* apC, void* apD, void* apE, void* apF);

void FUN_1425b7fe0(void** apThis, int* apB, void** apC, void* apD)
{
	reinterpret_cast<Callback>(apThis[0])(apThis[6], *apB, *apC, apD, apThis[2], apThis[1]);
}
}   // namespace f4m_1425b7fe0
