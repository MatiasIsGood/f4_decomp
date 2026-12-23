// src/f4staging/f4blk_142410000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14241b370
namespace f4m_14241b370 {
namespace Scaleform {
template <class T> struct Ptr {
    T *pObject;
    T *operator->() const { return pObject; }
};
template <class T> struct AutoPtr {
    T *pObject;
    bool Owner;
    T *operator->() const { return pObject; }
};
namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char *pData;
    ASStringManager *pManager;
    union {
        ASStringNode *pLower;
        ASStringNode *pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
    void ReleaseNode();
};
class ASString {
  public:
    ASStringNode *pNode;
    ASString(const ASString &other) : pNode(other.pNode) { ++pNode->RefCount; }
    explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
    ~ASString() {
        ASStringNode *node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};
class ASStringManager {
  public:
    ASStringNode *CreateStringNode(const char *text);
    ASString CreateString(const char *text) { return ASString(CreateStringNode(text)); }
};
class FunctionHandler;
class Value {
  public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_DisplayObject = 10,
        VT_ManagedBit = 64,
        VT_TypeMask = 0x8f
    };
    class ObjectInterface {
      public:
        void ObjectRelease(Value *value, void *object);
        bool SetMember(void *object, const char *name, const Value &value, bool isDisplayObject);
        bool Invoke(void *object, Value *result, const char *name, const Value *args,
                    unsigned __int64 count, bool isDisplayObject);
    };
    ObjectInterface *pObjectInterface;
    ValueType Type;
    union ValueUnion {
        long IValue;
        unsigned long UIValue;
        double NValue;
        bool BValue;
        const char *pString;
        const char **pStringManaged;
        const wchar_t *pStringW;
        void *pData;
    } mValue;
    unsigned __int64 DataAux;
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ValueType GetType() const { return static_cast<ValueType>(Type & VT_TypeMask); }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0; }
    bool IsNull() const { return GetType() == VT_Null; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char *name, Value *result, const Value *args, unsigned __int64 count) {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
};
class Movie {
  public:
    void CreateFunction(Value *result, FunctionHandler *handler, void *userData);
};
class DisplayObjectBase {
  public:
    unsigned char m_unmodeledDisplayState[104];
    unsigned short ClipDepth;
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
};
class DisplayObject : public DisplayObjectBase {};
class AvmDisplayObjContainerBase {
  public:
    void **VirtualMethods;
};
class AvmSpriteBase;
class AvmButtonBase;
class AvmTextFieldBase;
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
  public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase *ToAvmInteractiveObjBase();
    virtual AvmSpriteBase *ToAvmSpriteBase();
    virtual AvmButtonBase *ToAvmButttonBase();
    virtual AvmTextFieldBase *ToAvmTextFieldBase();
    virtual AvmDisplayObjContainerBase *ToAvmDispContainerBase();
};
class AvmInteractiveObjBase {
  public:
    void **VirtualMethods;
};
class ASIMEManager {
  public:
    class IMEFuncHandler;
    void **VirtualMethods;
    unsigned char m_unmodeledReferenceAndStrings[24];
    Movie *pMovie;
    Value pLangContext;
    DisplayObject *pLangContext2;
    DisplayObject *pStatusContext2;
    Value pStatusContext;
    Movie *pMovieContext;
    void *pTextField;
    Ptr<IMEFuncHandler> CustomFuncCandList;
    Ptr<IMEFuncHandler> CustomFuncLanguageBar;
    void *pimeManager;
};
namespace AS3 {
class Value;
class Multiname;
class Object;
class ASVM;
class MovieRoot;
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
class CheckResult {
  public:
    bool Result;
    CheckResult() : Result(false) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
};
template <int Stat> class RefCountCollector;
template <int Stat> class RefCountBaseGC {
  public:
    virtual void ForEachChild_GC(RefCountCollector<Stat> *,
                                 void (*)(RefCountCollector<Stat> *,
                                          const RefCountBaseGC<Stat> **)) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    void *pRCC;
    const RefCountBaseGC *pNext;
    const RefCountBaseGC *pPrev;
    unsigned long RefCount;

  private:
    void ReleaseInternal() const;

  public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --const_cast<RefCountBaseGC *>(this)->RefCount;
            ReleaseInternal();
        }
    }
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template <class T> class SPtr {
  public:
    T *pObject;
    SPtr(const SPtr &other);
    T *operator->() const { return pObject; }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T *>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
extern "C" void FUN_1420c6890(Value *);
class Value {
  public:
    unsigned long Flags;
    union Extra {
        void *pWeakProxy;
    } Bonus;
    union VU {
        double VNumber;
        struct VStruct {
            Object *VObj;
            const void *pTraits;
        } VS;
    } value;
    enum Kind { kLastValueWithoutRefCount = 9, kKindMask = 31 };
    Kind GetKind() const { return static_cast<Kind>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kLastValueWithoutRefCount; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    Value(const ASString &string);
    Value(const Value &other);

  private:
    void ReleaseWeakRef();

  public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
    Object *GetObject() const { return value.VS.VObj; }
};
namespace Abc {
enum MultinameKind { Multiname_Unknown = 0 };
}
class Multiname {
  public:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
    Multiname(Instances::fl::Namespace &ns, const Value &name);
};
class Object : public GASRefCountBase {
  public:
    virtual CheckResult SetProperty(const Multiname &name, const Value &value);
    virtual CheckResult GetProperty(const Multiname &name, Value &value);
    unsigned char m_unmodeledObjectState[24];
};
namespace Instances {
namespace fl_display {
class LoaderInfo;
class Loader : public Object {
  public:
    unsigned char m_unmodeledEventState[24];
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    void *pReleaseProxy;
    void *m_unmodeledContainerState;
    void *pContentLoaderInfo;
};
} // namespace fl_display
} // namespace Instances
class VM {
  public:
    unsigned char m_unmodeledVMState[424];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};
class ASVM : public VM {};
class StringManager {
  public:
    ASStringNode *Builtins[65];
    ASStringManager *pStringManager;
    const char **pStaticStrings;
    ASString CreateString(const char *text) const { return pStringManager->CreateString(text); }
};
class AvmDisplayObj : public AvmDisplayObjBase {
  public:
    unsigned char m_unmodeledAvmDisplayState[48];
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
  public:
    unsigned char MouseOverCnt;
    unsigned char Flags;
};
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase {
  public:
    void AddChild(DisplayObjectBase *child);
};
class MovieRoot {
  public:
    unsigned char m_unmodeledRootBases[72];
    AutoPtr<ASVM> pAVM;
    unsigned char m_unmodeledRootState[256];
    Ptr<GFx::DisplayObject> pStage;
    StringManager BuiltinsMgr;
    void ASValue2GFxValue(const Value &value, GFx::Value *result) const;
};
class IMEManager : public ASIMEManager {
  public:
    unsigned int UnsupportedIMEWindowsFlag;
    void *pLog;
    long CandidateListState;
    GFx::Value CandListVal;
    Ptr<ASIMEManager::IMEFuncHandler> pCustomFunc;
};
class NotifyLoadInitC {
  public:
    virtual ~NotifyLoadInitC();
    unsigned long RefCount;
    virtual void InitEventCallback();
};
class NotifyLoadInitCandidateList : public NotifyLoadInitC {
  public:
    MovieRoot *pMovieRoot;
    SPtr<Instances::fl_display::Loader> pLoader;
    Ptr<IMEManager> pASIMEManager;
    virtual void InitEventCallback();
};

inline Multiname MakePublicMultiname(MovieRoot *const &root, const char *text) {
    ASString string = root->BuiltinsMgr.CreateString(text);
    Value name(string);
    Multiname result(*root->pAVM->PublicNamespace.pObject, name);
    return result;
}

// src: PC_PDB_2019 0x14241b370
void NotifyLoadInitCandidateList::InitEventCallback() {
    GFx::Value result;
    GFx::Value args;
    Value val;
    Value val2;
    Multiname mn = MakePublicMultiname(pMovieRoot, "contentLoaderInfo");
    if (pLoader->GetProperty(mn, val) && pASIMEManager->CandListVal.IsNull()) {
        Multiname mn2 = MakePublicMultiname(pMovieRoot, "content");
        if (val.GetObject()->GetProperty(mn2, val2)) {
            pMovieRoot->ASValue2GFxValue(val2, &pASIMEManager->CandListVal);
            if (!pASIMEManager->CandListVal.IsNull()) {
                GFx::Value func;
                pASIMEManager->pMovie->CreateFunction(
                    &func,
                    reinterpret_cast<FunctionHandler *>(pASIMEManager->CustomFuncCandList.pObject),
                    0);
                pASIMEManager->CandListVal.SetMember("SendIMEMessage", func);
                pASIMEManager->CandidateListState = 2;
                GFx::DisplayObject *stage = pMovieRoot->pStage.pObject;
                GFx::DisplayObject *child = pLoader->pDispObj.pObject;
                AvmDisplayObjContainer *container;
                if (stage) {
                    AvmDisplayObj *avm = reinterpret_cast<AvmDisplayObj *>(
                        reinterpret_cast<unsigned char *>(stage) +
                        static_cast<unsigned __int64>(stage->AvmObjOffset) * 4);
                    container =
                        static_cast<AvmDisplayObjContainer *>(avm->ToAvmDispContainerBase());
                } else {
                    container = 0;
                }
                container->AddChild(child);
                typedef void (*OnOpenCallback)(IMEManager *);
                reinterpret_cast<OnOpenCallback *>(pASIMEManager->VirtualMethods)[17](
                    pASIMEManager.pObject);
                pASIMEManager->CandListVal.Invoke("Init", 0, 0, 0);
            }
        }
    }
}
static_assert(sizeof(AvmDisplayObjContainer) == 80, "AVM container layout");
static_assert(sizeof(NotifyLoadInitCandidateList) == 40, "callback layout");
static_assert(sizeof(Value) == 32, "runtime value layout");
static_assert(sizeof(GFx::Value) == 32, "player value layout");
static_assert(sizeof(Multiname) == 48, "multiname layout");
static_assert(sizeof(IMEManager) == 224, "IME layout");
static_assert(offsetof(MovieRoot, pStage) == 344, "stage layout");
static_assert(offsetof(Instances::fl_display::Loader, pDispObj) == 96, "display layout");
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14241b370

// @f4 0x14241ba60
namespace f4m_14241ba60 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie {
public:
    // Scaleform::GFx::Movie::GetVariable  // src: modding community (Buffout 4 PDB)
    bool FUN_142101df0(Value* value, const char* path);
};

namespace AS3 {
// The path of the movie variable ("_global.gfx_ime_candidate_list_state").  src: reasoned
extern const char DAT_142f1a1a0[];

// The text input method support of the movies.  src: modding community (Buffout 4 PDB)
class IMEManager {
public:
    // Scaleform::GFx::AS3::IMEManager::IsCandidateListLoaded  // src: modding community (Buffout 4 PDB)
    bool IsCandidateListLoaded();

    uint8_t pad000[0x20];  // src: reasoned (the movie is at +0x20)
    Movie* movie;
};

// Reads the movie's candidate list state (0 when the movie has none); false without a movie.
bool IMEManager::IsCandidateListLoaded()
{
    if (movie) {
        Value state;
        if (!movie->FUN_142101df0(&state, DAT_142f1a1a0)) {
            state.SetNumber(0.0);
        }
        return true;
    }
    return false;
}
}
}
}
}   // namespace f4m_14241ba60

