// src/f4staging/f4blk_140580000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x14058e450
namespace f4m_14058e450 {
// The list owner: the pointer block at +0x90 and the count at +0xa0.
// src: reasoned name
struct ListOwner {
    uint8_t pad000[0x90];
    void** m_ppData90;    // +0x90
    uint8_t pad098[0x08];
    uint32_t m_uiCountA0; // +0xa0
};

// The context handed to each element.  src: reasoned name
struct VisitContext {
    void* m_pOwner;   // +0x00
    void* m_pArg;     // +0x08
    int32_t m_iArg;   // +0x10
};

// Visits one element; returns 1 to continue.  src: traced callee
extern "C" int32_t FUN_14058fde0(VisitContext* pContext, void* pElement);

// Visits the elements until one of them stops the walk.
// src: reasoned name
void FUN_14058e450(ListOwner* self, void* pArg, int32_t iArg)
{
    VisitContext context;
    context.m_pOwner = self;
    context.m_pArg = pArg;
    context.m_iArg = iArg;

    void** end = NULL;
    void** it = NULL;
    if (self->m_uiCountA0)
        it = self->m_ppData90;
    if (self->m_uiCountA0)
        end = self->m_ppData90 + self->m_uiCountA0;

    for (; it != end; ++it)
    {
        if (FUN_14058fde0(&context, *it) != 1)
            break;
    }
}
}   // namespace f4m_14058e450

// @f4 0x14058e4c0
namespace f4m_14058e4c0 {
struct FUN_14058e4c0_Data
{
    uint8_t unk00[0x14];
    uint8_t unkLow : 1;
    uint8_t flag : 1; // 0x14
    uint8_t unkHigh : 6;
};

struct FUN_14058e4c0_Object;
FUN_14058e4c0_Data* FUN_14058c950(FUN_14058e4c0_Object* object);

// Reasoned: whether the object's data has the flag set (bit 0 at 0x7c).
struct FUN_14058e4c0_Object
{
    bool FUN_14058e4c0();
};

bool FUN_14058e4c0_Object::FUN_14058e4c0()
{
    FUN_14058e4c0_Data* data = FUN_14058c950(this);
    if (data)
        return data->flag;
    return false;
}
}   // namespace f4m_14058e4c0

// @f4 0x14058e4f0
namespace f4m_14058e4f0 {
struct LookupResult_14058e4f0;

LookupResult_14058e4f0* FUN_14058c950(void* object);

struct LookupResult_14058e4f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual float unk88(void* object);
};

float FUN_14058e4f0(void* object)
{
    LookupResult_14058e4f0* result = FUN_14058c950(object);
    if (result)
        return result->unk88(object);
    return 0.0f;
}
}   // namespace f4m_14058e4f0

// @f4 0x14058e530
namespace f4m_14058e530 {
uint64_t FUN_140152c90();

void FUN_14058e530()
{
    const uint64_t callResult1 = FUN_140152c90();
    if (callResult1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x28);
    if ((value2 & 1) == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x28) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x28) | 8);
    return;
}
}   // namespace f4m_14058e530

// @f4 0x14058e560
namespace f4m_14058e560 {
extern uint32_t DAT_145aa4390;

struct Result_14058e560
{
    uint32_t value;
};

void FUN_1405dcf60(void* source, Result_14058e560* out, int index);

class Holder_14058e560
{
public:
    Result_14058e560* FUN_14058e560(Result_14058e560* out);

    char pad00[0xa8];
    void* source;           // 0xa8
    char padb0[0x18];
    int index;              // 0xc8
};

Result_14058e560* Holder_14058e560::FUN_14058e560(Result_14058e560* out)
{
    if (index == -2)
        out->value = DAT_145aa4390;
    else
        FUN_1405dcf60(source, out, index);
    return out;
}
}   // namespace f4m_14058e560

