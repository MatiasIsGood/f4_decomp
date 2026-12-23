// src/f4staging/f4blk_140410000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x1404150e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404150e0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1459d74f0;
extern uint32_t DAT_1459d7548;
extern void FUN_142b69cf0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404150e0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7548 & initialized) == 0) {
        DAT_1459d7548 |= initialized;
        DAT_1459d74f0.Initialize();
        FUN_142936bcc(&FUN_142b69cf0);
    }
    return &DAT_1459d74f0;
}
}   // namespace f4m_1404150e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140415180
namespace f4m_140415180 {
uint64_t FUN_1404150e0();
void FUN_14042c8c0(uint64_t object, uint64_t* values);

void FUN_140415180(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = FUN_1404150e0();
    FUN_14042c8c0(object, values);
}
}   // namespace f4m_140415180

// @f4 0x140415210
namespace f4m_140415210 {
// Reference-counted base of the scene graph objects: vtable, then the count.
class NiRefObject
{
public:
    virtual void Unused();      // 00
    virtual void DeleteThis();  // 08

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    long refCount;  // 08
};

struct NiExtraDataContainer;

// Shared header of the scene graph objects.
class NiObjectNET : public NiRefObject
{
public:
    void* name;                       // 10
    NiRefObject* controller;          // 18
    NiExtraDataContainer* extraData;  // 20
};

class NiAVObject : public NiObjectNET
{
public:
    NiAVObject* parent;  // 28
};

struct BIPOBJECT
{
    unsigned char pad00[0x30];
    NiAVObject* partClone;  // 30
};

struct BIPED_OBJECT;

// Growable arena of scene-graph pointers, N elements per page.
class BSTObjectArena
{
public:
    struct Page
    {
        NiAVObject* buffer[32];  // 000
        Page* pNext;             // 100

        char* Begin() { return reinterpret_cast<char*>(buffer); }
        char* End() { return reinterpret_cast<char*>(&pNext); }
    };

    struct Iterator
    {
        NiAVObject** pCurrPos;  // 00
        Page* pCurrPage;        // 08

        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(NiAVObject** a_pos, Page* a_page) : pCurrPos(a_pos), pCurrPage(a_page) {}
    };

    // A position that leaves the current page is moved onto the next page.
    static char* NormalizePos(Page* pPage, char* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End()) {
            Page* pNext = pPage->pNext;
            if (pNext != nullptr)
                pPos = pNext->Begin();
        }
        return pPos;
    }

    // An empty arena has nothing to walk, so it yields the end position.
    Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr)
                   : Iterator(pHead != nullptr ? reinterpret_cast<NiAVObject**>(pCurrHeadPos) : nullptr, pHead);
    }

    Iterator End()
    {
        return Iterator(reinterpret_cast<NiAVObject**>(NormalizePos(pCurr, pCurrAddPos)), nullptr);
    }

    // Index of the first slot that holds the object, -1 when it is not in the arena.
    __forceinline int FindIndex(NiAVObject* a_object)
    {
        int index = 0;
        Iterator it = Begin();
        Iterator itEnd = End();
        for (; it.pCurrPos != itEnd.pCurrPos;) {
            if (*it.pCurrPos == a_object)
                return index;
            ++it.pCurrPos;
            ++index;
            if (it.pCurrPos >= reinterpret_cast<NiAVObject**>(it.pCurrPage->End())) {
                it.pCurrPage = it.pCurrPage->pNext;
                if (it.pCurrPage != nullptr)
                    it.pCurrPos = reinterpret_cast<NiAVObject**>(it.pCurrPage->Begin());
            }
        }
        return -1;
    }

    void* scrapHeap;         // 00
    Page* pHead;             // 08
    Page** ppTail;           // 10
    Page* pCurr;             // 18
    Page* pAvail;            // 20
    char* pCurrAddPos;       // 28
    char* pCurrHeadPos;      // 30
    unsigned int Size;       // 38
};

NiAVObject** FUN_1403056e0(BSTObjectArena* pArena);

