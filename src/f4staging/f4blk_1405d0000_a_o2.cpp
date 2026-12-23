// src/f4staging/f4blk_1405d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405da060
namespace f4m_1405da060 {
// src: PC_PDB_2019 0x1405da060
class BGSScene
{
public:
    void SetSceneActive(bool abActive);
};

namespace TESObjectREFR_Events
{
    void SendQuestStartStop(unsigned int auiQuestID, bool abStart, bool abUnk);
}

template <class T> class Array_1405da060
{
public:
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESQuest
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12();
    virtual void AddChange(unsigned int auiChangeFlags); // slot 13
    char pad008[0x14 - 0x8];
    unsigned int uiFormID;                  // +0x14
    char pad018[0xf4 - 0x18];
    unsigned short usFlags;                 // +0xf4
    char pad0f6[0x290 - 0xf6];
    Array_1405da060<BGSScene*> kScenes;     // +0x290
    bool GetFlag13() const { return (usFlags >> 13) & 1; }
    void FreeCurrentInstanceData();
    void ShutDown();
};

void TESQuest::ShutDown()
{
    usFlags &= ~1;
    AddChange(2);
    for (BGSScene** it = kScenes.begin(), **last = kScenes.end(); it != last; ++it)
    {
        if (*it)
            (*it)->SetSceneActive(false);
    }
    TESObjectREFR_Events::SendQuestStartStop(uiFormID, false, false);
    if (!GetFlag13())
        FreeCurrentInstanceData();
    if (GetFlag13())
    {
        usFlags &= ~0x2000;
        AddChange(2);
    }
}
}   // namespace f4m_1405da060

// @f4 0x1405dafe0
namespace f4m_1405dafe0 {
struct TypeInfo_1405dafe0
{
    void* tag;                      
};

struct Item_1405dafe0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual TypeInfo_1405dafe0* unk18();
};

struct Object_1405dafe0
{
    uint32_t flags;                 
    uint32_t unk04;                 
    union
    {
        uint32_t inlineValue;       
        uint32_t* target;           
    };
    uint32_t unk10;                 
    uint32_t unk14;                 
};

struct Context_1405dafe0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    uint64_t unk60;                 
    uint64_t unk68;                 
    Item_1405dafe0** itemSlots;     
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    Object_1405dafe0* entries;       
    uint64_t unkc0;                 
    uint64_t unkc8;                 
    uint64_t unkd0;                 
    uint64_t unkd8;                 
    uint64_t unke0;                 
    uint64_t unke8;                 
    uint64_t unkf0;                 
    uint64_t unkf8;                 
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
    uint32_t count;                 
};

extern void* DAT_1458e29a8;

uint32_t FUN_1405e2ba0(Context_1405dafe0* context, void* arg2, uint32_t* value);
void FUN_1405f2130(Context_1405dafe0* context, uint32_t index, uint32_t* local);
void FUN_1405f1940(Object_1405dafe0* entry, uint32_t* local);

void FUN_1405dafe0(Context_1405dafe0* context, void* arg2, uint32_t* value)
{
    uint32_t index = FUN_1405e2ba0(context, arg2, value);
    if (index == -1)
        return;

    Item_1405dafe0* item = context->itemSlots[index];
    if (item != 0) {
        TypeInfo_1405dafe0* type = item->unk18();
        if (type->tag == DAT_1458e29a8) {
            uint32_t local = *value;
            FUN_1405f2130(context, index, &local);
            return;
        }
    }

    Object_1405dafe0& entry = context->entries[index];
    if (entry.unk10 != 0) {
        uint32_t toStore = *value;
        uint32_t* slot = (entry.flags & 0x80000000) ? &entry.inlineValue : entry.target;
        *slot = toStore;
    } else {
        uint32_t local = *value;
        FUN_1405f1940(&entry, &local);
        ++context->count;
    }
}
}   // namespace f4m_1405dafe0
