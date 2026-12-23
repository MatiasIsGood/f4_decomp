// src/f4staging/f4blk_142730000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <intrin.h>

// @f4 0x14273d1e0
namespace f4m_14273d1e0 {
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
extern void FUN_141b41d40(BSFixedString *, const char *) throw();
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();
extern const char DAT_142d8e0e0[], DAT_142c4bb83[];
extern const char DAT_14307f878[], DAT_14307f890[];
struct LinePrefix {
  char buffer[64];
  char *pString;
  unsigned short sLen, sMaxLen;
  LinePrefix() : pString(0), sLen(0), sMaxLen(0) {}
  int FUN_140a18c60(const char *, ...);
  const char *c_str() const { return pString ? pString : DAT_142c4bb83; }
};
namespace BSScript {
class ICachedErrorMessage;
class ErrorLogger;
extern void FUN_14270a120(ICachedErrorMessage *) throw();
extern void FUN_14270a140(ICachedErrorMessage *) throw();
extern void FUN_14270a8f0(ErrorLogger *, const ICachedErrorMessage &,
                          int) throw();
class ICachedErrorMessage {
public:
  const void *methods;
  explicit ICachedErrorMessage(const void *table) {
    FUN_14270a120(this);
    methods = table;
  }
  ~ICachedErrorMessage() { FUN_14270a140(this); }
};
struct LogMessage : ICachedErrorMessage {
  const char *const &prefix;
  BSFixedString cache;
  LogMessage(const void *table, const char *const &caption)
      : ICachedErrorMessage(table), prefix(caption) {
    FUN_141b41ca0(&cache);
  }
  ~LogMessage() { FUN_141b41e60(&cache); }
};
namespace Internal { struct ObjectVisitor; }
class Object {
  friend struct Internal::ObjectVisitor;
  void DumpVarsPointingAtObjToLog(const char *, unsigned __int64,
                                  ErrorLogger &) const throw();
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  unsigned vmRefCount;
};
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
class IVMDebugInterface {
public:
  virtual ~IVMDebugInterface();
  virtual void DumpRunningStacksToLog();
  virtual void DumpStackFrameToLog(unsigned, unsigned, bool);
  virtual void GetStackFrame(unsigned, unsigned, bool, BSFixedString &);
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const;
  virtual void DumpEventRelayInformationToLog(const char *, unsigned __int64,
                                              const BSFixedString &) const;
};
namespace Internal {
class VirtualMachine;
struct ObjectVisitor {
  unsigned __int64 object;
  const VirtualMachine *vm;
  LinePrefix &prefix;
  void operator()(Object *) const;
};
struct ScriptTable {
  void *allocator;
  char kernel[40];
};
extern void FUN_1427517f0(const void *, const ObjectVisitor &) throw();
extern void FUN_142751730(const void *, const ObjectVisitor &) throw();
struct DetachedArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    Object *const *cursor;
    Iterator(Object *const *p) : cursor(p) {}
    Object *operator*() const { return *cursor; }
    void operator++() { ++cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
  };
  Iterator begin() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data));
  }
  Iterator end() const {
    return Iterator(!size ? 0 : static_cast<Object *const *>(data) + size);
  }
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface,
                       public IVMDebugInterface {
  friend struct ObjectVisitor;
  char vmInterfaces[0x80 - 0x28];
  ErrorLogger &rkErrorLogger;
  char executionState[0xbd58 - 0x88];
  mutable BSSpinLock kRunningStacksLock;
  ScriptTable kAllRunningStacks;
  char suspendedState[0xbdf8 - 0xbd90];
  mutable BSSpinLock kAttachedScriptsLock;
  ScriptTable kAttachedScripts;
  unsigned uiNextObjectToClean;
  unsigned __int64 NextAttachedObjToClean;
  DetachedArray kDetachedScripts;

public:
  virtual void DumpPersistenceInformationToLog(const char *,
                                               unsigned __int64) const throw();
};
inline void ObjectVisitor::operator()(Object *obj) const {
  if (obj)
    obj->DumpVarsPointingAtObjToLog(prefix.c_str(), object, vm->rkErrorLogger);
}
// src: SYMBOL
// BSScript::Internal::VirtualMachine::DumpPersistenceInformationToLog
void VirtualMachine::DumpPersistenceInformationToLog(
    const char *apLinePrefix, unsigned __int64 aObject) const throw() {
  LinePrefix prefix;
  prefix.FUN_140a18c60(DAT_142d8e0e0, apLinePrefix);
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    FUN_14270a8f0(&logger, LogMessage(DAT_14307f878, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
    ObjectVisitor visitor = {aObject, this, prefix};
    FUN_1427517f0(kAttachedScripts.kernel, visitor);
    for (Object *object : kDetachedScripts) {
      ObjectVisitor direct = {aObject, this, prefix};
      direct(object);
    }
  }
  {
    const char *caption = apLinePrefix;
    ErrorLogger &logger = rkErrorLogger;
    FUN_14270a8f0(&logger, LogMessage(DAT_14307f890, caption), 0);
  }
  {
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    ObjectVisitor visitor = {aObject, this, prefix};
    FUN_142751730(kAllRunningStacks.kernel, visitor);
  }
  if (!(DAT_1458d4178 & 1)) {
    DAT_1458d4178 |= 1;
    FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
    atexit(DAT_142b57d10);
  }
  DumpEventRelayInformationToLog(apLinePrefix, aObject, DAT_1458d4170);
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14273d1e0

// @f4 0x14273d430
namespace f4m_14273d430 {
struct Target_14273d430 {
    uint8_t unk00;               
};

struct Handler_14273d430;

struct String_14273d430 {
    void* ptr;                   
};

struct ErrorMessage_14273d430 {
    void* vtbl;                  
    void* captured;              
    String_14273d430 text;       
};

struct ErrorData_14273d430 {
    uint8_t unk00[0x40];         
    uint64_t unk40;              
    uint32_t unk48;              
};

struct Self_14273d430 {
    uint8_t unk00[0x60];         
    Handler_14273d430* handler;  
    uint8_t unk68[0xbf28];       
    BSSpinLock lock;             
    uint64_t unk98;              
    Target_14273d430 target;     
};

struct Prefix_14273d430 {
    uint8_t unk00[0x20];         
};

struct Outer_14273d430 : Prefix_14273d430, Self_14273d430 {
};

struct CallArgs_14273d430 {
    void* arg3;                  
    void* arg4;                  
    Outer_14273d430* outer;      
    ErrorData_14273d430* data;   
};

extern uint8_t DAT_142d8e0e0[];
extern uint8_t DAT_14307f8a8[];

void FUN_140a18c60(ErrorData_14273d430* data, void* source, void* arg);
struct Object_14273fbe0;
struct Message_14273fbe0;
extern "C" void FUN_14270a120(void* destination, void* text, uint32_t code);
extern "C" void FUN_141b41ca0(Object_14273fbe0* result);
extern "C" void FUN_14270a8f0(void* handler, Message_14273fbe0* message, uint32_t code);
extern "C" void FUN_141b41e60(Object_14273fbe0* str);
extern "C" void FUN_14270a140(Message_14273fbe0* message);
void FUN_1427519f0(Target_14273d430* target, CallArgs_14273d430* args);

void FUN_14273d430(Self_14273d430* self, void* arg2, void* arg3, void* arg4)
{
    ErrorData_14273d430 buffer;
    buffer.unk40 = 0;
    buffer.unk48 = 0;
    FUN_140a18c60(&buffer, DAT_142d8e0e0, arg2);

    void* captured = arg2;
    Handler_14273d430* handler = self->handler;

    ErrorMessage_14273d430 msg;
    reinterpret_cast<void (*)(ErrorMessage_14273d430*)>(&FUN_14270a120)(&msg);
    msg.vtbl = DAT_14307f8a8;
    String_14273d430* text = &msg.text;
    msg.captured = &captured;
    FUN_141b41ca0(reinterpret_cast<Object_14273fbe0*>(text));
    reinterpret_cast<void (*)(Handler_14273d430*, ErrorMessage_14273d430*, bool)>(&FUN_14270a8f0)(handler, &msg, false);
    FUN_141b41e60(reinterpret_cast<Object_14273fbe0*>(&msg.text));
    FUN_14270a140(reinterpret_cast<Message_14273fbe0*>(&msg));

    BSSpinLock* lock = &self->lock;
    lock->Lock();

    CallArgs_14273d430 args;
    args.outer = static_cast<Outer_14273d430*>(self);
    args.arg3 = arg3;
    args.arg4 = arg4;
    args.data = &buffer;
    FUN_1427519f0(&self->target, &args);

    if (lock)
        lock->Unlock();
}
}   // namespace f4m_14273d430

// @f4 0x14273d550
namespace f4m_14273d550 {
// src: PC_PDB_2019 constructor and destructor symbols
class BSFixedString
{
public:
    BSFixedString(const char* text) throw();  // Q14: Reflects the absence of exception cleanup.
    ~BSFixedString() throw();  // Q14: Reflects the absence of exception cleanup.

private:
    const char* data;
};

// src: PC_PDB_2019 type name and intrusive reference operations
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 layout
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(0)
    {
        T* ptr = rhs.pPtr;
        if (ptr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
        }
    }

    ~BSTSmartPointer()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* ptr = rhs.pPtr;
        T* oldPtr = pPtr;
        if (ptr != oldPtr) {
            RefCount::Acquire(ptr);
            pPtr = ptr;
            RefCount::Release(oldPtr);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace BSScript
{
// src: RTTI and the virtual raw type query
class IComplexType;

// src: PC_PDB_2019 type name and raw type query
class TypeInfo
{
public:
    enum RawType : unsigned int
    {
        kNone = 0,
        kArrayStart = 10,
        kObjectArray = 11,
        kStructArray = 17,
        kArrayEnd = 18,
    };

    RawType GetRawType() const;

private:
    bool IsArray() const
    {
        const unsigned int arrayIndex = words.rawType - kObjectArray;
        return arrayIndex <= kStructArray - kObjectArray || (type & 1) != 0;
    }

    IComplexType* QComplexTypePtr() const
    {
        if (IsArray())
            return reinterpret_cast<IComplexType*>(type & ~uintptr_t(1));
        return reinterpret_cast<IComplexType*>(type);
    }

public:
    // Q14: The two-word view preserves the value copy before decoding.
    struct TypeWords
    {
        RawType rawType;
        unsigned int highBits;
    };

    union
    {
        uintptr_t type;
        TypeWords words;
    };
};

class IComplexType
{
public:
    virtual ~IComplexType() throw();  // Q14: Reflects the absence of exception cleanup.
    virtual TypeInfo::RawType GetRawType() const throw();  // Q14: Reflects the absence of exception cleanup.

    long refCount;  // src: intrusive reference operations
};

inline TypeInfo::RawType TypeInfo::GetRawType() const
{
    if (words.rawType < kArrayEnd)
        return words.rawType;

    IComplexType* complexType = QComplexTypePtr();
    const uint8_t offset = IsArray() ? kArrayStart : kNone;
    return static_cast<RawType>(offset + complexType->GetRawType());
}

// src: RTTI and intrusive reference operations
class IFunction
{
public:
    virtual ~IFunction() throw();  // Q14: Reflects the absence of exception cleanup.
    long refCount;
};

// src: PC_PDB_2019 layout and assignment operator
class PropertyTypeInfo
{
public:
    PropertyTypeInfo& operator=(const PropertyTypeInfo& rhs) throw();  // Q14: Reflects the absence of exception cleanup.

    TypeInfo GetType() const { return kType; }

private:
    enum Permissions { kNoPermissions = 0 };

    BSFixedString sParentObjName;
    BSFixedString sPropertyName;
    TypeInfo kType;
    Permissions ePermissions;
    BSTSmartPointer<IFunction> kGetFunction;
    BSTSmartPointer<IFunction> kSetFunction;
    unsigned int uiAutoVarIndex;
    unsigned int uiUserFlags;
    BSFixedString sDocString;
};

// src: RTTI and PC_PDB_2019 property query symbol
class ObjectTypeInfo : public IComplexType
{
public:
    virtual ~ObjectTypeInfo() throw();
    virtual TypeInfo::RawType GetRawType() const throw();

    PropertyTypeInfo GetProperty(const BSFixedString& name, bool) const throw();  // Q14: Reflects the absence of exception cleanup.
    void GetParent(BSTSmartPointer<ObjectTypeInfo>& outParent) const { outParent = parent; }

private:
    BSFixedString name;
    BSTSmartPointer<ObjectTypeInfo> parent;
};

namespace Internal
{
class VirtualMachine
{
public:
    bool GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
        BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw();  // Q14: Reflects the absence of exception cleanup.
};

// src: PC_PDB_2019 0x14273d550
bool VirtualMachine::GetProperty(const BSTSmartPointer<ObjectTypeInfo>& apObjType, const char* asPropName,
    BSTSmartPointer<ObjectTypeInfo>& apFoundObjType, PropertyTypeInfo& akProperty) const throw()
{
    bool found = false;
    ObjectTypeInfo* objType = apObjType.get();
    if (objType) {
        akProperty = objType->GetProperty(BSFixedString(asPropName), true);
        if (akProperty.GetType().GetRawType() == TypeInfo::kNone) {
            BSTSmartPointer<ObjectTypeInfo> pparent;
            apObjType->GetParent(pparent);
            found = GetProperty(pparent, asPropName, apFoundObjType, akProperty);
        } else {
            apFoundObjType = apObjType;
            found = true;
        }
    }
    return found;
}
}
}
}   // namespace f4m_14273d550

// @f4 0x14273d860
namespace f4m_14273d860 {
struct ResolveNode_14273d860
{
    virtual void unk00(int flags) = 0;         
    long refCount;                               
    uint64_t unk10;                              
    ResolveNode_14273d860* unk18;                
};

static inline void AddRef_14273d860(ResolveNode_14273d860* node)
{
    if (node)
        _InterlockedIncrement(&node->refCount);
}

static inline void ReleaseRef_14273d860(ResolveNode_14273d860* node)
{
    if (node && _InterlockedDecrement(&node->refCount) == 0)
        node->unk00(1);
}

extern ResolveNode_14273d860* DAT_14671e9f8;

void FUN_1426f4010(ResolveNode_14273d860* node, ResolveNode_14273d860** context,
                   void* userData, void** result, bool flag);

bool FUN_14273d860(void* owner, ResolveNode_14273d860** source, void* userData,
                   ResolveNode_14273d860** context, ResolveNode_14273d860** output, void** result)
{
    ResolveNode_14273d860* node = *source;
    AddRef_14273d860(node);

    bool found = false;
    while (node != 0 && !found)
    {
        FUN_1426f4010(node, context, userData, result, true);
        if (*result != 0)
        {
            ResolveNode_14273d860* previous = *output;
            if (node != previous)
            {
                AddRef_14273d860(node);
                *output = node;
                ReleaseRef_14273d860(previous);
            }
            found = true;
        }
        else
        {
            ResolveNode_14273d860* next = node->unk18;
            if (next != node)
            {
                ResolveNode_14273d860* previous = node;
                node = next;
                AddRef_14273d860(next);
                ReleaseRef_14273d860(previous);
            }
        }
    }

    if (!found && DAT_14671e9f8 != *context)
        found = FUN_14273d860(owner, source, userData, &DAT_14671e9f8, output, result);

    ReleaseRef_14273d860(node);
    return found;
}
}   // namespace f4m_14273d860

// @f4 0x14273d9b0
namespace f4m_14273d9b0 {
// src: PC_PDB_2019 0x14273d9b0

class BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* next = other.pPtr;
        T* old = pPtr;
        if (next != old)
        {
            pPtr = next;
            if (next != nullptr)
                _InterlockedIncrement(&next->refCount);
            if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* pPtr;
};

class BSFixedString
{
public:
    void* pData;
};

namespace BSScript {

class Object;
class ObjectTypeInfo;
class ErrorLogger;
class IMemoryPagePolicy;
class IObjectHandlePolicy;

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsType(unsigned int a_type, unsigned __int64 a_handle) const throw();
    virtual bool GetHandleType(unsigned __int64 a_handle, unsigned int& a_type) const throw();
    virtual bool IsHandleLoaded(unsigned __int64 a_handle) const throw();
    virtual bool IsHandleObjectAvailable(unsigned __int64 a_handle) const throw();
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 a_handle) const throw();
    virtual unsigned __int64 EmptyHandle() const throw();
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo() throw();

    long refCount;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
};

class Object
{
public:
    unsigned int bConstructed : 1;
    unsigned int bInitialized : 1;
    unsigned int bValid : 1;
    unsigned int uiRemainingPropsToInit : 29;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
    BSFixedString sCurrentState;
    void* pLockStructure;
    unsigned __int64 hHandle;
    unsigned int uiRefCountAndHandleLock;
};

} // namespace BSScript

extern "C" {
    unsigned __int64 FUN_1426ec110(BSScript::Object* object) throw();              // BSScript::Object::GetHandle
    unsigned int FUN_1426ed210(BSScript::Object* object) throw();                  // BSScript::Object::DecRef
    void FUN_1426ebfa0(BSScript::Object* object) throw();                          // BSScript::Object::~Object
    const char* FUN_141b41fe0(BSFixedString* string) throw();                      // BSFixedString::QString
    void FUN_141b0f450(void* cbuffer, unsigned* uiinitFence) throw();              // MemoryManager::UpdateInitState
    void FUN_141b0f2e0(void* cbuffer, void* block, bool aligned) throw();          // MemoryManager::Deallocate
}

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    BSScript::Object* pPtr;
};

namespace BSScript {
namespace Internal {

class VirtualMachine
{
public:
    virtual ~VirtualMachine() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual void V06() throw();
    virtual void V07() throw();
    virtual void V08() throw();
    virtual void V09() throw();
    virtual void V10() throw();
    virtual void V11() throw();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, unsigned int& typeID) const throw();
    virtual void V12() throw();
    virtual void V13() throw();
    virtual void V14() throw();
    virtual void V15() throw();
    virtual void V16() throw();
    virtual void V17() throw();
    virtual void V18() throw();
    virtual void V19() throw();
    virtual void V20() throw();
    virtual void V21() throw();
    virtual void V22() throw();
    virtual void V23() throw();
    virtual void V24() throw();
    virtual void V25() throw();
    virtual void V26() throw();
    virtual void V27() throw();
    virtual void V28() throw();
    virtual void V29() throw();
    virtual bool FindBoundObject(unsigned __int64 objectHandle, const char* objectTypeName,
        bool allowConst, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& attachedObj,
        bool exactMatch) const throw();

    bool CanCastObject(const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
        const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const;

private:
    char pad00[0x78];
    BSScript::ErrorLogger& rkErrorLogger;
    BSScript::IMemoryPagePolicy& rkMemoryPagePolicy;
    BSScript::IObjectHandlePolicy& rkHandlePolicy;
};

} // namespace Internal
} // namespace BSScript

bool BSScript::Internal::VirtualMachine::CanCastObject(
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& akObjType,
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akSourceObj) const
{
    bool bCanCast = false;
    BSScript::ObjectTypeInfo* v6 = nullptr;

    if (akSourceObj.pPtr->pType.pPtr != nullptr)
    {
        v6 = akSourceObj.pPtr->pType.pPtr;
        _InterlockedIncrement(&v6->refCount);
        do
        {
            if (bCanCast)
                break;

            BSScript::ObjectTypeInfo* v9 = v6->pParentTypeInfo.pPtr;
            bCanCast = v6 == akObjType.pPtr;
            if (v9 != v6)
            {
                BSScript::ObjectTypeInfo* v10 = v6;
                v6 = v6->pParentTypeInfo.pPtr;
                if (v9 != nullptr)
                    _InterlockedIncrement(&v9->refCount);
                if (v10 != nullptr && _InterlockedDecrement(&v10->refCount) == 0)
                    delete v10;
            }
        } while (v6 != nullptr);
    }

    unsigned __int64 handle = FUN_1426ec110(akSourceObj.pPtr);
    if (!bCanCast && handle != this->rkHandlePolicy.EmptyHandle())
    {
        BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> kalreadyCreatedObj;
        const char* objectTypeName = FUN_141b41fe0(&akObjType.pPtr->sName);

        if (this->FindBoundObject(handle, objectTypeName, true, kalreadyCreatedObj, false)
            && kalreadyCreatedObj.pPtr != nullptr)
        {
            bCanCast = true;
        }
        else
        {
            bCanCast = false;
            unsigned int uitypeID = 0;
            if (this->GetTypeIDForScriptObject(akObjType.pPtr->sName, uitypeID))
                bCanCast = this->rkHandlePolicy.HandleIsType(uitypeID, handle);
        }

        BSScript::Object* alreadyCreated = kalreadyCreatedObj.pPtr;
        if (alreadyCreated != nullptr && FUN_1426ed210(alreadyCreated) == 0)
        {
            FUN_1426ebfa0(alreadyCreated);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, alreadyCreated, false);
        }
    }

    if (v6 != nullptr && _InterlockedDecrement(&v6->refCount) == 0)
        delete v6;

    return bCanCast;
}
}   // namespace f4m_14273d9b0
