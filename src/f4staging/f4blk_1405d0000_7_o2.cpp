// src/f4staging/f4blk_1405d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"

// @f4 0x1405d7050
namespace f4m_1405d7050 {
struct Child_1405d7050 {
    unsigned char pad[0x28];
    uint8_t flags;
};

void FUN_14058e330(Child_1405d7050* child, uint32_t arg);

struct Parent_1405d7050 {
    unsigned char pad[0x290];
    Child_1405d7050** data;
    uint32_t capacity;
    uint32_t pad2;
    uint32_t size;

    Child_1405d7050** begin() { return size == 0 ? 0 : data; }
    Child_1405d7050** end() { return size == 0 ? 0 : data + size; }
};

void FUN_1405d7050(Parent_1405d7050* self, uint32_t arg)
{
    Child_1405d7050** it = self->begin();
    Child_1405d7050** last = self->end();
    for (; it != last; ++it) {
        Child_1405d7050* child = *it;
        if (child && (child->flags & 1))
            FUN_14058e330(child, arg);
    }
}
}   // namespace f4m_1405d7050

// @f4 0x1405d70c0
namespace f4m_1405d70c0 {
class TESQuest;
class BGSStoryEvent;
class PeriodicUpdateTimer;
class QueuedPromoteQuestTask;

struct QUEST_DATA {
    uint32_t delay;
    union {
        unsigned short flags;
        struct {
            unsigned char runtimeFlags;
            unsigned char persistenceFlags;
        } flagBytes;
    };
    unsigned char priority;
    unsigned char type;
};

struct BGSLocationLoadedStoryEvent {
    TESQuest* quest;
};

extern "C" void FUN_1407e7e00(BGSLocationLoadedStoryEvent* event, TESQuest* quest);
extern "C" unsigned int DAT_14374ab50;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
    friend class TESQuest;

protected:
    unsigned int AddEvent(unsigned int eventID, const void* eventData);
};

class BGSStoryTeller {
public:
    void BeginStartUpQuest(TESQuest* quest);
};

extern "C" BGSStoryTeller* DAT_1458d0778;

class TESQuest {
public:
    bool EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate);
    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* delayed);

private:
    enum { kRunning = 1, kRunOnce = 1, kStoppingBit = 7 };
    bool CanStart() const { return !(data.flagBytes.persistenceFlags & kRunOnce) || !bAlreadyRun; }
    bool IsStopping() const { return (data.flags >> kStoppingBit) & 1; }
    bool IsStartingOrStopping() const { return IsStopping() || spPromoteTask != 0; }

    char questFormData[0xf0];
    QUEST_DATA data;
    char questContents[0x1be];
    bool bAlreadyRun;
    char startupData[0x19];
    QueuedPromoteQuestTask* spPromoteTask;
};

// src: PC_PDB_2019 0x1405d70c0
bool TESQuest::EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate)
{
    abOutStartDelayed = false;
    if (!(data.flagBytes.runtimeFlags & kRunning)) {
        const bool canStart = CanStart();
        if (abImmediate) {
            if (canStart && FillAliases(0, 0, 0)) {
                DAT_1458d0778->BeginStartUpQuest(this);
                abOutStartDelayed = true;
                return true;
            }
            return false;
        }
        if (canStart) {
            BGSLocationLoadedStoryEvent queststarter;
            FUN_1407e7e00(&queststarter, this);
            BGSStoryEventManager::QInstance().AddEvent(DAT_14374ab50, &queststarter);
            abOutStartDelayed = true;
        }
        return canStart;
    }
    abOutStartDelayed = IsStartingOrStopping() && !IsStopping();
    return true;
}
}   // namespace f4m_1405d70c0

// @f4 0x1405d71e0
namespace f4m_1405d71e0 {
class TESQuest;

// src: PC_PDB_2019 (TESQuestStage: its index at 0x18)
class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abForce);

    char cData00[0x18];
    unsigned short usIndex;   // 0x18
};

