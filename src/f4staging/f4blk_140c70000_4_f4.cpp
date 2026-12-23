// src/f4staging/f4blk_140c70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c74a20
namespace f4m_140c74a20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    static void DecRef(T*& rpObject)
    {
        if (rpObject)
            rpObject->DecRefCount();
    }

    ~NiPointer()
    {
        T* pObject = m_pObject;
        DecRef(pObject);
    }

    T* m_pObject;
};

class NiAVObject : public NiRefObject
{
};

class BGSArtObjectCloneTask
{
public:
    virtual ~BGSArtObjectCloneTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            delete this;
    }

    char taskState[0x28];
    volatile long m_uiRefCount;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

namespace BSAttachTechniques {

class AttachTechniqueInput
{
public:
    virtual ~AttachTechniqueInput();

    char inputState[0x18];
};

}

class __declspec(novtable) RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput
{
public:
    virtual ~RefAttachTechniqueInput() {}

    char refInputState[0x20];
    BSFixedString BoneName;
};

class ReferenceEffect
{
public:
    virtual ~ReferenceEffect();
    virtual void EffectVirtual01();
    virtual void EffectVirtual02();
    virtual void Detach();

    char effectState[0x40];
};

class SimpleAnimationGraphManagerHolder
{
protected:
    virtual ~SimpleAnimationGraphManagerHolder();

    char holderState[0x10];
};

struct BSAnimationGraphEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class BGSArtObject;

class ModelReferenceEffect : public ReferenceEffect,
                             public SimpleAnimationGraphManagerHolder,
                             public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ModelReferenceEffect();

    RefAttachTechniqueInput HitEffectArtData;
    void* LoadedDataSubBuffer;
    BGSArtObject* pArtObject;
    NiPointer<BGSArtObjectCloneTask> spCloneTask;
    NiPointer<NiAVObject> spArtObject3D;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140c74a20
ModelReferenceEffect::~ModelReferenceEffect()
{
    Detach();
}
}   // namespace f4m_140c74a20

// @f4 0x140c74af0
namespace f4m_140c74af0 {
class NiAVObject;
class BGSArtObject;
class HandleManager;

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(NiPointer&& other) {
        if (this != &other) {
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = other.m_pObject;
            other.m_pObject = 0;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    Handle m_handle;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount; // +0x08
};

class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles; // +0x08
    uint32_t formFlags; // +0x10
    uint32_t formID;    // +0x14
    uint16_t inGameFormFlags; // +0x18
    uint8_t formType;   // +0x1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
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
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void VirtualSlot141();
    virtual bool IsUsingFirstPerson3D();
};

class ReferenceEffectController {
public:
    virtual ~ReferenceEffectController();
    virtual void HandleEvent(const void* eventName);
    virtual float GetElapsedTime();
    virtual float GetScale();
    virtual void SwitchAttachedRoot(NiAVObject* root, NiAVObject* attachRoot);
    virtual const void* GetSourcePosition();
    virtual bool GetUseSourcePosition();
    virtual bool GetNoInitialFlare();
    virtual bool GetEffectPersists();
};

class BGSArtObjectCloneTask {
public:
    static void Create(NiPointer<BGSArtObjectCloneTask>& task, BGSArtObject* artObject);
    void IncRefCount();
    void DecRefCount();

    // Flags word at +0xC8.
    uint32_t& GetFlags() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0xC8); }
};

extern TESObjectREFR* DAT_1459d6fd0;

class ReferenceEffect {
public:
    virtual ~ReferenceEffect();
    NiPointer<TESObjectREFR> GetTargetReference() {
        NiPointer<TESObjectREFR> target;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, target);
        return target;
    }
    virtual bool Init() {
        if (pController) {
            fAge = pController->GetElapsedTime();
            bFinished = !pController->GetEffectPersists();
        }
        return false;
    }

    uint32_t m_uiRefCount;                  // +0x08
    void* unk10;                            // +0x10
    void* unk18;                            // +0x18
    float fAge;                             // +0x20
    float fLifetime;                        // +0x24
    void* unk28;                            // +0x28
    ReferenceEffectController* pController; // +0x30
    BSPointerHandle<TESObjectREFR> hTarget; // +0x38
    uint32_t unk3C;                         // +0x3C
    bool bFinished;                         // +0x40
};

struct SimpleAnimationGraphManagerHolder {
    const void* const* vtable; // +0x00
    void* animationGraphManager; // +0x08
    void* unk10;               // +0x10
};

struct RefAttachTechniqueInput {
    const void* const* vtable; // +0x00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
};

class ModelReferenceEffect : public ReferenceEffect {
public:
    virtual bool Init();

protected:
    bool CheckArtReady();

public:
    SimpleAnimationGraphManagerHolder animationGraphHolder; // +0x48
    const void* const* eventSinkVtable;      // +0x60
    RefAttachTechniqueInput HitEffectArtData;  // +0x68
    void* LoadedDataSubBuffer;                 // +0xB0
    BGSArtObject* pArtObject;                  // +0xB8
    NiPointer<BGSArtObjectCloneTask> spCloneTask; // +0xC0
    NiAVObject* spArtObject3D;                 // +0xC8
    uint32_t uiFlags;                          // +0xD0
};

// Starts the art object's clone task once the target's 3D is loaded, tracking whether the player is in first person.
bool ModelReferenceEffect::Init() // src: PC_PDB_2019 0x140c74af0
{
    bool result = false;
    ReferenceEffect::Init();
    NiPointer<TESObjectREFR> sptarget;
    sptarget = GetTargetReference();
    if (sptarget) {
        if (sptarget->Get3D()) {
            if (sptarget == DAT_1459d6fd0) {
                if (sptarget->IsUsingFirstPerson3D()) {
                    uiFlags |= 2;
                } else {
                    uiFlags &= ~2u;
                }
            }
            if (pArtObject) {
                BGSArtObjectCloneTask::Create(spCloneTask, pArtObject);
                if (spCloneTask) {
                    spCloneTask->GetFlags() |= 1;
                }
                CheckArtReady();
                result = true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140c74af0
