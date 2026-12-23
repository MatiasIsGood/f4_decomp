// src/f4staging/f4blk_140120000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140127a00
namespace f4m_140127a00 {
namespace BSResource {
struct EntryBase;
}

struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};

extern void FUN_1400f06c0(ReleaseQueue* self, BSResource::EntryBase* apEntry);
extern bool FUN_141b6e100(BSResource::EntryBase* apEntry);

struct ReleaseState {
    unsigned char precedingState[0x22700];
    struct {
        ReleaseQueue Buckets[64];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 63;
            FUN_1400f06c0(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};

extern ReleaseState* DAT_1458d0800;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apRhs) {
        T* pOld = m_pObject;
        if (pOld != apRhs) {
            m_pObject = apRhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiTexture : public NiRefObject {};

class BSLensFlareSpriteRenderData {
public:
    char pad0[0x40];
    BSResource::EntryBase* pTextureEntry;
    NiPointer<NiTexture> spTexture;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    class iterator : public IteratorBase {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        T* pItem;
    };

    // Forced inline: listing +0x0037..+0x0064 inlines begin() and end() with no call.
    __forceinline iterator begin() const {
        T* pitem = 0;
        if (size)
            pitem = static_cast<T*>(data);
        return iterator(pitem);
    }

    __forceinline iterator end() const {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(data) + size;
        return iterator(pitem);
    }
};

class BSLensFlareRenderData {
public:
    void ClearTextures();

    float FadeDistRadiusScale;
    float ColorInfluence;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData> > Sprites;
    BSSpinLock Lock;
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 0x140127a00
void BSLensFlareRenderData::ClearTextures() {
    BSAutoLock<BSSpinLock> lock(Lock);
    if (uiRefCount && --uiRefCount == 0) {
        for (NiPointer<BSLensFlareSpriteRenderData>& spSprite : Sprites) {
            BSLensFlareSpriteRenderData* psprite = spSprite.m_pObject;
            psprite->spTexture = 0;
            BSResource::EntryBase* pentry = psprite->pTextureEntry;
            if (pentry) {
                psprite->pTextureEntry = 0;
                ReleaseState* pstate = DAT_1458d0800;
                if (FUN_141b6e100(pentry))
                    pstate->ReleaseQueueData.Push(pentry, 63);
            }
        }
    }
}
}   // namespace f4m_140127a00