namespace TESQuestEvent
{
    // src: PC_PDB_2019 (TESQuestEvent::Event; names assumed)
    struct Event
    {
        unsigned int uiType;   // 0x00
        TESQuest* pQuest;      // 0x08
    };
}

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace TESQuestEvent
{
    namespace
    {
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuestStage...>, 32 bytes: the quest's stages by index; a slot per
// index hash, each holding the stage's position in its high half and the next slot of the chain in its low half,
// 0xffff ending either; field names assumed)
struct StageScatterTable
{
    unsigned int QFirstSlot(unsigned short ausIndex) const { return pSlots[ausIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: m_listStages at 0x100, StageTable at 0x130, usCurrentStage at 0x2b4; the flags
// at 0xf4 assumed)
class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void AddChange(unsigned int auiChangeFlags);   // slot 13 (+0x68)

    bool SetStage(unsigned short ausIndex);

    char cData08[0xf4 - 8];
    unsigned int uiQuestFlags;            // 0xf4
    char cDataF8[0x100 - 0xf8];
    TESQuestStage** m_listStages;         // 0x100 (the buffer of the BSTArray<TESQuestStage*>)
    char cData108[0x130 - 0x108];
    StageScatterTable StageTable;         // 0x130
    char cData150[0x2b4 - 0x150];
    unsigned short usCurrentStage;        // 0x2b4
};

// Marks the stage done, raises the current stage to it and sends the stage event. False when the quest is not running
// or has no such stage.
// src: PC_PDB_2019 0x1405d71e0
bool TESQuest::SetStage(unsigned short ausIndex)
{
    if (uiQuestFlags & 1)
    {
        unsigned int uiSlot = StageTable.QFirstSlot(ausIndex);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            bool bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            const StageScatterTable& rTable = StageTable;
            while (!bFound)
            {
                if ((uiSlot & 0xffff) == 0xffff)
                    break;
                uiSlot = rTable.QNextSlot(uiSlot);
                bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            }
            if (bFound)
            {
                const bool bDone = m_listStages[uiSlot >> 16]->SetDone(this, false);
                if (ausIndex > usCurrentStage)
                    usCurrentStage = ausIndex;
                AddChange(0x80000000);
                TESQuestEvent::Event kEvent = { 2, this };
                TESQuestEvent::QEventSource().Notify(kEvent);
                return bDone;
            }
        }
    }
    return false;
}
}   // namespace f4m_1405d71e0

// @f4 0x1405d7370
namespace f4m_1405d7370 {
// One entry of the open-addressed table: the low 16 bits chain to the next bucket,
// the high 16 bits index the object table, and 0xffff0000 marks an empty bucket.
// src: reasoned name
struct Entry {
    char pad00[0x18];
    uint16_t key;        // +0x18
    uint8_t  flags;      // +0x1a
};

// The table itself.  src: reasoned name
struct Table {
    char pad000[0x100];
    Entry** objects;            // +0x100
    char pad108[0x30];
    volatile uint32_t* buckets; // +0x138
    uint32_t field140;          // +0x140
    uint32_t mask;              // +0x144
};

// Reports whether the key is present with bit 0 of the entry's flag byte set.
// src: reasoned name
bool FUN_1405d7370(Table* self, uint16_t key)
{
    uint32_t entry = self->buckets[key & self->mask];
    if ((entry & 0xffff0000) != 0xffff0000) {
        Entry** objects = self->objects;

        bool found = objects[entry >> 16]->key == key;
        while (!found && (entry & 0xffff) != 0xffff) {
            entry = self->buckets[entry & 0xffff];
            found = objects[entry >> 16]->key == key;
        }

        if (found && (objects[entry >> 16]->flags & 1) != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1405d7370

// @f4 0x1405d7420
namespace f4m_1405d7420 {
class TESQuestStageItem;typedef BSSimpleList<TESQuestStageItem*>List;
extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void*FUN_141b0efd0(size_t,unsigned,bool);void FUN_141b0f2e0(void*,bool);};extern Heap DAT_1438cc980;
inline void Free(void*p){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(p,false);}
inline void*Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}
class TESQuest{public:unsigned char unknown00[0xf4];unsigned char flags;static void GetQuestLog(List*,TESQuest*,bool,bool,bool);};
class TESQuestStageItem{public:unsigned char unknown00[0x16];bool displayed;TESQuest*owner;};
struct Player{unsigned char unknown00[0x7c8];List questLog;};extern Player*DAT_145aa4388;
struct Arena{void*data;void FUN_141b13830();Arena(){FUN_141b13830();}void*FUN_141b138a0(unsigned);};
struct TreeNode{unsigned char unknown00[0x30];void*child;unsigned char unknown38[0x68-0x38];unsigned count;};
struct FoundList{Arena arena;unsigned count,degree;TreeNode*root;void*last;FoundList():count(0),degree(6),root(0),last(0){TreeNode*n=(TreeNode*)arena.FUN_141b138a0(128);n->count=0;n->child=0;root=n;}void FUN_1405eed50();bool FUN_1405f7910(TESQuest**,TESQuest**);};
struct Node:List{Node(TESQuestStageItem*p){m_item=p;m_pkNext=0;}static void*operator new(size_t n){return Allocate(n);}};
void FUN_140550860(List*,bool,bool);
// src: PC_PDB_2019 0x1405d7420
void TESQuest::GetQuestLog(List*out,TESQuest*quest,bool completed,bool newest,bool all){if(!out)return;
 while(out->m_pkNext){List*next=out->m_pkNext->m_pkNext;out->m_pkNext->m_pkNext=0;List*node=out->m_pkNext;if(node){FUN_140550860(node,false,false);Free(node);}out->m_pkNext=next;}out->m_item=0;
 FoundList found;List*it=&DAT_145aa4388->questLog;
 while(it){TESQuestStageItem*item=it->m_item;if(!item)break;TESQuest*owner=item->owner;it=it->m_pkNext;
 if(!owner)continue;
 bool include = !quest ? ((completed==((owner->flags>>1)&1)||all) && !found.FUN_1405f7910(&owner,&owner)) : owner==quest; if(!include)continue;
 if(!item->displayed)continue;
 if(newest){List*last=out;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item)last->m_pkNext=new Node(item);else last->m_item=item;}
 else{if(out->m_item){List*node=new Node(out->m_item);node->m_pkNext=out->m_pkNext;out->m_pkNext=node;}out->m_item=item;}
 }
 found.FUN_1405eed50();
}
}   // namespace f4m_1405d7420

// @f4 0x1405d76d0
namespace f4m_1405d76d0 {
// FUN_1405d76d0: returns the 16-bit value at +0x2B4.
// src: reasoned (name unknown)
struct Object_1405d76d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint32_t unk2B0;  // 2B0
    uint16_t value;  // 2B4

    uint16_t FUN_1405d76d0();
};

uint16_t Object_1405d76d0::FUN_1405d76d0()
{
    return value;
}
}   // namespace f4m_1405d76d0

// @f4 0x1405d7a20
namespace f4m_1405d7a20 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void FUN_14058da70(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartEnabledScenes  // src: modding community (Buffout 4 PDB)
    void StartEnabledScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts the scenes that begin with the quest.
void TESQuest::StartEnabledScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->flags & 1)) {
            scene->FUN_14058da70(true);
        }
    }
}
}   // namespace f4m_1405d7a20

