// src/f4staging/f4blk_1403c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1403c0960
namespace f4m_1403c0960 {
struct FUN_1403c0960_Data;
float FUN_1400944f0(FUN_1403c0960_Data* data);

struct FUN_1403c0960_Base
{
    uint8_t unk00[0x2b8];
    float   value; // 0x2b8
};

// Reasoned: the value from the data (0x48) when flag 0 (0x40) is set, else the base's value.
struct FUN_1403c0960_Object
{
    float FUN_1403c0960() const;

    uint8_t              unk00[0x40];
    uint8_t              flags; // 0x40
    uint8_t              unk41[7];
    FUN_1403c0960_Data*  data;  // 0x48
    uint8_t              unk50[0x78];
    FUN_1403c0960_Base*  base;  // 0xc8
};

float FUN_1403c0960_Object::FUN_1403c0960() const
{
    if (flags & 1)
        return FUN_1400944f0(data);
    return base->value;
}
}   // namespace f4m_1403c0960

// @f4 0x1403c0990
namespace f4m_1403c0990 {
struct Obj {
    uint8_t unk00[0x48];
    void* p48;
};

#pragma pack(push, 1)
struct Arg {
    uint8_t unk00[0x1B];
    uint32_t flags;
};
#pragma pack(pop)

extern bool FUN_1401529f0(Obj* obj, Arg* arg);
extern void* FUN_140094600(void* p48);

// src: reasoned from disassembly
bool FUN_1403c0990(Obj* obj, Arg* arg) {
    bool ok = FUN_1401529f0(obj, arg);
    if ((arg->flags & 0x80000000) != 0) {
        if (!FUN_140094600(obj->p48)) {
            arg->flags &= 0x7fffffff;
        }
    }
    return ok;
}
}   // namespace f4m_1403c0990

// @f4 0x1403c0ae0
namespace f4m_1403c0ae0 {
extern unsigned int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern __declspec(thread) int32_t DAT_146a8c9c0;  // .tls + 0x9c0: load marker

struct TESForm;
class BGSLoadFormBuffer
{
public:
    uint8_t unk00[0x40];
    uint32_t flags;  // iChangeFlags.iFlags  // src: PC_PDB_2019 0x1403c0ae0
};

struct SeenData
{
    virtual void Fn00() = 0;
    virtual void Fn08(BGSLoadFormBuffer* buffer) = 0;
    virtual void LoadGame(BGSLoadFormBuffer* buffer) = 0;
};

class TESObjectCELL
{
public:
    virtual void Fn00() = 0;
    virtual void Fn08() = 0;
    virtual void Fn10() = 0;
    virtual void Fn18() = 0;
    virtual void Fn20() = 0;
    virtual void Fn28() = 0;
    virtual void Fn30() = 0;
    virtual void Fn38() = 0;
    virtual void Fn40() = 0;
    virtual void Fn48() = 0;
    virtual void Fn50() = 0;
    virtual void Fn58() = 0;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);  // src: PC_PDB_2019 0x1403c0ae0
    virtual void AddChange(uint32_t code) = 0;

    uint8_t unk08Bytes[0x20];
    uint8_t localizedString[0x18];
    uint16_t flags;
    uint16_t flags2;
    uint8_t unk44Bytes[4];
    void* extraData;
};

