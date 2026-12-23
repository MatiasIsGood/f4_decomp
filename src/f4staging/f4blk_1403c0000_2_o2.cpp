// src/f4staging/f4blk_1403c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1403c2010
namespace f4m_1403c2010 {
void FUN_140434f30();
void FUN_140434ff0(uint64_t);

void FUN_1403c2010(int64_t argument1)



{

  int64_t value1;

  

  value1 = *(int64_t *)(argument1 + 0xd0);

  if ((value1 != 0) && ((*(char *)(value1 + 0x215) == '\0' || (*(char *)(value1 + 0x214) != '\0')))) {

    if ((*(int *)(value1 + 0x204) == 0) &&

       (((*(int *)(value1 + 0x200) == 0 && (*(int *)(value1 + 0x210) != 0)) &&

        (*(int *)(value1 + 0x20c) == 0)))) {

      if (*(char *)(value1 + 0x215) == '\0') {

        FUN_140434f30();

      }

      if (*(char *)(*(int64_t *)(argument1 + 0xd0) + 0x214) != '\0') {

        FUN_140434ff0((uint64_t)(argument1));

      }

      *(uint8_t *)(*(int64_t *)(argument1 + 0xd0) + 0x215) = 1;

      *(uint8_t *)(*(int64_t *)(argument1 + 0xd0) + 0x214) = 0;

      return;

    }

    if (*(int *)(value1 + 0x20c) != 0) {

      *(int *)(value1 + 0x20c) = *(int *)(value1 + 0x20c) + -1;

    }

  }

  return;

}
}   // namespace f4m_1403c2010

// @f4 0x1403c20f0
namespace f4m_1403c20f0 {
// A loaded-cell record: flags byte at 0x215 marks the cell's references as fully loaded.
struct CellLoadedData
{
    char pad00[0x215];
    bool bRefsFullyLoaded; // src: reasoned name (set once every reference has loaded)
};

struct TESObjectCELL
{
    char pad00[0xd0];
    CellLoadedData* pLoadedData;
};

// src: reasoned name (marks every reference of a cell as loaded)
void FUN_1403c20f0(TESObjectCELL* pCell)
{
    CellLoadedData* pLoadedData = pCell->pLoadedData;
    if (pLoadedData != NULL)
        pLoadedData->bRefsFullyLoaded = true;
}
}   // namespace f4m_1403c20f0

// @f4 0x1403c2110
namespace f4m_1403c2110 {
struct FUN_1403c2110_Struct {
    uint8_t unk00[0xd0];
    void* unk0d0;
};

struct TargetStruct {
    uint8_t unk00[0x204];
    uint32_t unk204;
};

extern "C" uint32_t FUN_1403c2110(FUN_1403c2110_Struct* self)
{
    void* target = self->unk0d0;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk204;
    }

    return 0;
}
}   // namespace f4m_1403c2110

// @f4 0x1403c2130
namespace f4m_1403c2130 {
// The part's setting at +0x204.  src: reasoned name
struct Part {
    char unknown000[0x204];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void FUN_1403c2130();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_1403c2130()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_1403c2130

// @f4 0x1403c2150
namespace f4m_1403c2150 {
struct FUN_1403c2150_Shared
{
    uint8_t       unk000[0x204];
    volatile long counter; // 0x204
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct FUN_1403c2150_Owner
{
    void FUN_1403c2150();

    uint8_t         unk00[0xd0];
    FUN_1403c2150_Shared* shared; // 0xd0
};

void FUN_1403c2150_Owner::FUN_1403c2150()
{
    _InterlockedIncrement(&shared->counter);
}
}   // namespace f4m_1403c2150

// @f4 0x1403c2170
namespace f4m_1403c2170 {
// Shared runtime data with a use counter at 0x204.
struct SharedRuntime
{
    uint8_t headerData[0x204];
    long useCount;  // 0x204
};

// Object holding the shared runtime data.
struct RuntimeUser
{
    uint8_t headerData[0xd0];
    SharedRuntime* runtime;  // 0xd0

