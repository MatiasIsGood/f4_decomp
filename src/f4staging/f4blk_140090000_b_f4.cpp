// src/f4staging/f4blk_140090000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x14009b670
namespace f4m_14009b670 {
struct BGSKeyword;

struct BSReadWriteLock {
    void LockForWrite();
    void UnlockWrite();
};

extern void FUN_141b109b0(BSReadWriteLock*);
extern void FUN_141b10c00(BSReadWriteLock*);

template <class T>
struct BSAutoLockWritePolicy {
    static void Lock(T& lock) { FUN_141b109b0(&lock); }
    static void Unlock(T& lock) { FUN_141b10c00(&lock); }
};

struct BSExtraData {
    virtual ~BSExtraData();
    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

struct ExtraIgnoredAttractionKeywords : BSExtraData {
    void* data;
    uint32_t capacity;
    uint32_t pad24;
    uint32_t size;
};

struct BaseExtraList {
    uint64_t pad00[3];
};

struct ExtraDataList {
    BSExtraData* GetByType(uint8_t type);
    uint64_t pad00;
    BaseExtraList baseExtraList;
    BSReadWriteLock rwLock;
};

extern BSExtraData* FUN_140080530(BaseExtraList*, uint8_t);
extern bool FUN_1400a7870(void*, const BGSKeyword* const&);

void FUN_14009b670(ExtraDataList* self, const BGSKeyword* keyword)
{
    ExtraIgnoredAttractionKeywords* extra = (ExtraIgnoredAttractionKeywords*)self->GetByType(0xC8);
    if (extra) {
        FUN_1400a7870(&extra->data, keyword);
        if (extra->size == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWritePolicy> lock(self->rwLock);
            BSExtraData* removed = FUN_140080530(&self->baseExtraList, extra->type);
            delete removed;
        }
    }
}
}   // namespace f4m_14009b670
