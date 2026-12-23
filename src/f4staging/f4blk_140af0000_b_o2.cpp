// src/f4staging/f4blk_140af0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140afbb80
namespace f4m_140afbb80 {
class BarterMenu;

bool FUN_140afbb80(const BarterMenu*)
{
    return true;
}
}   // namespace f4m_140afbb80

// @f4 0x140afbb90
namespace f4m_140afbb90 {
struct BarterMenu
{
    uint8_t pad0[0x200];
    void* m200;
    uint8_t pad208[0x8];
    unsigned int m210;
    uint8_t pad214[0x4];
    unsigned char m218;
    uint8_t pad219[0x67];
    void* m280;
    uint8_t pad288[0x8];
    unsigned int m290;
    uint8_t pad294[0x4];
    unsigned char m298;
    uint8_t pad299[0x23f];
    void* m4d8;
    uint8_t pad4e0[0x8];
    unsigned int m4e8;
    uint8_t pad4ec[0x4];
    unsigned char m4f0;
    uint8_t pad4f1[0x67];
    void* m558;
    uint8_t pad560[0x8];
    unsigned int m568;
    uint8_t pad56c[0x4];
    unsigned char m570;
};

extern uint8_t DAT_145a66bb0;

void* FUN_140afbb90(BarterMenu* apThis, unsigned char aInContainer, int aIndex)
{
    int value;
    if (aInContainer != 0)
    {
        value = apThis->m568;
    }
    else
    {
        value = apThis->m4e8;
    }
    if ((unsigned int)aIndex < (unsigned int)value)
    {
        if (aInContainer != 0)
        {
            if (apThis->m570 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m568)
                    {
                        return (uint8_t*)apThis->m558 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->m4f0 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m4e8)
                    {
                        return (uint8_t*)apThis->m4d8 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    else
    {
        aIndex -= value;
        if (aInContainer != 0)
        {
            if (apThis->m298 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m290)
                    {
                        return (uint8_t*)apThis->m280 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->m218 == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->m210)
                    {
                        return (uint8_t*)apThis->m200 + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    return &DAT_145a66bb0;
}
}   // namespace f4m_140afbb90

// @f4 0x140afbc70
namespace f4m_140afbc70 {
struct InventoryHandle;

struct InventoryQueryInterface
{
    void (*unused[27])();
    const InventoryHandle* (*getItemByListIndex)(void* self, bool fromContainer, unsigned int itemId);
};

struct InventoryHandle
{
    void* owner;
    unsigned int flags;
    union
    {
        unsigned short inlineIndex;
        unsigned short* externalIndex;
    };

    const unsigned short* GetIndexPtr() const
    {
        if ((flags & 0x80000000u) != 0)
            return &inlineIndex;
        return externalIndex;
    }
};

struct InventoryQuery
{
    InventoryQueryInterface* dispatch;

    unsigned int FUN_140afbc70(unsigned int itemId, bool fromContainer);
};

extern "C" {
extern unsigned __int64 DAT_1458d4980;
void* FUN_1401a3650(unsigned __int64 singleton, const InventoryHandle& handle);
bool FUN_140b0ba00(void* item);
void FUN_1406649e0(bool owns);
unsigned int FUN_1401a7550(void* item, unsigned int index, bool includeCount);
}

unsigned int InventoryQuery::FUN_140afbc70(unsigned int itemId, bool fromContainer)
{
    // BarterMenu::GetItemValue  // src: PDB 1.10.155
    const InventoryHandle* handle = dispatch->getItemByListIndex(this, fromContainer, itemId);
    if (handle != nullptr)
    {
        void* item = FUN_1401a3650(DAT_1458d4980, *handle);
        if (item != nullptr)
        {
            FUN_1406649e0(FUN_140b0ba00(item));
            return FUN_1401a7550(item, *handle->GetIndexPtr(), false);
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140afbc70

// @f4 0x140afbe90
namespace f4m_140afbe90 {
struct BarterMenuMovie;
struct BarterMenuView {
    char base[0x468];
    BarterMenuMovie* movie;
};

extern void FUN_140b0be70(BarterMenuView*, bool);
extern void FUN_1420f1d10(BarterMenuMovie*, bool);

void FUN_140afbe90(BarterMenuView* menu, bool suppressInput)
{
    FUN_140b0be70(menu, suppressInput);
    FUN_1420f1d10(menu->movie, !suppressInput);
}
}   // namespace f4m_140afbe90