// @f4 0x1405d7a90
namespace f4m_1405d7a90 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void FUN_14058da70(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StopAllScenes  // src: modding community (Buffout 4 PDB)
    void StopAllScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Stops every scene of the quest.
void TESQuest::StopAllScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene) {
            scene->FUN_14058da70(false);
        }
    }
}
}   // namespace f4m_1405d7a90

// @f4 0x1405d7af0
namespace f4m_1405d7af0 {
void FUN_1405d7d30(void*);
void FUN_1405d7db0(void*);

void FUN_1405d7af0(void* apArg1)
{
    FUN_1405d7d30(apArg1);
    FUN_1405d7db0(apArg1);
}
}   // namespace f4m_1405d7af0

// @f4 0x1405d7b20
namespace f4m_1405d7b20 {
void FUN_1405e3070();
void FUN_141b503d0(void*, void (*)(), void*, int);

void FUN_1405d7b20(void* apArg1, void* apArg2)
{
    FUN_141b503d0(apArg2, FUN_1405e3070, apArg1, 0);
}
}   // namespace f4m_1405d7b20

// @f4 0x1405d7b40
namespace f4m_1405d7b40 {
void FUN_1405eaf20(void* apThis, bool** appResult);

bool FUN_1405d7b40(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_1405eaf20(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1405d7b40

// @f4 0x1405d7b70
namespace f4m_1405d7b70 {
void FUN_1405eae60(void* apThis, bool** appResult);

bool FUN_1405d7b70(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_1405eae60(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_1405d7b70

// @f4 0x1405d7be0
namespace f4m_1405d7be0 {
extern "C" uint8_t FUN_1402c21f0(void* self);
extern "C" void FUN_14058eed0(void* self);

extern "C" int32_t FUN_1405d7be0(void* self, void* obj)
{
    if (obj != nullptr) {
        uint8_t result;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xB0);
        if (ptr != nullptr) {
            result = FUN_1402c21f0(ptr);
        } else {
            uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 0xB8);
            result = static_cast<uint8_t>((flags >> 5) & 1);
        }
        if (result != 0) {
            FUN_14058eed0(obj);
        }
    }
    return 1;
}
}   // namespace f4m_1405d7be0

// @f4 0x1405d7c30
namespace f4m_1405d7c30 {
// Applies the update to the object.  src: reasoned name
extern "C" void FUN_14058da70(void* aObject, unsigned char aFlag);

// The object being updated.  src: reasoned name
struct Target
{
    char pad000[0xb8];
    unsigned char m_b8;  // 0xb8
};

// Updates the object when the flag allows it.
// src: reasoned name
int FUN_1405d7c30(unsigned char* a1, Target* a2)
{
    if (a2 != NULL && (*a1 == 0 || (a2->m_b8 & 1) != 0))
        FUN_14058da70(a2, *a1);

    return 1;
}
}   // namespace f4m_1405d7c30

// @f4 0x1405d7c70
namespace f4m_1405d7c70 {
struct Form_1405d7c70
{
    char pad00[0x28];
    uint32_t flags;             // 0x28
    char pad2c[0xb8 - 0x2c];
    uint32_t state;             // 0xb8

    bool IsBit8() const { return (state >> 8) & 1; }
};

struct Settings_1405d7c70
{
    char pad00[0x1e0];
    uint32_t count;             // 0x1e0
};

struct Owner_1405d7c70;

extern Settings_1405d7c70* DAT_1458d0898;

bool FUN_140c8ed50(Owner_1405d7c70* self, Form_1405d7c70* form);
void FUN_14058d1b0(Form_1405d7c70* form);

int FUN_1405d7c70(Owner_1405d7c70* self, Form_1405d7c70* form)
{
    if (form && (form->flags & 1))
    {
        if (!(DAT_1458d0898->count > 0) || (form->IsBit8() && !FUN_140c8ed50(self, form)))
            FUN_14058d1b0(form);
    }
    return 1;
}
}   // namespace f4m_1405d7c70

// @f4 0x1405d7cd0
namespace f4m_1405d7cd0 {
uint64_t FUN_14058d820(uint64_t, uint64_t);

uint32_t FUN_1405d7cd0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_14058d820(arg2, value2);
    return 1;
}
}   // namespace f4m_1405d7cd0

// @f4 0x1405d7d00
namespace f4m_1405d7d00 {
uint64_t FUN_14058e330(uint64_t, uint32_t);

uint32_t FUN_1405d7d00(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    if ((value1 & 1) == 0) {
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    FUN_14058e330(arg2, value2);
    return 1;
}
}   // namespace f4m_1405d7d00

// @f4 0x1405d7d30
namespace f4m_1405d7d30 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::StartOrEndScene  // src: modding community (Buffout 4 PDB)
    void FUN_14058ce60();

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }
};

// The scene manager.  src: reasoned
struct SceneManager {
    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)

    bool HasActive() const { return activeCount > 0; }
};

// The scene manager.  src: reasoned
extern SceneManager* DAT_1458d0898;

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartOrEndScenes  // src: modding community (Buffout 4 PDB)
    void StartOrEndScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts or ends every running scene that may run now.
void TESQuest::StartOrEndScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() && (!DAT_1458d0898->HasActive() || scene->RunsDuringActive())) {
            scene->FUN_14058ce60();
        }
    }
}
}   // namespace f4m_1405d7d30