// Adds the parent node of a part clone to the arena unless it is already in it.
// src: PC_PDB_2019 0x140415210
char FUN_140415210(const BSTObjectArena** a_arenaRef, const BIPED_OBJECT* a_biped, const BIPOBJECT* arObject)
{
    NiAVObject* pPart = arObject->partClone;
    if (pPart == nullptr)
        return 1;

    NiAVObject* pNode = pPart->parent;
    if (pNode == nullptr)
        return 1;
    pNode->IncRefCount();

    BSTObjectArena* pArena = const_cast<BSTObjectArena*>(*a_arenaRef);
    int index = pArena->FindIndex(pNode);

    if (index == -1) {
        NiAVObject** pSlot = FUN_1403056e0(pArena);
        if (pSlot != nullptr) {
            *pSlot = pNode;
            pNode->IncRefCount();
            *pSlot = pNode;
        }
    }

    if (pNode->DecRefCount() == 0)
        pNode->DeleteThis();
    return 1;
}
}   // namespace f4m_140415210

// @f4 0x140415340
namespace f4m_140415340 {
extern uint8_t FUN_14081cdb0(void *component);
// src: reasoned — stores an object's component query result and returns its
// truth value.
uint32_t StoreComponentQueryResult(uint8_t **output, void *object) {
  **output = FUN_14081cdb0(static_cast<uint8_t *>(object) + 0x48);
  return **output != 0;
}
}   // namespace f4m_140415340

// @f4 0x140415390
namespace f4m_140415390 {
typedef uint64_t (*MemberCallback140415390_19)(uint64_t);
uint64_t FUN_141d81150(uint64_t, uint8_t);
uint64_t FUN_141ba3be0(uint64_t, uint64_t);

uint32_t FUN_140415390(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(arg2 == value91)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult251 = (*reinterpret_cast<const MemberCallback140415390_19*>(value141 + 0x460))(arg2);
        if (!(callResult251 == 0)) {
            FUN_141d81150(callResult251, 1);
            const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            FUN_141ba3be0(callResult251, value491);
        }
    }
    return 0;
}
}   // namespace f4m_140415390

