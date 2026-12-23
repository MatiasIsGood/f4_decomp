#include <cstdint>
#include <cstddef>
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern const char DAT_142c4bb83[];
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
#include "BSTArray.h"

class BSStorage {
public:
    virtual ~BSStorage();
};

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    bool Set(const char* apStr, size_t aLen);
    void Clear() { Set(DAT_142c4bb83, 0); }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    void Clear() {
        T* p = static_cast<T*>(this->data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i) {
                p[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSSearchParams;
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    uint8_t data[0x158];
    ~BSUserContent();
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_142581970;
} // namespace BSPlatform

typedef BSPlatform::Fn_142581970 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
public:
    bool IsLoggedIn(bool abCheck) const;
};

class BSModsManager {
    void FUN_1425849e0(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSUserContent, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSUserContent, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized && pAccountMgr && pAccountMgr->IsLoggedIn(true); }
public:
    BSBethesdaPlatform* pPlatform;
    BSBNetAccountManager* pAccountMgr;

    uint64_t SearchContentAsync(const BSSearchParams& arParams, Fn_t aCb);
    BNetResult SearchContent(const BSSearchParams& arParams, BSTArray<BSUserContent, BSTArrayHeapAllocator>& arOut);
};

// Dispatches SearchContent synchronously via SearchContentAsync and flushes the platform request.
// src: PC_PDB_2019 0x142581970
BNetResult BSModsManager::SearchContent(const BSSearchParams& arParams, BSTArray<BSUserContent, BSTArrayHeapAllocator>& arOut) {
    BNetResult eRes = static_cast<BNetResult>(4);
    arOut.Clear();
    if (IsReady()) {
        uint64_t reqId = SearchContentAsync(arParams, std::bind(&BSModsManager::FUN_1425849e0, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes, &arOut));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