// @f4 0x14241bb30
namespace f4m_14241bb30 {
namespace Scaleform {

class MemoryHeap {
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
    virtual void Free(void* ptr); // +0x60
};

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable int RefCount; // +0x08

    void AddRef() const { ++RefCount; }
    bool AddRef_NotZero() const {
        if (RefCount != 0) {
            ++RefCount;
            return true;
        }
        return false;
    }
    void Release() const;
};

} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52();
    virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56();
    virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72();
    virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual int GetType() const; // +0x288 (index 81)
};

class TextField : public InteractiveObject {
public:
    bool IsIMEEnabled() const;
};

struct WeakPtrProxy {
    int RefCount;
    InteractiveObject* pObject;

    void Release() {
        if (--RefCount == 0)
            DAT_146577eb0->Free(this);
    }
};

template <typename T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) : pObject(p) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

struct WeakPtr {
    WeakPtrProxy* pProxy;

    Ptr<InteractiveObject> GetPtr() {
        InteractiveObject* p = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                p = pProxy->pObject;
                if (p->RefCount == 0)
                    p = 0;
                else
                    ++p->RefCount;
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        Ptr<InteractiveObject> res(p);
        if (p)
            p->Release();
        return res;
    }
};

struct FocusGroup {
    WeakPtr FocusedElem; // +0x00
    unsigned char pad8[0x58]; // total 0x60
};

