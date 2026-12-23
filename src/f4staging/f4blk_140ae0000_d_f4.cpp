// src/f4staging/f4blk_140ae0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140aed6d0
namespace f4m_140aed6d0 {
class TESObjectREFR;
class BGSInventoryItem;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    uint32_t iHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace Scaleform { namespace GFx { class Value; } }

class InventoryUserUIInterfaceEntry {
public:
    uint32_t hInvHandle;
    uint32_t pad04;
    char usStackIndexA[0x18];
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
    void* data;
};

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry);
    void PopulateFlashObject(Scaleform::GFx::Value& arMenuObj) const;

    BSFixedStringCS sName;
    char pad[0x18];
};

namespace InventoryUserUIUtils {
    void PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj);
}

// src: PC_PDB_2019 0x140aed6d0
void InventoryUserUIUtils::PopulateMenuObj(ObjectRefHandle ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    if (DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle)) {
        InventoryItemDisplayData displayData(ahInventoryRef, arEntry);
        displayData.PopulateFlashObject(arMenuObj);
    }
}
}   // namespace f4m_140aed6d0
