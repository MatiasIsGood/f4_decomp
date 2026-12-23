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
#include "BSTArray.h"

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

class BSLegalDocument {
public:
    uint8_t data[0x40];
    ~BSLegalDocument();
};

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>&)> Fn_1425b5680;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425b5680 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSBNetAccountManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSBNetAccountManager {
    void FUN_1425b74d0(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized; }
public:
    BSBethesdaPlatform* pPlatform;

    uint64_t GetLegalDocumentsListAsync(bool abForce, Fn_t aCb);
    BNetResult GetLegalDocumentsList(bool abForce, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut);
};

// Dispatches GetLegalDocumentsList synchronously via GetLegalDocumentsListAsync and flushes the platform request.
// src: PC_PDB_2019 0x1425b5680
BNetResult BSBNetAccountManager::GetLegalDocumentsList(bool abForce, BSTArray<BSLegalDocument, BSTArrayHeapAllocator>& arOut) {
    BNetResult eRes = static_cast<BNetResult>(4);
    arOut.Clear();
    if (IsReady()) {
        uint64_t reqId = GetLegalDocumentsListAsync(abForce, std::bind(&BSBNetAccountManager::FUN_1425b74d0, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes, &arOut));
        pPlatform->FlushRequest(reqId);
        return eRes;
    }
    return static_cast<BNetResult>(6);
}

} // namespace BSPlatform
