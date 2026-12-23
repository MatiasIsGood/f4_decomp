// src/f4staging/f4blk_1403a0000_c_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdlib.h>

// @f4 0x1403ac5d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403ac5d0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Attach(T* apObject) { m_pObject = apObject; }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray() {
        Clear();
    }

    void Clear() {
        T* pData = static_cast<T*>(QBuffer());
        if (pData) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                pData[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }
};

class NiCamera;
class bhkNPCollisionObjectBase : public NiRefObject {
};

class NiUpdateData {
public:
    NiUpdateData(float afTime, uint32_t auiFlags)
        : fTime(afTime)
        , pCamera(0)
        , uiFlags(auiFlags)
        , uiUnk14(0)
        , uiUnk18(0)
    {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
};

class NiAVObject : public NiObjectNET {
public:
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void Update(NiUpdateData& arData);
};

class NiControllerSequence {
public:
    void SetPhase(float afPhase, bool abUpdate);
    bool Activate(char acPriority, bool abStartOver, float afWeight, float afEaseInTime, NiControllerSequence* apTimeSyncSeq, bool abTransition);

    void SetSequenceWeight(float afWeight) {
        m_fSeqWeight = afWeight;
        if (m_fSeqWeight < 0.0f) {
            m_fSeqWeight = 0.0f;
        }
    }

    uint64_t unk00[6];
    float m_fSeqWeight;
    uint32_t unk34;
    uint64_t unk38[6];
    uint32_t m_eState;
};

class NiControllerManager : public NiObject {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);

    bool GetActive() const { return ((m_uFlags >> 3) & 1) != 0; }
    void SetActive(bool abActive) {
        if (abActive) {
            m_uFlags |= 8;
        } else {
            m_uFlags &= static_cast<uint16_t>(~8);
        }
    }

    uint16_t m_uFlags;
};

class Sky {
public:
    static Sky* GetInstance();

    uint64_t unk00[99];
    uint32_t unk318;
    float fWindSpeed2;
    float fUnk320;
    float fWindSpeed;
};

class hknpBSWorld {
public:
    static void DeferPhysicsCommands(bool abDefer);
};

namespace BSRandom {
    float Float(float afMin, float afMax);
}

namespace CELLJobs {
    struct AnimatedRefJobData {
        NiPointer<NiAVObject> spObject;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        float fDelta;
        uint32_t uiFlags;
        bool bUpdate;
    };

    void TransUpdateWithParticlesAndMorphs(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData);
    void PostRenderUpdateJob(void* apData);
}

extern CELLJobs::AnimatedRefJobData* DAT_1459d6d28;
extern TESObjectREFR* DAT_145aa4388;
extern BSFixedString DAT_1459d6d70;
extern uint32_t DAT_1459d6d78;
extern BSFixedString DAT_1459d6d80;

extern "C" void FUN_142b69680();
extern "C" void FUN_142b69690();

extern NiCamera* FUN_140d3c6b0();
extern void FUN_14040f910(BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t> >& arCmds);
extern void FUN_14040f940();
extern bool FUN_14040f230(const TESObjectREFR* apRef);
extern bool FUN_14000ab60(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& apOut);

// src: PC_PDB_2019 0x1403ac5d0
void CELLJobs::PostRenderUpdateJob(void* apData) {
    uint32_t uiIndex = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
    AnimatedRefJobData& rJobData = DAT_1459d6d28[uiIndex];
    NiAVObject* pObject = rJobData.spObject;
    if (!pObject) {
        return;
    }

    NiUpdateData updateData(rJobData.fDelta, rJobData.uiFlags | 0x100);
    updateData.pCamera = FUN_140d3c6b0();

    if (rJobData.uiFlags != 0 || rJobData.bUpdate) {
        BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t> > deferredTransChangeCmdA;
        FUN_14040f910(deferredTransChangeCmdA);
        hknpBSWorld::DeferPhysicsCommands(true);
        if (rJobData.uiFlags != 0) {
            TransUpdateWithParticlesAndMorphs(rJobData, updateData);
        } else {
            pObject->Update(updateData);
        }
        hknpBSWorld::DeferPhysicsCommands(false);
        FUN_14040f940();
    }

    if (!FUN_14040f230(DAT_145aa4388)) {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(pObject);
        if (pManager) {
            if ((DAT_1459d6d78 & 1) == 0) {
                DAT_1459d6d78 |= 1;
                new (&DAT_1459d6d70) BSFixedString("windMax");
                atexit(FUN_142b69680);
            }
            NiControllerSequence* pWindMax = pManager->GetSequenceByName(DAT_1459d6d70);
            if (pWindMax) {
                if ((DAT_1459d6d78 & 2) == 0) {
                    DAT_1459d6d78 |= 2;
                    new (&DAT_1459d6d80) BSFixedString("windMin");
                    atexit(FUN_142b69690);
                }
                NiControllerSequence* pWindMin = pManager->GetSequenceByName(DAT_1459d6d80);
                if (pWindMin) {
                    Sky* pSky = Sky::GetInstance();
                    if (pSky) {
                        float fWindSpeed = (pSky->fWindSpeed + pSky->fWindSpeed2) * 0.5f;
                        if (fWindSpeed == 0.0f) {
                            if (pManager->GetActive()) {
                                pManager->SetActive(false);
                            }
                        } else {
                            float fPhase = 0.0f;
                            if (rJobData.hRef.iBits != 0) {
                                TESObjectREFR* pRef = 0;
                                FUN_14000ab60(rJobData.hRef, pRef);
                                NiPointer<TESObjectREFR> sphRef;
                                sphRef.Attach(pRef);
                                if (sphRef) {
                                    if (sphRef->GetRandomAnim()) {
                                        fPhase = BSRandom::Float(0.0f, 100.0f);
                                    }
                                }
                            }
                            if (!pManager->GetActive()) {
                                pManager->SetActive(true);
                            }
                            if (pWindMin->m_eState == 0) {
                                pWindMin->SetPhase(fPhase, false);
                                pWindMin->Activate(0, false, 1.0f - fWindSpeed, 0.0f, 0, false);
                            }
                            if (pWindMax->m_eState == 0) {
                                pWindMax->SetPhase(fPhase, false);
                                pWindMax->Activate(0, false, fWindSpeed, 0.0f, 0, false);
                            }
                            pWindMin->SetSequenceWeight(1.0f - fWindSpeed);
                            pWindMax->SetSequenceWeight(fWindSpeed);
                        }
                    }
                }
            }
        }
    }

    rJobData.spObject = 0;
}
}   // namespace f4m_1403ac5d0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
