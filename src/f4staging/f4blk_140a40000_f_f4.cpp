// src/f4staging/f4blk_140a40000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x140a4f110
namespace f4m_140a4f110 {
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }
private:
    BSStringPool::Entry* pData;
};

class HUDModeType : public BSFixedString {
public:
    explicit HUDModeType(const char* name) : BSFixedString(name) {}
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

template<class T, class Allocator>
inline uint32_t Find(const BSTArray<T, Allocator>& items, const T& value, uint32_t start = 0)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t i = start; i < items.size && found == uint32_t(-1); ++i) {
        if (items[i] == value)
            found = i;
    }
    return found;
}

typedef BSTArray<HUDModeType> HUDModeArray;
enum POWER_ARMOR_HUD_VISIBILITY_RULE { kRule1 = 1 };

struct HUDModeInitParams {
    HUDModeInitParams(const HUDModeType* modes, uint32_t count, POWER_ARMOR_HUD_VISIBILITY_RULE rule)
        : pModes(modes), uiCount(count), eRule(rule) {}
    // Member names inferred from HUDModes construction.
    const HUDModeType* pModes;
    uint32_t uiCount;
    POWER_ARMOR_HUD_VISIBILITY_RULE eRule;
};

extern const HUDModeType pPowerArmorGeometryModesA[9]; // Nine modes in the geometry configuration.

namespace nsHUDModes {
    inline const HUDModeInitParams& QPowerArmorGeometryModesA()
    {
        static const HUDModeInitParams PowerArmorGeometryModesSC(pPowerArmorGeometryModesA, 9, kRule1);
        return PowerArmorGeometryModesSC;
    }
}

namespace HUDMode {
    inline const HUDModeType& QPowerArmor()
    {
        static const HUDModeType PowerArmorMode("PowerArmor");
        return PowerArmorMode;
    }
}

class HUDModes {
public:
    explicit HUDModes(const HUDModeInitParams&);
    ~HUDModes();
    bool HiddenByDialogueCamera(const HUDModeArray&) const;
    static bool PowerArmorCanBeVisible(const HUDModeArray& arModesA);
private:
    // Inferred accessor name.
    bool IsValidMode(const HUDModeType& mode) const
    {
        return Find(ValidHUDModesA, mode) != uint32_t(-1);
    }

    HUDModeArray ValidHUDModesA;
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;
    bool bCanBeVisible;
};

const HUDModeType& GetTopMode(const HUDModeArray&);

// src: PC_PDB_2019 0x140a4f110
bool HUDModes::PowerArmorCanBeVisible(const HUDModeArray& arModesA)
{
    static HUDModes PowerArmorModesS(nsHUDModes::QPowerArmorGeometryModesA());
    return !PowerArmorModesS.HiddenByDialogueCamera(arModesA)
        && Find(arModesA, HUDMode::QPowerArmor()) != uint32_t(-1)
        && PowerArmorModesS.IsValidMode(GetTopMode(arModesA));
}
}   // namespace f4m_140a4f110

// @f4 0x140a4f260
namespace f4m_140a4f260 {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*))
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

// src: PC_PDB_2019 (HUDModeType: a mode name)
class HUDModeType
{
public:
    bool operator==(const BSFixedString& arName) const { return kName.pData == arName.pData; }

    BSFixedString kName;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

extern unsigned int DAT_145a62238;    // $S9: the first-use flags of DialogueCameraModeMode
extern BSFixedString DAT_145a62230;   // DialogueCameraModeMode ("DialogueCameraMode"); src: PC_PDB_2019 data names
void __cdecl FUN_142bc97d0();         // destroys it at exit

// The name of the dialogue camera HUD mode, made on first use.
inline const BSFixedString& GetDialogueCameraModeName()
{
    if (!(DAT_145a62238 & 1))
    {
        DAT_145a62238 |= 1;
        new (&DAT_145a62230) BSFixedString("DialogueCameraMode");
        atexit(FUN_142bc97d0);
    }
    return DAT_145a62230;
}

// src: PC_PDB_2019 (HUDModes layout)
class HUDModes
{
public:
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const;

