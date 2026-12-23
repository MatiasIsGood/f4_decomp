// src/f4staging/f4blk_142220000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1422291b0
namespace f4m_1422291b0 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_1422291b0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_1422291b0 {
    uint8_t pad00[0x10];
    StringManager_1422291b0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_1422291b0 {
    uint8_t pad00[0x80];
    VM_1422291b0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_1422291b0* pTraits;
    uint8_t pad30[0x30];

    VM_1422291b0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AccelerometerEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AccelerometerEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422291b0
void AccelerometerEvent::toString(ASString& result) {
    Value res;
    VM_1422291b0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AccelerometerEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("timestamp")),
        Value(vm.GetStringManager().CreateConstString("accelerationX")),
        Value(vm.GetStringManager().CreateConstString("accelerationY")),
        Value(vm.GetStringManager().CreateConstString("accelerationZ"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422291b0

// @f4 0x1422294c0
namespace f4m_1422294c0 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_1422294c0 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_1422294c0 {
    uint8_t pad00[0x10];
    StringManager_1422294c0* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_1422294c0 {
    uint8_t pad00[0x80];
    VM_1422294c0* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_1422294c0* pTraits;
    uint8_t pad30[0x30];

    VM_1422294c0& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class AppLifecycleEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats AppLifecycleEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x1422294c0
void AppLifecycleEvent::toString(ASString& result) {
    Value res;
    VM_1422294c0& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("AppLifecycleEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("status"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422294c0

// @f4 0x142229710
namespace f4m_142229710 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_142229710 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_142229710 {
    uint8_t pad00[0x10];
    StringManager_142229710* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_142229710 {
    uint8_t pad00[0x80];
    VM_142229710* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_142229710* pTraits;
    uint8_t pad30[0x30];

    VM_142229710& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class ErrorEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats ErrorEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229710
void ErrorEvent::toString(ASString& result) {
    Value res;
    VM_142229710& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("ErrorEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("text")),
        Value(vm.GetStringManager().CreateConstString("errorID"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229710

// @f4 0x1422299d0
namespace f4m_1422299d0 {
namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    class Event : public fl::Object
                    {
                    public:
                        void formatToString(Value& result, unsigned argc, const Value* const argv);
                        void toString(ASString& result);
                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual AS3::Object* GetEventClass() const;

                    public:
                        virtual SPtr<Event> Clone() const;


                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                        bool Bubbles : 1;
                        bool Cancelable : 1;
                        bool DefaultPrevented : 1;
                        bool PropagationStopped : 1;
                        bool ImmPropagationStopped : 1;
                        bool WasDispatched : 1;
                    };

                    // src: PC_PDB_2019 0x1422299d0
                    void Event::toString(ASString& result)
                    {
                        Value res;
                        VM& vm = GetVM();
                        Value params[] = {
                            Value(vm.GetStringManager().CreateConstString(GetEventClassName())),
                            Value(vm.GetStringManager().CreateConstString("type")),
                            Value(vm.GetStringManager().CreateConstString("bubbles")),
                            Value(vm.GetStringManager().CreateConstString("cancelable")),
                            Value(vm.GetStringManager().CreateConstString("eventPhase"))
                        };
                        formatToString(res, 5, params);
                        res.Convert2String(result);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422299d0

// @f4 0x142229c20
namespace f4m_142229c20 {
extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    explicit ASString(ASStringNode* pnode) {
        pNode = pnode;
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    template <size_t N>
    ASString CreateConstString(const char (&pstr)[N]) {
        return ASString(CreateConstStringNode(pstr, N - 1, 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kThunkFunction = 9
    };

    union {
        uint32_t Flags;
        struct {
            uint32_t Kind : 5;
            uint32_t Reserved : 4;
            uint32_t WeakRef : 1;
        } Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    uint64_t Data[2];

    Value() : Flags(0), Bonus(0) {}
    explicit Value(const ASString& v);

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsRefCounted() const {
        return GetKind() > kThunkFunction;
    }

    bool IsWeakRef() const {
        return Bits.WeakRef != 0;
    }

    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

class StringManagerHolder {
public:
    uint8_t pad00[0x208];
    ASStringManager* pStringManager;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerHolder* pStringManagerHolder;

    ASStringManager& GetStringManager() const {
        return *pStringManagerHolder->pStringManager;
    }
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};
} // namespace InstanceTraits

template <typename T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {

namespace fl_display {
class InteractiveObject;
} // namespace fl_display

namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    InstanceTraits::Traits* pTraits;
    uint8_t pad30[0x30];

    VM& GetVM() const { return *pTraits->pVM; }
    void formatToString(Value& result, unsigned int argc, const Value* const argv);
};

class FocusEvent : public Event {
public:
    bool ShiftKey;
    unsigned long KeyCode;
    SPtr<fl_display::InteractiveObject> RelatedObj;

    void toString(ASString& result);
};

// src: PC_PDB_2019 0x142229c20
void FocusEvent::toString(ASString& result) {
    Value res;
    VM& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("FocusEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("eventPhase")),
        Value(vm.GetStringManager().CreateConstString("relatedObject")),
        Value(vm.GetStringManager().CreateConstString("shiftKey")),
        Value(vm.GetStringManager().CreateConstString("keyCode"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229c20

// @f4 0x142229f30
namespace f4m_142229f30 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    void ReleaseNode();
};

class ASConstString {
public:
    ASStringNode* pNode;

    ASConstString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ~ASConstString() {
        pNode->Release();
    }
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) : ASConstString(pnode) {}
};

class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char* pstr, size_t length, unsigned long strFlags);

    __forceinline ASString CreateConstString(const char* pstr) {
        return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
    void DoNotCheck() const {}
};

class Value {
public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t value0;
    uint64_t value1;

    Value() : Flags(0), Bonus(0) {}
    Value(const ASString& v);

    ~Value() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    CheckResult Convert2String(ASString& result) const;

private:
    void ReleaseWeakRef();
};

struct StringManager_142229f30 {
    uint8_t pad00[0x208];
    ASStringManager* pManager;
};

struct VM_142229f30 {
    uint8_t pad00[0x10];
    StringManager_142229f30* StringManagerRef;

    ASStringManager& GetStringManager() const {
        return *StringManagerRef->pManager;
    }
};

struct Traits_142229f30 {
    uint8_t pad00[0x80];
    VM_142229f30* pVM;
};

namespace Instances {
namespace fl_events {

class Event {
public:
    uint8_t pad00[0x28];
    Traits_142229f30* pTraits;
    uint8_t pad30[0x30];

    VM_142229f30& GetVM() const {
        return *pTraits->pVM;
    }

    void formatToString(Value& result, unsigned argc, const Value* const argv);
};

class GeolocationEvent : public Event {
public:
    void toString(ASString& result);
};

// Formats GeolocationEvent fields into an ActionScript string representation.
// src: PC_PDB_2019 0x142229f30
void GeolocationEvent::toString(ASString& result) {
    Value res;
    VM_142229f30& vm = GetVM();
    Value params[] = {
        Value(vm.GetStringManager().CreateConstString("GeolocationEvent")),
        Value(vm.GetStringManager().CreateConstString("type")),
        Value(vm.GetStringManager().CreateConstString("bubbles")),
        Value(vm.GetStringManager().CreateConstString("cancelable")),
        Value(vm.GetStringManager().CreateConstString("latitude")),
        Value(vm.GetStringManager().CreateConstString("longitude")),
        Value(vm.GetStringManager().CreateConstString("altitude")),
        Value(vm.GetStringManager().CreateConstString("hAccuracy")),
        Value(vm.GetStringManager().CreateConstString("vAccuracy")),
        Value(vm.GetStringManager().CreateConstString("speed")),
        Value(vm.GetStringManager().CreateConstString("heading")),
        Value(vm.GetStringManager().CreateConstString("timestamp"))
    };
    formatToString(res, sizeof(params) / sizeof(params[0]), params);
    res.Convert2String(result).DoNotCheck();
}

} // namespace fl_events
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142229f30