// @f4 0x14058e5b0
namespace f4m_14058e5b0 {
bool FUN_1402c21f0(void* object);

struct StateObject_14058e5b0
{
    uint8_t unk00[0xB0];
    void* owner;            
    uint32_t flags;         
    uint8_t unkBC[0xC];
    uint32_t value;         
};

void FUN_14058e5b0(StateObject_14058e5b0* self, uint32_t value)
{
    void* owner = self->owner;
    bool flag;
    if (owner != 0)
        flag = FUN_1402c21f0(owner);
    else
        flag = ((self->flags >> 5) & 1) != 0;

    uint32_t bits = self->flags;
    uint32_t result;
    if (flag)
        result = (uint32_t)(uint8_t)(~(uint8_t)(bits >> 11)) & 1;
    else
        result = (bits >> 11) & 1;

    if ((uint8_t)result != 0)
    {
        self->value = value;
        return;
    }

    bool flag2;
    if (owner != 0)
        flag2 = FUN_1402c21f0(owner);
    else
        flag2 = ((bits >> 5) & 1) != 0;

    if (flag2)
        self->value = value;
}
}   // namespace f4m_14058e5b0

// @f4 0x14058e640
namespace f4m_14058e640 {
// FUN_14058e640: returns the 32-bit handle at +0xDC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_14058e640 {
    Handle_14058e640(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_14058e640 {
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
    uint32_t unkD8;  // D8
    uint32_t handle;  // DC

    Handle_14058e640 FUN_14058e640();
};

Handle_14058e640 Object_14058e640::FUN_14058e640()
{
    return Handle_14058e640(handle);
}
}   // namespace f4m_14058e640

// @f4 0x14058e660
namespace f4m_14058e660 {
class Actor_14058e660;
class TESPackage_14058e660;
class BGSScene_14058e660;

class BGSSceneAction_14058e660
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual bool IsPackageActive(BGSScene_14058e660* apScene, TESPackage_14058e660* apPackage, Actor_14058e660* apActor);   // slot 10

    uint8_t pad08[0x0c];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray_14058e660 : BSTArrayHeapAllocator, BSTArrayBase {
};

class BGSScene_14058e660
{
public:
    bool FUN_14058e660(TESPackage_14058e660* apPackage, Actor_14058e660* apActor);

