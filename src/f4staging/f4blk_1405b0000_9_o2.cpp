// src/f4staging/f4blk_1405b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <type_traits>
#include <stdint.h>

// @f4 0x1405b9050
namespace f4m_1405b9050 {
class BGSHeadPart;
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1405cd410
namespace BSContainer {
enum ForEachResult {
    Stop,
    Continue
};
}

// src: PC_PDB_2019 0x1405cd410
namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSScrapArray<BGSHeadPart*>& headParts; // src: reasoned, destination of the merge
    unsigned int& usedFlags; // src: reasoned, head part types already merged

    BSContainer::ForEachResult operator()(BGSHeadPart* headPart) const;
};
}

enum SEX : int;

// src: reasoned, array of default head parts in race face data
template <class T>
class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// src: PC_PDB_2019 0x140602bf0
class TESRace {
public:
    // src: PC_PDB_2019 0x140607030
    struct FaceRelatedData {
        std::aligned_storage<0x30, 8>::type faceMorphData; // src: reasoned, preceding face data
        BSTArray<BGSHeadPart*>* headParts; // src: reasoned, default head parts
    };

    std::aligned_storage<0x698, 8>::type raceFormData; // src: reasoned, preceding race data
    FaceRelatedData* faceRelatedData[2]; // src: reasoned, face data for each sex
};

// src: PC_PDB_2019 0x1405b9050
class TESNPC {
public:
    SEX GetSex(); // src: PC_PDB_2019 0x1405a2560
    bool QUsingAlternateHeadPartList() const; // src: PC_PDB_2019 0x1405c0110
    static BGSHeadPart** GetAlternateHeadPartList(const TESNPC* npc); // src: PC_PDB_2019 0x1405c0230
    static unsigned int GetAlternateHeadPartListSize(const TESNPC* npc); // src: PC_PDB_2019 0x1405c02e0
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const;

    std::aligned_storage<432, 8>::type actorBase;
    const void* raceFormVtable;
    TESRace* pRace;
    std::aligned_storage<56, 8>::type overridePackCollection;
    std::aligned_storage<16, 8>::type forcedLocRefType;
    std::aligned_storage<16, 8>::type nativeTerminalForm;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSink;
    std::aligned_storage<176, 8>::type npcDataBeforeHeadParts;
    BGSHeadPart** pHeadPartsA;
    std::aligned_storage<16, 8>::type sliderData;
    unsigned char uiNumHeadParts;
};

// src: PC_PDB_2019 0x1405b9050
void TESNPC::GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const
{
    BGSHeadPart** headParts = pHeadPartsA;
    unsigned int numHeadParts = uiNumHeadParts;
    unsigned int uiusedFlags = 0;
    TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { arScrapHeadPartA, uiusedFlags };

    if (QUsingAlternateHeadPartList()) {
        headParts = GetAlternateHeadPartList(this);
        numHeadParts = GetAlternateHeadPartListSize(this);
    }

    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int index = 0; index < numHeadParts && result == BSContainer::Continue; ++index) {
        result = doMergeHeadParts(*headParts);
        ++headParts;
    }

    const TESRace* race = pRace;
    if (race) {
        const TESRace::FaceRelatedData* faceData = race->faceRelatedData[const_cast<TESNPC*>(this)->GetSex()];
        if (faceData && faceData->headParts) {
            const BSTArray<BGSHeadPart*>& defaultHeadParts = *faceData->headParts;
            const unsigned int count = defaultHeadParts.arrayBase.size;
            BGSHeadPart** part = nullptr;
            if (count)
                part = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data);
            BGSHeadPart** end = nullptr;
            if (count)
                end = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data) + count;
            for (; part != end; ++part) {
                if (doMergeHeadParts(*part) != BSContainer::Continue)
                    break;
            }
        }
    }
}
}   // namespace f4m_1405b9050

// @f4 0x1405b97c0
namespace f4m_1405b97c0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);

__int64 FUN_1405b97c0(__int64 obj)
{
    __int64 result;
    __int64 value = *(__int64*)((char*)obj + 0x2d0);
    unsigned int value2 = *(unsigned char*)((char*)obj + 0x2e8);
    if (value != 0) {
        if (*(int*)DAT_1438cce00 != 2) {
            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        result = FUN_141b0f2e0((__int64)DAT_1438cc980, value, 0);
        *(__int64*)((char*)obj + 0x2d0) = 0;
        *(unsigned char*)((char*)obj + 0x2e8) = 0;
        return result;
    }
    *(unsigned char*)((char*)obj + 0x2e8) = (unsigned char)value2;
    return (int)value2;
}
}   // namespace f4m_1405b97c0

// @f4 0x1405b9850
namespace f4m_1405b9850 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned
struct Owner_1405b9850
{
    void FUN_1405b9850(void** block, uint32_t* size);
};

// Frees the block (if any) and clears it and its size.
void Owner_1405b9850::FUN_1405b9850(void** block, uint32_t* size)
{
    void* b = *block;
    if (b)
    {
        FUN_141b0f2e0(&MemoryManager::GetSingleton(), b, false);
        *block = NULL;
        *size = 0;
    }
}
}   // namespace f4m_1405b9850

// @f4 0x1405b9a60
namespace f4m_1405b9a60 {
uint64_t FUN_1405b98c0(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void FUN_1405b9a60(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    FUN_1405b98c0(arg1, value2, value1, arg3, arg4);
    return;
}
}   // namespace f4m_1405b9a60

// @f4 0x1405b9a90
namespace f4m_1405b9a90 {
// Passes the given head parts, with the NPC's head-part array and its count, to the callee, which may replace the
// array and changes the count; then stores the new count.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSHeadPart;   // src: RTTI

// src: RTTI (TESNPC); fields after CommonLibF4 TESBoundAnimObjects.h
class TESNPC
{
public:
    void FUN_1405b9a90(BGSHeadPart* const* parts, uint32_t count);

    uint8_t unknown000[0x2D0];
    BGSHeadPart** headParts;   // 2D0
    uint8_t unknown2D8[0x10];
    uint8_t numHeadParts;      // 2E8
};

void FUN_1405b98c0(TESNPC* npc, BGSHeadPart* const* parts, uint32_t count, BGSHeadPart**& list, uint32_t& size);

void TESNPC::FUN_1405b9a90(BGSHeadPart* const* parts, uint32_t count)
{
    uint32_t size = numHeadParts;
    FUN_1405b98c0(this, parts, count, headParts, size);
    numHeadParts = static_cast<uint8_t>(size);
}
}   // namespace f4m_1405b9a90

// @f4 0x1405b9ae0
namespace f4m_1405b9ae0 {
struct Source_1405b9ae0
{
    char pad00[0x8];
    void* data08;
    char pad10[0x8];
    uint32_t count18;
};

struct Owner_1405b9ae0
{
    char pad000[0x2d0];
    char payload2d0[0x18];
    uint8_t flag2e8;
};

void FUN_1405b98c0(void* owner, void* data, uint32_t count, void* target, uint32_t* flag);

void FUN_1405b9ae0(Owner_1405b9ae0* owner, Source_1405b9ae0* source)
{
    if (source->count18 == 0)
        return;

    uint32_t flag = owner->flag2e8;
    FUN_1405b98c0(owner, source->data08, source->count18, &owner->payload2d0, &flag);
    owner->flag2e8 = (uint8_t)flag;
}
}   // namespace f4m_1405b9ae0