    BSTArray<HUDModeType> ValidHUDModesA;   // 0x00
};

// Whether the new modes bring in the dialogue camera while the current ones do not.
// src: PC_PDB_2019 0x140a4f260
bool HUDModes::HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const
{
    return arModesA.GetItemIndex(GetDialogueCameraModeName()) != (uint32_t)-1
        && ValidHUDModesA.GetItemIndex(GetDialogueCameraModeName()) == (uint32_t)-1;
}
}   // namespace f4m_140a4f260

// @f4 0x140a4f390
namespace f4m_140a4f390 {
// src: PC_PDB_2019 (BSFixedString::BSFixedString(const char*))
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

// src: PC_PDB_2019 (HUDModeType: a mode name)
class HUDModeType
{
public:
    bool operator==(const BSFixedString& arName) const { return kName.pData == arName.pData; }

    BSFixedString kName;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
    const T& Last() const { return (*this)[size - 1]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

extern unsigned int DAT_145a621d8;   // $S3: the first-use flags of AllMode
extern HUDModeType DAT_145a621d0;    // AllMode, used when no mode is set; src: PC_PDB_2019 data names
extern const char DAT_142d16da4[];   // "All"
void __cdecl FUN_142bc9770();        // destroys it at exit

// The mode that applies when the mode stack is empty, made on first use.
inline const HUDModeType& GetAllMode()
{
    if (!(DAT_145a621d8 & 1))
    {
        DAT_145a621d8 |= 1;
        new (&DAT_145a621d0.kName) BSFixedString(DAT_142d16da4);
        atexit(FUN_142bc9770);
    }
    return DAT_145a621d0;
}

// src: PC_PDB_2019 (the enum type); the enumerator names are assumed from how the rules are used
enum POWER_ARMOR_HUD_VISIBILITY_RULE
{
    POWER_ARMOR_HUD_VISIBILITY_RULE_IGNORE = 0,
    POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_IN_POWER_ARMOR = 1,
    POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_OUTSIDE_POWER_ARMOR = 2,
};

// src: PC_PDB_2019 (HUDModes layout)
class HUDModes
{
public:
    void OnHUDModesChanged(const BSTArray<HUDModeType>& arModesA);
    bool HiddenByDialogueCamera(const BSTArray<HUDModeType>& arModesA) const;
    static bool PowerArmorCanBeVisible(const BSTArray<HUDModeType>& arModesA);

    BSTArray<HUDModeType> ValidHUDModesA;                            // 0x00
    POWER_ARMOR_HUD_VISIBILITY_RULE ePowerArmorHUDVisibilityRule;    // 0x18
    bool bCanBeVisible;                                              // 0x1c
};

// Recomputes whether the HUD can be visible for the new mode stack.
// src: PC_PDB_2019 0x140a4f390
void HUDModes::OnHUDModesChanged(const BSTArray<HUDModeType>& arModesA)
{
    const HUDModeType& rMode = arModesA.GetSize() == 0 ? GetAllMode() : arModesA.Last();
    bCanBeVisible = ValidHUDModesA.GetItemIndex(rMode.kName) != (uint32_t)-1 && !HiddenByDialogueCamera(arModesA);
    switch (ePowerArmorHUDVisibilityRule)
    {
    case POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_IN_POWER_ARMOR:
        bCanBeVisible = bCanBeVisible && PowerArmorCanBeVisible(arModesA);
        break;
    case POWER_ARMOR_HUD_VISIBILITY_RULE_ONLY_OUTSIDE_POWER_ARMOR:
        bCanBeVisible = bCanBeVisible && !PowerArmorCanBeVisible(arModesA);
        break;
    }
}
}   // namespace f4m_140a4f390
