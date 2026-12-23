// src/f4staging/f4blk_1404f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1404f6410
namespace f4m_1404f6410 {
class TESObject;
class TESObjectREFR;
class Script;
class HandleManager;

enum SCRIPT_PARAM_TYPE { SCRIPT_PARAM_TYPE_NONE = 0 };
enum ENUM_LOD_MULT { LOD_MULT_NONE = 0 };

struct SCRIPT_PARAMETER {
    const char* pParamName;         // 0x00
    SCRIPT_PARAM_TYPE eParamType;   // 0x08
    bool bOptional;                 // 0x0C
};

class ScriptLocals {
public:
    Script* m_pMasterScript;        // 0x00
    char m_cFlags;                  // 0x08
    void* m_pActionList;            // 0x10
    void* m_pLocalList;             // 0x18
    void* m_pScriptEffectData;      // 0x20
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

// The low 10 bits of the count are the references; the rest belong to the handle.
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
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

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

struct NiMatrix3 {
    float entry[3][4];              // 0x00
};

struct NiTransform {
    NiMatrix3 rotate;               // 0x00
    NiPoint3 translate;             // 0x30
    float scale;                    // 0x3C
};

struct NiBound {
    NiPoint3 center;                // 0x00
    float radius;                   // 0x0C
};

// A scene graph object (NiObject, NiObjectNET and NiAVObject folded into one; layout after the reference count is
// reasoned, the names from 0x110 on are guesses).
class NiAVObject : public NiRefObject {
public:
    // Unused placeholder slots: they only place the node cast at its real vtable offset.
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual NiAVObject* AsFadeNode();   // slot 6 (0x30); name and return type are guesses

    const char* pName;              // 0x10
    void* pControllers;             // 0x18
    void* ppExtra;                  // 0x20
    NiAVObject* pParent;            // 0x28
    NiTransform local;              // 0x30
    NiTransform world;              // 0x70
    NiTransform previousWorld;      // 0xB0
    NiBound worldBound;             // 0xF0
    void* pCollisionObject;         // 0x100
    bool GetFlag14() const { return (uiFlags >> 14) & 1; }

    unsigned long long uiFlags;     // 0x108
    float fFadeAmount;              // 0x110
    unsigned int uiUserData;        // 0x114
    unsigned int uiFadeFlags;       // 0x118
    unsigned char cLODMult;         // 0x11C (ENUM_LOD_MULT; 9 = not set yet)
};

class TESForm {
public:
    // Unused placeholder slots: they only place the called virtuals at their real vtable offsets.
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13();
    virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17();
    virtual void Unk18(); virtual void Unk19(); virtual void Unk1A(); virtual void Unk1B();
    virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E(); virtual void Unk1F();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27();
    virtual void Unk28(); virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B();
    virtual void Unk2C(); virtual void Unk2D(); virtual void Unk2E(); virtual void Unk2F();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33();
    virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39();
    virtual const char* GetFormEditorID() const;   // slot 0x3A (0x1D0)

    unsigned int GetFormID() const { return iFormID; }
    bool GetFormFlag11() const { return (iFormFlags >> 11) & 1; }

    void* pSourceFiles;             // 0x08
    unsigned int iFormFlags;        // 0x10
    unsigned int iFormID;           // 0x14
    unsigned short usInGameFormFlags;   // 0x18
    unsigned char cFormType;        // 0x1A
};

struct NiPoint3A {
    float x;                        // 0x00
    float y;                        // 0x04
    float z;                        // 0x08
    float w;                        // 0x0C
};

struct OBJ_REFR {
    NiPoint3A Angle;                // 0x00
    NiPoint3A Location;             // 0x10
    TESObject* pObjectReference;    // 0x20
};

// The interface bases of a reference; none of them is used here, they only place the fields below.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent_Event;
struct ActorValueChangedEvent;
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct BSTSinkArray {
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

template <class Event>
class BSTEventSource {
public:
    BSSpinLock lock;                    // 0x00
    BSTSinkArray sinks;                 // 0x08
    BSTSinkArray pendingRegisters;      // 0x20
    BSTSinkArray pendingUnregisters;    // 0x38
    bool bNotifying;                    // 0x50
};

class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent_Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueChangedEvent> {
public:
    BSPointerHandle<TESObjectREFR> GetEnableStateParent() const;
    NiPointer<TESObjectREFR> GetEnableStateParentRef() const;

    // Unused placeholder slots after TESForm's: they only place Get3D at its real vtable offset.
    virtual void Unk3B(); virtual void Unk3C(); virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43();
    virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47();
    virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F();
    virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53();
    virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57();
    virtual void Unk58(); virtual void Unk59(); virtual void Unk5A(); virtual void Unk5B();
    virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63();
    virtual void Unk64(); virtual void Unk65(); virtual void Unk66(); virtual void Unk67();
    virtual void Unk68(); virtual void Unk69(); virtual void Unk6A(); virtual void Unk6B();
    virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E(); virtual void Unk6F();
    virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77();
    virtual void Unk78(); virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B();
    virtual void Unk7C(); virtual void Unk7D(); virtual void Unk7E(); virtual void Unk7F();
    virtual void Unk80(); virtual void Unk81(); virtual void Unk82(); virtual void Unk83();
    virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B();
    virtual NiAVObject* Get3D() const;   // slot 0x8C (0x460)

    TESObjectCELL* pParentCell;     // 0xB8
    OBJ_REFR data;                  // 0xC0
};



// Set while a console command runs on this thread (name is a guess).
extern __declspec(thread) bool DAT_146a8c830;

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;

class ConsoleLog {
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }
    void PrintLine(const char* apFormat, ...);
};
extern const char DAT_142c9a980[];   // "Enable is being called on reference '%s' (%08X) even though it has enable state parent '%s' (%08X). ..."

class TES {
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T>& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static void RemoveDelayedScriptActionReference(TESObjectREFR* apRef);
    static void AddPendingEnabledReference(TESObjectREFR* apRef);
    static bool EnableFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404f6410
bool Script::EnableFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                            TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                            ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int iFade = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &iFade))
        return false;