// @f4 0x1404153f0
namespace f4m_1404153f0 {
// src: PC_PDB_2019 0x1404153f0

class NiAVObject;
class bhkCharacterController;

class bhkNPCollisionObject
{
public:
	static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
};

class TESObjectREFR
{
public:
	virtual void vf000();
	virtual void vf001();
	virtual void vf002();
	virtual void vf003();
	virtual void vf004();
	virtual void vf005();
	virtual void vf006();
	virtual void vf007();
	virtual void vf008();
	virtual void vf009();
	virtual void vf010();
	virtual void vf011();
	virtual void vf012();
	virtual void vf013();
	virtual void vf014();
	virtual void vf015();
	virtual void vf016();
	virtual void vf017();
	virtual void vf018();
	virtual void vf019();
	virtual void vf020();
	virtual void vf021();
	virtual void vf022();
	virtual void vf023();
	virtual void vf024();
	virtual void vf025();
	virtual void vf026();
	virtual void vf027();
	virtual void vf028();
	virtual void vf029();
	virtual void vf030();
	virtual void vf031();
	virtual void vf032();
	virtual void vf033();
	virtual void vf034();
	virtual void vf035();
	virtual void vf036();
	virtual void vf037();
	virtual void vf038();
	virtual void vf039();
	virtual void vf040();
	virtual void vf041();
	virtual void vf042();
	virtual void vf043();
	virtual void vf044();
	virtual void vf045();
	virtual void vf046();
	virtual void vf047();
	virtual void vf048();
	virtual void vf049();
	virtual void vf050();
	virtual void vf051();
	virtual void vf052();
	virtual void vf053();
	virtual void vf054();
	virtual void vf055();
	virtual void vf056();
	virtual void vf057();
	virtual void vf058();
	virtual void vf059();
	virtual void vf060();
	virtual void vf061();
	virtual void vf062();
	virtual void vf063();
	virtual void vf064();
	virtual void vf065();
	virtual void vf066();
	virtual void vf067();
	virtual void vf068();
	virtual void vf069();
	virtual void vf070();
	virtual void vf071();
	virtual void vf072();
	virtual void vf073();
	virtual void vf074();
	virtual void vf075();
	virtual void vf076();
	virtual void vf077();
	virtual void vf078();
	virtual void vf079();
	virtual void vf080();
	virtual void vf081();
	virtual void vf082();
	virtual void vf083();
	virtual void vf084();
	virtual void vf085();
	virtual void vf086();
	virtual void vf087();
	virtual void vf088();
	virtual void vf089();
	virtual void vf090();
	virtual void vf091();
	virtual void vf092();
	virtual void vf093();
	virtual void vf094();
	virtual void vf095();
	virtual void vf096();
	virtual void vf097();
	virtual void vf098();
	virtual void vf099();
	virtual void vf100();
	virtual void vf101();
	virtual void vf102();
	virtual void vf103();
	virtual void vf104();
	virtual void vf105();
	virtual void vf106();
	virtual void vf107();
	virtual void vf108();
	virtual void vf109();
	virtual void vf110();
	virtual void vf111();
	virtual void vf112();
	virtual void vf113();
	virtual void vf114();
	virtual void vf115();
	virtual void vf116();
	virtual void vf117();
	virtual void vf118();
	virtual void vf119();
	virtual void vf120();
	virtual void vf121();
	virtual void vf122();
	virtual void vf123();
	virtual void vf124();
	virtual void vf125();
	virtual void vf126();
	virtual void vf127();
	virtual void vf128();
	virtual void vf129();
	virtual void vf130();
	virtual void vf131();
	virtual void vf132();
	virtual void vf133();
	virtual void vf134();
	virtual void vf135();
	virtual void vf136();
	virtual void vf137();
	virtual void vf138();
	virtual void vf139();
	virtual NiAVObject* Get3D() const;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned char unk18;
	unsigned char unk19;
	unsigned char ucFormType;  // 1a
};

class Actor : public TESObjectREFR
{
public:
	bhkCharacterController* GetCharController() const;
};

class BGSHavokSaveData
{
public:
	unsigned long long unk00;
	unsigned long long unk08;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	const TESObjectREFR* pRefr;  // 40
	NiAVObject* pNode;  // 48
	bhkNPCollisionObject* pCollision;  // 50
	unsigned long long unk58;
	unsigned int uiCount60;
	unsigned int uiCount64;
	unsigned int uiCount68;
	unsigned int uiCount6c;
	unsigned char ucFlags;  // 70
};

struct GatherLambdaB
{
	BGSHavokSaveData* pData;
	unsigned int* puiCount;
};

struct GatherLambdaA
{
	bhkNPCollisionObject** ppFound;
	GatherLambdaB* pB;
};

struct GatherLambdaC
{
	GatherLambdaB* pB;
	BGSHavokSaveData* pData;
};

void FUN_140423580(NiAVObject* apNode, const GatherLambdaA& arFunctor);
void FUN_140423db0(bhkNPCollisionObject* apFound, const GatherLambdaC& arFunctor);

void FUN_1404153f0(const TESObjectREFR& arRefr, BGSHavokSaveData& arHavokSaveData)
{
	NiAVObject* pNode = arRefr.Get3D();
	if (!pNode)
		return;
	arHavokSaveData.pRefr = &arRefr;
	arHavokSaveData.pNode = pNode;
	arHavokSaveData.pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(pNode);

	bhkNPCollisionObject* pFound = 0;
	unsigned int uiCount = 0;
	GatherLambdaB kB = { &arHavokSaveData, &uiCount };
	{
		GatherLambdaA kA = { &pFound, &kB };
		FUN_140423580(pNode, kA);
	}
	{
		GatherLambdaC kC = { &kB, &arHavokSaveData };
		FUN_140423db0(pFound, kC);
	}

	if (arHavokSaveData.uiCount60 && arHavokSaveData.uiCount64)
		arHavokSaveData.ucFlags |= 4;
	else if (arHavokSaveData.uiCount60)
		arHavokSaveData.ucFlags |= 1;
	if (arHavokSaveData.uiCount68 || uiCount)
		arHavokSaveData.ucFlags |= 4;
	if (arHavokSaveData.uiCount6c > 0)
		arHavokSaveData.ucFlags |= 0x20;
	const Actor* pActor = arRefr.ucFormType == 0x41 ? static_cast<const Actor*>(&arRefr) : 0;
	if (pActor && pActor->GetCharController())
		arHavokSaveData.ucFlags |= 0x10;
}
}   // namespace f4m_1404153f0

