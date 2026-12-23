// src/f4staging/f4blk_1423d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <atomic>

// @f4 0x1423de1f0
namespace f4m_1423de1f0 {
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

                    class GlowFilter : public BitmapFilter
                    {
                    public:
                        void alphaSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetGlowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void innerSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualitySet(const Value& result, long value) { GetGlowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Strength = (float)value; }

                        Render::GlowFilter* GetGlowFilterData() const { return static_cast<Render::GlowFilter*>(FilterData.GetPtr()); }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x1423de1f0
                    void GlowFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        unsigned long color = 0xFF0000;
                        double alpha = 1.0;
                        double blurX = 6.0;
                        double blurY = 6.0;
                        double stren = 2.0;
                        long qual = 1;
                        bool inner = false;
                        bool knockout = false;

                        if (argc >= 1 && !argv[0].Convert2UInt32(color))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(alpha))
                            return;
                        if (argc >= 3 && !argv[2].Convert2Number(blurX))
                            return;
                        if (argc >= 4 && !argv[3].Convert2Number(blurY))
                            return;
                        if (argc >= 5 && !argv[4].Convert2Number(stren))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Int32(qual))
                            return;
                        if (argc >= 7)
                            inner = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            knockout = argv[7].Convert2Boolean();

                        Value result;
                        colorSet(result, color);
                        alphaSet(result, alpha);
                        blurXSet(result, blurX);
                        blurYSet(result, blurY);
                        strengthSet(result, stren);
                        qualitySet(result, qual);
                        innerSet(result, inner);
                        knockoutSet(result, knockout);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423de1f0

