// src/f4staging/f4blk_141400000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"

// @f4 0x141406cf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141406cf0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct TESObjectREFR;
struct BGSKeyword;

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_142db0e50[];

extern "C" TESObjectREFR* FUN_140481000(TESObjectREFR*, BGSKeyword*);
void FUN_14141ff50(void*, void*, void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*);

struct CachedErrorMsg {
    void* vftable;
    unsigned int** argPtr;
    uint64_t str;
};

struct AllocInit : public BSScrapArrayAllocator {
    AllocInit() {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

struct BSScrapArray : public AllocInit, public BSTArrayBase {
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void push_back(TESObjectREFR* item) {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, 8);
        if (idx != (uint32_t)-1) {
            TESObjectREFR** slot = &((TESObjectREFR**)data)[idx];
            if (slot) {
                *slot = item;
            }
        }
    }
    int32_t GetItemIndex(TESObjectREFR* item) const {
        int32_t idx = -1;
        uint32_t count = size;
        uint32_t i = 0;
        if (i < count) {
            TESObjectREFR** p = (TESObjectREFR**)data;
            do {
                if (idx != -1) {
                    return idx;
                }
                if (*p == item) {
                    idx = (int32_t)i;
                }
                ++i;
                ++p;
            } while (i < count);
        }
        return idx;
    }
};

void* FUN_141406cf0(void* result, void* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, unsigned int arg2)
{
    uint32_t maxCount = arg2;
    if (maxCount > 0x80) {
        unsigned int* pArg2 = &arg2;
        arg2 = 0x80;
        CachedErrorMsg err;
        FUN_14270a120(&err);
        err.vftable = DAT_142db0e50;
        err.argPtr = &pArg2;
        FUN_141b41ca0(&err.str);
        ((void (*)(void*, void*, unsigned int, int))(*(void***)apVM)[60])(apVM, &err, auiStackID, 1);
        FUN_141b41e60(&err.str);
        FUN_14270a140(&err);
        maxCount = arg2;
    }

    BSScrapArray chainA;
    chainA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&chainA), maxCount, 8);

    TESObjectREFR* cur = FUN_140481000(apSelf, arg1);
    if (cur) {
        uint32_t curSize = chainA.size;
    loop_top:
        if (curSize < arg2) {
            chainA.push_back(cur);
            cur = FUN_140481000(cur, arg1);
            if (cur) {
                curSize = chainA.size;
                if (chainA.GetItemIndex(cur) == -1) {
                    goto loop_top;
                }
            }
        }
    }

    *(uint64_t*)result = 0;
    ((int*)result)[0] = 0;
    *((uint64_t*)result + 1) = 0;
    FUN_14141ff50(result, &chainA, apVM);
    return result;
}
}   // namespace f4m_141406cf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