// @f4 0x140415510
namespace f4m_140415510 {
struct Entry_140415510 {
    uint16_t unk00;
    uint8_t unk02[0x16];
    uint16_t flags18;          
    uint8_t unk1a[0x26];
    uint8_t flags40;           
};

struct Owner_140415510 {
    uint8_t unk00[0x50];
    Entry_140415510* unk50;
    uint8_t unk58[0x08];
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint8_t unk6c[0x04];
    uint8_t flags70;           
};

int* FUN_141d7f7c0(Entry_140415510* entry, void* out);
void* FUN_140305650(Owner_140415510* owner);
Entry_140415510* FUN_141d7f660(Entry_140415510* entry);

void FUN_140415510(uint8_t* context, Entry_140415510* entry)
{
    uint32_t limitOut;
    int* limit = FUN_141d7f7c0(entry, &limitOut);
    if (*limit == 0x7fffffff)
        return;

    Owner_140415510* owner = *(Owner_140415510**)context;
    void* slot = FUN_140305650(owner);
    if (slot != 0)
        *(Entry_140415510**)slot = entry;

    Entry_140415510* resolved = FUN_141d7f660(entry);

    owner = *(Owner_140415510**)context;
    if (entry == owner->unk50)
        owner->flags70 |= 2;

    if (resolved->flags40 & 8) {
        ++(*(Owner_140415510**)context)->unk60;
    } else {
        ++(*(Owner_140415510**)context)->unk64;
    }

    if (resolved->flags40 & 4)
        ++(*(Owner_140415510**)context)->unk68;

    uint16_t bits = entry->flags18;
    if ((uint8_t)((bits >> 10) & 1))
        ++**(uint32_t**)(context + 8);
}
}   // namespace f4m_140415510

// @f4 0x1404155c0
namespace f4m_1404155c0 {
struct Object_1404155c0
{
    char pad00[0x10];
    void* type;                 // 0x10
};

struct Context_1404155c0
{
    Object_1404155c0** found;   // 0x00
    void* collection;           // 0x08
};

extern void* DAT_1458d5010;

void* FUN_141d7f370(Object_1404155c0* object);
void FUN_140415510(void* collection, void* item);

int FUN_1404155c0(Context_1404155c0* context, Object_1404155c0* object)
{
    if (object->type == DAT_1458d5010)
    {
        *context->found = object;
        return 2;
    }
    void* item = FUN_141d7f370(object);
    if (item)
        FUN_140415510(context->collection, item);
    return 0;
}
}   // namespace f4m_1404155c0

// @f4 0x140415630
namespace f4m_140415630 {
uint64_t FUN_140415510(uint64_t);

uint32_t FUN_140415630(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 0;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    FUN_140415510(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value3 + 0x6c) = (*reinterpret_cast<const uint32_t*>(value3 + 0x6c) + 1);
    return 0;
}
}   // namespace f4m_140415630

