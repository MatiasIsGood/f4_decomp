// src/f4staging/f4blk_1423d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <math.h>

// @f4 0x1423dfab0
namespace f4m_1423dfab0 {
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

        class ShadowFilter : public BlurFilterImpl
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
                        Ptr<Render::Filter> FilterData;
                    };

                    class DropShadowFilter;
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
                    class DropShadowFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::DropShadowFilter> MakeInstance(DropShadowFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class DropShadowFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::DropShadowFilter;

                    protected:
                        DropShadowFilter(InstanceTraits::Traits& t);

                    public:
                        void alphaGet(double& result) { result = GetShadowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void alphaSet(const Value& result, double value) { GetShadowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetShadowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetShadowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorGet(unsigned long& result) { result = GetShadowFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetShadowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void angleGet(double& result) { result = GetShadowFilterData()->GetAngle() * 180.0 / 3.141592653589793; }
                        void angleSet(const Value& result, double value) { GetShadowFilterData()->SetAngleDistance((float)(((float)value * 3.141592653589793) / 180.0), GetShadowFilterData()->GetDistance()); }
                        void distanceGet(double& result) { result = TwipsToPixels(GetShadowFilterData()->GetDistance()); }
                        void distanceSet(const Value& result, double value) { GetShadowFilterData()->SetAngleDistance(GetShadowFilterData()->GetAngle(), PixelsToTwips((float)value)); }
                        void hideObjectGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_HideObject) != 0; }
                        void hideObjectSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_HideObject : 0; }
                        void innerGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0; }
                        void innerSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutGet(bool& result) { result = (GetShadowFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetShadowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetShadowFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetShadowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthGet(double& result) { result = GetShadowFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetShadowFilterData()->GetParams().Strength = (float)value; }
                        void clone(SPtr<BitmapFilter>& result);

                        Render::ShadowFilter* GetShadowFilterData() const { return static_cast<Render::ShadowFilter*>(FilterData.GetPtr()); }
                    };

                    // src: PC_PDB_2019 0x1423dfab0
                    void DropShadowFilter::clone(SPtr<BitmapFilter>& result)
                    {
                        InstanceTraits::fl_filters::DropShadowFilter& itr = static_cast<InstanceTraits::fl_filters::DropShadowFilter&>(GetTraits());
                        Pickable<DropShadowFilter> r = itr.MakeInstance(itr);

                        double dist, angl, alpha, blurX, blurY, stren;
                        unsigned long color;
                        long qual;
                        bool inner, knockout, hide;
                        distanceGet(dist);
                        angleGet(angl);
                        colorGet(color);
                        alphaGet(alpha);
                        blurXGet(blurX);
                        blurYGet(blurY);
                        strengthGet(stren);
                        qualityGet(qual);
                        innerGet(inner);
                        knockoutGet(knockout);
                        hideObjectGet(hide);

                        Value tempResult;
                        r->distanceSet(tempResult, dist);
                        r->angleSet(tempResult, angl);
                        r->colorSet(tempResult, color);
                        r->alphaSet(tempResult, alpha);
                        r->blurXSet(tempResult, blurX);
                        r->blurYSet(tempResult, blurY);
                        r->strengthSet(tempResult, stren);
                        r->qualitySet(tempResult, qual);
                        r->innerSet(tempResult, inner);
                        r->knockoutSet(tempResult, knockout);
                        r->hideObjectSet(tempResult, hide);
                        result = r;
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::DropShadowFilter> DropShadowFilter::MakeInstance(DropShadowFilter& t)
                    {
                        return Pickable<Instances::fl_filters::DropShadowFilter>(new (t.Alloc()) Instances::fl_filters::DropShadowFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dfab0

// @f4 0x1423dfdc0
namespace f4m_1423dfdc0 {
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

        class GlowFilter : public BlurFilterImpl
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
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter;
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
                    class GlowFilter : public InstanceTraits::Traits
                    {
                    public:
                        static Pickable<Instances::fl_filters::GlowFilter> MakeInstance(GlowFilter& t);
                    };
                }
            }

            namespace Instances
            {
                namespace fl_filters
                {
                    class GlowFilter : public BitmapFilter
                    {
                        friend class InstanceTraits::fl_filters::GlowFilter;

                    protected:
                        GlowFilter(InstanceTraits::Traits& t);

                    public:
                        void alphaGet(double& result) { result = GetGlowFilterData()->GetParams().Colors[0].GetAlpha() / 255.0; }
                        void alphaSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXGet(double& result) { result = TwipsToPixels(GetGlowFilterData()->GetParams().BlurX); }
                        void blurXSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYGet(double& result) { result = TwipsToPixels(GetGlowFilterData()->GetParams().BlurY); }
                        void blurYSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorGet(unsigned long& result) { result = GetGlowFilterData()->GetParams().Colors[0].Raw & 0x00FFFFFF; }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetGlowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void innerGet(bool& result) { result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams_Inner) != 0; }
                        void innerSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutGet(bool& result) { result = (GetGlowFilterData()->GetParams().Mode & Render::BlurFilterParams_Knockout) != 0; }
                        void knockoutSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualityGet(long& result) { result = GetGlowFilterData()->GetParams().Passes; }
                        void qualitySet(const Value& result, long value) { GetGlowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthGet(double& result) { result = GetGlowFilterData()->GetParams().Strength; }
                        void strengthSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Strength = (float)value; }
                        void clone(SPtr<BitmapFilter>& result);

                        Render::GlowFilter* GetGlowFilterData() const { return static_cast<Render::GlowFilter*>(FilterData.GetPtr()); }
                    };

                    // src: PC_PDB_2019 0x1423dfdc0
                    void GlowFilter::clone(SPtr<BitmapFilter>& result)
                    {
                        InstanceTraits::fl_filters::GlowFilter& itr = static_cast<InstanceTraits::fl_filters::GlowFilter&>(GetTraits());
                        Pickable<GlowFilter> r = itr.MakeInstance(itr);

                        double alpha, blurX, blurY, stren;
                        unsigned long color;
                        long qual;
                        bool inner, knockout;
                        colorGet(color);
                        alphaGet(alpha);
                        blurXGet(blurX);
                        blurYGet(blurY);
                        strengthGet(stren);
                        qualityGet(qual);
                        innerGet(inner);
                        knockoutGet(knockout);

                        Value tempResult;
                        r->colorSet(tempResult, color);
                        r->alphaSet(tempResult, alpha);
                        r->blurXSet(tempResult, blurX);
                        r->blurYSet(tempResult, blurY);
                        r->strengthSet(tempResult, stren);
                        r->qualitySet(tempResult, qual);
                        r->innerSet(tempResult, inner);
                        r->knockoutSet(tempResult, knockout);
                        result = r;
                    }
                }
            }

            namespace InstanceTraits
            {
                namespace fl_filters
                {
                    inline Pickable<Instances::fl_filters::GlowFilter> GlowFilter::MakeInstance(GlowFilter& t)
                    {
                        return Pickable<Instances::fl_filters::GlowFilter>(new (t.Alloc()) Instances::fl_filters::GlowFilter(t));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dfdc0