struct MovieImpl2 {
    unsigned char pad0[0x2978];
    FocusGroup FocusGroups[1]; // +0x2978
    unsigned char pad29D8[0x2f54 - 0x2978 - 0x60];
    unsigned char ActiveFocusGroup; // +0x2f54
};

class IMEManager {
public:
    unsigned char pad0[0x20];
    MovieImpl2* pMovie; // +0x20

    bool IsTextFieldFocused(InteractiveObject* ptf) const;
};

bool IMEManager::IsTextFieldFocused(InteractiveObject* ptf) const {
    if (pMovie) {
        Ptr<InteractiveObject> pfocused = pMovie->FocusGroups[pMovie->ActiveFocusGroup].FocusedElem.GetPtr();
        if (pfocused && pfocused.GetPtr()->GetType() == 4 && static_cast<TextField*>(pfocused.GetPtr())->IsIMEEnabled() && pfocused.GetPtr() == ptf)
            return true;
        return false;
    }
    return false;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14241bb30

// @f4 0x14241bc10
namespace f4m_14241bc10 {
namespace Scaleform {

typedef size_t UPInt;

// src: Scaleform (MemoryHeap, reduced to Free: vtable slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

// src: Scaleform (RefCountNTSImpl: non-thread-safe reference count)
class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { RefCount++; }
    void Release() const;

    mutable int RefCount;  // 08
};

// src: Scaleform (WeakPtrProxy)
class WeakPtrProxy
{
public:
    void operator delete(void* p) { DAT_146577eb0->Free(p); }

    RefCountNTSImpl* GetObject() const { return pObject; }
    void Release()
    {
        if (--RefCount == 0)
            delete this;
    }

    int              RefCount;  // 00
    RefCountNTSImpl* pObject;   // 08
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr(C* pobj)
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    Ptr(C& robj) { pObject = &robj; }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }

    operator C*() const { return pObject; }

    C* pObject;
};

// src: Scaleform (WeakPtr<C>)
template <class C>
class WeakPtr
{
public:
    operator Ptr<C>() const
    {
        C* p = 0;
        if (pProxy)
        {
            if (pProxy->GetObject())
            {
                p = static_cast<C*>(pProxy->GetObject());
                if (p->RefCount == 0)
                    p = 0;
                else
                    p->AddRef();
            }
            else
            {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return Ptr<C>(*p);
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl
{
};

// src: PC_PDB_2019 (Scaleform::GFx::MovieImpl::FocusGroupDescr, the field used here)
struct FocusGroupDescr
{
    WeakPtr<InteractiveObject> LastFocused;    // 00
    char                       Rest[0x58];
};

// src: PC_PDB_2019 (Scaleform::GFx::MovieImpl, the fields used here)
class MovieImpl
{
public:
    __forceinline Ptr<InteractiveObject> GetFocusedCharacter(unsigned controllerIdx) const
    {
        return FocusGroups[FocusGroupIndexes[controllerIdx]].LastFocused;
    }

    char            Header[0x2978];
    FocusGroupDescr FocusGroups[15];          // 2978
    char            Gap[0x3c];
    unsigned char   FocusGroupIndexes[16];    // 2f54
};

// src: PC_PDB_2019 (Scaleform::GFx::ASIMEManager, the field used here)
class ASIMEManager
{
public:
    virtual ~ASIMEManager();

    char       Base[0x18];
    MovieImpl* pMovie;      // 20
};

namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::IMEManager)
class IMEManager : public ASIMEManager
{
public:
    bool IsTextFieldFocused(InteractiveObject* ptextfield) const;
    virtual bool IsTextFieldFocused() const;
};

// src: PC_PDB_2019 0x14241bc10
bool IMEManager::IsTextFieldFocused() const
{
    if (pMovie)
    {
        Ptr<InteractiveObject> pfocusedCh = pMovie->GetFocusedCharacter(0);
        return IsTextFieldFocused(pfocusedCh);
    }
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14241bc10

// @f4 0x14241bf70
namespace f4m_14241bf70 {
struct _iobuf;

extern const void* DAT_142d274a0[];
extern const void* DAT_142f1a690[];

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc;

        String(const String& src);

        union
        {
            DataDesc* pData;
            uint64_t HeapTypeBits;
        };
    };

    // Reference-counted base: its own vtable, a count that starts at one, then the derived class vtable.
    class RefCountImplCore
    {
    public:
        explicit RefCountImplCore(const void* const* apVtable) : vtable(DAT_142d274a0), RefCount(1) { vtable = apVtable; }

        ~RefCountImplCore();

        const void* const* vtable;   // 0x00
        volatile int RefCount;       // 0x08
    };

    class File : public RefCountImplCore
    {
    public:
        explicit File(const void* const* apVtable) : RefCountImplCore(apVtable) {}
    };

    class FILEFile : public File
    {
    public:
        FILEFile(const String& fileName, int flags, int mode);

    private:
        void init();

        String FileName;   // 0x10
        bool Opened;       // 0x18
        _iobuf* fs;        // 0x20
        int OpenFlags;     // 0x28
        int ErrorCode;     // 0x2C
        int LastOp;        // 0x30
    };

    // Remembers the name and open flags, then opens the file.
    // src: PC_PDB_2019 0x14241bf70
    FILEFile::FILEFile(const String& fileName, int flags, int mode)
        : File(DAT_142f1a690), FileName(fileName)
    {
        OpenFlags = flags;
        init();
    }
}
}   // namespace f4m_14241bf70