// @f4 0x140415660
namespace f4m_140415660 {
// src: PDB 1.10.155 (the function's name, in the comment above it, and its parameter and local names)
// src: PDB 1.10.155 (class, member and enumeration names, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for float 0x1400088c0 and for unsigned char 0x140043f00, SaveSimpleData<float> 0x1400086d0 and
// <unsigned char> 0x1400419d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }
    void SaveData(const unsigned char* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned char))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned char), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (members, the enumeration's name; the size of the part used here)
class NiControllerSequence
{
public:
    enum AnimState
    {
    };

    uint8_t unknown000[0x50];
    float m_fLastTime;
    float m_fWeightedLastTime;
    uint8_t unknown058[0x10];
    AnimState m_eState;
    float m_fOffset;
    uint8_t unknown070[0x8];
    float m_fDestFrame;
};

void FUN_140415660(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);

// `anonymous namespace'::SequenceSaveGame (src: PDB 1.10.155), a function of TESObjectREFR.cpp's anonymous namespace:
// its decorated name is unique to that file, so it keeps its placeholder name here (ruling 27.1).
// Saves a playing sequence: its offset moved by the given time, its state, the last time and weighted last time it
// ran, and the frame it heads for. The metadata argument is unused by these writes and the game's code shows no value
// for it: written 0.
void FUN_140415660(const NiControllerSequence& arSequence, BGSSaveGameBuffer* apSaveGameBuffer, float afTime)
{
    float foffset = afTime + arSequence.m_fOffset;
    apSaveGameBuffer->SaveData(&foffset, sizeof(foffset), 0);
    unsigned char cstate = static_cast<unsigned char>(arSequence.m_eState);
    apSaveGameBuffer->SaveData(&cstate, sizeof(cstate), 0);
    float fsave = arSequence.m_fLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fWeightedLastTime;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
    fsave = arSequence.m_fDestFrame;
    apSaveGameBuffer->SaveData(&fsave, sizeof(fsave), 0);
}
}   // namespace f4m_140415660

// @f4 0x140415770
namespace f4m_140415770 {
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* dest, unsigned int size, unsigned int elementSize);
};

class NiControllerSequence
{
public:
    enum AnimState { INACTIVE = 0 };
    void SetupSequenceFromLoadedData(float afA, float afB, float afC, float afD, const AnimState& aeState);
    char pad00[0x6c];
    float m_fOffset;            // 0x6c
};

namespace {

// src: PC_PDB_2019 0x140415770
void SequenceLoadGame(NiControllerSequence& arSequence, BGSLoadGameBuffer* apLoadGameBuffer, float afTime)
{
    float foffset = 0.0f;
    apLoadGameBuffer->LoadDataEndian(&foffset, 4, 4);
    uint8_t cstate = 0;
    arSequence.m_fOffset = foffset - afTime;
    apLoadGameBuffer->LoadDataEndian(&cstate, 1, 1);
    float fweightedLastTime;
    apLoadGameBuffer->LoadDataEndian(&fweightedLastTime, 4, 4);
    float flastTime;
    apLoadGameBuffer->LoadDataEndian(&flastTime, 4, 4);
    float fdestFrame;
    apLoadGameBuffer->LoadDataEndian(&fdestFrame, 4, 4);
    if (afTime > -FLT_MAX)
    {
        NiControllerSequence::AnimState state = (NiControllerSequence::AnimState)cstate;
        arSequence.SetupSequenceFromLoadedData(afTime, fweightedLastTime, flastTime, fdestFrame, state);
    }
}

}
}   // namespace f4m_140415770

// @f4 0x140415890
namespace f4m_140415890 {
class TESForm;

class ObjectRefHandle
{
public:
    ObjectRefHandle() {}
    uint32_t handle;
};

class ExtraDataList
{
public:
    ObjectRefHandle FUN_14008b620();
};

struct InventoryStack
{
    const void* const* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

struct InventoryItem
{
    TESForm* object;
    InventoryStack* stackData;
};

class InventoryOwner;

struct StackIndexFinder
{
    InventoryOwner* owner;
    const uint32_t* handle;
    int* index;

    int FUN_140415890(const InventoryItem& item) const;
};

// Records the position of the stack whose extra data refers to the handle; returns 1 while still searching.
int StackIndexFinder::FUN_140415890(const InventoryItem& item) const
{
    if (item.object == *reinterpret_cast<TESForm* const*>(reinterpret_cast<const uint8_t*>(owner) + 0xE0)) {
        const uint32_t& key = *handle;
        int& result = *index;
        int position = 0;
        InventoryStack* stack = item.stackData;
        do {
            if (!stack)
                break;
            if (stack->extra->FUN_14008b620().handle == key)
                result = position;
            else
                ++position;
            stack = stack->nextStack;
        } while (result == -1);
    }
    return *index == -1;
}
}   // namespace f4m_140415890

// @f4 0x140415950
namespace f4m_140415950 {
// Stand-in for the extra-data list node whose original-reference handle is tested.
struct ExtraDataNode
{
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 field10;
    void* pExtraData;
};

// Captured state of the inventory stack visitor.
struct StackVisitor
{
    int* pRefCount;
    int* pResult;
    int* pCounter;