// @f4 0x1405d7db0
namespace f4m_1405d7db0 {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::RunScene  // src: modding community (Buffout 4 PDB)
    void FUN_14058d1b0();

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)
};

// The scene manager.  src: reasoned
struct SceneManager {
    bool HasActive() const { return activeCount > 0; }

    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)
};

// The scene manager.  src: reasoned
extern SceneManager* DAT_1458d0898;

// The game's sound.  src: modding community (Buffout 4 PDB)
namespace TESAudio {
// TESAudio::QRadioCategoryPaused  // src: modding community (Buffout 4 PDB)
bool FUN_140c8ed50();
}

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::RunActiveScenes  // src: modding community (Buffout 4 PDB)
    void RunActiveScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Runs every running scene that may run now.
void TESQuest::RunActiveScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() &&
            (!DAT_1458d0898->HasActive() || (scene->RunsDuringActive() && !TESAudio::FUN_140c8ed50()))) {
            scene->FUN_14058d1b0();
        }
    }
}
}   // namespace f4m_1405d7db0

// @f4 0x1405d7e40
namespace f4m_1405d7e40 {
// Accepts a story manager visitor: the visitor visits this quest.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;

// src: RTTI (BGSStoryManagerTreeVisitor); slots 00-03 after CommonLibF4 BGSStoryManagerTreeForm.h
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor();
    virtual int32_t VisitBranchNode(BGSStoryManagerBranchNode& node) = 0;          // VisitControl
    virtual int32_t VisitQuestNode(BGSStoryManagerQuestNode& node, bool canReset) = 0;
    virtual int32_t VisitQuest(TESQuest& quest) = 0;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    int32_t FUN_1405d7e40(BGSStoryManagerTreeVisitor& visitor);
};