    void FUN_1403c2170();
};

// Drops one use of the shared data, clamping the counter at zero.
void RuntimeUser::FUN_1403c2170()
{
    if (runtime)
    {
        _InterlockedDecrement(&runtime->useCount);
        if (runtime->useCount < 0)
            runtime->useCount = 0;
    }
}
}   // namespace f4m_1403c2170

// @f4 0x1403c21b0
namespace f4m_1403c21b0 {
struct FUN_1403c21b0_Struct {
    uint8_t unk00[0xd0];
    void* unk0d0;
};

struct DataStruct {
    uint8_t unk00[0x200];
    uint32_t unk200;
};

extern "C" uint32_t FUN_1403c21b0(FUN_1403c21b0_Struct* self)
{
    void* data = self->unk0d0;

    if (data != nullptr)
    {
        DataStruct* d = (DataStruct*)data;
        return d->unk200;
    }

    return 0;
}
}   // namespace f4m_1403c21b0

// @f4 0x1403c21d0
namespace f4m_1403c21d0 {
// The part's setting at +0x200.  src: reasoned name
struct Part {
    char unknown000[0x200];
    uint32_t setting;
};

// An object with an optional part at +0xd0.  src: reasoned name
struct Owner {
    char unknown000[0xd0];
    Part* part;

    void FUN_1403c21d0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_1403c21d0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_1403c21d0

// @f4 0x1403c21f0
namespace f4m_1403c21f0 {
struct FUN_1403c21f0_Shared
{
    uint8_t       unk000[0x200];
    volatile long counter; // 0x200
};

// Reasoned: increments a counter in the shared data at 0xd0.
struct FUN_1403c21f0_Owner
{
    void FUN_1403c21f0();

    uint8_t         unk00[0xd0];
    FUN_1403c21f0_Shared* shared; // 0xd0
};

void FUN_1403c21f0_Owner::FUN_1403c21f0()
{
    _InterlockedIncrement(&shared->counter);
}
}   // namespace f4m_1403c21f0

// @f4 0x1403c2210
namespace f4m_1403c2210 {
// Shared state whose use count sits at 0x200.
struct SharedState {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    long useCount;
};

struct StateOwner {
    void FUN_1403c2210();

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    SharedState* state;
};

// Drops one use of the shared state, never letting the count go below zero.
void StateOwner::FUN_1403c2210()
{
    if (state) {
        _InterlockedDecrement(&state->useCount);
        if (state->useCount < 0) {
            state->useCount = 0;
        }
    }
}
}   // namespace f4m_1403c2210

// @f4 0x1403c2250
namespace f4m_1403c2250 {
struct FUN_1403c2250_Struct {
    uint8_t unk00[0xd0];
    void* unk_d0;
};

struct TargetStruct {
    uint8_t unk00[0x208];
    uint32_t unk208;
};

extern "C" uint32_t FUN_1403c2250(FUN_1403c2250_Struct* self)
{
    void* target = self->unk_d0;

    if (target != nullptr)
    {
        TargetStruct* data = (TargetStruct*)target;
        return data->unk208;
    }

    return 0;
}
}   // namespace f4m_1403c2250

// @f4 0x1403c2270
namespace f4m_1403c2270 {
struct Inner_1403c2270
{
    char pad00[0x208];
    uint32_t value;             // 0x208
};

class Owner_1403c2270
{
public:
    void FUN_1403c2270();

    char pad00[0xD0];
    Inner_1403c2270* inner;     // 0xD0
};

void Owner_1403c2270::FUN_1403c2270()
{
    if (inner)
        inner->value = 0;
}
}   // namespace f4m_1403c2270

// @f4 0x1403c2290
namespace f4m_1403c2290 {
// Follows the chain of objects that defer to a parent (flag bit 13 of +0x10): each step looks the parent up in the
// object's parent list (+0xc8, none when bit 0 of +0x40 is set) by the key at +0xd0 of the argument (FUN_140493df0);
// the walk stops silently if a step fails or isn't of type 8 (+0x44). The final object's data (+0xd0) gets its
// counter (+0x208) bumped and its slot (+0x1f8) reset. Real names unknown.

struct Data1403c2290
{
    char unk000[0x1f8];
    uint64_t slot;         // 1f8
    char unk200[0x208 - 0x200];
    volatile long counter; // 208
};

struct ParentList1403c2290;

struct Object1403c2290
{
    bool DefersToParent() const { return (flags >> 13) & 1; }
    void Touch();