    uint8_t pad00[0x90];
    SceneArray_14058e660<BGSSceneAction_14058e660*> ActionsA;   // 0x90
};

// addr: 0x14058e660
// src: RTTI, PC_PDB_2019 0x14058e660 (BGSScene::IsScenePackageActionActive)
bool BGSScene_14058e660::FUN_14058e660(TESPackage_14058e660* apPackage, Actor_14058e660* apActor)
{
    bool bActive = false;
    BGSSceneAction_14058e660** pLast = 0;
    BGSSceneAction_14058e660** pFirst = pLast;
    if (ActionsA.size != 0) {
        pFirst = static_cast<BGSSceneAction_14058e660**>(ActionsA.data);
    }
    if (ActionsA.size != 0) {
        pLast = static_cast<BGSSceneAction_14058e660**>(ActionsA.data) + ActionsA.size;
    }
    for (BGSSceneAction_14058e660** ppAction = pFirst; ppAction != pLast; ++ppAction) {
        BGSSceneAction_14058e660* pAction = *ppAction;
        if (pAction && (pAction->ucFlags & 1)) {
            bActive = pAction->IsPackageActive(this, apPackage, apActor);
            if (bActive) {
                break;
            }
        }
    }
    return bActive;
}
}   // namespace f4m_14058e660

// @f4 0x14058ec40
namespace f4m_14058ec40 {
struct BGSScene;
struct Object2;

struct BGSScene
{
    uint8_t pad0[0x28];
    unsigned int m28;
    uint8_t pad2c[0x4];
    void* m30;
    uint8_t pad38[0x8];
    unsigned int m40;
    uint8_t pad44[0x4c];
    void* m90;
    uint8_t pad98[0x8];
    unsigned int ma0;
    uint8_t pada4[0x14];
    unsigned int uiFlags;
    uint8_t padbc[0xc];
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    uint8_t padd0[0xc];
    int mdc;
    unsigned char me0;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(void*);
};

extern "C" float DAT_1459da8b4;
extern "C" int DAT_1438cce04;
extern "C" void* FUN_140152bb0(void*, void*);
extern "C" void* FUN_14059f880(void*, void*);

void FUN_14058ec40(BGSScene* apThis, void* apLoadGameBuffer)
{
    FUN_140152bb0(apThis, apLoadGameBuffer);
    unsigned int i = 0;
    apThis->m28 = 0;
    (&apThis->uiFlags)[0] &= 0xffffff7f;
    apThis->iCurrentActivePhase = 0xffffffff;
    unsigned int actionIndex = 0;
    if (apThis->ma0 > 0)
    {
        do
        {
            Object2* action = (Object2*)(((void**)apThis->m90)[actionIndex]);
            action->vf13(apLoadGameBuffer);
            ++actionIndex;
        } while (actionIndex < apThis->ma0);
    }
    if (apThis->m40 > 0)
    {
        do
        {
            FUN_14059f880(((void**)apThis->m30)[i], apLoadGameBuffer);
            ++i;
        } while (i < apThis->m40);
    }
    if (((unsigned int)((uint8_t)(apThis->m28 >> 5)) & 1) != 0)
    {
        DAT_1459da8b4 = 0.0f;
    }
    apThis->iSpeakerID = 0xffffffff;
    apThis->mdc = DAT_1438cce04;
    (&apThis->me0)[0] = 0;
    apThis->m28 &= 0xfffffffb;
}
}   // namespace f4m_14058ec40

// @f4 0x14058ed30
namespace f4m_14058ed30 {
// BGSScene virtual slot 19: broadcast to the scene's object list.
// src: reasoned name (BGSScene method, virtual slot 19 from RTTI)

class BGSScene;

class SceneObject {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void visit(BGSScene* scene, void* arg) = 0;
};

class SceneArg;

class BGSScene {
public:
    void broadcast(void* arg);

private:
    char reserved[0x90];
    SceneObject** objects;
    char reserved2[8];
    unsigned int objectCount;
};

void BGSScene::broadcast(void* arg)
{
    for (unsigned int i = 0; i < objectCount; ++i) {
        objects[i]->visit(this, arg);
    }
}
}   // namespace f4m_14058ed30

// @f4 0x14058ee80
namespace f4m_14058ee80 {
// Advance the cursor past entries whose low flag bit is clear, stopping at the
// first flagged one or at the end of the list. src: reasoned name

struct Entry14058ee80 {
    uint64_t u00;    // 0x00
    uint64_t u08;    // 0x08
    uint8_t  flags;  // 0x10
};

struct Self14058ee80 {
    uint64_t u00, u08, u10, u18, u20, u28;
    Entry14058ee80** entries;   // 0x30
    uint64_t u38;               // 0x38
    uint32_t limit;             // 0x40
};

void FUN_14058ee80(Self14058ee80* self)
{
    uint32_t* cursor = (uint32_t*)((char*)self + 0xcc);
    uint32_t limit = self->limit;

    if (*cursor >= limit)
        return;

    Entry14058ee80** entries = self->entries;
    do {
        if (entries[*cursor]->flags & 1)
            return;
        ++*cursor;
    } while (*cursor < limit);
}
}   // namespace f4m_14058ee80

// @f4 0x14058eed0
namespace f4m_14058eed0 {
class BGSSceneAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual uint32_t GetType();   // slot 8
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction
{
public:
    void ResetSpeechChallengeInfo();
};

template <class T>
struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* begin() { return size ? static_cast<T*>(data) : 0; }
    T* end() { return size ? static_cast<T*>(data) + size : 0; }
};

class BGSScenePhase;
class BGSScene
{
public:
    void ResetSpeechChallengeInfos();

