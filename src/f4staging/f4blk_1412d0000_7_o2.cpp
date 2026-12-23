// src/f4staging/f4blk_1412d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412d7c20
namespace f4m_1412d7c20 {
struct BSFixedString_1412d7c20 {
    const char* pData;
};

extern "C" {
    extern uint8_t DAT_1438cc980;
    extern uint32_t DAT_1438cce00;
    extern BSFixedString_1412d7c20 DAT_1458d4170;
    extern uint32_t DAT_1458d4178;
    void FUN_141b0f450(void* mgr, uint32_t* state);
    void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
    void FUN_141b41d40(BSFixedString_1412d7c20* dst, const char* str);
    BSFixedString_1412d7c20& FUN_141b41ed0(BSFixedString_1412d7c20* dst, const BSFixedString_1412d7c20* src);
    void FUN_142b57d10();
    int atexit(void (*func)(void));
    void FUN_1412df4e0(const uint32_t& k, const void* v);
    void FUN_1412d9dc0(void* tbl, void (*fn)(const uint32_t&, const void*), bool freeBuf);
    void FUN_141b41e60(void* str);
}

struct InnerObj_1412d7c20 {
    volatile long refCount;
    uint32_t pad04;
    BSFixedString_1412d7c20 scriptName;
    BSFixedString_1412d7c20 funcName;

    __forceinline void Destroy() {
        FUN_141b41e60(&funcName);
        FUN_141b41e60(&scriptName);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

template <class T>
struct SmartPtrXAdd_1412d7c20 {
    T* ptr;
    __forceinline SmartPtrXAdd_1412d7c20() : ptr(0) {}
    __forceinline ~SmartPtrXAdd_1412d7c20() {
        if (ptr && (_InterlockedExchangeAdd(&ptr->refCount, -1) - 1) == 0) {
            ptr->Destroy();
        }
    }
};

template <class T>
struct SmartPtrDec_1412d7c20 {
    T* ptr;
    __forceinline SmartPtrDec_1412d7c20() : ptr(0) {}
    __forceinline ~SmartPtrDec_1412d7c20() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy();
        }
    }
};

template <class V>
struct MapEntry_1412d7c20 {
    uint32_t key;
    uint32_t pad04;
    V* val;
    MapEntry_1412d7c20* next;
};

template <class V, class SP>
struct FragMap_1412d7c20 {
    uint8_t pad00[0x0c];
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    MapEntry_1412d7c20<V>* sentinel;
    uint64_t pad20;
    MapEntry_1412d7c20<V>* entries;

    __forceinline bool Find(uint32_t key, SP& out) const {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        const MapEntry_1412d7c20<V>* buckets = entries;
        const MapEntry_1412d7c20<V>* found = 0;
        if (buckets) {
            const MapEntry_1412d7c20<V>* cur = buckets + static_cast<size_t>(hash & (size - 1));
            if (cur && cur->next) {
                do {
                    if (cur->key == key) {
                        found = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        bool ok = (found != 0);
        if (ok) {
            V* p = found->val;
            if (p) {
                out.ptr = p;
                _InterlockedIncrement(&p->refCount);
            }
        }
        return ok;
    }
};

struct OuterObj_1412d7c20 {
    volatile long refCount;
    uint32_t pad04;
    FragMap_1412d7c20<InnerObj_1412d7c20, SmartPtrXAdd_1412d7c20<InnerObj_1412d7c20> > subMap;

    __forceinline void Destroy() {
        FUN_1412d9dc0(reinterpret_cast<uint8_t*>(this) + 0x10, FUN_1412df4e0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
};

static __forceinline const BSFixedString_1412d7c20& GetEmptyString_1412d7c20() {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

struct FragmentSystem_1412d7c20 {
    uint8_t pad00[0xe0];
    FragMap_1412d7c20<OuterObj_1412d7c20, SmartPtrDec_1412d7c20<OuterObj_1412d7c20> > fragMap;
    mutable BSSpinLock lock;

    // Looks up a nested script fragment entry under the fragment system spinlock.
    // src: PC_PDB_2019 0x1412d7c20
    bool GetPerkEntryFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d7c20& outScriptName, BSFixedString_1412d7c20& outFuncName) const;
};

bool FragmentSystem_1412d7c20::GetPerkEntryFragment(uint32_t formId, uint32_t subId, BSFixedString_1412d7c20& outScriptName, BSFixedString_1412d7c20& outFuncName) const {
    BSAutoLock<BSSpinLock> guard(lock);
    SmartPtrDec_1412d7c20<OuterObj_1412d7c20> outer;
    bool hasOuter = fragMap.Find(formId, outer) && outer.ptr;
    SmartPtrXAdd_1412d7c20<InnerObj_1412d7c20> inner;
    bool ok = hasOuter && outer.ptr->subMap.Find(subId, inner) && inner.ptr;
    FUN_141b41ed0(&outScriptName, ok ? &inner.ptr->scriptName : &GetEmptyString_1412d7c20());
    FUN_141b41ed0(&outFuncName, ok ? &inner.ptr->funcName : &GetEmptyString_1412d7c20());
    return ok;
}
}   // namespace f4m_1412d7c20
