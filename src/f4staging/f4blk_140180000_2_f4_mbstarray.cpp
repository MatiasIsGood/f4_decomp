// src/f4staging/f4blk_140180000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140182210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140182210 {
#define BSTARRAY_SPECIAL_MEMBERS

void FUN_141b0f450(char* apBuffer, uint32_t* apFence);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;
};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void Unk10();
    virtual void Unk18();
    virtual NiNode* IsNode();

    void FUN_141b97810(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { FUN_141b97810(arName); }

    char pad10[0x108 - 0x10];
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    NiNode(uint32_t auiChildCount);
    virtual void Node28();
    virtual void Node30();
    virtual void Node38();
    virtual void Node40();
    virtual void Node48();
    virtual void Node50();
    virtual void Node58();
    virtual void Node60();
    virtual void Node68();
    virtual void Node70();
    virtual void Node78();
    virtual void Node80();
    virtual void Node88();
    virtual void Node90();
    virtual void Node98();
    virtual void Nodea0();
    virtual void Nodea8();
    virtual void Nodeb0();
    virtual void Nodeb8();
    virtual void Nodec0();
    virtual void Nodec8();
    virtual void Noded0();
    virtual void Noded8();
    virtual void Nodee0();
    virtual void Nodee8();
    virtual void Nodef0();
    virtual void Nodef8();
    virtual void Node100();
    virtual void Node108();
    virtual void Node110();
    virtual void Node118();
    virtual void Node120();
    virtual void Node128();
    virtual void Node130();
    virtual void Node138();
    virtual void Node140();
    virtual void Node148();
    virtual void Node150();
    virtual void Node158();
    virtual void Node160();
    virtual void Node168();
    virtual void Node170();
    virtual void Node178();
    virtual void Node180();
    virtual void Node188();
    virtual void Node190();
    virtual void Node198();
    virtual void Node1a0();
    virtual void Node1a8();
    virtual void Node1b0();
    virtual void Node1b8();
    virtual void Node1c0();
    virtual void Node1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    char pad110[0x140 - 0x110];
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class BGSDecalNode : public NiNode
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

struct BSDecalGeometry
{
    char pad00[0x60];
    NiAVObject* pGeometry;
    char pad68[0xc4 - 0x68];
    uint16_t usLightIndex;
};

class BSTempEffect : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    BSTempEffect();
    virtual void TempEffect10();
    virtual void TempEffect18();
    virtual void TempEffect20();
    virtual void TempEffect28();
    virtual void TempEffect30();
    virtual void TempEffect38();
    virtual void TempEffect40();
    virtual void TempEffect48();
    virtual void TempEffect50();
    virtual void TempEffect58();
    virtual void TempEffect60();
    virtual void TempEffect68();
    virtual void TempEffect70();
    virtual void TempEffect78();
    virtual void TempEffect80();
    virtual void TempEffect88();
    virtual void TempEffect90();
    virtual void TempEffect98();
    virtual void TempEffecta0();
    virtual void TempEffecta8();
    virtual void TempEffectb0();
    virtual void TempEffectb8();
    virtual void TempEffectc0();
    virtual void TempEffectc8();
    virtual void TempEffectd0();
    virtual void TempEffectd8();
    virtual void TempEffecte0();
    virtual void TempEffecte8();
    virtual void TempEffectf0();
    virtual void TempEffectf8();
    virtual void TempEffect100();
    virtual void TempEffect108();
    virtual void TempEffect110();
    virtual void TempEffect118();
    virtual void TempEffect120();
    virtual void TempEffect128();
    virtual void TempEffect130();
    virtual void TempEffect138();
    virtual void TempEffect140();
    virtual void TempEffect148();
    virtual void TempEffect150();
    virtual void TempEffect158();
    virtual void TempEffect160();
    virtual void TempEffect168();
    virtual void TempEffect170();
    virtual void TempEffect178();
    virtual void TempEffect180();
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};

