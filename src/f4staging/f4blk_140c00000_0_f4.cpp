// src/f4staging/f4blk_140c00000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x140c00ab0
namespace f4m_140c00ab0 {
class BSFixedString {
public:
    const char* QString() const;
private:
    const void* data;
};

namespace Scaleform {
template<class T> class Ptr { T* pObject; };
namespace GFx {
class Movie {
public:
    enum ScaleModeType : int;
};
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
}
}
class GFxValue : public Scaleform::GFx::Value {};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
private:
    long RefCount;
};
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
private:
    bool inputEventHandlingEnabled;
};
// Menu member names are inferred from their use.
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    GFxValue menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    unsigned menuFlags;
    unsigned uiUnknown5C; // meaning unknown
    unsigned uiUnknown60; // meaning unknown
    unsigned char uiUnknown64; // meaning unknown
    unsigned uiUnknown68; // meaning unknown
};

enum HUDColorTypes { kMenuColor = 2 };
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float brightness);
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Push(T item) {
        BSTArrayAllocatorFunctor<Allocator> alloc(this);
        unsigned index = AddUninitialized(alloc, this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BSScaleformManager;
extern BSScaleformManager* DAT_1458de410;
class BSScaleformManager {
public:
    static BSScaleformManager* GetSingleton() { return DAT_1458de410; }
    bool LoadMovie(IMenu&, Scaleform::Ptr<Scaleform::GFx::Movie>&, const char*, const char*,
                   Scaleform::GFx::Movie::ScaleModeType, float);
};
namespace InterfaceStrings { const BSFixedString& QWorkshop_CaravanMenu(); }
class HUDModeType;
namespace HUDMode { const HUDModeType& QWorkshopCaravanMode(); }
extern void FUN_140ae1ff0(const HUDModeType& mode); // SendHUDMessage::PopHudMode

class BSReadWriteLock {
    unsigned writerThread;
    unsigned lock;
};
template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public:
    void* data;
    unsigned capacity;
};

class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
    virtual ~GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget&, const char*, HUDColorTypes);
    BSTArray<BSGFxShaderFXTarget*> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    class ButtonHintBar* buttonHintBar;
    BSTArray<struct UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> shaderFXInfos;
    BSTArray<struct UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> backgroundFXInfos;
    BSReadWriteLock shaderFXLock;
    BSFixedString hudMode;
    bool hasHUDMode;
};

enum UI_MESSAGE_TYPE : int;
class UIMessage {
protected:
    UIMessage();
    virtual ~UIMessage();
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class BGSListForm;
class BGSLocation;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
private:
    T* pPtr;
};
class DynamicMemoryManagementPol;
template<class Char, int Max, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template<unsigned Bits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
private:
    unsigned uiHandle;
};
class TESObjectREFR;
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle { Handle handle; };

namespace nsWS_Caravan {
// Payload member names are inferred from ShowMenu.
class MessageData : public UIMessage {
public:
    MessageData() { Clear(); }
    virtual ~MessageData();
    void Clear();
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    const BGSKeyword* keyword;
    const BGSListForm* firstList;
    const BGSListForm* secondList;
    const BGSLocation* location;
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
    unsigned stackID;
    BSStringT<char, -1, DynamicMemoryManagementPol> text;
    bool uiUnknown60; // meaning unknown
    bool uiUnknown61; // meaning unknown
    bool uiUnknown62; // meaning unknown
    bool uiUnknown63; // meaning unknown
    bool uiUnknown64; // meaning unknown
};
}

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t, unsigned, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

class Workshop_CaravanMenu : public GameMenuBase {
public:
    Workshop_CaravanMenu(const UIMessage&);
    virtual ~Workshop_CaravanMenu();
    class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopCaravanMenu(const GFxValue&);
    };
private:
    nsWS_Caravan::MessageData CurrData;
};

// src: PC_PDB_2019 0x140c00ab0
Workshop_CaravanMenu::Workshop_CaravanMenu(const UIMessage&)
{
    menuFlags |= 0x8848409;
    const char* movieName = InterfaceStrings::QWorkshop_CaravanMenu().QString();
    BSScaleformManager::GetSingleton()->LoadMovie(*this, uiMovie, movieName,
                             "root1", static_cast<Scaleform::GFx::Movie::ScaleModeType>(2), 0.0f);
    FUN_140ae1ff0(HUDMode::QWorkshopCaravanMode());
    // Size of the complete FX object, including its four embedded shader targets.
    void* storage = MemoryManager::GetSingleton().Allocate(0x370, 0, false);
    BSGFxShaderFXTarget* replacement = new (storage) FXWorkshopCaravanMenu(menuObj);
    if (replacement != filterHolder) {
        delete filterHolder;
        filterHolder = replacement;
    }
    BSGFxShaderFXTarget* target = filterHolder;
    target->CreateAndSetFiltersToHUD(kMenuColor, 1.0f);
    shaderFXObjects.Push(target);
    SetUpButtonBar(*target, "ButtonHintBar_mc", kMenuColor);
}
}   // namespace f4m_140c00ab0

