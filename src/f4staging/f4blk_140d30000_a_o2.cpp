// src/f4staging/f4blk_140d30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"

// @f4 0x140d3a040
namespace f4m_140d3a040 {
extern "C" uint8_t FUN_140d414f0(void* self);
extern "C" void FUN_1400f57c0(void* a, void* b, uint8_t c, uint32_t d);
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_145aa4288;

extern "C" void FUN_140d3a040(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[0x1D0] != 0) {
        return;
    }
    if (p[0x2A] != 0) {
        return;
    }
    if (FUN_140d414f0(self) != 0) {
        return;
    }
    void* rdx = reinterpret_cast<uint8_t*>(DAT_145aa4388) + 0xD0;
    void* rcx = DAT_145aa4288;
    FUN_1400f57c0(rcx, rdx, 1, 0);
}
}   // namespace f4m_140d3a040

// @f4 0x140d3a090
namespace f4m_140d3a090 {
void FUN_141cf62c0();

void FUN_140d3a090(void)
{
    FUN_141cf62c0();
    return;
}
}   // namespace f4m_140d3a090

// @f4 0x140d3a330
namespace f4m_140d3a330 {
// Ref-counted pointer to a scene object (Gamebryo NiPointer).
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    typedef T* pointer;
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// An image space modifier instance that is alive in the modifier list.
class ImageSpaceModifierInstance : public NiRefObject {
public:
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool IsExpired();
    virtual void Apply();

    void UpdateAge();
    bool GetFlag4() const { return ((m_uiFlags >> 4) & 1) != 0; }

    unsigned int m_unk0c;
    float m_fStrength;
    void* m_pTarget;
    float m_fAge;
    unsigned int m_uiFlags;
};

class ImageSpaceModifierInstanceForm {
public:
    static void UpdateCrossFade();
};

class ImageSpaceManager {
public:
    void ResetToBaseData();

    char pad00[0x1a8];
    float fMotionBlurIntensity;
    float fMotionBlurMaxBlur;
};

class ImageSpaceHolder {
public:
    char pad00[0x140];
    void* pBaseData;
};

class ImageSpaceModifierList {
public:
    char pad00[0xa0];
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > lInstances;
};

extern float DAT_143719f08;
extern float DAT_143719f20;
extern bool DAT_1436e95e8;
extern void* DAT_146721ae0;
extern ImageSpaceManager* DAT_1467220e8;
extern ImageSpaceHolder* DAT_145aa4358;
extern ImageSpaceModifierList* DAT_145aa4288;

extern "C" void FUN_140106170(void* apNode);
extern "C" void FUN_1427dad60(void* apManager);

typedef BSSimpleList<NiPointer<ImageSpaceModifierInstance> > Node;

// Returns the node's memory to the engine heap (its value was destroyed by FUN_140106170).
__forceinline void FreeNode(Node* apNode)
{
    FUN_140106170(apNode);
    MemoryManager::Instance().Deallocate(apNode, false);
}

class Main {
public:
    void OnIdle_UpdateImageSpace(bool abAdvanceTime);
};

// src: PC_PDB_2019 0x140d3a330
void Main::OnIdle_UpdateImageSpace(bool abAdvanceTime)
{
    float fIntensity = DAT_143719f08;
    float fMaxBlur = DAT_143719f20;
    DAT_1467220e8->fMotionBlurIntensity = fIntensity;
    DAT_1467220e8->fMotionBlurMaxBlur = fMaxBlur;

    void* pSaved = DAT_146721ae0;
    DAT_146721ae0 = DAT_145aa4358->pBaseData;
    ImageSpaceModifierInstanceForm::UpdateCrossFade();
    DAT_1467220e8->ResetToBaseData();

    Node* pIter = &DAT_145aa4288->lInstances;
    while (pIter) {
        ImageSpaceModifierInstance* pInstance = pIter->m_item;
        if (pInstance) {
            if (abAdvanceTime)
                pInstance->UpdateAge();
            if (pInstance->IsExpired() || pInstance->GetFlag4()) {
                pInstance->IncRefCount();
                Node* pNext = pIter->m_pkNext;
                if (pNext || pIter->m_item) {
                    Node* pCur = pIter;
                    Node* pPrev = pIter;
                    while (pCur && pCur->m_item != pInstance) {
                        pPrev = pCur;
                        pCur = pCur->m_pkNext;
                    }
                    if (pCur) {
                        if (pCur == pIter) {
                            if (pNext) {
                                pIter->m_pkNext = pNext->m_pkNext;
                                pIter->m_item = pNext->m_item;
                                pNext->m_pkNext = 0;
                                FreeNode(pNext);
                            } else {
                                pIter->m_item = 0;
                            }
                        } else {
                            pPrev->m_pkNext = pCur->m_pkNext;
                            pCur->m_pkNext = 0;
                            FreeNode(pCur);
                        }
                    }
                }
                pInstance->DecRefCount();
                pInstance->m_uiFlags &= ~0x10u;
                continue;
            } else if (DAT_1436e95e8) {
                pInstance->Apply();
            }
        }
        pIter = pIter->m_pkNext;
    }

    FUN_1427dad60(DAT_1467220e8);
    DAT_146721ae0 = pSaved;
}
}   // namespace f4m_140d3a330

// @f4 0x140d3a560
namespace f4m_140d3a560 {
extern float DAT_14378e5d0;
extern void* DAT_145ac64f0;
void FUN_1404e4d40();
void FUN_140d57fa0(void*, float, int);

void FUN_140d3a560()
{
    FUN_1404e4d40();
    FUN_140d57fa0(DAT_145ac64f0, DAT_14378e5d0 * 0.5f, 8);
}
}   // namespace f4m_140d3a560
