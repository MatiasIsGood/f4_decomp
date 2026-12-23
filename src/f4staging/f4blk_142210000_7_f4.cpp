// src/f4staging/f4blk_142210000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142217e10
namespace f4m_142217e10 {
// AS3::Instances::fl_events::Event vftable
extern const void* const DAT_142ed0780[];
// AS3::Instances::fl_events::AppLifecycleEvent vftable
extern const void* const DAT_142ed4bf0[];

namespace Scaleform
{
    typedef size_t UPInt;
    class MemoryHeap;

    inline double PixelsToTwips(double x) { return x * 20.0; }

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

            const char* ToCStr() const { return pNode->pData; }
            bool IsNull() const;
            bool operator==(const char* str) const { return strcmp(ToCStr(), str) == 0; }

            ASStringNode* pNode;
        };

        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        template <class C, int Stat>
        class RefCountBase : public RefCountImplCore
        {
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };

        inline bool ASString::IsNull() const { return pNode == &pNode->pManager->NullStringNode; }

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

                typedef double Number;

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus() {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus() { value.VBool = v; }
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
                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    VUType v;
                    v.VObj = NULL;
                    value = v;
                }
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
                ASString AsString() const { return ASString(value.VStr); }
                CheckResult Convert2Number(Number& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union VUType
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    ASStringNode* VStr;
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
                ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }
                ASStringNode* GetEmptyStringNode() const { return pStringManager->GetEmptyStringNode(); }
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

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };
            }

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
                    protected:
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_events
                {
                    // The game's Event vftable (DAT_142ed0780) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) Event : public fl::Object
                    {
                    public:
                        Event(InstanceTraits::Traits& t)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                        }
                        // used by derived events: their vftable (also unnamed) is stored once the event fields are set
                        Event(InstanceTraits::Traits& t, const void* const* vt)
                        : fl::Object(t)
                        , Type((*reinterpret_cast<const void* const**>(this) = DAT_142ed0780, GetVM().GetStringManager().GetEmptyStringNode()))
                        , Phase(2)
                        , Bubbles(false)
                        , Cancelable(false)
                        , DefaultPrevented(false)
                        , PropagationStopped(false)
                        , ImmPropagationStopped(false)
                        , WasDispatched(false)
                        {
                            *reinterpret_cast<const void* const**>(this) = vt;
                        }

                        virtual const char* GetEventClassName() const;

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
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

                    // The game's StageOrientationEvent vftable (DAT_142ed4bf0) has no symbol-map name, so the ctor stores it by hand.
                    class __declspec(novtable) StageOrientationEvent : public Event
                    {
                    protected:
                        StageOrientationEvent(InstanceTraits::Traits& t);

                    public:
                        Value BeforeOrientation;
                        Value AfterOrientation;
                    };

                    // src: PC_PDB_2019 0x142217e10
                    StageOrientationEvent::StageOrientationEvent(InstanceTraits::Traits& t)
                    : Event(t, DAT_142ed4bf0)
                    {
                        BeforeOrientation.SetNull();
                        AfterOrientation.SetNull();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142217e10
