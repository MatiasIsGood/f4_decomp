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

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3660;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b3660 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void FUN_1425b7460(BNetResult aeRes, uint64_t auiReqId, BNetResult* apOutRes);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& arInfo, Fn_t aCb);
    BNetResult CreateQuickAccount(const BSBNetAccountInfo& arInfo);
};

// Dispatches CreateQuickAccount synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b3660
BNetResult BSBNetAccountManager::CreateQuickAccount(const BSBNetAccountInfo& arInfo) {
    BNetResult eRes = static_cast<BNetResult>(4);
    if (pfnSessionCleanup) {
        pfnSessionCleanup(pSession);
    }
    pSession = 0;
    if (pPlatform && pPlatform->bInitialized) {
        uint64_t reqId = CreateQuickAccountAsync(arInfo, std::bind(&BSBNetAccountManager::FUN_1425b7460, this, std::placeholders::_1, std::placeholders::_2, &eRes));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
