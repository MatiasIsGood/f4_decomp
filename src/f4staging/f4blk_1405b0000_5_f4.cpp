// src/f4staging/f4blk_1405b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405b52e0
namespace f4m_1405b52e0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405b52e0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1405b52e0Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1405b52e0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1405b52e0Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1405b52e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown1405b52e0Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown1405b52e0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1405b52e0HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};

// The sex of a character.  src: PC_PDB_2019 SEX
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// Whether a head part type allows only one part per character.  src: PC_PDB_2019
bool IsSelectedValue(int aiValue);

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    char cFlags;
    int eType;
    Unknown1405b52e0HeapArray ExtraParts;
};

// A race.  src: PC_PDB_2019 TESRace
class TESRace {
public:
    bool GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart* apPart);
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    bool AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts);
    SEX GetSex();
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    TESRace* pFormRace;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part (and, when asked, its extra parts) to the character's head parts.  src: PC_PDB_2019 0x1405b52e0
bool TESNPC::AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts)
{
    if (apPart) {
        if (abIgnoreIfRaceDefault) {
            TESRace* pRace = pFormRace;
            if (pRace->GetHasDefaultHeadPart(GetSex(), apPart)) {
                return false;
            }
        }
        if (abAddExtraParts) {
            for (BGSHeadPart** it = apPart->ExtraParts.begin(), **last = apPart->ExtraParts.end(); it != last; ++it) {
                AddHeadPart(*it, true, false, true);
            }
        }
        Unknown1405b52e0Array temparray(uiNumHeadParts + 1);
        temparray.Add(apPart);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (!abEnsureUnique || !IsSelectedValue(apPart->eType) || pHeadPartsA[i]->eType != apPart->eType) {
                BGSHeadPart* const& item = pHeadPartsA[i];
                Unknown1405b52e0Functor functor;
                functor.vtable = DAT_142c49db8;
                functor.allocator = &temparray;
                uint32_t index = temparray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), temparray.uiAllocSize, sizeof(BGSHeadPart*));
                functor.vtable = DAT_142c496c8;
                if (index != (uint32_t)-1) {
                    BGSHeadPart** slot = temparray.Data() + index;
                    if (slot) {
                        *slot = item;
                    }
                }
            }
        }
        ClearHeadParts();
        if (temparray.size) {
            unsigned int count = uiNumHeadParts;
            CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
            uiNumHeadParts = static_cast<unsigned char>(count);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1405b52e0

// @f4 0x1405b5560
namespace f4m_1405b5560 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405b5560Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, const Unknown1405b5560Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown1405b5560Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown1405b5560Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
        Unknown1405b5560Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        FUN_141b10d50(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown1405b5560Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown1405b5560Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1405b5560HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    Unknown1405b5560HeapArray ExtraParts;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts);
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Removes a head part (and, when asked, its extra parts) from the character's head parts.  src: PC_PDB_2019 0x1405b5560
void TESNPC::RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts)
{
    if (apHeadPart) {
        if (abRemoveExtraParts) {
            for (BGSHeadPart** it = apHeadPart->ExtraParts.begin(), **last = apHeadPart->ExtraParts.end(); it != last; ++it) {
                RemoveHeadPart(*it, true);
            }
        }
        Unknown1405b5560Array temparray(uiNumHeadParts);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (apHeadPart != pHeadPartsA[i]) {
                temparray.Add(pHeadPartsA[i]);
            }
        }
        if (temparray.size != uiNumHeadParts) {
            ClearHeadParts();
            if (temparray.size) {
                unsigned int count = uiNumHeadParts;
                CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
                uiNumHeadParts = static_cast<unsigned char>(count);
            }
        }
    }
}
}   // namespace f4m_1405b5560