// @f4 0x140c00cb0
namespace f4m_140c00cb0 {
enum UI_MESSAGE_RESULTS
{
    UI_MESSAGE_RESULTS_0 = 0
};

namespace nsWS_Caravan
{
    class MessageData
    {
    public:
        uint8_t pad[0x18];
        void CopyData(MessageData* apOther);
    };
}

class UIMessage
{
public:
    virtual void v0();
    virtual void v1();
    virtual nsWS_Caravan::MessageData* GetData();
    uint64_t Menu;
    uint32_t eType;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* pval, void* pdata);
                bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj);
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);
            };

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            void* pData;
            uint64_t DataAux;

            Value(const char* ps)
                : pObjectInterface(0)
                , Type(6)
                , pData(const_cast<char*>(ps))
            {}

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

            ~Value()
            {
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, pData);
                    pObjectInterface = 0;
                }
                Type = 0;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0xa; }

            bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, uint64_t nargs = 0)
            {
                return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
            }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(pData, name, val, IsDisplayObject());
            }
        };
    }
}

class DynamicMemoryManagementPol {};

template <class CharT, int Size, class Policy>
class BSStringT
{
public:
    const CharT* pData;
    uint32_t uiLen;
    bool Set(const CharT* apStr, uint64_t auiLen = 0);
    const CharT* c_str() const { return pData ? pData : ""; }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint8_t pad8[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle
{
public:
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut);
};

int FormatTextBuffer(char* apBuf, uint64_t auiSize, const char* apFmt, ...);

extern "C" const char* DAT_143732038;
extern "C" const char* DAT_143732020;

class IMenu
{
public:
    virtual ~IMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad8[0x18];
    Scaleform::GFx::Value menuObj;
};

class Workshop_CaravanMenu : public IMenu
{
public:
    uint8_t pad40[0xa0];
    nsWS_Caravan::MessageData CurrData;
    BSPointerHandle<TESObjectREFR> refHandle;
    uint8_t padFC[0x34];
    BSStringT<char, -1, DynamicMemoryManagementPol> confirmStr;
    uint8_t pad140[2];
    bool bSkipHeader;

    // src: PC_PDB_2019 0x140c00cb0
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// src: PC_PDB_2019 0x140c00cb0
UI_MESSAGE_RESULTS Workshop_CaravanMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UI_MESSAGE_RESULTS_0;
    switch (arMessage.eType)
    {
    case 1:
    {
        CurrData.CopyData(arMessage.GetData());
        menuObj.Invoke("onShowMenu");

        if (strlen(confirmStr.c_str()) == 0)
            confirmStr.Set(DAT_143732038, 0);

        Scaleform::GFx::Value arg(confirmStr.c_str());
        menuObj.SetMember("confirmMessage", arg);

        NiPointer<TESObjectREFR> spscriptNPCRef;
        {
            TESObjectREFR* pRaw = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(refHandle, reinterpret_cast<NiPointer<TESObjectREFR>&>(pRaw));
            spscriptNPCRef.m_pObject = pRaw;
        }
        if (spscriptNPCRef.m_pObject)
        {
            char headerText[260] = { 0, 0 };
            if (!bSkipHeader)
            {
                const char* fmt = DAT_143732020;
                FormatTextBuffer(headerText, 260, fmt, spscriptNPCRef.m_pObject->GetDisplayFullName());
            }

            menuObj.SetMember("headerText", Scaleform::GFx::Value(headerText));
        }
        break;
    }
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }

    return result;
}
}   // namespace f4m_140c00cb0

// @f4 0x140c00f70
namespace f4m_140c00f70 {
// src: PC_PDB_2019 0x140c00f70

class BSFixedString;
class TESForm {
public:
  static TESForm* GetFormByNumericID(uint32_t auiID);
};
class BGSLocation : public TESForm {};
class BGSKeyword;
class TESObjectREFR;

namespace Scaleform {
namespace GFx {

class Value {
public:
  enum ValueType { VT_Int = 3, VTC_ManagedBit = 0x40 };

  class ObjectInterface {
  public:
    bool RemoveElements(void* apData, uint32_t auiIndex, int aiCount);
    void ObjectAddRef(Value* apValue, void* apData);
    void ObjectRelease(Value* apValue, void* apData);
  };

  union ValueUnion {
    uint32_t UIValue;
    int IValue;
    void* pData;
  };

  Value(const Value& aOther) : pObjectInterface(0), Type(aOther.Type), mValue(aOther.mValue), DataAux(aOther.DataAux) {
    if (aOther.IsManagedValue()) {
      pObjectInterface = aOther.pObjectInterface;
      pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
  }
  ~Value() {
    if (IsManagedValue())
      pObjectInterface->ObjectRelease(this, mValue.pData);
  }

  bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  uint32_t GetUInt() const { return mValue.UIValue; }
  void ClearElements() { pObjectInterface->RemoveElements(mValue.pData, 0, -1); }
  __forceinline void SetInt(int aiValue) {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue.pData);
      pObjectInterface = 0;
    }
    Type = VT_Int;
    mValue.IValue = aiValue;
  }