    int FUN_140415950(ExtraDataNode* pNode);
};

struct ReferenceHandle
{
    int iBits;
};

// ExtraDataList::GetOriginalReferenceHandle  // src: PDB 1.10.155
ReferenceHandle* FUN_14008b620(void* pExtraData, ReferenceHandle* pOutHandle);

// <lambda_e49b2a423839891195d279590112f581>::operator()  // src: PDB 1.10.155
int StackVisitor::FUN_140415950(ExtraDataNode* pNode)
{
    void* pExtraData = pNode->pExtraData;
    int* pRefCount = this->pRefCount;
    ReferenceHandle handle;
    if (FUN_14008b620(pExtraData, &handle)->iBits == *pRefCount)
    {
        *pResult = *pCounter;
    }
    else
    {
        ++*pCounter;
    }
    return *pResult == -1;
}
}   // namespace f4m_140415950

// @f4 0x1404159b0
namespace f4m_1404159b0 {
struct ChainParent;

// A node in a chain of parents (+0x40); the walk stops at the first node that neither has flag bit 5 set nor answers
// the query at virtual slot 0x27.
struct ChainNode
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void* Query();

	unsigned long long m_word08;
	unsigned short m_flag0 : 1;
	unsigned short m_flag1 : 1;
	unsigned short m_flag2 : 1;
	unsigned short m_flag3 : 1;
	unsigned short m_flag4 : 1;
	unsigned short m_passThrough : 1;
	unsigned short m_flag6 : 1;
	unsigned short m_flag7 : 1;
	unsigned short m_bits08 : 8;
	unsigned short m_word12;
	unsigned int m_word14;
	unsigned long long m_word18;
	unsigned long long m_word20;
	unsigned long long m_word28;
	unsigned long long m_word30;
	unsigned long long m_word38;
	ChainParent* m_parent;

	bool PassesThrough() const { return m_passThrough; }
};

// The same walk for the parent's type; the linker folded its identical code into this function's.
bool FUN_1404159b0(ChainParent* a_node, bool a_walk);

bool FUN_1404159b0(ChainNode* a_node, bool a_walk)
{
	if (a_node)
	{
		if (a_walk)
		{
			if (a_node->PassesThrough() || a_node->Query())
				return FUN_1404159b0(a_node->m_parent, a_walk);
		}
		return true;
	}
	return false;
}
}   // namespace f4m_1404159b0

// @f4 0x140415a30
namespace f4m_140415a30 {
struct NiRTTI;

extern NiRTTI DAT_145c0a1f8;
extern NiRTTI DAT_145c0a860;

struct NiTimeController
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const; // +0x10
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual bool IsRelevant() const; // +0x160

    uint8_t unk08[0x38];
    NiTimeController* next; // +0x40
};

struct NiAVObject
{
    virtual void v0();
    virtual void v1();
    virtual const NiRTTI* GetRTTI() const; // +0x10

    uint64_t unk08;
    uint64_t unk10;
    NiTimeController* controllers; // +0x18
};

struct CheckAnimatedFunctor
{
    bool* found;

    uint32_t FUN_140415a30(NiAVObject* ap3D) const;
};

uint32_t CheckAnimatedFunctor::FUN_140415a30(NiAVObject* ap3D) const
{
    if (ap3D && ap3D->GetRTTI() == &DAT_145c0a1f8)
    {
        *found = true;
    }
    else
    {
        for (NiTimeController* ctrl = ap3D->controllers; ctrl && !*found; ctrl = ctrl->next)
        {
            *found = ctrl->IsRelevant() || ctrl->GetRTTI() == &DAT_145c0a860;
        }
    }
    return *found ? 1u : 0u;
}
}   // namespace f4m_140415a30

