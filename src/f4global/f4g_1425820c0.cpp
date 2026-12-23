#include <cstdint>
#include <cstddef>
#define _VARIADIC_MAX 10

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
}
extern void FUN_141b0f450(char* mgr, unsigned int* state);
extern void* FUN_141b0efd0(char* mgr, size_t sz, unsigned int align, bool aligned);
extern void FUN_141b0f2e0(char* mgr, void* ptr, bool aligned);
extern void FUN_14256f970(const void* src, void* dst);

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

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc>
class BSStringT {
public:
    T* pData;
    uint16_t usLen;
    uint16_t usMaxLen;
    uint32_t pad0c;
    __forceinline ~BSStringT() {
        T* s = pData;
        if (s) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, s, false);
            pData = nullptr;
        }
    }
};

template <class T, class Alloc>
class BSTArray : public Alloc {
public:
    uint32_t size;
    uint32_t padSize;
    __forceinline void Clear() {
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_1425820c0;
} // namespace BSPlatform

typedef BSPlatform::Fn_1425820c0 Fn_t;

namespace BSPlatform {

class BSBethesdaPlatform {
    BNetResult FlushRequest(uint64_t uiReqId);
    friend class BSModsManager;
public:
    uint8_t pad00[0x0a];
    uint8_t bInitialized;
};

class BSModsManager {
    void FUN_142584a10(BNetResult aeRes, uint64_t auiReqId, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arIn, BNetResult* apOutRes, BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>* apOut);
    bool IsReady() const { return pPlatform && pPlatform->bInitialized; }
public:
    BSBethesdaPlatform* pPlatform;
    uint8_t pad08[0x18];
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> cachedCategories;

    uint64_t GetCategoriesListAsync(Fn_t aCb);
    BNetResult GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arOut, bool bUseCache);
};

// Retrieves mod categories from cache if enabled, otherwise dispatches GetCategoriesListAsync and flushes.
// src: PC_PDB_2019 0x1425820c0
BNetResult BSModsManager::GetCategoriesList(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arOut, bool bUseCache) {
    BNetResult eRes = static_cast<BNetResult>(4);
    arOut.Clear();
    BNetResult ret = kBNetResult_OK;
    if (IsReady()) {
        if (cachedCategories.size != 0 && bUseCache) {
            FUN_14256f970(&cachedCategories, &arOut);
        } else {
            uint64_t reqId = GetCategoriesListAsync(std::bind(&BSModsManager::FUN_142584a10, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3, &eRes, &arOut));
            pPlatform->FlushRequest(reqId);
            ret = eRes;
        }
    } else {
        ret = static_cast<BNetResult>(6);
    }
    return ret;
}

} // namespace BSPlatform