    char unk00[0x10];
    uint32_t flags;               // 10
    char unk14[0x40 - 0x14];
    uint8_t listFlags;            // 40
    char unk41[0x44 - 0x41];
    uint8_t type;                 // 44
    char unk45[0xc8 - 0x45];
    ParentList1403c2290* parents; // c8
    Data1403c2290* data;          // d0
};

Object1403c2290* FUN_140493df0(ParentList1403c2290* parents, void* key);

struct Argument1403c2290
{
    char unk00[0xd0];
    char key[8];   // d0
};

void Touch1403c2290(Object1403c2290* object, Argument1403c2290* argument)
{
    while (object->DefersToParent()) {
        object = FUN_140493df0((object->listFlags & 1) ? 0 : object->parents, argument->key);
        if (!object || object->type != 8)
            return;
    }
    _InterlockedIncrement(&object->data->counter);
    object->data->slot = 0xffffffff;
}
}   // namespace f4m_1403c2290

// @f4 0x1403c2310
namespace f4m_1403c2310 {
// What a node counts its activity on.
struct Owner {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t deadline;
    uint64_t unk200;
    long activeCount;
};

struct Node {
    bool IsActive() const throw() { return (flags >> 13) & 1; }

    void FUN_1403c2310(Node* other) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t detached;
    uint8_t unk41;
    uint16_t unk42;
    uint8_t kind;
    uint8_t unk45;
    uint16_t unk46;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    Node* parent;
    Owner* owner;
};

Node* FUN_140493df0(Node* parent, Owner** owner) throw();

extern float DAT_1438c4e48;
extern const float DAT_142c54438;
extern uint64_t DAT_145b5b6d8;

// Walks up through active nodes to the first one that stops being active, then counts one activity off its owner.
void Node::FUN_1403c2310(Node* other) throw()
{
    Node* node = this;
    while (node->owner) {
        if (node->IsActive()) {
            Node* parent = (node->detached & 1) ? 0 : node->parent;
            node = FUN_140493df0(parent, &other->owner);
            if (!node || node->kind != 8) {
                return;
            }
        } else {
            _InterlockedDecrement(&node->owner->activeCount);
            if (node->owner->activeCount < 0) {
                node->owner->activeCount = 0;
            }
            if (node->owner->activeCount == 0) {
                node->owner->deadline = static_cast<uint32_t>(DAT_142c54438 * DAT_1438c4e48) + DAT_145b5b6d8;
            }
            return;
        }
    }
}
}   // namespace f4m_1403c2310

// @f4 0x1403c2730
namespace f4m_1403c2730 {
// TESObjectCELL::CullChildrenOfMultibounds  // src: PDB 1.10.155

struct NiNode;

// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >  // src: PDB 1.10.155
struct NiNodeChildrenArray
{
    void* m_vftable;            // 0x00
    NiNode** m_pBase;           // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

// NiAVObject vtable prefix  // src: CommonLibF4
struct NiAVObject
{
    virtual ~NiAVObject();                     // 0x00
    virtual void DeleteThis();                 // 0x08
    virtual const void* GetRTTI() const;       // 0x10
    virtual const NiNode* IsNodeConst() const; // 0x18  IsNode() const
    virtual NiNode* IsNode();                  // 0x20
};

// NiNode  // src: PDB 1.10.155
struct NiNode : NiAVObject
{
    unsigned char m_pad00[0x118];    // 0x00 .. 0x11F
    NiNodeChildrenArray m_kChildren; // 0x120  // src: PDB 1.10.155
};

// BSHandleRefObject : NiRefObject  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject(); // 0x00
    virtual void DeleteThis();    // 0x08
    unsigned int m_uiRefCount;    // 0x08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char m_pad00[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20  // src: PDB 1.10.155
};

// LOADED_CELL_DATA  // src: PDB 1.10.155
struct LOADED_CELL_DATA
{
    unsigned char m_pad00[0x1c0];
    NiNode* spCell3D; // 0x1c0  // src: PDB 1.10.155
};

// TESObjectCELL  // src: PDB 1.10.155
struct TESObjectCELL
{
    unsigned char m_pad00[0xd0];
    LOADED_CELL_DATA* pLoadedData; // 0xd0  // src: PDB 1.10.155
};

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AlwaysRenderChildrenIterator
{
    NiAVObject** pCurrent;
};

struct AlwaysRenderChildrenArray : BSTArrayHeapAllocator, BSTArrayBase
{
    AlwaysRenderChildrenIterator begin() const
    {
        AlwaysRenderChildrenIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data);
        return it;
    }