void FUN_140152a90(TESObjectCELL* cell, BGSLoadFormBuffer* buffer);  // TESForm::LoadGame
void FUN_141b0f450(uint64_t* heap, unsigned int* state);  // MemoryManager::UpdateInitState
void* FUN_141b0efd0(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate
void* FUN_140094600(void* extraData);  // ExtraDataList::GetSeenData
void FUN_140094630(void* extraData, SeenData* seenData);  // ExtraDataList::SetSeenData
void FUN_140d06e20(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t count);  // LoadDataEndian
SeenData* FUN_140d57110(void* object, char a, char b);  // IntSeenData::IntSeenData
SeenData* FUN_140d56b70(void* object);  // SeenData::SeenData
char* FUN_140d06c40(BGSLoadFormBuffer* buffer, char* dest);  // LoadStringA
bool FUN_140d06bc0(BGSLoadFormBuffer* buffer, uint32_t& formId);  // LoadFormID
TESForm* FUN_140152c90(uint32_t formId);  // TESForm::GetFormByNumericID
void FUN_140086740(void* extraData, TESForm* form, bool flag);  // SetOwnership
void FUN_1401b2e60(void* localizedString, const char* text);  // BGSLocalizedString::SetString

static inline void EnsureMemory()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

void TESObjectCELL::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)  // src: PC_PDB_2019 0x1403c0ae0
{
    uintptr_t zero = 0;
    AllocationContextScope outer;
    outer.Enter(0x67);
    FUN_140152a90(this, apLoadGameBuffer);

    if (((uint8_t)(apLoadGameBuffer->flags >> 1) & 1) != 0)
    {
        uint16_t loadedFlags = static_cast<uint16_t>(zero);
        FUN_140d06e20(apLoadGameBuffer, &loadedFlags, 2, 2);
        flags &= 0xdd9b;
        flags |= static_cast<uint16_t>(loadedFlags & 0x2264);
        flags2 = static_cast<uint16_t>(loadedFlags & 0xdd9b);
    }

    if (apLoadGameBuffer->flags & 0x80000000)
    {
        SeenData* seen = static_cast<SeenData*>(FUN_140094600(extraData));
        if (!seen)
        {
            if (flags & 1)
            {
                EnsureMemory();
                void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
                seen = memory ? FUN_140d57110(memory, 0, 0) : reinterpret_cast<SeenData*>(zero);
            }
            else
            {
                EnsureMemory();
                void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x28, 0, false);
                seen = memory ? FUN_140d56b70(memory) : reinterpret_cast<SeenData*>(zero);
            }
            FUN_140094630(extraData, seen);
        }
        seen->LoadGame(apLoadGameBuffer);
    }

    char text[0x110];
    if (((uint8_t)(apLoadGameBuffer->flags >> 2) & 1) != 0)
    {
        FUN_140d06c40(apLoadGameBuffer, text);
        AllocationContextScope inner;
        inner.Enter(0x62);
        FUN_1401b2e60(&localizedString, text);
        inner.Leave();
    }

    if (((uint8_t)(apLoadGameBuffer->flags >> 3) & 1) != 0)
    {
        uint32_t formId = static_cast<uint32_t>(zero);
        FUN_140d06bc0(apLoadGameBuffer, formId);
        TESForm* form = FUN_140152c90(formId);
        FUN_140086740(extraData, form, false);
        AddChange(8);
    }

    outer.Leave();
}
}   // namespace f4m_1403c0ae0

// @f4 0x1403c0dd0
namespace f4m_1403c0dd0 {
// addr: 0x1403c0dd0
// src: PC_PDB_2019 0x1403c0dd0 (TESObjectCELL::ClearPersistentRef3D)

// The engine thread keeps its allocation context in a slot of its TLS block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

// Sets the thread allocation context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope_1403c0dd0
{
public:
    explicit ThreadMemoryContextScope_1403c0dd0(unsigned int aContext)
        : m_savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = aContext; }
    void Leave() { DAT_146a8c9c0 = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// src: modding community (NiRefObject)
class NiRefObject_1403c0dd0
{
public:
    virtual ~NiRefObject_1403c0dd0();
    virtual void DeleteThis();

    volatile long m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject_1403c0dd0 : public NiRefObject_1403c0dd0
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (TESForm, reduced to the vtable size this function needs)
class TESForm_1403c0dd0
{
public:
    virtual ~TESForm_1403c0dd0();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void ClearPersistent3D(unsigned int aValue, bool aFlag);

    char pad[0x20 - sizeof(void*)];
};

// src: PC_PDB_2019 (TESObjectREFR: the handle-ref base starts at 0x20)
class TESObjectREFR_1403c0dd0 : public TESForm_1403c0dd0, public BSHandleRefObject_1403c0dd0
{
};

// The reference smart pointer is just the object pointer in the cell array.
struct NiPointer_1403c0dd0
{
    TESObjectREFR_1403c0dd0* m_pObject;
};

struct RefArray_1403c0dd0 : BSTArrayHeapAllocator, BSTArrayBase
{
    NiPointer_1403c0dd0& operator[](uint32_t i) const
    { return ((NiPointer_1403c0dd0*)data)[i]; }
};

// src: PC_PDB_2019 (the form compared before the virtual call)
extern TESObjectREFR_1403c0dd0* DAT_1459d6fd0;
bool FUN_1403f4da0(TESObjectREFR_1403c0dd0* apRef);
class TESObjectCELL_1403c0dd0;
void FUN_1403c4720(TESObjectCELL_1403c0dd0* apCell);

// src: PC_PDB_2019 (TESObjectCELL, fields this function uses)
class TESObjectCELL_1403c0dd0
{
public:
    void FUN_1403c0dd0();

private:
    char formBase[0x70];                                  // 00
    RefArray_1403c0dd0 ReferencesA;                       // 70
    char waterData[0xc0 - 0x88];                          // 88
    BSSpinLock kSpinLock;                                 // c0
};

void TESObjectCELL_1403c0dd0::FUN_1403c0dd0()
{
    ThreadMemoryContextScope_1403c0dd0 contextScope(0x67);
    FUN_1403c4720(this);
    for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0; --i)
    {
        TESObjectREFR_1403c0dd0* pRef = ReferencesA[i].m_pObject;
        if (!pRef)
            continue;
        pRef->IncRefCount();
        if (pRef != DAT_1459d6fd0 && FUN_1403f4da0(pRef))
            pRef->ClearPersistent3D(0, true);
        pRef->DecRefCount();
    }
    kSpinLock.Unlock();
    contextScope.Leave();
}
}   // namespace f4m_1403c0dd0
