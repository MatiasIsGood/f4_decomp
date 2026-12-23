// src/f4staging/f4blk_140150000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14015e180
namespace f4m_14015e180 {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_14015e2b0(void const* self, void* arDestArray);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }
private:
    template<class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

class TESBoundObject;
class TESForm;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void FUN_14007e920(ContainerItemExtra*);
extern void FUN_14007eac0(ContainerItemExtra* self, ContainerItemExtra const* apCopy);

class ContainerItemExtra {
    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
public:
    ContainerItemExtra() { FUN_14007e920(this); }
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel, altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;

    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;

    CALCED_OBJECT(const CALCED_OBJECT& other) {
        object = other.object;
        overrideName = other.overrideName;
        count = other.count;
        FUN_14007eac0(&itemExtra, &other.itemExtra);
        instanceFilter.levelOverride = other.instanceFilter.levelOverride;
        instanceFilter.tierStartLevel = other.instanceFilter.tierStartLevel;
        instanceFilter.altLevelsPerTier = other.instanceFilter.altLevelsPerTier;
        FUN_14015e2b0(&other.instanceFilter.keywordChances, &instanceFilter.keywordChances);
        instanceFilter.epic = other.instanceFilter.epic;
    }
};

template<> template<>
// src: PC_PDB_2019 0x14015e180
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::ConstructItems<const CALCED_OBJECT&>(
    unsigned aiStartIndex, unsigned aiCount, const CALCED_OBJECT& aP0)
{
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CALCED_OBJECT(aP0);
}
}   // namespace f4m_14015e180
