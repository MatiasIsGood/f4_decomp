// src/f4staging/f4blk_140e40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140e48700
namespace f4m_140e48700 {
class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};

extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

class BGSAction;
class TESBoundObject;
class Actor;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    volatile long refCount;
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle(const BSPointerHandle& other) throw() { this->value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESForm {
public:
    virtual ~TESForm();
    char formIdentity[0x12];
    unsigned char formType;
    void SetTemporary() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR() throw();
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 16, true);
    }
    ObjectRefHandle GetHandle() throw();
    void SetObjectReference(TESBoundObject* apObject) {
        typedef void (*Setter)(TESObjectREFR*, TESBoundObject*);
        reinterpret_cast<Setter>((*reinterpret_cast<void***>(this))[170])(this, apObject);
    }
    char refData[0x110 - 0x30];
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) throw() : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static void Destroy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle) throw();
};

class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class Actor : public TESObjectREFR {};

class BGSDefaultObjectManager {
public:
    char formData[32];
    BGSAction* objects[394];
};
extern BGSDefaultObjectManager& FUN_14006b2a0() throw();

class HighProcessData;
class AIProcess {
public:
    void PlayTorchUnequip(Actor& arActor, TESBoundObject* apObject);

    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e48700
void AIProcess::PlayTorchUnequip(Actor& arActor, TESBoundObject* apObject)
{
    if (pHigh && apObject) {
        NiPointer<TESObjectREFR> sptorchRef(new TESObjectREFR);
        sptorchRef->SetTemporary();
        sptorchRef->SetObjectReference(apObject);
        ObjectRefHandle htargetRef = sptorchRef->GetHandle();
        BGSDefaultObjectManager& defaults = FUN_14006b2a0();
        TESActionData actionData(ActionInput::Normal, &arActor, defaults.objects[43], sptorchRef, ActionInput::Data(0));
        actionData.DoIt();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(htargetRef);
    }
}
}   // namespace f4m_140e48700