  ObjectInterface* pObjectInterface;  // 0x00
  uint32_t Type;                      // 0x08
  ValueUnion mValue;                  // 0x10
  uint64_t DataAux;                   // 0x18
};

namespace FunctionHandler {
struct Params {
  Value* pRetVal;
  void* pMovie;
  Value* pThis;
  Value* pArgsWithThisRef;
  Value* pArgs;
  unsigned int ArgCount;
  void* pUserData;
};
}
}
}

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();

  void DecRefCount() {
    if ((_InterlockedDecrement(&iRefCount) & 0x3ff) == 0)
      DeleteThis();
  }

  volatile long iRefCount;  // 0x08
};

template <class T>
class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<char*>(pObject) + 0x20)->DecRefCount();
  }

  T* pObject;
};

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
  uint32_t uiHandle;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

template <class M>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

namespace TESObjectREFR_Events {
void SendWNPCTransferEvent(
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arRef,
    const BGSLocation* apLocation, const BGSKeyword* apKeyword);
}

namespace BSScript {
class Variable {
public:
  ~Variable() { Cleanup(); }
  static const Variable& QNoneValue();

  uint64_t uiType;
  uint64_t uiValue;

private:
  void Cleanup();
};

class IVirtualMachine {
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
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void ReturnLatentValue(uint32_t auiStackID, const Variable& arValue);
};
}

void FUN_140c01dd0(BSScript::Variable& arResult, BGSLocation* apLocation, BSScript::IVirtualMachine* apVM);

__forceinline BSScript::Variable ToVariable(BGSLocation* apLocation, BSScript::IVirtualMachine* apVM) {
  BSScript::Variable result;
  FUN_140c01dd0(result, apLocation, apVM);
  return result;
}

enum UI_MESSAGE_TYPE { UIMSG_HIDE = 3 };

class UIMessageQueue {
public:
  void AddMessage(const BSFixedString& arName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QWorkshop_CaravanMenu();
}

extern UIMessageQueue* DAT_1458d0ac8;

class Workshop_CaravanMenu;
struct lambda_830a8caa0c7b4d97ea59150812389743 {
  lambda_830a8caa0c7b4d97ea59150812389743(Workshop_CaravanMenu* apMenu, int& arCount, Scaleform::GFx::Value& arList)
      : pMenu(apMenu), pCount(&arCount), pList(&arList) {}

  Workshop_CaravanMenu* pMenu;
  int* pCount;
  Scaleform::GFx::Value* pList;
};

template <class T>
class BSTSmartPointer {
public:
  T* operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
  T* get() const { return pPtr; }
  T* pPtr;
};

namespace nsWS_Caravan {
class MessageData {
public:
  char pad00[0x18];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x18
  char pad1c[4];
  BGSKeyword* pKeyword;                                                    // 0x20
  char pad28[0x18];
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;                         // 0x40
  uint32_t uiStackID;                                                      // 0x48
};

template <class F>
void ForEachValidWorkshop(MessageData& arData, F aFunctor);
}

class Workshop_CaravanMenu {
public:
  virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

  char pad08[0xe0 - 8];
  nsWS_Caravan::MessageData CurrData;  // 0xE0
};

void Workshop_CaravanMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params) {
  switch (static_cast<uint32_t>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
      if (params.ArgCount == 1) {
        Scaleform::GFx::Value list(params.pArgs[0]);
        list.ClearElements();
        int iCount = 0;
        nsWS_Caravan::ForEachValidWorkshop(CurrData, lambda_830a8caa0c7b4d97ea59150812389743(this, iCount, list));
        params.pRetVal->SetInt(iCount);
      }
      break;
    case 1:
      if (params.ArgCount == 1) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spActor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrData.hActor, spActor);
        BGSLocation* pLocation = static_cast<BGSLocation*>(TESForm::GetFormByNumericID(params.pArgs[0].GetUInt()));
        TESObjectREFR_Events::SendWNPCTransferEvent(spActor, pLocation, CurrData.pKeyword);
        BSScript::IVirtualMachine* pVM = CurrData.pVM.get();
        if (pVM) {
          pVM->ReturnLatentValue(CurrData.uiStackID, ToVariable(pLocation, pVM));
        }
        UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UIMSG_HIDE);
      }
      break;
    case 2: {
      if (CurrData.pVM)
        CurrData.pVM->ReturnLatentValue(CurrData.uiStackID, BSScript::Variable::QNoneValue());
      UIMessageQueue* pQueue = DAT_1458d0ac8;
        pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UIMSG_HIDE);
      break;
    }
  }
}
}   // namespace f4m_140c00f70
