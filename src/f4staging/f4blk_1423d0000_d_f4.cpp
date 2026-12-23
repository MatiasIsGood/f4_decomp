// src/f4staging/f4blk_1423d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>

// @f4 0x1423dd4b0
namespace f4m_1423dd4b0 {
namespace Scaleform
{
    typedef size_t UPInt;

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

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_HideObject = 0x40
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float GetAngle() const { return Angle; }
            float GetDistance() const { return Distance; }
            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            float Distance;
            float Angle;
        };

        class BevelFilter : public BlurFilterImpl
        {
        };
    }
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

            const char* ToCStr() const { return pNode->pData; }
            void operator=(const char* str);

            ASStringNode* pNode;
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;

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
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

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
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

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
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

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
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Error,
                    Output_Warning,
                    Output_Action
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };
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
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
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
                FlashUI& GetUI() const { return UI; }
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
                void* Alloc() const;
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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        virtual Render::Filter* GetFilterData() const;

                        Ptr<Render::Filter> FilterData;
                    };

                    class BevelFilter;
                }
            }

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                public:
                    SPtr<Instances::fl::Namespace> Ns;
                };

                namespace fl_filters
                {
                    class BevelFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::BevelFilter> MakeInstance(BevelFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class BevelFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::BevelFilter;

                    protected:
                        BevelFilter(InstanceTraits::Traits& t);

                    public:
                        void angleGet(double& result) { result = GetBevelFilterData()->GetAngle() * 180.0 / 3.141592653589793; }
                        void angleSet(const Value& result, double value) { GetBevelFilterData()->SetAngleDistance((float)(((float)value * 3.141592653589793) / 180.0), GetBevelFilterData()->GetDistance()); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetBevelFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetBevelFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void distanceGet(double& result) { result = TwipsToPixels(GetBevelFilterData()->GetDistance()); }
                        void distanceSet(const Value& result, double value) { GetBevelFilterData()->SetAngleDistance(GetBevelFilterData()->GetAngle(), PixelsToTwips((float)value)); }
                        void highlightAlphaGet(double& result) { result = GetBevelFilterData()->GetParams().Colors[1].GetAlpha() / 255.0; }
                        void highlightAlphaSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Colors[1].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void highlightColorGet(unsigned long& result) { result = GetBevelFilterData()->GetParams().Colors[1].Raw & 0x00FFFFFF; }
                        void highlightColorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetBevelFilterData()->GetParams().Colors[1];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void knockoutGet(bool& result) { result = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetBevelFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetBevelFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetBevelFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void shadowAlphaGet(double& result) { result = GetBevelFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void shadowAlphaSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void shadowColorGet(unsigned long& result) { result = GetBevelFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void shadowColorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetBevelFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void strengthGet(double& result) { result = GetBevelFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetBevelFilterData()->GetParams().Strength = (float)value; }
                        void typeGet(ASString& result) { result = (GetBevelFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0 ? "inner" : "outer"; }
                        void typeSet(const Value& result, const ASString& value)
                        {
                            if (!strcmp(value.ToCStr(), "inner"))
                                GetBevelFilterData()->GetParams().Mode |= Render::BlurFilterParams_Inner;
                            else if (!strcmp(value.ToCStr(), "outer"))
                                GetBevelFilterData()->GetParams().Mode &= ~Render::BlurFilterParams_Inner;
                            else if (!strcmp(value.ToCStr(), "full"))
                                GetVM().GetUI().Output(FlashUI::Output_Warning, "The method instance::BevelFilter::typeSet() - full is not implemented\n");
                        }
                        void clone(SPtr<BitmapFilter>& result);

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:

                        Render::BevelFilter* GetBevelFilterData() const { return static_cast<Render::BevelFilter*>(GetFilterData()); }
                    };

                    // src: PC_PDB_2019 0x1423dd4b0
                    void BevelFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        double dist = 4.0;
                        double angl = 45.0;
                        unsigned long highC = 0xFFFFFF;
                        double highA = 1.0;
                        unsigned long shadowC = 0;
                        double shadowA = 1.0;
                        double blurX = 4.0;
                        double blurY = 4.0;
                        double stren = 1.0;
                        long qual = 1;
                        ASString type = GetVM().GetStringManager().CreateConstString("inner");
                        bool knockout = false;

                        if (argc >= 1 && !argv[0].Convert2Number(dist))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(angl))
                            return;
                        if (argc >= 3 && !argv[2].Convert2UInt32(highC))
                            return;
                        if (argc >= 4 && !argv[3].Convert2Number(highA))
                            return;
                        if (argc >= 5 && !argv[4].Convert2UInt32(shadowC))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Number(shadowA))
                            return;
                        if (argc >= 7 && !argv[6].Convert2Number(blurX))
                            return;
                        if (argc >= 8 && !argv[7].Convert2Number(blurY))
                            return;
                        if (argc >= 9 && !argv[8].Convert2Number(stren))
                            return;
                        if (argc >= 10 && !argv[9].Convert2Int32(qual))
                            return;
                        if (argc >= 11 && !argv[10].Convert2String(type))
                            return;
                        if (argc >= 12)
                            knockout = argv[11].Convert2Boolean();

                        Value result;
                        distanceSet(result, dist);
                        angleSet(result, angl);
                        highlightColorSet(result, highC);
                        highlightAlphaSet(result, highA);
                        shadowColorSet(result, shadowC);
                        shadowAlphaSet(result, shadowA);
                        blurXSet(result, blurX);
                        blurYSet(result, blurY);
                        strengthSet(result, stren);
                        qualitySet(result, qual);
                        typeSet(result, type);
                        knockoutSet(result, knockout);
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::BevelFilter> BevelFilter::MakeInstance(BevelFilter& t)
                    {
                        return Pickable<Instances::fl_filters::BevelFilter>(new (t.Alloc()) Instances::fl_filters::BevelFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dd4b0

// @f4 0x1423dd940
namespace f4m_1423dd940 {
namespace Scaleform
{
    typedef size_t UPInt;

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

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float unk3c;
            float unk40;
        };

        class BlurFilter : public BlurFilterImpl
        {
        };
    }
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
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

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


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    public:
                        void blurXSet(const Value& result, double value) { GetBlurFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYSet(const Value& result, double value) { GetBlurFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void qualitySet(const Value& result, long value) { GetBlurFilterData()->GetParams().Passes = Alg::Min((unsigned)(short)value, 15u); }

                        Render::BlurFilter* GetBlurFilterData() const { return static_cast<Render::BlurFilter*>(FilterData.GetPtr()); }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x1423dd940
                    void BlurFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Value result;
                        double bx = 4.0;
                        double by = 4.0;
                        long qual = 1;

                        if (argc >= 1 && !argv[0].Convert2Number(bx))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(by))
                            return;
                        if (argc >= 3 && !argv[2].Convert2Int32(qual))
                            return;

                        blurXSet(result, bx);
                        blurYSet(result, by);
                        qualitySet(result, qual);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dd940

// @f4 0x1423ddaf0
namespace f4m_1423ddaf0 {
namespace Scaleform
{
    typedef size_t UPInt;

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

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }
    template <class T>
    inline T TwipsToPixels(T x) { return x * T(0.05); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(unsigned long raw) { Raw = raw; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }
            void SetRGB(unsigned char r, unsigned char g, unsigned char b) { Channels.Red = r; Channels.Green = g; Channels.Blue = b; }
            void SetRGB(unsigned long raw) { Channels.Red = (unsigned char)(raw >> 16); Channels.Green = (unsigned char)(raw >> 8); Channels.Blue = (unsigned char)raw; }
            void SetRGB2(unsigned long raw) { Color c(raw); Channels.Red = c.Channels.Red; Channels.Green = c.Channels.Green; Channels.Blue = c.Channels.Blue; }
            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_HideObject = 0x40
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float GetAngle() const { return Angle; }
            float GetDistance() const { return Distance; }
            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            float Distance;
            float Angle;
        };

        class BevelFilter : public BlurFilterImpl
        {
        };

        class Image;

        enum DisplacementMode
        {
            DisplacementMode_Wrap,
            DisplacementMode_Clamp,
            DisplacementMode_Ignore,
            DisplacementMode_Color
        };

        class DisplacementMapFilter : public Filter
        {
        public:
            Ptr<Image> DisplacementMap;
            Point<float> MapPoint;
            unsigned ColorCompX;
            unsigned ColorCompY;
            DisplacementMode Mode;
            float ScaleX;
            float ScaleY;
            Color ColorValue;
        };
    }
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

            const char* ToCStr() const { return pNode->pData; }
            void operator=(const char* str);

            ASStringNode* pNode;
        };

        class ASStringManager : public RefCountBase<ASStringManager, 324>
        {
        public:
            struct StringSetTableType;
            struct StringNodePage;
            struct TextPage;
            struct TextPageEntry;

            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }

            StringSetTableType* pStringSetTable;
            MemoryHeap* pHeap;
            ASStringNode* pFreeStringNodes;
            StringNodePage* pStringNodePages;
            TextPageEntry* pFreeTextBuffers;
            TextPage* pTextBufferPages;
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;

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
            class Pickable
            {
            public:
                explicit Pickable(T* p) : pV(p) {}
                T* GetPtr() const { return pV; }
                T* operator->() const { return pV; }

                T* pV;
            };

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
                template <class R>
                SPtr& operator=(const Pickable<R>& other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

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
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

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
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message,
                    Output_Error,
                    Output_Warning,
                    Output_Action
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType type, const char* msg) = 0;
            };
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
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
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

                enum ErrorID
                {
                    eCheckTypeFailedError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // VM::ThrowError (unnamed in the symbol map)
                void FUN_1420d83e0(const Error& e);
                void ThrowError(const Error& e) { FUN_1420d83e0(e); }
                bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain.GetPtr(); }

                StringManager& GetStringManager() const { return StringManagerRef; }
                FlashUI& GetUI() const { return UI; }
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
                void* Alloc() const;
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


                namespace fl_display
                {
                    class BitmapData;
                }

                namespace fl_geom
                {
                    class Point : public fl::Object
                    {
                    public:
                        double x;
                        double y;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        virtual Render::Filter* GetFilterData() const;

                        Ptr<Render::Filter> FilterData;
                    };

                    class DisplacementMapFilter : public BitmapFilter
                    {
                    public:
                        void alphaSet(const Value& result, double value) { GetDisplacementMapFilterData()->ColorValue.SetAlpha((unsigned char)(unsigned long)((float)value * 255.0f)); }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color t(value);
 Render::Color& c = GetDisplacementMapFilterData()->ColorValue;
 c.SetRGB(t.GetRed(), t.GetGreen(), t.GetBlue());
                        }
                        void componentXSet(const Value& result, unsigned long value) { GetDisplacementMapFilterData()->ColorCompX = value; }
                        void componentYSet(const Value& result, unsigned long value) { GetDisplacementMapFilterData()->ColorCompY = value; }
                        void mapBitmapSet(const Value& result, Instances::fl_display::BitmapData* value);
                        void mapPointSet(const Value& result, Instances::fl_geom::Point* value)
                        {
                            if (value)
                                GetDisplacementMapFilterData()->MapPoint = Render::Point<float>((float)value->x, (float)value->y);
                            else
                                GetDisplacementMapFilterData()->MapPoint = Render::Point<float>(0, 0);
                        }
                        void modeSet(const Value& result, const ASString& value)
                        {
                            if (!strcmp(value.ToCStr(), "wrap"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "clamp"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "ignore"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else if (!strcmp(value.ToCStr(), "color"))
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                            else
                                GetDisplacementMapFilterData()->Mode = Render::DisplacementMode_Wrap;
                        }
                        void scaleXSet(const Value& result, double value) { GetDisplacementMapFilterData()->ScaleX = (float)value; }
                        void scaleYSet(const Value& result, double value) { GetDisplacementMapFilterData()->ScaleY = (float)value; }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);

                    public:
                        Render::DisplacementMapFilter* GetDisplacementMapFilterData() const { return static_cast<Render::DisplacementMapFilter*>(FilterData.GetPtr()); }

                        SPtr<Instances::fl_display::BitmapData> MapBitmap;
                    };

                    // src: PC_PDB_2019 0x1423ddaf0
                    void DisplacementMapFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        Value tempResult;
                        Instances::fl_display::BitmapData* mapBitmap = NULL;
                        Instances::fl_geom::Point* mapPoint = NULL;
                        unsigned long componentX = 0;
                        unsigned long componentY = 0;
                        double scaleX = 0.0;
                        double scaleY = 0.0;
                        ASString mode = GetVM().GetStringManager().CreateConstString("wrap");
                        unsigned long color = 0;
                        double alpha = 0.0;

                        if (argc >= 1)
                        {
                            if (GetVM().IsOfType(argv[0], "flash.display.BitmapData", GetVM().GetCurrentAppDomain()))
                                mapBitmap = reinterpret_cast<Instances::fl_display::BitmapData*>(argv[0].GetObject());
                            else
                                return GetVM().ThrowError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                        }
                        if (argc >= 2)
                        {
                            if (!GetVM().IsOfType(argv[1], "flash.geom.Point", GetVM().GetCurrentAppDomain()))
                                return GetVM().ThrowError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                            mapPoint = static_cast<Instances::fl_geom::Point*>(argv[1].GetObject());
                        }
                        if (argc >= 3 && !argv[2].Convert2UInt32(componentX))
                            return;
                        if (argc >= 4 && !argv[3].Convert2UInt32(componentY))
                            return;
                        if (argc >= 5 && !argv[4].Convert2Number(scaleX))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Number(scaleY))
                            return;
                        if (argc >= 7 && !argv[6].Convert2String(mode))
                            return;
                        if (argc >= 8 && !argv[7].Convert2UInt32(color))
                            return;
                        if (argc >= 9 && !argv[8].Convert2Number(alpha))
                            return;

                        mapBitmapSet(tempResult, mapBitmap);
                        mapPointSet(tempResult, mapPoint);
                        componentXSet(tempResult, componentX);
                        componentYSet(tempResult, componentY);
                        scaleXSet(tempResult, scaleX);
                        scaleYSet(tempResult, scaleY);
                        modeSet(tempResult, mode);
                        colorSet(tempResult, color);
                        alphaSet(tempResult, alpha);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ddaf0
