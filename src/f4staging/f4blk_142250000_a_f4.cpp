// src/f4staging/f4blk_142250000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14225a050
namespace f4m_14225a050 {
// src: PC_PDB_2019 0x14225a050 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (PixelsToTwips)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return T(x * T(20.));
        }
    }

    namespace GFx
    {
        namespace NumberUtil
        {
            // src: PDB 1.10.155 (IsNaN)
            inline bool IsNaN(double v)
            {
                // all exponent bits set and a mantissa that is not zero
                union
                {
                    unsigned __int64 I;
                    double D;
                    uint8_t unknown000[0x8];
                } u;
                u.D = v;
                return (u.I & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.I & 0xfffffffffffffULL);
            }
        }

        // src: PDB 1.10.155 (MoveTo, LineTo)
        class DrawingContext
        {
        public:
            void MoveTo(float x, float y);
            void LineTo(float x, float y);
        };

        // src: PDB 1.10.155 (InvalidateHitResult)
        class DisplayObjectBase
        {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidArgumentError = 0x5e4
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void FUN_1420d83e0(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (Number)
            class Value
            {
            public:
                typedef double Number;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, members, drawRect)
                    class Graphics : public fl::Object
                    {
                    public:
                        void drawRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };

                    void Graphics::drawRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height)
                    {
                        if (NumberUtil::IsNaN(width))
                        {
                            GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }
                        if (NumberUtil::IsNaN(height))
                        {
                            GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
                            return;
                        }

                        // the corners in twips, drawn as a closed outline
                        float x0 = (float)Render::PixelsToTwips(x);
                        float y0 = (float)Render::PixelsToTwips(y);
                        float x1 = (float)Render::PixelsToTwips(x + width);
                        float y1 = (float)Render::PixelsToTwips(y + height);
                        pDrawing->MoveTo(x0, y0);
                        pDrawing->LineTo(x1, y0);
                        pDrawing->LineTo(x1, y1);
                        pDrawing->LineTo(x0, y1);
                        pDrawing->LineTo(x0, y0);
                        pDispObj->InvalidateHitResult();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225a050

// @f4 0x14225a1d0
namespace f4m_14225a1d0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14225a1d0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform {
namespace GFx {
    typedef Scaleform::Double Double;
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    GFx::Double __cdecl NaN();
    inline bool __stdcall IsNaN(Double v)
    {
        typedef char assertion_failed___FILE___80[2*!!(sizeof(double) == sizeof(UInt64))-1] ;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000 && (u.I & 0xFFFFFFFFFFFFF));
    }
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    void FUN_1420d83e0(const Error& e);
};
}}}
namespace Scaleform { namespace Render {
class FilterSet;
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    void                    InvalidateHitResult() const;
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
class DrawingContext : public RefCountBaseNTS<DrawingContext, StatMV_MovieClip_Mem>, public ListNode<DrawingContext>
{
public:
    void    MoveTo(float x, float y);
    void    LineTo(float x, float y);
    void    CurveTo(float cx, float cy, float ax, float ay);
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    class Graphics : public Instances::fl::Object
    {
    public:
        void drawRoundRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height, Value::Number ellipseWidth, Value::Number ellipseHeight = NumberUtil::NaN());
    public:
        Ptr<DrawingContext> pDrawing;
        GFx::DisplayObject* pDispObj;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    void Graphics::drawRoundRect(const Value& result, Value::Number x, Value::Number y, Value::Number width, Value::Number height, Value::Number ellipseWidth, Value::Number ellipseHeight)
    {
        (result);
        if (NumberUtil::IsNaN(width))
            return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM() ));
        if (NumberUtil::IsNaN(height))
            return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM() ));
        if (NumberUtil::IsNaN(ellipseWidth))
            return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM() ));
        if (NumberUtil::IsNaN(ellipseHeight))
            ellipseHeight = ellipseWidth;
        float fx = (float)x, fy = (float)y;
        float fx1 = fx + (float)width, fy1 = fy + (float)height;
        float fhalfWidth = (float)width * 0.5f, fhalfHeight = (float)height * 0.5f;
        float fexradius = Alg::Min((float)ellipseWidth * 0.5f, fhalfWidth), feyradius = Alg::Min((float)ellipseHeight * 0.5f, fhalfHeight);
        float fexcenter = fx1 - fexradius, feycenter = fy1 - feyradius;
        const float tanPIover8 = (float)(double(0.41421356237309504880)), sinPIover4 = (float)(double(0.70710678118654752440));
        pDrawing->MoveTo(PixelsToTwips(fx1), PixelsToTwips(fy1 - feyradius));
        pDrawing->CurveTo(PixelsToTwips(fexcenter + fexradius),
                          PixelsToTwips(tanPIover8 * feyradius + feycenter),
                          PixelsToTwips(sinPIover4 * fexradius + fexcenter),
                          PixelsToTwips(sinPIover4 * feyradius + feycenter));
        pDrawing->CurveTo(PixelsToTwips(tanPIover8 * fexradius + fexcenter),
                          PixelsToTwips(feycenter + feyradius),
                          PixelsToTwips(fexcenter),
                          PixelsToTwips(feycenter + feyradius));
        pDrawing->LineTo(PixelsToTwips(fx + fexradius), PixelsToTwips(fy1));
        fexcenter = fx + fexradius;
        pDrawing->CurveTo(PixelsToTwips(-tanPIover8 * fexradius + fexcenter),
                          PixelsToTwips(feycenter + feyradius),
                          PixelsToTwips(-sinPIover4 * fexradius + fexcenter),
                          PixelsToTwips(sinPIover4 * feyradius + feycenter));
        pDrawing->CurveTo(PixelsToTwips(fexcenter - fexradius),
                          PixelsToTwips(tanPIover8 * feyradius + feycenter),
                          PixelsToTwips(fexcenter - fexradius),
                          PixelsToTwips(feycenter));
        pDrawing->LineTo(PixelsToTwips(fx), PixelsToTwips(fy + feyradius));
        feycenter = fy + feyradius;
        pDrawing->CurveTo(PixelsToTwips(fexcenter - fexradius),
                          PixelsToTwips(-tanPIover8 * feyradius + feycenter),
                          PixelsToTwips(-sinPIover4 * fexradius + fexcenter),
                          PixelsToTwips(-sinPIover4 * feyradius + feycenter));
        pDrawing->CurveTo(PixelsToTwips(-tanPIover8 * fexradius + fexcenter),
                          PixelsToTwips(feycenter - feyradius),
                          PixelsToTwips(fexcenter),
                          PixelsToTwips(feycenter - feyradius));
        pDrawing->LineTo(PixelsToTwips(fx1 - fexradius), PixelsToTwips(fy));
        fexcenter = fx1 - fexradius;
        pDrawing->CurveTo(PixelsToTwips(tanPIover8 * fexradius + fexcenter),
                          PixelsToTwips(feycenter - feyradius),
                          PixelsToTwips(sinPIover4 * fexradius + fexcenter),
                          PixelsToTwips(-sinPIover4 * feyradius + feycenter));
        pDrawing->CurveTo(PixelsToTwips(fexcenter + fexradius),
                          PixelsToTwips(-tanPIover8 * feyradius + feycenter),
                          PixelsToTwips(fexcenter + fexradius),
                          PixelsToTwips(feycenter));
        pDispObj->InvalidateHitResult();
    }
}}
}}}
}   // namespace f4m_14225a1d0