extern const void* const DAT_142c5b508[];

class BSTempEffectScreenSpaceDecal : public BSTempEffect
{
public:
    BSTempEffectScreenSpaceDecal()
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142c5b508;
        bLoaded = false;
        pDecal = 0;
    }

    BSDecalGeometry* GetDecal() const { return pDecal; }
    NiAVObject* GetGeometry() const { return pDecal->pGeometry; }
    char pad10[0x30 - 0x10];
    bool bLoaded;
    BSDecalGeometry* pDecal;
};



bool BSLoadGameAVObject(BGSLoadGameBuffer* apBuffer, NiAVObject*& arpObject, bool abA, bool abB);

struct DecalArrayT : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~DecalArrayT();
    void push_back(BSTempEffect* const& arItem)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(void*));
        if (index != 0xffffffff) {
            BSTempEffect** pSlot = (BSTempEffect**)data + index;
            if (pSlot) {
                *pSlot = arItem;
                arItem->IncRefCount();
            }
        }
    }
};

class BGSDecalManager
{
public:
    void LoadAllDecals(BGSLoadGameBuffer* apLoadGameBuffer);
    void FUN_140188630();
    BGSDecalNode* CreateDecalNode(NiNode* apParent, bool abSkinned);
private:
    void UpdateDecalLighting(NiAVObject& arObject, uint16_t& arIndex);
public:
    char pad00[0x10];
    uint32_t uiDecalNodeCount;
    char pad14[0x21b8 - 0x14];
    DecalArrayT DecalArray;
};

extern BSFixedString DAT_1458d4e78;

// src: PC_PDB_2019 0x140182210
void BGSDecalManager::LoadAllDecals(BGSLoadGameBuffer* apLoadGameBuffer)
{
    FUN_140188630();
    uint32_t decalCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < decalCount; ++i) {
        BSTempEffectScreenSpaceDecal* pEffect = new BSTempEffectScreenSpaceDecal;
        pEffect->LoadGame(apLoadGameBuffer);
        if (pEffect->pDecal) {
            uint16_t usIndex = pEffect->pDecal->usLightIndex;
            if (usIndex) {
                if (pEffect->pDecal->pGeometry) {
                    uint16_t stencilRef = usIndex;
                    UpdateDecalLighting(*pEffect->pDecal->pGeometry, stencilRef);
                    pEffect->pDecal->usLightIndex = stencilRef;
                } else {
                    pEffect->pDecal->usLightIndex = 1;
                }
            }
            BSFadeNode* pparent = BSFadeNode::FindParentFadeNode(pEffect->GetGeometry());
            if (pparent) {
                pparent->IncRefCount();
                pparent->uiFlags &= ~0x40000000ull;
            }
            DecalArray.push_back(pEffect);
            if (pparent)
                pparent->DecRefCount();
        } else {
            delete pEffect;
        }
    }
    uint32_t nodeCountTotal = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t j = 0; j < nodeCountTotal; ++j) {
        bool skinned = false;
        apLoadGameBuffer->LoadDataEndian(&skinned, 1, 1);
        NiAVObject* pObject = 0;
        BSLoadGameAVObject(apLoadGameBuffer, pObject, true, true);
        uint32_t nodeCount = 0;
        apLoadGameBuffer->LoadDataEndian(&nodeCount, 4, 4);
        if (pObject) {
            NiNode* pNode = pObject->IsNode();
            if (pNode) {
                BGSDecalNode* pDecalNode = CreateDecalNode(pNode, skinned);
                for (uint32_t i = 0; i < nodeCount; ++i) {
                    NiNode* pChild = new NiNode(0);
                    pChild->SetName(DAT_1458d4e78);
                    pDecalNode->AttachChild(pChild, true);
                    ++uiDecalNodeCount;
                }
            }
        }
    }
}
}   // namespace f4m_140182210
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