int32_t TESQuest::FUN_1405d7e40(BGSStoryManagerTreeVisitor& visitor)
{
    return visitor.VisitQuest(*this);
}
}   // namespace f4m_1405d7e40

// @f4 0x1405d7e60
namespace f4m_1405d7e60 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

void FUN_1405ecbe0(unsigned __int64, unsigned __int64, void*, Object*, unsigned char);

void FUN_1405d7e60(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	FUN_1405ecbe0(auiArg1, auiArg2, &apThis->k118, apThis, (unsigned char)auiArg3);
}
}   // namespace f4m_1405d7e60

// @f4 0x1405d7e90
namespace f4m_1405d7e90 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

void FUN_1405eca90(unsigned __int64, unsigned __int64, void*, Object*, unsigned char);

void FUN_1405d7e90(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	FUN_1405eca90(auiArg1, auiArg2, &apThis->k118, apThis, (unsigned char)auiArg3);
}
}   // namespace f4m_1405d7e90

// @f4 0x1405d7ec0
namespace f4m_1405d7ec0 {
namespace MemoryManager {
struct AutoScrapBuffer {
    char* buffer;
    AutoScrapBuffer(unsigned __int64 size, unsigned __int64 align) throw();
    ~AutoScrapBuffer() throw();
};
} // namespace MemoryManager

class DynamicMemoryManagementPol;
template <class T, int N, class P> struct BSStringT {
    char* pString;
    bool Set(const char* str, unsigned __int64 len) throw();
};
extern char DAT_142c4bb83[];

struct TESQuest {
    char pad[0x2b0];
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    virtual bool SetFormEditorID(const char* apEditorID);
};

// src: PC_PDB_2019 0x1405d7ec0
bool TESQuest::SetFormEditorID(const char* apEditorID)
{
    int size = (int)strlen(apEditorID) + 1;
    MemoryManager::AutoScrapBuffer kbuf(size, 8);
    char* text = kbuf.buffer;
    strcpy_s(text, size, apEditorID);
    const char* current = cFormEditorID.pString ? cFormEditorID.pString : DAT_142c4bb83;
    bool result = false;
    if (text) {
        if (_stricmp(current, text) != 0)
            goto changed;
    } else if (cFormEditorID.pString) {
        goto changed;
    }
    return result;
changed:
    cFormEditorID.Set(text, 0);
    return true;
}
}   // namespace f4m_1405d7ec0