    if (iFade == 0)
        apRefObject->iFormFlags |= 0x8000000;

    if (apRefObject) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spparentRef(
            apRefObject->GetEnableStateParent());
        if (spparentRef) {
            if (DAT_146a8c830)
                ConsoleLog::GetSingleton()->PrintLine(DAT_142c9a980, apRefObject->GetFormEditorID(),
                                                      apRefObject->GetFormID(), spparentRef->GetFormEditorID(),
                                                      spparentRef->GetFormID());
            return true;
        }

        RemoveDelayedScriptActionReference(apRefObject);
        if (apRefObject->GetFormFlag11())
            AddPendingEnabledReference(apRefObject);

        NiAVObject* p3D = apRefObject->Get3D();
        if (p3D && p3D->GetFlag14()) {
            NiAVObject* pFadeNode = p3D->AsFadeNode();
            if (pFadeNode && pFadeNode->cLODMult == 9)
                pFadeNode->cLODMult = (unsigned char)TES::GetLODMult(apRefObject->data.pObjectReference);
        }
    }

    apScriptLocals->m_cFlags &= ~1;
    return true;
}
}   // namespace f4m_1404f6410

// @f4 0x1404f65f0
#pragma push_macro("VF1")
#pragma push_macro("VF10")
namespace f4m_1404f65f0 {
class ScriptLocals {
public:
    char pad00[8];
    unsigned char ucFlags;
};
struct SCRIPT_PARAMETER;
class TESObjectREFR;

class ConsoleLog;
extern ConsoleLog *DAT_1458e0ae0;
class ConsoleLog {
public:
    static ConsoleLog *GetSingleton() { return DAT_1458e0ae0; }
    void PrintLine(const char *apFormat, ...) throw();
};
extern __declspec(thread) bool DAT_146a8c830;

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)

class BSFadeNode {
public:
    char pad00[0x11c];
    unsigned char cFadeState;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void IsNodeConst();
    virtual void IsNode();
    virtual void IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    char pad08[0x100];
    unsigned __int64 flags;
    bool GetAppCulled() const { return (flags >> 14) & 1; }
};

class TESForm {
public:
    virtual ~TESForm();
    VF10(0) VF10(1) VF10(2) VF10(3) VF10(4)
    VF1(50) VF1(51) VF1(52) VF1(53) VF1(54) VF1(55) VF1(56)
    virtual const char *GetFormEditorID() const;
    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
    unsigned int GetFormID() const { return formID; }
    bool IsDeleted() const { return (formFlags >> 11) & 1; }
    bool IsIgnored() const { return (formFlags >> 14) & 1; }

};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCount;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vr59();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    virtual void vr94();
    virtual void vr95();
    virtual void vr96();
    virtual void vr97();
    virtual void vr98();
    virtual void vr99();
    virtual void vr100();
    virtual void vr101();
    virtual void vr102();
    virtual void vr103();
    virtual void vr104();
    virtual void vr105();
    virtual void vr106();
    virtual void vr107();
    virtual void vr108();
    virtual void vr109();
    virtual void vr110();
    virtual void vr111();
    virtual void vr112();
    virtual void vr113();
    virtual void vr114();
    virtual void vr115();
    virtual void vr116();
    virtual void vr117();
    virtual void vr118();
    virtual void vr119();
    virtual void vr120();
    virtual void vr121();
    virtual void vr122();
    virtual void vr123();
    virtual void vr124();
    virtual void vr125();
    virtual void vr126();
    virtual void vr127();
    virtual void vr128();
    virtual void vr129();
    virtual void vr130();
    virtual void vr131();
    virtual void vr132();
    virtual void vr133();
    virtual void vr134();
    virtual void vr135();
    virtual void vr136();
    virtual void vr137();
    virtual void vr138();
    virtual void vr139();
    virtual NiAVObject *Get3D() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetEnableStateParent() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class HandleManager;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                                TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
    static void AddPendingDisabledReference(TESObjectREFR *apRef, bool abFade) throw();
    static bool DisableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
    }
};

// src: PC_PDB_2019 0x1404f65f0
bool Script::DisableFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                             TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                             ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
    int iFade = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, &iFade))
        return false;
    if (apRefObject && !apRefObject->IsDeleted() && !apRefObject->IsIgnored()) {
        BSPointerHandleSmartPointer<TESObjectREFR> spparentRef(apRefObject->GetEnableStateParent());
        if (spparentRef) {
            if (DAT_146a8c830)
                ConsoleLog::GetSingleton()->PrintLine("Disable is being called on reference '%s' (%08X) even though it has enable "
                                         "state parent '%s' (%08X).  This is not valid behavior and will be ignored.",
                                         apRefObject->GetFormEditorID(), apRefObject->GetFormID(),
                                         spparentRef.m_pObject->GetFormEditorID(), spparentRef.m_pObject->GetFormID());
            return true;
        }
        if (iFade > 0) {
            NiAVObject *p3D = apRefObject->Get3D();
            if (p3D && p3D->GetAppCulled()) {
                BSFadeNode *pFadeNode = p3D->IsFadeNode();
                if (pFadeNode)
                    pFadeNode->cFadeState = 9;
            }
        }
        AddPendingDisabledReference(apRefObject, iFade != 0);
    }
    apScriptLocals->ucFlags |= 1;
    return true;
}
}   // namespace f4m_1404f65f0
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")