    uint8_t pad00[0x30];
    SceneArray<BGSScenePhase*> PhasesA;               // 0x30
    SceneArray<uint32_t> ActorsA;                     // 0x48
    SceneArray<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray<BGSSceneAction*> ActionsA;             // 0x90
};

// src: PC_PDB_2019 0x14058eed0
void BGSScene::ResetSpeechChallengeInfos()
{
    BGSSceneAction** last = 0;
    BGSSceneAction** it = 0;
    if (ActionsA.size)
        it = static_cast<BGSSceneAction**>(ActionsA.data);
    if (ActionsA.size)
        last = static_cast<BGSSceneAction**>(ActionsA.data) + ActionsA.size;
    for (; it != last; ++it)
    {
        BGSSceneAction* action = *it;
        if (action->GetType() == 3)
            static_cast<BGSSceneActionPlayerDialogue*>(action)->ResetSpeechChallengeInfo();
    }
}
}   // namespace f4m_14058eed0

// @f4 0x14058ef40
namespace f4m_14058ef40 {
// src: PC_PDB_2019 (BGSSceneAction, reduced: Reset(void*) is virtual slot 13)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void Reset(void* apData);
};

// src: PC_PDB_2019 (BSTArray<BGSSceneAction*,BSTArrayHeapAllocator>)
struct BGSSceneActionPtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    BGSSceneAction** begin() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data; return p; }
    BGSSceneAction** end() { BGSSceneAction** p = 0; if (size) p = (BGSSceneAction**)data + size; return p; }
};

// src: PC_PDB_2019 (BGSScene, reduced)
class BGSScene
{
public:
    void ResetAllSceneActions();

    char unk00[0x90];
    BGSSceneActionPtrArray ActionsA;  // 90
};

// src: PC_PDB_2019 0x14058ef40
void BGSScene::ResetAllSceneActions()
{
    for (BGSSceneAction** it = ActionsA.begin(), **last = ActionsA.end(); it != last; ++it)
    {
        if (*it)
            (*it)->Reset(0);
    }
}
}   // namespace f4m_14058ef40

// @f4 0x14058efa0
namespace f4m_14058efa0 {
class BGSSceneAction_14058efa0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool IsComplete();   // slot 6

    uint8_t pad08[6];
    uint16_t usPhase;            // 0x0e
    uint8_t pad10[4];
    uint8_t ucFlags;             // 0x14
};

template <class T>
struct SceneArray_14058efa0 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_14058efa0 {
        T* p;
        T& operator*() const { return *p; }
        iterator_14058efa0& operator++() { ++p; return *this; }
        bool operator!=(T* o) const { return p != o; }
    };
    iterator_14058efa0 begin() { iterator_14058efa0 r; r.p = 0; if (size) r.p = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class BGSScenePhase_14058efa0;
class BGSScene_14058efa0
{
public:
    void FUN_14058efa0(uint32_t auiPhase);   // CompleteAllActions

    uint8_t pad00[0x30];
    SceneArray_14058efa0<BGSScenePhase_14058efa0*> PhasesA;               // 0x30
    SceneArray_14058efa0<uint32_t> ActorsA;                     // 0x48
    SceneArray_14058efa0<uint32_t> ActorFlagsA;                 // 0x60
    SceneArray_14058efa0<uint32_t> ActorProgressionFlagsA;      // 0x78
    SceneArray_14058efa0<BGSSceneAction_14058efa0*> ActionsA;             // 0x90
    uint8_t pad_a8[0xcc - 0xa8];
    uint32_t iCurrentActivePhase;                     // 0xcc
};

// addr: 0x14058efa0
// src: reasoned from PC_PDB_2019 0x14058efa0 (BGSScene::CompleteAllActions)
void BGSScene_14058efa0::FUN_14058efa0(uint32_t auiPhase)
{
    SceneArray_14058efa0<BGSSceneAction_14058efa0*>::iterator_14058efa0 it = ActionsA.begin();
    BGSSceneAction_14058efa0** last = ActionsA.end();
    for (; it != last; ++it)
    {
        BGSSceneAction_14058efa0* action = *it;
        if (action && action->usPhase < auiPhase)
        {
            if (!action->IsComplete())
                action->ucFlags |= 2;
            action->ucFlags &= ~1;
        }
    }
    iCurrentActivePhase = 0xFFFFFFFF;
}
}   // namespace f4m_14058efa0
