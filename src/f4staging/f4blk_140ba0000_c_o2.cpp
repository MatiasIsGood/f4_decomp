// src/f4staging/f4blk_140ba0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140bac300
namespace f4m_140bac300 {
void FUN_140b1c300(void*);
void FUN_140baab90(void*);

void FUN_140bac300(void* apArg1)
{
    FUN_140b1c300(apArg1);
    FUN_140baab90(apArg1);
}
}   // namespace f4m_140bac300

// @f4 0x140bac330
namespace f4m_140bac330 {
void FUN_140b1c160(void*);
void FUN_140baab90(void*);

void FUN_140bac330(void* apArg1)
{
    FUN_140b1c160(apArg1);
    FUN_140baab90(apArg1);
}
}   // namespace f4m_140bac330

// @f4 0x140bac550
namespace f4m_140bac550 {
class RobotModMenu;

int FUN_140bac550(const RobotModMenu*)
{
    return 0;
}
}   // namespace f4m_140bac550

// @f4 0x140bac600
namespace f4m_140bac600 {
class RobotModMenu;

// src: RTTI (slot 40 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140bac600(RobotModMenu* object)
{
}
}   // namespace f4m_140bac600

// @f4 0x140bac610
namespace f4m_140bac610 {
void FUN_140baafc0(void*, void*, int);

void FUN_140bac610(void* apArg1, void* apArg2)
{
    FUN_140baafc0(apArg1, apArg2, 0);
}
}   // namespace f4m_140bac610

// @f4 0x140bac620
namespace f4m_140bac620 {
void FUN_1412c13d0(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bac620(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[44](arg0);
    FUN_1412c13d0((arg0 + 0x4A8), result2, 0, 0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x558)) = 1;
}
}   // namespace f4m_140bac620

// @f4 0x140bac6e0
namespace f4m_140bac6e0 {
class TESBoundObject;
class TESObjectREFR;
class RobotModMenu;

// Intrusive reference-counted header stored inside game objects (vtable, then count).
class NiRefCountedLite {
public:
    virtual ~NiRefCountedLite();
    virtual void Free();
    long refCount;
};

// Stand-in for the object layout the function reads: refcount header at +0x20, base object at +0xe0.
class TESObjectREFR {
public:
    unsigned char pad_0000[0x20];
    NiRefCountedLite refHeader;
    unsigned char pad_0030[0xb0];
    TESBoundObject* baseObject;
};

// Drops one reference taken by the handle resolver (the pointer is known to be non-null here).
inline void ReleaseRefLite(TESObjectREFR* ref) {
    NiRefCountedLite* h = &ref->refHeader;
    long old = _InterlockedExchangeAdd(&h->refCount, -1);
    if (((old - 1) & 0x3ff) == 0) {
        h->Free();
    }
}

const uint32_t* FUN_1409e7980(uint32_t* out);
bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR** out);

class RobotModMenu {
public:
    virtual TESBoundObject* GetCurrentObj();
};

// src: PC_PDB_2019 0x140bac6e0
TESBoundObject* RobotModMenu::GetCurrentObj() {
    uint32_t sprobot;
    const uint32_t* h = FUN_1409e7980(&sprobot);
    TESObjectREFR* spRef = 0;
    FUN_14000ac90(h, &spRef);
    TESBoundObject* result = spRef->baseObject;
    ReleaseRefLite(spRef);
    return result;
}
}   // namespace f4m_140bac6e0

// @f4 0x140bacae0
namespace f4m_140bacae0 {
extern unsigned char DAT_143759a2c;
void FUN_140bacae0(const void* context, unsigned char value)
{
    DAT_143759a2c = value;
}
}   // namespace f4m_140bacae0

// @f4 0x140bacaf0
namespace f4m_140bacaf0 {
class RobotModMenu;

// src: RTTI (slot 46 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140bacaf0(RobotModMenu* object)
{
}
}   // namespace f4m_140bacaf0