    NiAVObject** end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<NiAVObject**>(data) + size;
    }
};

// BSPortalGraph  // src: PDB 1.10.155
struct BSPortalGraph
{
    unsigned char m_pad00[0x58];
    AlwaysRenderChildrenArray m_kAlwaysRenderChildren; // 0x58  // src: PDB 1.10.155
};

// ShadowSceneNode  // src: PDB 1.10.155
struct ShadowSceneNode
{
    unsigned char m_pad00[0x238];
    BSPortalGraph* pBSPortalGraph; // 0x238  // src: PDB 1.10.155
};

typedef int CELL_CULL_NODE; // TESObjectCELL::CELL_CULL_NODE  // src: PDB 1.10.155

// TESObjectCELL::CullChildrenOfMultibounds::__l15::<lambda>  // src: PDB 1.10.155
struct ShowHideRefFunctor
{
    CELL_CULL_NODE* aeAsProxyForNode;
    bool* abCull;
};

// TESObjectCELL::CullChildrenOfMultibounds::__l45::<lambda>  // src: PDB 1.10.155
struct CullChildFunctor
{
    ShowHideRefFunctor* fnShowHideRef;
};

void FUN_1403c9fb0(ShowHideRefFunctor* apFunctor, TESObjectREFR* apRef); // <lambda>::operator()
void FUN_1403cf060(NiNode* apNode, CullChildFunctor* apFunctor);        // NiNode::ForEachChild<...>
TESObjectREFR* FUN_140408580(NiAVObject* apObject);                     // TESObjectREFR::FindReferenceFor3D

extern ShadowSceneNode* DAT_146721b70; // BSShaderManager::St.pShadowSceneNode[0]  // src: PDB 1.10.155

void FUN_1403c2730(TESObjectCELL* apCell, bool abCull, CELL_CULL_NODE aeAsProxyForNode)
{
    ShowHideRefFunctor fnShowHideRef;
    fnShowHideRef.aeAsProxyForNode = &aeAsProxyForNode;
    fnShowHideRef.abCull = &abCull;

    LOADED_CELL_DATA* pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 7 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pMultiBound = pCell3D->m_kChildren.m_pBase[7];
            if (pMultiBound != nullptr) {
                for (unsigned int i = 0; i < pMultiBound->m_kChildren.m_usSize; ++i) {
                    NiNode* pRoom = pMultiBound->m_kChildren.m_pBase[i];
                    if (pRoom != nullptr) {
                        for (unsigned int j = 0; j < pRoom->m_kChildren.m_usSize; ++j) {
                            NiNode* pChild = pRoom->m_kChildren.m_pBase[j];
                            if (pChild != nullptr) {
                                TESObjectREFR* pRef = FUN_140408580(pChild);
                                if (pRef != nullptr) {
                                    pRef->BSHandleRefObject.IncRefCount();
                                    FUN_1403c9fb0(&fnShowHideRef, pRef);
                                    pRef->BSHandleRefObject.DecRefCount();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    pLoadedData = apCell->pLoadedData;
    if (pLoadedData != nullptr) {
        NiNode* pCell3D = pLoadedData->spCell3D;
        if (pCell3D != nullptr && 6 < pCell3D->m_kChildren.m_usSize) {
            NiNode* pNode = pCell3D->m_kChildren.m_pBase[6];
            if (pNode != nullptr && pNode->m_kChildren.m_usESize != 0 && pNode->m_kChildren.m_usSize > 0) {
                NiAVObject* pFirstChild = pNode->m_kChildren.m_pBase[0];
                if (pFirstChild != nullptr) {
                    NiNode* pFirstNode = pFirstChild->IsNode();
                    if (pFirstNode != nullptr) {
                        CullChildFunctor aFunctor;
                        aFunctor.fnShowHideRef = &fnShowHideRef;
                        FUN_1403cf060(pFirstNode, &aFunctor);
                    }
                }
            }
        }
    }

    BSPortalGraph* pPortalGraph = DAT_146721b70->pBSPortalGraph;
    if (pPortalGraph != nullptr) {
        AlwaysRenderChildrenArray* pChildren = &pPortalGraph->m_kAlwaysRenderChildren;
        AlwaysRenderChildrenIterator it[1];
        it[0] = pChildren->begin();
        NiAVObject** itEnd = pChildren->end();
        for (; it[0].pCurrent != itEnd; ++it[0].pCurrent) {
            TESObjectREFR* pRef = FUN_140408580(*it[0].pCurrent);
            if (pRef != nullptr) {
                pRef->BSHandleRefObject.IncRefCount();
                FUN_1403c9fb0(&fnShowHideRef, pRef);
                pRef->BSHandleRefObject.DecRefCount();
            }
        }
    }
}
}   // namespace f4m_1403c2730

// @f4 0x1403c2980
namespace f4m_1403c2980 {
extern "C" void* FUN_1404949c0(void* self);

struct Obj_1403c2980 {
    uint8_t unk00[0x40];
    uint8_t flags40;
    uint8_t unk41[0x87];
    void* unkC8;
    void* unkD0;
};

extern "C" void* FUN_1403c2980(Obj_1403c2980* self)
{
    void* result = self->unkD0;
    if (result != nullptr) {
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x1B8);
        if (result != nullptr) {
            return result;
        }
    }
    if ((self->flags40 & 1) != 0) {
        return nullptr;
    }
    void* p = self->unkC8;
    if (p != nullptr) {
        return FUN_1404949c0(p);
    }
    return nullptr;
}
}   // namespace f4m_1403c2980

// @f4 0x1403c29c0
namespace f4m_1403c29c0 {
struct RefCounted_1403c29c0
{
    virtual void Unk00();
    virtual void Release();
    long refCount;                  
};

struct Holder_1403c29c0
{
    uint8_t unk00[0x1B8];
    RefCounted_1403c29c0* target;   
};

struct Owner_1403c29c0
{
    uint8_t unk00[0xD0];
    Holder_1403c29c0* holder;       
};

void FUN_1403c29c0(Owner_1403c29c0* owner, RefCounted_1403c29c0* object)
{
    Holder_1403c29c0* holder = owner->holder;
    RefCounted_1403c29c0* previous = holder->target;

    if (previous != object)
    {
        if (object != 0)
            _InterlockedIncrement(&object->refCount);

        holder->target = object;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release();
    }
}
}   // namespace f4m_1403c29c0

// @f4 0x1403c2c10
namespace f4m_1403c2c10 {
// src: reasoned name
struct Data {
    char unknown000[0x60];
    char block[1];
};

struct Other {
    char unknown000[0x168];
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[0x40];
    uint8_t flags;
    char unknown041[0x87];
    Other* other;
    Data* data;

    void* FUN_1403c2c10() const;
};

// The data block when flag 1 is set, else the other object's value.
void* Object::FUN_1403c2c10() const
{
    if (flags & 1)
        return data->block;
    return other->value;
}
}   // namespace f4m_1403c2c10

// @f4 0x1403c2c40
namespace f4m_1403c2c40 {
struct Settings1403c2c40 {
    void* unk00;
};

struct OwnData1403c2c40 {
    uint8_t unk00[0x90];
    Settings1403c2c40 settings;
};

struct Source1403c2c40 {
    uint8_t unk000[0x170];
    Settings1403c2c40* settings;
};

struct Object1403c2c40 {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    Source1403c2c40* source;
    OwnData1403c2c40* ownData;
};

// The object's own settings when flag bit 0 is set, otherwise the settings of its source.
Settings1403c2c40* FUN_1403c2c40(Object1403c2c40* object)
{
    if (object->flags & 1)
        return &object->ownData->settings;
    return object->source->settings;
}
}   // namespace f4m_1403c2c40

// @f4 0x1403c2c70
namespace f4m_1403c2c70 {
struct Obj {
    char m_pad_0x0[0xd8];
    void* m_value;
};

void FUN_1403c2c70(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1403c2c70

// @f4 0x1403c2c80
namespace f4m_1403c2c80 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_1403c2c80(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1403c2c80

// @f4 0x1403c2c90
namespace f4m_1403c2c90 {
struct DataStruct
{
    uint8_t unk00[0x58];
    int32_t value;
};

struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xf];
    DataStruct* unk50;
};

extern "C" int32_t FUN_1403c2c90(TargetStruct* self)
{
    if (self->flag & 1)
    {
        if (self->unk50 != nullptr)
        {
            return self->unk50->value;
        }
    }

    return 0;
}
}   // namespace f4m_1403c2c90

// @f4 0x1403c2cb0
namespace f4m_1403c2cb0 {
struct SubData
{
    uint8_t unk00[0x58];
    uint32_t mask;
};

struct TargetStruct
{
    uint8_t unk00[0x40];
    uint8_t flag;
    uint8_t unk41[0xF];
    SubData* subData;
};

extern "C" bool FUN_1403c2cb0(TargetStruct* self, uint32_t mask)
{
    if (self->flag & 1)
    {
        if (self->subData != nullptr)
        {
            if ((self->subData->mask & mask) != 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace f4m_1403c2cb0

// @f4 0x1403c2cd0
namespace f4m_1403c2cd0 {
// Object owned through the +0x50 pointer; a bit mask lives at +0x58.
struct FlaggedData {
    uint8_t unk00[0x58];
    uint32_t flags; // +0x58
};

// Owner: status byte at +0x40, object pointer at +0x50.
struct FlagOwner {
    uint8_t unk00[0x40];
    uint8_t status;      // +0x40
    uint8_t unk41[0x0F]; // +0x41..+0x4F
    FlaggedData* data;   // +0x50

    // src: reasoned name from byte pattern (set/clear a bit on the owned object)
    void FUN_1403c2cd0(uint32_t mask, bool set);
};

void FlagOwner::FUN_1403c2cd0(uint32_t mask, bool set) {
    if ((status & 1) != 0 && data != nullptr) {
        if (set)
            data->flags |= mask;
        else
            data->flags &= ~mask;
    }
}
}   // namespace f4m_1403c2cd0

// @f4 0x1403c2d00
namespace f4m_1403c2d00 {
struct FUN_1403c2d00_Data
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};

// Reasoned: the value of the data at 0x50, or NULL while flag 1 (at 0x40) is set.
struct FUN_1403c2d00_Object
{
    void* FUN_1403c2d00() const;

    uint8_t             unk00[0x40];
    uint8_t             flags; // 0x40
    uint8_t             unk41[0xf];
    FUN_1403c2d00_Data* data;  // 0x50
};

void* FUN_1403c2d00_Object::FUN_1403c2d00() const
{
    if (!(flags & 1))
        return data->value;
    return NULL;
}
}   // namespace f4m_1403c2d00

// @f4 0x1403c2d20
namespace f4m_1403c2d20 {
// A form whose type sits in bits 28-30 of its flags.
struct Form_1403c2d20
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    uint8_t  data[8]; // 0x20

    bool IsType3or4() const
    {
        uint32_t type = flags & 0x70000000;
        return type == 0x30000000 || type == 0x40000000;
    }
};

void FUN_1403d5e60(void* target, void* data);

struct Object_1403c2d20
{
    void FUN_1403c2d20(void* target);
    bool HasType3or4Form() const { return form && form->IsType3or4(); }

    uint8_t         unk00[0xe0];
    Form_1403c2d20* form; // 0xe0
};

// Passes the form's data on when the form is of type 3 or 4.
void Object_1403c2d20::FUN_1403c2d20(void* target)
{
    if (HasType3or4Form())
    {
        FUN_1403d5e60(target, form->data);
    }
}
}   // namespace f4m_1403c2d20

// @f4 0x1403c2d60
namespace f4m_1403c2d60 {
struct T
{
    uint8_t  m_auGap00[0xc];
    uint32_t m_uField0c;
    uint8_t  m_auGap10[0x10];
    void*    m_pField20;
};

struct Self
{
    uint8_t  m_auGap00[0xe0];
    volatile T* m_pFieldE0;
};

bool FUN_1403c2d60(Self* self)
{
    if (self->m_pFieldE0)
    {
        switch (self->m_pFieldE0->m_uField0c & 0x70000000)
        {
        case 0x30000000:
        case 0x40000000:
            T* p = (T*)self->m_pFieldE0;
            if (p->m_pField20)
                return true;
            break;
        }
    }
    return false;
}
}   // namespace f4m_1403c2d60

// @f4 0x1403c2da0
namespace f4m_1403c2da0 {
// src: modding community
class NiAVObject;
class Actor;
class TESObjectREFR;
class TESObjectLAND;
class NavMeshArray;
class hknpBSWorld;
class bhkWorld;

// src: PC_PDB_2019 0x140094f80
class ExtraDataList {
public:
    bhkWorld* GetbhkWorld() const;
};

// src: modding community
enum FormType : uint8_t {
    kDoor = 0x20,
    kActor = 0x41
};

// src: modding community
class TESForm {
public:
    const void* const* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount() {
        // src: reasoned name for the count bits in the reference handle.
        enum { kRefCountMask = 0x3ff };
        if ((_InterlockedDecrement(&refCount) & kRefCountMask) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: modding community
class TESObjectREFR : public TESForm {
public:
    NiAVObject* Get3D() const {
        // src: PC_PDB_2019 0x140405e50
        enum { kGet3DSlot = 140 };
        typedef NiAVObject* (*Get3DFunction)(const TESObjectREFR*);
        return reinterpret_cast<Get3DFunction>(virtualFunctions[kGet3DSlot])(this);
    }

    Actor* AsActor() {
        return formType == kActor ? reinterpret_cast<Actor*>(this) : nullptr;
    }

    // src: reasoned name for the reference flag that selects island activation.
    bool IsSubmerged() const { return (formFlags >> 6) & 1; }

    BSHandleRefObject handleRef;

    // Intervening reference fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    TESForm* baseObject;
};

// src: modding community
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x141d710f0
class bhkWorld {
public:
    static bool Activate(NiAVObject*, bool, bool, bool);

    // Intervening wrapper fields are outside this partial declaration.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    hknpBSWorld* world;
};

// src: PC_PDB_2019 0x1403c2da0
struct ExteriorCellSingleton {
    bhkWorld* world;
};
extern ExteriorCellSingleton* DAT_1458d0a90; // src: PC_PDB_2019, pInstanceS

// src: reasoned name for the thread-local flag that defers physics commands.
extern __declspec(thread) bool DAT_146a8d539;

// src: reasoned roles for the world mark and its corresponding releases.
void FUN_141d6d890(hknpBSWorld* world);
void FUN_141d6d8b0(hknpBSWorld* world);
void FUN_141d6d8f0(hknpBSWorld* world);

// src: reasoned name for the scoped physics world lock
class PhysicsWorldLock {
public:
    enum Mode { kRead, kWrite, kUnlocked };

    PhysicsWorldLock() : world(nullptr), mode(kUnlocked) {}

    explicit PhysicsWorldLock(bhkWorld* wrapper) : mode(kWrite) {
        if (!DAT_146a8d539) {
            if (wrapper) {
                world = wrapper->world;
                if (world) {
                    FUN_141d6d890(world);
                }
            } else {
                world = nullptr;
            }
            return;
        }
        mode = kUnlocked;
        world = nullptr;
    }

    void Release() {
        if (world) {
            if (mode == kRead) {
                FUN_141d6d8f0(world);
            } else {
                FUN_141d6d8b0(world);
            }
        }
    }

    void Replace(PhysicsWorldLock other) {
        if (world != other.world) {
            if (world) {
                if (mode == kRead) {
                    FUN_141d6d8f0(world);
                } else {
                    FUN_141d6d8b0(world);
                }
            }
            world = other.world;
            mode = other.mode;
        } else {
            // The current lock already covers this world. Drop the extra mark.
            other.Release();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: modding community
class TESFullName {
    const void* virtualFunctions;
    const char* fullName;
};

// src: PC_PDB_2019 0x1403c2da0
class TESObjectCELL : public TESForm, public TESFullName {
public:
    void ActivateAllSubmergedReferencesIslands();

private:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;
    void* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;

    // src: PC_PDB_2019, element type and allocator for ReferencesA.
    struct ReferenceArray : BSTArrayHeapAllocator, BSTArrayBase {
        const NiPointer<TESObjectREFR>& operator[](ptrdiff_t index) const {
            return static_cast<const NiPointer<TESObjectREFR>*>(data)[index];
        }
    } ReferencesA;
};

// src: PC_PDB_2019 0x1403c2da0
void TESObjectCELL::ActivateAllSubmergedReferencesIslands() {
    PhysicsWorldLock lock;
    // src: modding community
    enum { kInterior = 1 };
    bhkWorld* world =
        (sCellFlags & kInterior) ? spExtraList->GetbhkWorld() : DAT_1458d0a90->world;

    for (ptrdiff_t index = static_cast<int>(ReferencesA.size - 1); index >= 0; --index) {
        TESObjectREFR* reference = ReferencesA[index];
        if (reference) {
            reference->handleRef.IncRefCount();
            if (reference->Get3D() && !reference->AsActor() &&
                reference->baseObject->formType != kDoor && reference->IsSubmerged()) {
                lock.Replace(PhysicsWorldLock(world));
                bhkWorld::Activate(reference->Get3D(), true, true, true);
            }
            reference->handleRef.DecRefCount();
        }
    }
    lock.Release();
}
}   // namespace f4m_1403c2da0

// @f4 0x1403c2f70
namespace f4m_1403c2f70 {
// FUN_1403c2f70: when the object has both of its parts, hands it to the manager while the
// manager is active, otherwise to the fallback handler.

struct QueuedObject
{
    unsigned char pad00[0x58];
    void* part58;
    unsigned char pad60[0x70];
    void* partD0;
};

struct ObjectManager
{
    bool unk00;
    bool active;
};

extern ObjectManager* DAT_1458d0a98;

void FUN_14018ff20(ObjectManager* a_manager, QueuedObject* a_object, bool* a_result);
void FUN_1400f4420(QueuedObject* a_object);

void FUN_1403c2f70(QueuedObject* a_object)
{
    if (a_object->part58 && a_object->partD0) {
        ObjectManager* manager = DAT_1458d0a98;
        if (manager->active) {
            bool result = false;
            FUN_14018ff20(manager, a_object, &result);
        } else {
            FUN_1400f4420(a_object);
        }
    }
}
}   // namespace f4m_1403c2f70

// @f4 0x1403c2fc0
namespace f4m_1403c2fc0 {
struct ExtraDataList
{
    void* records;
    void* presenceBits;
    uint32_t count;
};

struct ExtraDataLock
{
    uint32_t ownerThread;
    uint32_t recursionDepth;
};

struct ReferenceExtraData
{
    uint64_t unknown00;
    ExtraDataList extraData;
    ExtraDataLock lock;
};

struct Reference
{
    void* virtualFunctions;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    ReferenceExtraData* data;
};

void FUN_141b10930(ExtraDataLock* lock);
void FUN_141b10bf0(ExtraDataLock* lock);
bool FUN_140080710(ExtraDataList* list, uint8_t type);

struct ExtraDataLockScope
{
    ExtraDataLock* lock;

    void Enter(ExtraDataLock* acquired)
    {
        lock = acquired;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
        {
            FUN_141b10bf0(lock);
        }
    }
};

bool FUN_1403c2fc0(Reference* reference)
{
    ReferenceExtraData* data = reference->data;
    ExtraDataLockScope scope;
    scope.Enter(&data->lock);
    bool hasRecord = FUN_140080710(&data->extraData, 0xb2);
    scope.Leave();
    return hasRecord;
}
}   // namespace f4m_1403c2fc0