// @f4 0x1405d7f80
namespace f4m_1405d7f80 {
class TESQuestStageItem;
class BGSQuestInstanceText;
class BGSBaseAlias;
class BGSQuestObjective;
class BGSLocation;
class TESGlobal;
class TESTopic;
class BGSScene;
class BGSStoryEvent;

struct QUEST_STAGE_DATA
{
    unsigned short uiIndex;      // +0x00: the stage's index
    unsigned short unk02;
    unsigned int unk04;
};

class TESQuestStage
{
public:
    BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator> ListStageItemsA;   // 0x00
    QUEST_STAGE_DATA m_Data;                                               // 0x18
};

// A scatter table whose slot words hold two 16-bit indices: the high half is the index into the
// array, the low half the next slot of the chain; 0xFFFF marks "none".
class BSTSmallIndexScatterTable
{
public:
    // Returns the first stage of a_stages whose index equals a_key, or null.
    template <class Array, class Key>
    __forceinline TESQuestStage* Find(const Array& a_stages, Key a_key) const
    {
        TESQuestStage* pResult = 0;
        const BSTSmallIndexScatterTable& table = *this;
        unsigned int uiSlot = table.m_pTable[a_key & table.m_uiMask];
        if ((uiSlot & 0xFFFF0000) != 0xFFFF0000) {
            TESQuestStage* const* pStages = static_cast<TESQuestStage* const*>(a_stages.data);
            if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                pResult = pStages[uiSlot >> 16];
            while (!pResult) {
                if ((uiSlot & 0xFFFF) == 0xFFFF)
                    break;
                uiSlot = m_pTable[uiSlot & 0xFFFF];
                if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                    pResult = pStages[uiSlot >> 16];
            }
        }
        return pResult;
    }

    unsigned __int64 unused000;      // 0x00
    unsigned int* m_pTable;          // 0x08: the slot words
    unsigned int m_uiSize;           // 0x10
    unsigned int m_uiMask;           // 0x14
    unsigned __int64 unk018;         // 0x18
};

class TESQuest
{
public:
    TESQuestStage* GetStage(unsigned short ausIndex) const;

    unsigned __int64 unused000[7];                                          // 0x00: bases BGSStoryManagerTreeForm, TESFullName
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;   // 0x38
    unsigned int uiCurrentInstanceID;                                       // 0x50
    unsigned int unused054;
    unsigned __int64 unk058[3];                                             // 0x58: FileOffsetA
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;               // 0x70
    unsigned __int64 unk088[6];                                             // 0x88: pAliasedLocMap
    unsigned __int64 unk0B8[3];                                             // 0xB8: hAliasedHandlesA
    BSReadWriteLock AliasAccessLock;                                        // 0xD0
    BGSLocation* pNonDormantLocation;                                       // 0xD8
    TESGlobal* pQuestCompleteXPGlobal;                                      // 0xE0
    BSFixedString cSWFFile;                                                 // 0xE8
    unsigned __int64 unk0F0;                                                // 0xF0: data
    unsigned int uiEventID;                                                 // 0xF8
    unsigned int unused0FC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;           // 0x100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 0x118
    BSTSmallIndexScatterTable StageTable;                                   // 0x130
    BSTSmallIndexScatterTable ObjectiveTable;                               // 0x150
    BSTSmallIndexScatterTable AliasesTable;                                 // 0x170
    unsigned __int64 unk190;                                                // 0x190: objConditions
    unsigned __int64 unk198;                                                // 0x198: StoryManagerConditions
    unsigned __int64 unk1A0[12];                                            // 0x1A0: BranchedDialogueA
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];                   // 0x200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;                      // 0x290
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;               // 0x2A8
    unsigned int uiTotalRefsAliased;                                        // 0x2B0
    unsigned short usCurrentStage;                                          // 0x2B4
    bool bAlreadyRun;                                                       // 0x2B6
    unsigned char unused2B7;
    unsigned __int64 unk2B8[2];                                             // 0x2B8: cFormEditorID
    const BGSStoryEvent* pStartEventData;                                   // 0x2C8
    unsigned __int64 unk2D0;                                                // 0x2D0: spPromoteTask
    unsigned __int64 unk2D8[3];                                             // 0x2D8: PromotedRefsArray
};

// src: PC_PDB_2019 0x1405d7f80
TESQuestStage* TESQuest::GetStage(unsigned short ausIndex) const
{
    return StageTable.Find(m_listStages, ausIndex);
}
}   // namespace f4m_1405d7f80
