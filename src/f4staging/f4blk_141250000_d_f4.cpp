// src/f4staging/f4blk_141250000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x14125d2b0
namespace f4m_14125d2b0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& aRhs)
    {
        iBits = aRhs.iBits;
        return *this;
    }
    bool operator==(const BSUntypedPointerHandle& aRhs) const { return iBits == aRhs.iBits; }

    unsigned int iBits;   // 0x0
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiAVObject;

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r;   // 0x0
    float g;   // 0x4
    float b;   // 0x8
    float a;   // 0xc
};

// TESObjectREFR with the vtable slots this function calls (the shared header does not model them).
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual91();
    virtual void UnknownVirtual92();
    virtual void UnknownVirtual93();
    virtual void UnknownVirtual94();
    virtual void UnknownVirtual95();
    virtual void UnknownVirtual96();
    virtual void UnknownVirtual97();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtual99();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual101();
    virtual void UnknownVirtual102();
    virtual void UnknownVirtual103();
    virtual void UnknownVirtual104();
    virtual void UnknownVirtual105();
    virtual void UnknownVirtual106();
    virtual void UnknownVirtual107();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual109();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual111();
    virtual void UnknownVirtual112();
    virtual void UnknownVirtual113();
    virtual void UnknownVirtual114();
    virtual void UnknownVirtual115();
    virtual void UnknownVirtual116();
    virtual void UnknownVirtual117();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual119();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual121();
    virtual void UnknownVirtual122();
    virtual void UnknownVirtual123();
    virtual void UnknownVirtual124();
    virtual void UnknownVirtual125();
    virtual void UnknownVirtual126();
    virtual void UnknownVirtual127();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual129();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual131();
    virtual void UnknownVirtual132();
    virtual void UnknownVirtual133();
    virtual void UnknownVirtual134();
    virtual void UnknownVirtual135();
    virtual void Set3D(NiAVObject* apNew3D, bool abQueue3DTasks);   // slot 136 (+0x440)
    virtual void UnknownVirtual137();
    virtual void UnknownVirtual138();
    virtual NiAVObject* Get3D() const;                            // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;          // slot 139 (+0x458)

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool HasGameFlag() const { return sInGameFormFlags & 1; }
    bool GetPermanentlyPersistent() const;
};

bool FUN_1403f4da0(const TESObjectREFR* apRef);   // TESObjectREFR::GetPersistFlagValue

class HandleManager;
struct HandleEntry
{
    unsigned int uiBits;          // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // +0x08
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TaskQueueInterface
{
public:
    void QueueTintScenegraph(NiAVObject* apObject, const NiColorA& aColor);
};

int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);

namespace Scaleform {
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

private:
    int RefCount;
};

namespace GFx {
class FunctionHandler : public RefCountImplCore {};

class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeString = 6, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };

    Value(const char* apString) : pObjectInterface(0), Type(TypeString) { mValue.pString = apString; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { const char* pString; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler {};
class SWFToCodeFunctionHandler : public BSGFxFunctionHandler {};

class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    bool bInputEventHandlingEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value MenuObj;   // 0x20
};

class GameMenuBase : public IMenu {};

class Console : public GameMenuBase
{
public:
    void SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR);
    void DisplayRef(NiPointer<TESObjectREFR>& asprefr);
};

extern BSPointerHandle<TESObjectREFR> DAT_145adb4a8;   // the current pick handle
extern TaskQueueInterface* DAT_145ac64f0;              // the task queue
extern unsigned int DAT_143805880;
extern unsigned char DAT_143805881;
extern unsigned short DAT_143805882;
extern unsigned char DAT_143805883;                     // the pick tint color, 0xAABBGGRR
extern float DAT_142c5b73c;                            // 1/255
extern const char DAT_142c4bb83[];                     // ""
extern const char DAT_142d86160[];
extern const char DAT_142d86174[];

void ConsolePrint(const char* apFormat, ...);

// Q14: DisplayRef (3 KB in the game) is defined ahead of SetCurrentPickREFR in Console.cpp. The compiler uses what it
// learned from that body: DisplayRef only reads asprefr, so sprefr is not reloaded after the call. This stand-in keeps
// those two facts (same unit, too large to inline, reads asprefr only); it is not the game's body.
void Console::DisplayRef(NiPointer<TESObjectREFR>& asprefr)
{
    TESObjectREFR* pRef = asprefr;
    if (!pRef)
        return;
    ConsolePrint("EditorID: %s", pRef->GetFormEditorID());
    ConsolePrint("FormID: %08x", pRef->GetFormID());
    ConsolePrint("Flags: %08x", pRef->iFormFlags);
    ConsolePrint("Deleted: %d", pRef->IsDeleted());
    ConsolePrint("Persistent: %d", FUN_1403f4da0(pRef));
    ConsolePrint("Permanently persistent: %d", pRef->GetPermanentlyPersistent());
    ConsolePrint("3D: %p", pRef->Get3D());
    ConsolePrint("First person 3D: %p", pRef->Get3D(true));
}

// src: PC_PDB_2019 0x14125d2b0
void Console::SetCurrentPickREFR(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahREFR)
{
    if (ahREFR == DAT_145adb4a8)
        return;

    NiPointer<TESObjectREFR> sppreviousRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_145adb4a8, sppreviousRef);
    if (sppreviousRef && sppreviousRef->Get3D())
    {
        TaskQueueInterface* queue = DAT_145ac64f0;
        queue->QueueTintScenegraph(sppreviousRef->Get3D(), NiColorA(0.0f, 0.0f, 0.0f, 0.0f));
    }

    DAT_145adb4a8 = ahREFR;
    NiPointer<TESObjectREFR> sprefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahREFR, sprefr);

    char crefName[260];
    TESObjectREFR* pSelected = sprefr;
    if (pSelected)
    {
        if (pSelected->Get3D() && DAT_143805880)
        {
            TaskQueueInterface* queue = DAT_145ac64f0;
            NiColorA color((DAT_143805880 & 0xff) * DAT_142c5b73c, DAT_143805881 * DAT_142c5b73c,
                (DAT_143805882 & 0xff) * DAT_142c5b73c, DAT_143805883 * DAT_142c5b73c);
            queue->QueueTintScenegraph(sprefr->Get3D(), color);
        }

        char pepic[8];
        memset(pepic, 0, sizeof(pepic));
        FormatTextBuffer(crefName, sizeof(crefName), "'%s' (%08x)%s%s%s%s", pSelected->GetFormEditorID(), pSelected->GetFormID(),
            pepic, pSelected->IsDeleted() ? DAT_142d86174 : DAT_142c4bb83,
            FUN_1403f4da0(pSelected) ? (pSelected->GetPermanentlyPersistent() ? "[EP]" : "[PP]") : DAT_142c4bb83,
            pSelected->HasGameFlag() ? DAT_142d86160 : DAT_142c4bb83);
    }
    else
    {
        crefName[0] = '\0';
    }

    MenuObj.SetMember("currentSelection", Scaleform::GFx::Value(crefName));
    DisplayRef(sprefr);
}








}   // namespace f4m_14125d2b0
