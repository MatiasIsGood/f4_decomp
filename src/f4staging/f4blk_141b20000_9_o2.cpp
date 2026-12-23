// src/f4staging/f4blk_141b20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141b29a90
namespace f4m_141b29a90 {
// FUN_141b29a90: 250 bytes. ControlMap::IsValidUserEvent
// src: PDB 1.10.155 (ControlMap::IsValidUserEvent)

extern const char DAT_142d27534[];         // "Cursor"
extern unsigned __int64 DAT_1458d0780;
extern unsigned __int64 DAT_145a69010;
extern unsigned DAT_145a69018;

void __fastcall FUN_141b41d40(unsigned __int64* a1, const char* a2);
bool __fastcall FUN_141b20ce0(unsigned __int64 a1, unsigned int a2);
bool __fastcall FUN_141b20d70(unsigned __int64 a1, unsigned int a2);
extern "C" void FUN_142bd12e0(void);
extern "C" int FUN_142936bcc(void (*func)(void));

struct BSFixedString
{
    unsigned __int64 pData;
    unsigned int length;
    unsigned int pad;
};

struct ControlMap
{
    char pad_000[0x140];
    unsigned char byTextEntryCount;
    bool bIgnoreKeyboardMouse;
    bool bIgnoreActivateDisabledEvents;
};

struct UserEventMapping
{
    BSFixedString EventID;
    unsigned int eUserEventGroupFlag;
};

bool __fastcall FUN_141b29a90(  // src: PDB 1.10.155 (ControlMap::IsValidUserEvent)
    ControlMap* pControlMap,
    const UserEventMapping* arMapping,
    unsigned int aeDevice)
{
    if ((DAT_145a69018 & 1) == 0)
    {
        DAT_145a69018 |= 1;
        FUN_141b41d40(&DAT_145a69010, DAT_142d27534);
        FUN_142936bcc(FUN_142bd12e0);
    }

    if (arMapping->EventID.pData == DAT_145a69010)
    {
        return FUN_141b20d70(DAT_1458d0780, 0x200);
    }

    unsigned int eUserEventGroupFlag = arMapping->eUserEventGroupFlag;

    bool result = ((eUserEventGroupFlag & 0x10) == eUserEventGroupFlag)
        ? true
        : (pControlMap->bIgnoreActivateDisabledEvents && (eUserEventGroupFlag & 4) != 0)
            ? false
            : (pControlMap->bIgnoreKeyboardMouse && aeDevice <= 1)
                ? (eUserEventGroupFlag == 0xFFFFFFFF)
                : ((pControlMap->byTextEntryCount <= 0 || aeDevice != 0)
                   && (eUserEventGroupFlag == 0xFFFFFFFF
                    || FUN_141b20ce0(DAT_1458d0780, eUserEventGroupFlag)));
    return result;
}
}   // namespace f4m_141b29a90

// @f4 0x141b29b90
namespace f4m_141b29b90 {
struct BSFixedString;
void FUN_141b41ed0(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string; two equal strings share one entry.  src: modding community
struct BSFixedString {
    BSFixedString& operator=(const BSFixedString& other) throw()
    {
        FUN_141b41ed0(this, &other);
        return *this;
    }
    bool operator==(const BSFixedString& other) const throw() { return data == other.data; }

    void* data;
};

// A named item.
struct NamedItem {
    BSFixedString name;
    uint32_t value;
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t extra;
};

struct NamedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    NamedItem* begin() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data);
        }
        return result;
    }
    NamedItem* end() throw()
    {
        NamedItem* result = 0;
        if (size) {
            result = static_cast<NamedItem*>(data) + size;
        }
        return result;
    }
};

struct ItemTable {
    bool FUN_141b29b90(const BSFixedString& name, int32_t group, int32_t list, NamedItem* result) throw();

    uint64_t unk00;
    NamedItemArray* groups[1];
};

// Finds the item with the given name in one list of one group and copies it out; false when it is not there.
bool ItemTable::FUN_141b29b90(const BSFixedString& name, int32_t group, int32_t list, NamedItem* result) throw()
{
    NamedItemArray* lists = groups[group];
    if (lists) {
        NamedItemArray& items = lists[list];
        NamedItem* item = items.begin();
        NamedItem* last = items.end();
        for (; item != last; ++item) {
            if (item->name == name) {
                *result = *item;
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141b29b90

// @f4 0x141b29c30
namespace f4m_141b29c30 {
enum INPUT_DEVICE {
    kInputDevice_Keyboard = 0,
    kInputDevice_Mouse = 1,
    kInputDevice_Gamepad = 2,
    kInputDevice_Total = 4
};

class ControlMap {
public:
    struct UserEventMapping {
        uint64_t eventID;
        int32_t inputKey;
        uint8_t indexInContext;
        bool remappable;
        bool linked;
        uint8_t pad0F;
        int32_t userEventGroupFlag;
        uint32_t pad14;
    };

    template <class T>
    struct MappingArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        T* begin() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data);
            }
            return result;
        }
        T* end() {
            T* result = 0;
            if (size != 0) {
                result = static_cast<T*>(data) + size;
            }
            return result;
        }
    };

    struct InputContext {
        MappingArray<UserEventMapping> deviceMappings[kInputDevice_Total];
    };

    uint64_t singletonPad;
    InputContext* pControlMapA[33];

protected:
    unsigned short GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes);
};

// src: PC_PDB_2019 0x141b29c30
unsigned short ControlMap::GetMappings(INPUT_DEVICE aeDevice, unsigned char* apDataArray, unsigned int auiNumBytes) {
    apDataArray[0] = 5;
    unsigned short length = 3;

    MappingArray<UserEventMapping>& mappings = pControlMapA[0]->deviceMappings[aeDevice];
    UserEventMapping* it = mappings.begin();
    UserEventMapping* end = mappings.end();
    for (; it != end; ++it) {
        if (length >= auiNumBytes) {
            break;
        }
        if (it->remappable) {
            apDataArray[length++] = it->indexInContext;
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 24) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 16) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>((it->inputKey >> 8) & 0xFF);
            apDataArray[length++] = static_cast<unsigned char>(it->inputKey & 0xFF);
        }
    }

    apDataArray[2] = static_cast<unsigned char>(length & 0xFF);
    apDataArray[1] = static_cast<unsigned char>((length >> 8) & 0xF0);
    return length;
}
}   // namespace f4m_141b29c30