// @f4 0x140415b10
namespace f4m_140415b10 {
// The state word that carries the forwarding flag.  src: reasoned name
struct StateFlags {
    uint32_t low : 19;      // bits 0..18
    uint32_t forward : 1;   // bit 19
    uint32_t high : 12;     // bits 20..31
};

// The object whose state decides whether the notification is forwarded.  src: reasoned name
struct StateObject {
    char pad00[0x1a];
    uint8_t kind;      // +0x1a
    char pad1b[0x2a8 - 0x1b];
    StateFlags flags;  // +0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    void* handler;     // +0x2e0
};

// The two values handed to the handler.  src: reasoned name
struct CallContext {
    void* first;     // +0x00
    void* second;    // +0x08
};

extern "C" void FUN_1402f2cd0(void* handler, void* first, void* second, int zero);

// Forwards the notification carried by the object, if it is the kind that has one.
int FUN_140415b10(CallContext* ctx, StateObject** pObject)
{
    StateObject* object = *pObject;
    bool forward = object->flags.forward;
    if (object->kind == 0x2b
        && forward
        && object->handler != NULL)
    {
        FUN_1402f2cd0(object->handler, ctx->first, ctx->second, 0);
    }

    return 1;
}
}   // namespace f4m_140415b10

// @f4 0x140415b80
namespace f4m_140415b80 {
uint64_t FUN_1404044f0(uint64_t, uint64_t, uint64_t);

uint32_t FUN_140415b80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x1a);
    if (value2 != 0x2b) {
        return 1;
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x2a8);
    if ((static_cast<uint8_t>((value3 >> 0x13)) & 1) == 0) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x2e0);
    if (value4 == 0) {
        return 1;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5);
    FUN_1404044f0(value6, value1, value7);
    return 1;
}
}   // namespace f4m_140415b80

// @f4 0x140415bd0
namespace f4m_140415bd0 {
// src: PC_PDB_2019 0x140415bd0
const char* GetNodeSuffix(const char* apNodeName)
{
    const char* pSuffix = strrchr(apNodeName, '|');
    if (pSuffix) {
        ++pSuffix;
        if (pSuffix && *pSuffix && !pSuffix[1]) {
            char* pend = 0;
            _strtoui64(pSuffix, &pend, 10);
            if (!pend || *pend)
                pSuffix = 0;
        }
    }
    return pSuffix;
}
}   // namespace f4m_140415bd0

// @f4 0x140415c60
namespace f4m_140415c60 {
// src: PC_PDB_2019 0x140415c60
// <lambda>::operator() in TESObjectREFR.cpp: detaches the biped 3D of a geometry
// tagged with the matching object-mod extra data.

class BSFixedString;
class NiExtraData;
class TESObjectREFR;

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle);

    Handle kHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class NiObjectNET
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void* IsGeometry();

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
public:
    char pad08[0x108 - 8];
    unsigned __int64 uiFlags;
};

class NiExtraData
{
public:
    char pad00[0x28];
    unsigned int uiModID;
    unsigned char ucAttachIndex;
};

namespace BGSMod { namespace Attachment { class Mod; } }

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(unsigned int auiID);
};

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();
};

struct ModOwner
{
    char pad00[0x2e0];
    BGSMod::Attachment::Mod* pMod;
};

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle aRef, NiAVObject* __restrict apObject, bool abRemove);
};

extern BSFixedString DAT_146542bd8;
extern TaskQueueInterface* DAT_145ac64f0;

struct DetachCaptures
{
    unsigned char* pAttachIndex;
    ModOwner** ppOwner;
    TESObjectREFR* pRef;
    NiAVObject** ppRoot;
};

