#include <cstdint>
#include <cstddef>
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void FUN_141b0f450(char* mgr, unsigned int* state);
extern void* FUN_141b0efd0(char* mgr, size_t sz, unsigned int align, bool aligned);

__forceinline void* __cdecl operator new(size_t sz) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
}
void __cdecl operator delete(void* p) throw();

#include <functional>
#include "f4_common.h"

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b5ea0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b5ea0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void FUN_1425b7500(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t AcceptLegalDocumentAsync(int32_t aiDocId, Fn_t aCb);
    BNetResult AcceptLegalDocument(int32_t aiDocId);
};

// Dispatches AcceptLegalDocument synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b5ea0
BNetResult BSBNetAccountManager::AcceptLegalDocument(int32_t aiDocId) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (IsLoggedIn(false)) {
        uint64_t reqId = AcceptLegalDocumentAsync(aiDocId, std::bind(&BSBNetAccountManager::FUN_1425b7500, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