// @f4 0x14225a710
namespace f4m_14225a710 {
// src: PC_PDB_2019 0x14225a710 (function name, parameter names and the locals x, y, width, height, topLeftRadius,
// topRightRadius, bottomLeftRadius and bottomRightRadius)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (class template)
template <int Tag>
class NewOverrideBase
{
};

template <class Picked>
class Pickable;

// src: PDB 1.10.155 (class template, member pObject, the member access); the library forces the accessor inline
template <class Elem>
class Ptr
{
public:
    __forceinline Elem* operator->() const { return pObject; }

protected:
    Elem* pObject;
};

namespace Render
{
// src: PDB 1.10.155 (function template): twenty twips to a pixel
template <class Num>
Num PixelsToTwips(Num pixels)
{
    return Num((pixels) * Num(20.));
}
}

namespace GFx
{
using Render::PixelsToTwips;

namespace NumberUtil
{
// src: PC_PDB_2019 0x1420b42a0 (function name)
// a NaN has every exponent bit set and a mantissa that is not zero
inline bool IsNaN(double number)
{
    union
    {
        unsigned __int64 bits;
        double real;
    } pun;
    pun.real = number;
    return ((pun.bits & 0x7FF0000000000000ULL) == 0x7FF0000000000000ULL && (pun.bits & 0xFFFFFFFFFFFFFULL));
}
}

// src: PDB 1.10.155 (class, MoveTo, LineTo, CurveTo)
class DrawingContext
{
public:
    void MoveTo(float, float);
    void LineTo(float, float);
    void CurveTo(float, float, float, float);
};

// src: PDB 1.10.155 (class, InvalidateHitResult)
class DisplayObjectBase
{
public:
    void InvalidateHitResult() const;
};

// src: PDB 1.10.155 (class, base)
class DisplayObject : public DisplayObjectBase
{
};

class ASStringManager;

// src: PDB 1.10.155 (struct, members, Release, ReleaseNode)
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3
{
class Value;
class Object;
class Traits;
class VM;
class WeakProxy;
class ASRefCountCollector;
class STPtr;

template <int Id>
class RefCountCollector;

template <class Pointee>
class APtr;

// src: PDB 1.10.155 (class template, member pObject, operator*)
template <class Pointee>
class SPtr
{
public:
    Pointee& operator*() const { return *pObject; }

private:
    mutable Pointee* pObject;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first slots); the collector links before the count
// are one gap; the access and friend lines are the library's
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class ASRefCountCollector;
    friend class Value;
    friend class STPtr;
    template <class Pointee>
    friend class SPtr;
    template <class Pointee>
    friend class APtr;
    template <class Picked>
    friend class Scaleform::Pickable;

private:
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, Convert2Number)
class Value
{
public:
    CheckResult Convert2Number(double& converted) const;

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        ASStringNode* VStr;
        Object* VObj;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        double VNumber;
        VStruct VS;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before pVM are one gap
class Traits : public GASRefCountBase
{
public:
    VM& GetVM() const { return *pVM; }

private:
    unsigned char unknown028[0x58];
    VM* pVM;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the members after pTraits are one gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }

    VM& GetVM() const;

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// the library defines this after the traits class
// src: PDB 1.10.155 (function name)
inline VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, the ErrorID enumerators, Error with its members and constructor, ThrowArgumentError)
class VM
{
public:
    enum ErrorID
    {
        eWrongArgumentCountError = 1063,
        eInvalidArgumentError = 1508
    };

    class Error
    {
    public:
        Error(ErrorID, VM&);

    private:
        ErrorID ID;
        ASString Message;
    };

    void FUN_1420d83e0(const Error&);   // VM::ThrowArgumentError (src: PDB 1.10.155)
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, drawRoundRectComplex, members pDrawing and pDispObj)
class Graphics : public fl::Object
{
public:
    void drawRoundRectComplex(Value& result, unsigned int argc, const Value* const argv);

public:
    Ptr<DrawingContext> pDrawing;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x14225a710
// ActionScript's drawRoundRectComplex(x, y, width, height, topLeftRadius, topRightRadius, bottomLeftRadius,
// bottomRightRadius): a rectangle with its own radius at each corner, each corner two quadratic curves, drawn
// clockwise from the lower right corner in twips. A radius is at most twice the smaller side.
void Graphics::drawRoundRectComplex(Value& result, unsigned int argc, const Value* const argv)
{
    if (argc < 8)
        return GetVM().FUN_1420d83e0(VM::Error(VM::eWrongArgumentCountError, GetVM()));

    double x, y, width, height, topLeftRadius, topRightRadius, bottomLeftRadius, bottomRightRadius;
    argv[0].Convert2Number(x).DoNotCheck();
    argv[1].Convert2Number(y).DoNotCheck();
    argv[2].Convert2Number(width).DoNotCheck();
    argv[3].Convert2Number(height).DoNotCheck();
    argv[4].Convert2Number(topLeftRadius).DoNotCheck();
    argv[5].Convert2Number(topRightRadius).DoNotCheck();
    argv[6].Convert2Number(bottomLeftRadius).DoNotCheck();
    argv[7].Convert2Number(bottomRightRadius).DoNotCheck();

    // the sizes and radii must be numbers
    if (NumberUtil::IsNaN(width))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(height))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(topLeftRadius))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(topRightRadius))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(bottomLeftRadius))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));
    if (NumberUtil::IsNaN(bottomRightRadius))
        return GetVM().FUN_1420d83e0(VM::Error(VM::eInvalidArgumentError, GetVM()));

    double right = x + width, bottom = y + height;

    double limit = (width < height) ? width * 2 : height * 2;
    topLeftRadius = (topLeftRadius < limit) ? topLeftRadius : limit;
    topRightRadius = (topRightRadius < limit) ? topRightRadius : limit;
    bottomLeftRadius = (bottomLeftRadius < limit) ? bottomLeftRadius : limit;
    bottomRightRadius = (bottomRightRadius < limit) ? bottomRightRadius : limit;

    // a quarter circle as two quadratic curves: the anchor at 45 degrees, the controls at the tangents' crossing
    const double anchorFactor = 0.2928932188134524;    // one minus the sine of 45 degrees
    const double controlFactor = 0.585786437626905;    // one minus the tangent of 22.5 degrees

    // the lower right corner first
    double anchorInset = bottomRightRadius * anchorFactor;
    double controlInset = bottomRightRadius * controlFactor;

    float rightTwips = (float)PixelsToTwips(right);

    pDrawing->MoveTo(rightTwips, (float)PixelsToTwips(bottom - bottomRightRadius));
    pDrawing->CurveTo(rightTwips,
                      (float)PixelsToTwips(bottom - controlInset),
                      (float)PixelsToTwips(right - anchorInset),
                      (float)PixelsToTwips(bottom - anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(right - controlInset),
                      (float)PixelsToTwips(bottom),
                      (float)PixelsToTwips(right - bottomRightRadius),
                      (float)PixelsToTwips(bottom));

    // then the lower left one
    anchorInset = bottomLeftRadius * anchorFactor;
    controlInset = bottomLeftRadius * controlFactor;

    pDrawing->LineTo((float)PixelsToTwips(x + bottomLeftRadius), (float)PixelsToTwips(bottom));
    pDrawing->CurveTo((float)PixelsToTwips(x + controlInset),
                      (float)PixelsToTwips(bottom),
                      (float)PixelsToTwips(x + anchorInset),
                      (float)PixelsToTwips(bottom - anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(x),
                      (float)PixelsToTwips(bottom - controlInset),
                      (float)PixelsToTwips(x),
                      (float)PixelsToTwips(bottom - bottomLeftRadius));

    // the upper left one
    anchorInset = topLeftRadius * anchorFactor;
    controlInset = topLeftRadius * controlFactor;

    pDrawing->LineTo((float)PixelsToTwips(x), (float)PixelsToTwips(y + topLeftRadius));
    pDrawing->CurveTo((float)PixelsToTwips(x),
                      (float)PixelsToTwips(y + controlInset),
                      (float)PixelsToTwips(x + anchorInset),
                      (float)PixelsToTwips(y + anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(x + controlInset),
                      (float)PixelsToTwips(y),
                      (float)PixelsToTwips(x + topLeftRadius),
                      (float)PixelsToTwips(y));

    // the upper right one, and the right side down to where the path began
    anchorInset = topRightRadius * anchorFactor;
    controlInset = topRightRadius * controlFactor;
    pDrawing->LineTo((float)PixelsToTwips(right - topRightRadius), (float)PixelsToTwips(y));
    pDrawing->CurveTo((float)PixelsToTwips(right - controlInset),
                      (float)PixelsToTwips(y),
                      (float)PixelsToTwips(right - anchorInset),
                      (float)PixelsToTwips(y + anchorInset));
    pDrawing->CurveTo((float)PixelsToTwips(right),
                      (float)PixelsToTwips(y + controlInset),
                      (float)PixelsToTwips(right),
                      (float)PixelsToTwips(y + topRightRadius));
    pDrawing->LineTo((float)PixelsToTwips(right), (float)PixelsToTwips(bottom - bottomRightRadius));

    pDispObj->InvalidateHitResult();
}
}
}
}
}
}
}   // namespace f4m_14225a710