unsigned int FUN_140415c60(const DetachCaptures* apCaptures, NiAVObject* apObject)
{
    if (apObject && apObject->IsGeometry())
    {
        NiExtraData* pExtra = apObject->GetExtraData(DAT_146542bd8);
        if (pExtra)
        {
            unsigned int uiModID = pExtra->uiModID;
            if (uiModID)
            {
                unsigned char ucIndex = *apCaptures->pAttachIndex;
                if (ucIndex != 0xff && pExtra->ucAttachIndex != ucIndex)
                    return 1;
                if (BGSObjectInstanceExtra::GetModFromID(uiModID) == (*apCaptures->ppOwner)->pMod)
                {
                    TaskQueueInterface* pQueue = DAT_145ac64f0;
                    pQueue->QueueBiped3DDetach(apCaptures->pRef->GetHandle(), apObject, true);
                    (*apCaptures->ppRoot)->uiFlags &= ~0x40000000ull;
                    return 0;
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140415c60

// @f4 0x140415da0
namespace f4m_140415da0 {
struct MemoryManager;
struct SceneNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
SceneNode* FUN_141cade80(void* storage, uint32_t type);

SceneNode* FUN_140415da0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
    if (storage)
        return FUN_141cade80(storage, 2);
    return 0;
}
}   // namespace f4m_140415da0

// @f4 0x140415e00
namespace f4m_140415e00 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void* FUN_141cade80(void* object, uint32_t kind);

// Allocates a 0x20-byte object from the memory manager and constructs it with kind 2.
void* FUN_140415e00()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
	if (memory)
		return FUN_141cade80(memory, 2);
	return NULL;
}
}   // namespace f4m_140415e00

// @f4 0x140415e80
namespace f4m_140415e80 {
struct Object_140415e80;
struct Inner_140415e80;

Inner_140415e80* FUN_141d7f370(Object_140415e80* object);
bool FUN_141d80d70(Inner_140415e80* inner);
void FUN_140423b20(Object_140415e80* object, uint8_t* out);

class Functor_140415e80
{
public:
    int FUN_140415e80(Object_140415e80* object);

    bool* flag;
};

int Functor_140415e80::FUN_140415e80(Object_140415e80* object)
{
    Inner_140415e80* inner = FUN_141d7f370(object);
    *flag = inner && !FUN_141d80d70(inner);
    if (*flag)
    {
        uint8_t out[1] = {};
        FUN_140423b20(object, out);
    }
    return *flag ? 2 : 0;
}
}   // namespace f4m_140415e80

// @f4 0x140415ef0
namespace f4m_140415ef0 {
extern uint8_t DAT_146721908;

struct TypeQuery_140415ef0
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct HandlerHost_140415ef0
{
    uint8_t unk00[0x138];
    TypeQuery_140415ef0* handler;
};

struct HandlerTarget_140415ef0
{
    uint8_t unk00[0xe2];
    uint16_t flag;
};

int FUN_140415ef0(HandlerHost_140415ef0* unused, HandlerTarget_140415ef0* host)
{
    HandlerHost_140415ef0* owner = reinterpret_cast<HandlerHost_140415ef0*>(host);
    TypeQuery_140415ef0* query = owner->handler;
    if (query != 0)
    {
        void* typeInfo = query->unk10();
        if (typeInfo == &DAT_146721908)
        {
            HandlerTarget_140415ef0* target = reinterpret_cast<HandlerTarget_140415ef0*>(owner->handler);
            target->flag = 1;
        }
    }
    return 0;
}
}   // namespace f4m_140415ef0

// @f4 0x140415f40
namespace f4m_140415f40 {
extern "C" void* DAT_146721908;

struct Cls_140415f40 {
    uint8_t unk00[0x138];
    void* ptr138;
};

extern "C" uint32_t FUN_140415f40(Cls_140415f40* self)
{
    void* p = self->ptr138;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[2])(p);
        if (result == &DAT_146721908) {
            void* q = self->ptr138;
            *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(q) + 0xE2) = 1;
        }
    }
    return 0;
}
}   // namespace f4m_140415f40

// @f4 0x140415fb0
namespace f4m_140415fb0 {
class BSScrapArrayAllocator;
template <class T, class Allocator> class BSTArray;
typedef BSTArray<void*, BSScrapArrayAllocator> ScrapPointerArray;

uint32_t FUN_14004c8a0(ScrapPointerArray* entries, void* const& entry);

// src: the shared callee searches the scrap array and appends only missing pointers.
int CollectUniquePointer_140415fb0(ScrapPointerArray* const& entries, void* entry)
{
    if (entry)
        FUN_14004c8a0(entries, entry);
    return 1;
}
}   // namespace f4m_140415fb0
