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
#include "BSTArray.h"

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        T* p = static_cast<T*>(data);
        if (p) {
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i, ++p) {
                p->~T();
            }
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };

class BSBNetAccountInfo;
class BSLegalDocument {
public:
    uint8_t pad[0x40];
    ~BSLegalDocument();
};
class BSEntitlement {
public:
    uint8_t pad[0x30];
    ~BSEntitlement();
};
class BSUserContent {
public:
    enum AbuseType { kAbuse_Default = 0 };
    void Clear();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Fn_1425b5aa0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b5aa0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void FUN_1425b74d0(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arDocs, BNetResult* apOutRes, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>* apOut);
public:
    BSBethesdaPlatform* pPlatform;
    void* pPad08;
    void* pSession;
    void (*pfnSessionCleanup)(void*);

    bool IsLoggedIn(bool abCheck) const;
    uint64_t GetUnacceptedLegalDocumentsListAsync(Fn_t aCb);
    BNetResult GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut);
};

// Dispatches GetUnacceptedLegalDocumentsList synchronously and flushes the platform request.
// src: PC_PDB_2019 0x1425b5aa0
BNetResult BSBNetAccountManager::GetUnacceptedLegalDocumentsList(BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut) {
    BNetResult eRes = static_cast<BNetResult>(4);
    arOut.Clear();
    if (IsLoggedIn(false)) {
        uint64_t reqId = GetUnacceptedLegalDocumentsListAsync(std::bind(&BSBNetAccountManager::FUN_1425b74d0, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes, &arOut));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(7);
}

} // namespace BSPlatform