// @f4 0x140bacb00
namespace f4m_140bacb00 {
struct RobotCustomizationData_140bacb00;

struct RobotReferenceCount_140bacb00 {
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long count;
};

struct RobotReference_140bacb00 {
    char unknown0[0x20];
    RobotReferenceCount_140bacb00 referenceCount;
    char unknown1[0xd0];
    RobotCustomizationData_140bacb00* customization;
};

uint32_t* FUN_1409e7980(uint32_t* handle);
void FUN_14000ac90(uint32_t* handle, RobotReference_140bacb00** reference);

struct RobotModMenu {
    RobotCustomizationData_140bacb00* FUN_140bacb00();
};

RobotCustomizationData_140bacb00* RobotModMenu::FUN_140bacb00()
{
    uint32_t handle;
    uint32_t* initializedHandle = FUN_1409e7980(&handle);
    RobotReference_140bacb00* reference = 0;
    FUN_14000ac90(initializedHandle, &reference);
    if (reference) {
        RobotCustomizationData_140bacb00* result = reference->customization;
        RobotReferenceCount_140bacb00& count = reference->referenceCount;
        if (((_InterlockedExchangeAdd(&count.count, -1) - 1) & 0x3ff) == 0) {
            count.DeleteThis();
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_140bacb00

// @f4 0x140bacb70
namespace f4m_140bacb70 {
class BGSKeyword;
class BGSConstructibleObject;

// A list of keywords of one type.  src: PC_PDB_2019 (class name)
template <int TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 (bound name)
    bool HasKeyword(BGSKeyword* apKeyword) const;
    uint8_t pad00[0x10];
};

// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name and field names)
    class Mod {
    public:
        uint8_t pad00[0xb0];
        BGSTypedKeywordValueArray<4> FilterKeywords;   // +B0
    };
}
}

// CRC-32 hashes.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name)
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

// A hash set of mods.  src: reasoned; layout src: modding community (CommonLibF4 BSTScatterTable)
struct ModHashSet {
    struct Entry {
        BGSMod::Attachment::Mod* key;
        Entry* next;
    };
    // Tells whether the set holds a mod.  src: reasoned
    __forceinline bool Contains(BGSMod::Attachment::Mod* pmod) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(pmod), 0);
        Entry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (entry && entry->next) {
            do {
                if (entry->key == pmod) {
                    return true;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    Entry* sentinel;       // +18
    uint64_t pad20;
    Entry* entries;        // +28
};
// The mods the robot menu does not offer.  src: reasoned
extern ModHashSet DAT_143759ac0;

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // src: PC_PDB_2019 (bound name)
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);

    // One node of the robot's tree of mod slots.  src: PC_PDB_2019 (class name); layout src: reasoned (the mods +20,
    // their count +30, the current mod +48, the slot index +4C; the elements have Mod's FilterKeywords at +B0)
    class ModTreeNode {
    public:
        // The mod being shown, if any.  src: reasoned
        BGSMod::Attachment::Mod* GetCurrentMod() const { return currentIndex < modCount ? mods[currentIndex] : 0; }

        uint8_t pad00[0x20];
        BGSMod::Attachment::Mod** mods;   // +20
        uint32_t modCapacity;
        uint32_t pad2C;
        uint32_t modCount;         // +30
        uint8_t pad34[0x14];
        uint32_t currentIndex;     // +48
        uint8_t slotIndex;         // +4C
    };
}
// The root of the mod slot tree.  src: reasoned
extern BuildABot::ModTreeNode* DAT_145a5f8b0;
// The keyword of the mods whose slot takes no loose mods.  src: reasoned
extern BGSKeyword* DAT_1459dcb08;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x2c8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        BGSMod::Attachment::Mod* mod;            // +00
        uint8_t pad08[0x28];
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
    // src: PC_PDB_2019 (field type BSTArray<WorkbenchMenuBase::ModChoiceData>)
    struct ModChoiceDataArray {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
    };

    ModChoiceDataArray ModChoiceArray;                // +2D0
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// Adds a loose mod to the choices, unless the current mod's slot takes no loose mods, the mod is one the menu does not
// offer or cannot go in the slot, or the choices hold it at that rank already.  src: PC_PDB_2019 0x140bacb70
bool RobotModMenu::AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank)
{
    BGSMod::Attachment::Mod* currentMod = DAT_145a5f8b0 ? DAT_145a5f8b0->GetCurrentMod() : 0;
    if ((currentMod && DAT_1459dcb08 && currentMod->FilterKeywords.HasKeyword(DAT_1459dcb08)) ||
        DAT_143759ac0.Contains(pmod) ||
        (DAT_145a5f8b0 && pmod && !BuildABot::CanModBePlacedAtIdx(*pmod, DAT_145a5f8b0->slotIndex))) {
        return false;
    }
    int index = -1;
    for (uint32_t i = 0; i < ModChoiceArray.size && index == -1; ++i) {
        const ModChoiceData& choice = ModChoiceArray.data[i];
        if (choice.mod == pmod && choice.rank == crank) {
            index = i;
        }
    }
    bool added = index == -1;
    if (added) {
        ExamineMenu::AddLooseModToModChoiceArray(pmod, 0);
    }
    return added;
}
}   // namespace f4m_140bacb70

// @f4 0x140bacd40
namespace f4m_140bacd40 {
void FUN_1409e8210(char*);
extern char DAT_143759a18[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140bacd40(char* arg0, void* arg1)
{
    FUN_1409e8210(DAT_143759a18);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x100));
    (*reinterpret_cast<void (***)(char*, void*)>((arg0 + 0x100)))[6]((arg0 + 0x100), arg1);
}
}   // namespace f4m_140bacd40