// @f4 0x1423de440
namespace f4m_1423de440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de440(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de440

// @f4 0x1423de450
namespace f4m_1423de450 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de450(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de450

// @f4 0x1423de460
namespace f4m_1423de460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de460(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de460

// @f4 0x1423de470
namespace f4m_1423de470 {
// A 24-bit id held in a 4-byte struct.
struct Id24_1423de470
{
	unsigned int m_value;  // 00
};

// An object whose low 24 bits of the word at +0 are its id.
struct PackedIdHolder_1423de470
{
	unsigned int m_packed;  // 00

	Id24_1423de470 FUN_1423de470() const;
};

// Returns the id as a struct (through the hidden result pointer).
Id24_1423de470 PackedIdHolder_1423de470::FUN_1423de470() const
{
	Id24_1423de470 result;
	result.m_value = m_packed & 0xFFFFFF;
	return result;
}
}   // namespace f4m_1423de470

// @f4 0x1423de480
namespace f4m_1423de480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de480(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de480

// @f4 0x1423de490
namespace f4m_1423de490 {
struct Obj {
    char m_pad[0x3c];
    float m_value;
};

float FUN_1423de490(Obj* self) { return self->m_value; }
}   // namespace f4m_1423de490

// @f4 0x1423de4a0
namespace f4m_1423de4a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de4a0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de4a0

// @f4 0x1423de4b0
namespace f4m_1423de4b0 {
struct Object_1423de4b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1423de4b0(const Object_1423de4b0* object)
{
    return object->value;
}
}   // namespace f4m_1423de4b0

// @f4 0x1423de4c0
namespace f4m_1423de4c0 {
__int64 FUN_1423de4c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4c0

// @f4 0x1423de4d0
namespace f4m_1423de4d0 {
__int64 FUN_1423de4d0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4d0

// @f4 0x1423de4e0
namespace f4m_1423de4e0 {
__int64 FUN_1423de4e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4e0

// @f4 0x1423de4f0
namespace f4m_1423de4f0 {
struct Object_1423de4f0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1423de4f0(const Object_1423de4f0* object)
{
    return object->value;
}
}   // namespace f4m_1423de4f0

// @f4 0x1423de500
namespace f4m_1423de500 {
__int64 FUN_1423de500(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de500

// @f4 0x1423de510
namespace f4m_1423de510 {
__int64 FUN_1423de510(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de510

// @f4 0x1423de520
namespace f4m_1423de520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1423de520(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de520

// @f4 0x1423de530
namespace f4m_1423de530 {
struct Inner_1423de530
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object_1423de530
{
    void* FUN_1423de530() const;

    Inner_1423de530* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1423de530::FUN_1423de530() const
{
    return inner->value;
}
}   // namespace f4m_1423de530

// @f4 0x1423de540
namespace f4m_1423de540 {
struct Object_1423de540
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1423de540(const Object_1423de540* object)
{
    return object->value;
}
}   // namespace f4m_1423de540

// @f4 0x1423de550
namespace f4m_1423de550 {
struct Data_1423de550
{
    uint8_t  unk00[0x70];
    volatile uint8_t flags; // 0x70, bit 5

    bool IsNotBit5() const
    {
        uint8_t f = ~(flags >> 5);
        return f & 1;
    }
    uint8_t  unk71[7];
    int32_t  kind;  // 0x78
};

struct Inner_1423de550
{
    uint8_t         unk00[0x28];
    Data_1423de550* data; // 0x28
};

struct Ref_1423de550
{
    uint32_t         type;  // 0x00, low 5 bits
    uint8_t          unk04[0xc];
    Inner_1423de550* inner; // 0x10
};

struct Object_1423de550
{
    bool FUN_1423de550(const Ref_1423de550* ref) const;
};

bool Object_1423de550::FUN_1423de550(const Ref_1423de550* ref) const
{
    bool result = false;
    switch (ref->type & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (ref->inner)
        {
            Data_1423de550* data = ref->inner->data;
            if (data->kind == 7)
            {
                if (data->IsNotBit5())
                {
                    result = true;
                }
            }
        }
        break;
    }
    return result;
}
}   // namespace f4m_1423de550

// @f4 0x1423de590
namespace f4m_1423de590 {
void *FUN_142080150(void *key);
void *FUN_1423db7b0(void *parent, void *key);

void **FUN_1423de590(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423db7b0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de590

// @f4 0x1423de5e0
namespace f4m_1423de5e0 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);

extern unsigned char DAT_142f0e310[];

uint64_t FUN_1423de5e0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0e310);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423de5e0

// @f4 0x1423de660
namespace f4m_1423de660 {
void *FUN_142080150(void *key);
void *FUN_1423dba10(void *parent, void *key);

void **FUN_1423de660(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423dba10(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de660

// @f4 0x1423de6b0
namespace f4m_1423de6b0 {
void *FUN_142080150(void *key);
void *FUN_1423dbb60(void *parent, void *key);

void **FUN_1423de6b0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423dbb60(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de6b0

// @f4 0x1423de700
namespace f4m_1423de700 {
void *FUN_142080150(void *key);
void *FUN_1423dbc60(void *parent, void *key);

void **FUN_1423de700(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423dbc60(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de700

// @f4 0x1423de750
namespace f4m_1423de750 {
void *FUN_142080150(void *key);
void *FUN_1423dbdf0(void *parent, void *key);

void **FUN_1423de750(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423dbdf0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de750

// @f4 0x1423de7a0
namespace f4m_1423de7a0 {
void *FUN_142080150(void *key);
void *FUN_1423dbee0(void *parent, void *key);

void **FUN_1423de7a0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423dbee0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de7a0

// @f4 0x1423de7f0
namespace f4m_1423de7f0 {
void* FUN_142080150(void* object);
void* FUN_1423db7b0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423de7f0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423db7b0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423de7f0

// @f4 0x1423de830
namespace f4m_1423de830 {
extern "C" void* FUN_142080150(void* self);
extern "C" void FUN_142166f40(void* self, void* arg);
extern "C" void FUN_1420be0d0(void* self, void* arg);
extern "C" void* DAT_142f0e310;

extern "C" void FUN_1423de830(void* self, void* a, void* b)
{
    void* r = FUN_142080150(b);
    if (r != nullptr) {
        FUN_142166f40(r, b);
        *static_cast<void**>(r) = &DAT_142f0e310;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(r) + 0x40) = 0;
    } else {
        r = nullptr;
    }
    FUN_1420be0d0(a, r);
}
}   // namespace f4m_1423de830

// @f4 0x1423de890
namespace f4m_1423de890 {
void* FUN_142080150(void* object);
void* FUN_1423dba10(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423de890(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423dba10(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423de890

// @f4 0x1423de8d0
namespace f4m_1423de8d0 {
void* FUN_142080150(void* object);
void* FUN_1423dbb60(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423de8d0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423dbb60(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423de8d0

// @f4 0x1423de910
namespace f4m_1423de910 {
void* FUN_142080150(void* object);
void* FUN_1423dbc60(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423de910(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423dbc60(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423de910

// @f4 0x1423de950
namespace f4m_1423de950 {
void* FUN_142080150(void* object);
void* FUN_1423dbdf0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423de950(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423dbdf0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423de950

// @f4 0x1423de990
namespace f4m_1423de990 {
class ScaleformValue;
class ScaleformMovieView;

void* FUN_142080150(ScaleformMovieView* movie);
void* FUN_1423dbee0(void* object, ScaleformMovieView* movie);
void FUN_1420be0d0(ScaleformValue* value, void* object);

// src: reasoned name (looks up an object in the movie and stores it in the result value)
void AssignResolvedObjectToValue(void* context, ScaleformValue* result, ScaleformMovieView* movie)
{
    void* object = FUN_142080150(movie);
    if (object)
        object = FUN_1423dbee0(object, movie);
    FUN_1420be0d0(result, object);
}
}   // namespace f4m_1423de990

// @f4 0x1423de9d0
namespace f4m_1423de9d0 {
// src: PC_PDB_2019 0x1423de9d0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pick

struct BitmapFilter
{
    char reserved[0x20];
    uint32_t refCount;
};

struct Pickable
{
    BitmapFilter* pV;
};

struct SPtr
{
    BitmapFilter* pObject;

    SPtr& Pick(Pickable v);
};

extern "C" void FUN_1420c6790(BitmapFilter* p);

SPtr& SPtr::Pick(Pickable v)
{
    BitmapFilter* old = pObject;
    if (v.pV == old)
        return *this;
    if (old)
    {
        if ((uintptr_t)old & 1)
            pObject = (BitmapFilter*)((uintptr_t)old - 1);
        else
        {
            uint32_t refs = old->refCount;
            if ((refs & 0x3FFFFFu) != 0)
            {
                old->refCount = refs - 1;
                FUN_1420c6790(old);
            }
        }
    }
    pObject = v.pV;
    return *this;
}
}   // namespace f4m_1423de9d0

// @f4 0x1423dea60
namespace f4m_1423dea60 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaGet(double& result)
{
    const uint8_t alpha = pFilter->alpha;
    result = alpha == 0 ? 0.0f : alpha / 255.0f;
}

}
}
}
}
}
}   // namespace f4m_1423dea60

// @f4 0x1423deaa0
namespace f4m_1423deaa0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace f4m_1423deaa0

// @f4 0x1423deac0
namespace f4m_1423deac0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace f4m_1423deac0

// @f4 0x1423deae0
namespace f4m_1423deae0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(static_cast<float>(value) * 255.0f);
}

}
}
}
}
}
}   // namespace f4m_1423deae0

// @f4 0x1423deb00
namespace f4m_1423deb00 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace f4m_1423deb00

// @f4 0x1423deb20
namespace f4m_1423deb20 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace f4m_1423deb20

// @f4 0x1423deb40
namespace f4m_1423deb40 {
// FUN_1423deb40: reports the object's angle (radians, at +0x40 of its data, slot 20) in degrees.

struct AngleData
{
    unsigned char pad00[0x40];
    float angle;
};

class AngleSource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual AngleData* GetData();

    void FUN_1423deb40(double* a_degrees);
};

void AngleSource::FUN_1423deb40(double* a_degrees)
{
    *a_degrees = static_cast<double>(GetData()->angle) * 180.0 / 3.141592653589793;
}
}   // namespace f4m_1423deb40

// @f4 0x1423deb80
namespace f4m_1423deb80 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float angle;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void angleGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "angle" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::angleGet(double& result)
{
    result = pFilter->angle * 180.0 / 3.14159265358979323846;
}

}
}
}
}
}
}   // namespace f4m_1423deb80

// @f4 0x1423debb0
namespace f4m_1423debb0 {
extern "C" float FUN_142936c7a(float x);
extern "C" float FUN_142936c80(float x);
extern "C" double DAT_142eb4328;
extern "C" double DAT_142eb4340;

struct Cls_1423debb0 {
    virtual void* FUN_0000();
    virtual void* FUN_0008();
    virtual void* FUN_0010();
    virtual void* FUN_0018();
    virtual void* FUN_0020();
    virtual void* FUN_0028();
    virtual void* FUN_0030();
    virtual void* FUN_0038();
    virtual void* FUN_0040();
    virtual void* FUN_0048();
    virtual void* FUN_0050();
    virtual void* FUN_0058();
    virtual void* FUN_0060();
    virtual void* FUN_0068();
    virtual void* FUN_0070();
    virtual void* FUN_0078();
    virtual void* FUN_0080();
    virtual void* FUN_0088();
    virtual void* FUN_0090();
    virtual void* FUN_0098();
    virtual void* FUN_00a0();
};

struct Sub_1423debb0 {
    uint8_t unk00[0x28];
    float unk28;
    float unk2c;
    uint8_t unk30[0xc];
    float unk3c;
    float unk40;
};

extern "C" void FUN_1423debb0(Cls_1423debb0* self, double a2, double a3)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    Sub_1423debb0* p = static_cast<Sub_1423debb0*>(reinterpret_cast<void*(*)(Cls_1423debb0*)>(vtbl[0x14])(self));
    float f8 = p->unk3c;
    float f7 = static_cast<float>(static_cast<double>(static_cast<float>(a3)) * DAT_142eb4328 / DAT_142eb4340);
    void** vtbl2 = *reinterpret_cast<void***>(self);
    Sub_1423debb0* q = static_cast<Sub_1423debb0*>(reinterpret_cast<void*(*)(Cls_1423debb0*)>(vtbl2[0x14])(self));
    q->unk40 = f7;
    q->unk3c = f8;
    float c = FUN_142936c7a(f7) * f8;
    float s = FUN_142936c80(f7) * f8;
    q->unk28 = c;
    q->unk2c = s;
}
}   // namespace f4m_1423debb0

// @f4 0x1423dec50
namespace f4m_1423dec50 {
extern double DAT_142eb4328;
extern double DAT_142eb4340;
float FUN_142936c7a(float, double);
float FUN_142936c80(float);

float FUN_1423dec50(__int64 obj, __int64 unused, double value)
{
    __int64 target = *(__int64*)(obj + 0x40);
    float scale = *(float*)(target + 0x3c);
    double ratio = (double)(float)value * DAT_142eb4328;
    *(float*)(*(__int64*)(obj + 0x40) + 0x3c) = scale;
    ratio = ratio / DAT_142eb4340;
    float f = (float)ratio;
    *(float*)(target + 0x40) = f;
    float x = FUN_142936c7a(f, ratio) * scale;
    float y = FUN_142936c80(f) * scale;
    *(float*)(target + 0x28) = x;
    *(float*)(target + 0x2c) = y;
    return y;
}
}   // namespace f4m_1423dec50

// @f4 0x1423dece0
namespace f4m_1423dece0 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x20];
    float m_f20;  // 0x20
};

// Stores the scaled value as a double.
// src: reasoned name
void FUN_1423dece0(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f20 * 0.05f);
}
}   // namespace f4m_1423dece0

// @f4 0x1423ded10
namespace f4m_1423ded10 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded10

// @f4 0x1423ded30
namespace f4m_1423ded30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded30

// @f4 0x1423ded50
namespace f4m_1423ded50 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded50

// @f4 0x1423ded70
namespace f4m_1423ded70 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual Result0* V20();
};

struct Result0
{
	char pad00[0x20];
	float f20;
};



void FUN_1423ded70(Object* apThis, void*, double afArg2)
{
	Result0* r0 = apThis->V20();
	Result0* v0 = r0;
	r0->f20 = (float)afArg2 * 20.0f;
}
}   // namespace f4m_1423ded70

// @f4 0x1423deda0
namespace f4m_1423deda0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXSet(const Value&, double value)
{
    pFilter->blurX = static_cast<float>(value) * 20.0f;
}

}
}
}
}
}
}   // namespace f4m_1423deda0

// @f4 0x1423dedc0
namespace f4m_1423dedc0 {
struct Data_1423dedc0 { unsigned char unknown[0x20]; float value; };
struct Binding_1423dedc0 { unsigned char unknown[0x40]; Data_1423dedc0* data; };
extern const float DAT_142c5b754;

void FUN_1423dedc0(Binding_1423dedc0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423dedc0

// @f4 0x1423dede0
namespace f4m_1423dede0 {
struct Data_1423dede0 { unsigned char unknown[0x20]; float value; };
struct Binding_1423dede0 { unsigned char unknown[0x40]; Data_1423dede0* data; };
extern const float DAT_142c5b754;

void FUN_1423dede0(Binding_1423dede0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423dede0

// @f4 0x1423dee00
namespace f4m_1423dee00 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x24];
    float m_f24;  // 0x24
};

// Stores the scaled value as a double.
// src: reasoned name
void FUN_1423dee00(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f24 * 0.05f);
}
}   // namespace f4m_1423dee00

// @f4 0x1423dee30
namespace f4m_1423dee30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee30

// @f4 0x1423dee50
namespace f4m_1423dee50 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee50

// @f4 0x1423dee70
namespace f4m_1423dee70 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee70

// @f4 0x1423dee90
namespace f4m_1423dee90 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual Result0* V20();
};

struct Result0
{
	char pad00[0x24];
	float f24;
};



void FUN_1423dee90(Object* apThis, void*, double afArg2)
{
	Result0* r0 = apThis->V20();
	Result0* v0 = r0;
	r0->f24 = (float)afArg2 * 20.0f;
}
}   // namespace f4m_1423dee90

// @f4 0x1423deec0
namespace f4m_1423deec0 {
struct Data_1423deec0 { unsigned char unknown[0x24]; float value; };
struct Binding_1423deec0 { unsigned char unknown[0x40]; Data_1423deec0* data; };
extern const float DAT_142c5b754;

void FUN_1423deec0(Binding_1423deec0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423deec0

// @f4 0x1423deee0
namespace f4m_1423deee0 {
struct Data_1423deee0 { unsigned char unknown[0x24]; float value; };
struct Binding_1423deee0 { unsigned char unknown[0x40]; Data_1423deee0* data; };
extern const float DAT_142c5b754;

void FUN_1423deee0(Binding_1423deee0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423deee0

// @f4 0x1423def00
namespace f4m_1423def00 {
struct Data_1423def00 { unsigned char unknown[0x24]; float value; };
struct Binding_1423def00 { unsigned char unknown[0x40]; Data_1423def00* data; };
extern const float DAT_142c5b754;

void FUN_1423def00(Binding_1423def00* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423def00

// @f4 0x1423def20
namespace f4m_1423def20 {
struct Self;
struct Result;
void FUN_1423def40(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_1423def20(Self* self, Result** out)
{
    *out = 0;
    FUN_1423def40(self, out);
    return out;
}
}   // namespace f4m_1423def20
