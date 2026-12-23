// src/f4staging/f4blk_1401b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401be4f0
namespace f4m_1401be4f0 {
extern bool DAT_1459d6ee1;
extern void FUN_1401bdf50(void *owner, void *record);
// src: reasoned — processes an indexed record unless the global bypass is
// enabled.
void ProcessIndexedRecordUnlessBypassed(void *owner, int32_t index) {
  if (!DAT_1459d6ee1) {
    FUN_1401bdf50(owner, static_cast<uint8_t *>(owner) + 0x10 +
                             static_cast<int64_t>(index) * 0x58);
  }
}
}   // namespace f4m_1401be4f0

// @f4 0x1401be520
namespace f4m_1401be520 {
extern bool DAT_1459d6ee1;

struct Entry_1401be520
{
    char pad00[0x20];
    void* key;          // 0x20
    char pad28[0x58 - 0x28];
};

class Owner_1401be520
{
public:
    void FUN_1401bdf50(void* entry, bool flag);
    void FUN_1401be520(void* key, bool flag);

    char pad00[0x10];
    Entry_1401be520 entries[0x2c];  // 0x10
};

void Owner_1401be520::FUN_1401be520(void* target, bool flag)
{
    if (!DAT_1459d6ee1 && target)
    {
        for (int i = 0; i < 0x2c; ++i)
        {
            if (entries[i].key == target && !DAT_1459d6ee1)
                FUN_1401bdf50(&entries[i], flag);
        }
    }
}
}   // namespace f4m_1401be520

// @f4 0x1401be5b0
namespace f4m_1401be5b0 {
extern void* DAT_1458cee98;

class BSTempEffect;

void FUN_140f0d940(void* apProcessLists, BSTempEffect* apEffect);

class BSTempEffect {
public:
    virtual ~BSTempEffect() {}
    virtual void DeleteThis() {}

    volatile long m_uiRefCount;
};

struct BIPOBJECT {
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    BSTempEffect* m_pTempEffect;
    uint64_t m_unk50;
};

class BipedAnim {
public:
    uint64_t m_refCount;
    void* pRoot;
    BIPOBJECT object[44];

    void Revert();
};

// src: PC_PDB_2019 0x1401be5b0
void BipedAnim::Revert()
{
    for (int i = 0; i < 44; ++i) {
        BIPOBJECT* pEntry = &object[i];
        BSTempEffect* pEffect = pEntry->m_pTempEffect;
        if (pEffect) {
            FUN_140f0d940(DAT_1458cee98, pEffect);
            pEffect = pEntry->m_pTempEffect;
            if (pEffect) {
                pEntry->m_pTempEffect = 0;
                long refCount = _InterlockedDecrement(&pEffect->m_uiRefCount);
                if (refCount == 0) {
                    pEffect->DeleteThis();
                }
            }
        }
    }
}
}   // namespace f4m_1401be5b0
