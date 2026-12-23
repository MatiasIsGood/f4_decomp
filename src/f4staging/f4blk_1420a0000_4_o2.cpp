// src/f4staging/f4blk_1420a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1420a4110
namespace f4m_1420a4110 {
const char* FUN_1420a4110()
{
    return "flash.display.Bitmap";
}
}   // namespace f4m_1420a4110

// @f4 0x1420a4120
namespace f4m_1420a4120 {
const char* FUN_1420a4120()
{
    return "flash.display.SimpleButton";
}
}   // namespace f4m_1420a4120

// @f4 0x1420a4130
namespace f4m_1420a4130 {
const char* FUN_1420a4130()
{
    return "flash.display.DisplayObject";
}
}   // namespace f4m_1420a4130

// @f4 0x1420a4140
namespace f4m_1420a4140 {
const char* FUN_1420a4140()
{
    return "flash.display.DisplayObjectContainer";
}
}   // namespace f4m_1420a4140

// @f4 0x1420a4150
namespace f4m_1420a4150 {
const char* FUN_1420a4150()
{
    return "flash.display.InteractiveObject";
}
}   // namespace f4m_1420a4150

// @f4 0x1420a4160
namespace f4m_1420a4160 {
const char* FUN_1420a4160()
{
    return "flash.display.Loader";
}
}   // namespace f4m_1420a4160

// @f4 0x1420a4170
namespace f4m_1420a4170 {
const char* FUN_1420a4170()
{
    return "flash.display.MovieClip";
}
}   // namespace f4m_1420a4170

// @f4 0x1420a4180
namespace f4m_1420a4180 {
const char* FUN_1420a4180()
{
    return "flash.display.Sprite";
}
}   // namespace f4m_1420a4180

// @f4 0x1420a4190
namespace f4m_1420a4190 {
const char* FUN_1420a4190()
{
    return "flash.display.Stage";
}
}   // namespace f4m_1420a4190

// @f4 0x1420a41a0
namespace f4m_1420a41a0 {
const char* FUN_1420a41a0()
{
    return "flash.text.StaticText";
}
}   // namespace f4m_1420a41a0

// @f4 0x1420a41b0
namespace f4m_1420a41b0 {
const char* FUN_1420a41b0()
{
    return "flash.text.TextField";
}
}   // namespace f4m_1420a41b0

// @f4 0x1420a41c0
namespace f4m_1420a41c0 {
const char* FUN_1420a41c0()
{
    return "flash.display.Shape";
}
}   // namespace f4m_1420a41c0

// @f4 0x1420a41d0
namespace f4m_1420a41d0 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class ValueDetail; } } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo {
public:
    class Scaleform::GFx::AS3::Abc::ValueDetail const & GetDefaultValue() const;
};
}
}
}
}

class Scaleform::GFx::AS3::Abc::ValueDetail const & Scaleform::GFx::AS3::Abc::TraitInfo::GetDefaultValue() const
{
    return *reinterpret_cast<class Scaleform::GFx::AS3::Abc::ValueDetail const*>(reinterpret_cast<const char*>(this) + 0x10);
}
}   // namespace f4m_1420a41d0

// @f4 0x1420a41e0
namespace f4m_1420a41e0 {
struct CounterGroup_1420a41e0 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t unk18; 
    uint32_t unk1C; 
    volatile uint32_t unk20; 
};

struct Request_1420a41e0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0C; 
};

struct Result_1420a41e0 {
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t* unk08; 
    CounterGroup_1420a41e0* unk10; 
    CounterGroup_1420a41e0* unk18; 
};

extern uint32_t DAT_146577d08;
extern uint32_t* DAT_146577d10;
extern CounterGroup_1420a41e0* DAT_146577d18;
extern CounterGroup_1420a41e0* DAT_146577d20;
extern uint32_t DAT_146577d28;

void FUN_142c01110();
void FUN_142936bcc(void (*callback)());
void* FUN_1420cc3a0(void* context, void* source, const Request_1420a41e0* request);
void FUN_1420a4310(void* context, Result_1420a41e0* out, void* item);

// src: PC_PDB_2019 0x1420a41e0 (Scaleform::GFx::AS3::VM::GetDefaultValue)
Result_1420a41e0* GetDefaultValue(void* context, Result_1420a41e0* out, void* source, const Request_1420a41e0* request)
{
    if (request->unk0C != 0 || request->unk08 != 0 || request->unk00 != 0)
    {
        void* item = FUN_1420cc3a0(context, source, request);
        if (item != 0)
        {
            FUN_1420a4310(context, out, item);
            return out;
        }
    }

    uint32_t flags = DAT_146577d28;
    if ((flags & 1) == 0)
    {
        DAT_146577d28 = flags | 1;
        DAT_146577d08 = 0;
        DAT_146577d10 = 0;
        FUN_142936bcc(&FUN_142c01110);
    }

    out->unk00 = DAT_146577d08;
    out->unk08 = DAT_146577d10;
    out->unk10 = DAT_146577d18;
    out->unk18 = DAT_146577d20;

    uint32_t code = DAT_146577d08;
    int32_t index = (int32_t)(code & 0x1f);
    if (index <= 9)
        return out;

    if (((uint8_t)(code >> 9) & 1) != 0)
    {
        ++*DAT_146577d10;
        return out;
    }

    CounterGroup_1420a41e0* counter;
    switch (index)
    {
    case 10:
        ++DAT_146577d18->unk18;
        return out;
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        counter = DAT_146577d18;
        break;
    case 16:
    case 17:
        counter = DAT_146577d20;
        break;
    default:
        return out;
    }

    if (counter != 0)
    {
        ++counter->unk20;
        counter->unk20 &= 0x8fbfffff;
    }
    return out;
}
}   // namespace f4m_1420a41e0

// @f4 0x1420a4310
namespace f4m_1420a4310 {
namespace Scaleform
{
class MemoryHeap;

namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY(); // src: PC_PDB_2019 0x1421ae900
}

// src: reasoned partial layout of the string node
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    unsigned long RefCount;
};

namespace AS3
{
class ASRefCountCollector;
class FlashUI;
class StringManager;
class VM;
class VMAppDomain;
class XMLSupport;

namespace Instances
{
namespace fl
{
class GlobalObject;
class Namespace;
}
}

// src: reasoned layouts for the reference-counted payloads
class GASRefCountBase
{
public:
    virtual ~GASRefCountBase();

    void AddRef() const
    {
        RefCount = (RefCount + 1) & RefCountMask;
    }

private:
    enum { RefCountMask = 0x8fbfffff };

    GASRefCountBase* pNext;
    GASRefCountBase* pPrev;
    void* pCollector;
    mutable unsigned long RefCount;
};

class WeakProxy
{
public:
    void AddRef() { ++RefCount; }

private:
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420a4310
// Partial declaration for default-value construction.
class Value
{
public:
    enum NoInitType { NoInit };
    explicit Value(NoInitType) {}

    void CopyPayload(const Value& source)
    {
        Flags = source.Flags;
        Payload = source.Payload;
    }

    void SetDefaultBoolean()
    {
        Flags.Bits = kBoolean;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VBool));
    }

    void SetDefaultInt()
    {
        Flags.Bits = kInt;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VInt));
    }

    void SetDefaultUInt()
    {
        Flags.Bits = kUInt;
        memset(&Payload, 0, sizeof(Payload.Bonus) + sizeof(Payload.value.VUInt));
    }

    void SetNumberUnsafe(double data)
    {
        Flags.Bits = kNumber;
        Payload.Bonus = Extra();
        Payload.value.VNumber = data;
    }

    friend class VM;

    Value(const Value& other) : Flags(other.Flags), Payload(other.Payload)
    {
        other.AddRef();
    }


    static const Value& GetNull();      // src: PC_PDB_2019 0x1420a95a0
    static const Value& GetUndefined(); // src: PC_PDB_2019 0x1420ae1d0

private:
    // src: reasoned value tags and weak reference flag
    enum KindType
    {
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kLastNonRefCounted = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableClosure = 17,
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    union Extra
    {
        WeakProxy* pWeakProxy;
        uintptr_t Raw;
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        ASStringNode* pString;
        GASRefCountBase* pObject;

        struct Closure
        {
            uintptr_t Function;
            GASRefCountBase* pObject;
        } VClosure;
    };

    KindType GetKind() const { return static_cast<KindType>(Flags.Bits & KindMask); }
    bool IsWeakRef() const { return ((Flags.Bits >> WeakRefShift) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > kLastNonRefCounted; }

    void AddRefWeakRef() const { Payload.Bonus.pWeakProxy->AddRef(); }
    void AddRefString() const { ++Payload.value.pString->RefCount; }

    static void AddRefObject(GASRefCountBase* object)
    {
        if (object)
            object->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject(Payload.value.pObject);
            break;
        case kThunkClosure:
        case kVTableClosure:
            AddRefObject(Payload.value.VClosure.pObject);
            break;
        }
    }

    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    // src: reasoned grouping of the value tag and its payload
    struct FlagWord
    {
        FlagWord() {}

        unsigned long Bits;
    } Flags;
    struct ValuePayload
    {
        Extra Bonus;
        VU value;
    } Payload;
};

// src: reasoned layouts of paged stacks and array headers
template <class T>
struct ArrayData
{
    T* Data;
    size_t Size;
    size_t Capacity;
};

template <class T>
struct ArrayDataDH
{
    ArrayData<T> Values;
    MemoryHeap* pHeap;
};

// src: reasoned partial layout of the common traits base
class Traits : public GASRefCountBase
{
public:
    enum PrimitiveType
    {
        Boolean = 1,
        Int = 2,
        UInt = 3,
        Number = 4
    };

    PrimitiveType GetPrimitiveType() const { return BuiltinType; }

private:
    VM& VMRef;
    const Traits* pParent;
    void* pConstructor;
    void* pVTable;
    ArrayDataDH<Value> StoredScopeStack;
    MemoryHeap* pHeap;
    unsigned int MemSize;
    unsigned int FixedMemSize;
    PrimitiveType BuiltinType;
};

namespace ClassTraits
{
// src: PC_PDB_2019 0x1420a4310
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420a4310
class VM
{
    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    ASRefCountCollector& GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    // The stack members have opaque layouts in this declaration.
    std::aligned_storage<32, 8>::type OpStack;
    std::aligned_storage<40, 8>::type RegisterFile;
    ArrayDataDH<Value> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayData<Instances::fl::GlobalObject*> GlobalObjects;
    std::aligned_storage<176, 8>::type CallStack;
    VMAppDomain* SystemDomain;
    VMAppDomain* CurrentDomain;
    Instances::fl::Namespace* PublicNamespace;
    Instances::fl::Namespace* AS3Namespace;
    Instances::fl::Namespace* VectorNamespace;
    Instances::fl::Namespace* ProxyNamespace;
    Instances::fl::Namespace* XMLNamespace;
    ClassTraits::Traits* TraitsClassClass;

    Value GetDefaultValue(const ClassTraits::Traits& ctr) const;
};

// src: PC_PDB_2019 0x1420a4310
Value VM::GetDefaultValue(const ClassTraits::Traits& ctr) const
{
    Value result(Value::NoInit);
    switch (ctr.GetPrimitiveType())
    {
    case Traits::Boolean:
        result.SetDefaultBoolean();
        return result;
    case Traits::Int:
        result.SetDefaultInt();
        return result;
    case Traits::UInt:
        result.SetDefaultUInt();
        return result;
    case Traits::Number:
        result.SetNumberUnsafe(NumberUtil::POSITIVE_INFINITY());
        return result;
    default:
        if (&ctr == TraitsClassClass)
        {
            const Value& fallback = Value::GetUndefined();
            result.CopyPayload(fallback);
            if (!fallback.IsRefCounted())
                return result;

            if (fallback.IsWeakRef())
            {
                fallback.AddRefWeakRef();
                return result;
            }

            GASRefCountBase* object;
            switch (fallback.GetKind())
            {
            case Value::kString:
                fallback.AddRefString();
                return result;
            case Value::kNamespace:
            case Value::kObject:
            case Value::kClass:
            case Value::kFunction:
            case Value::kThunkFunction:
                object = fallback.Payload.value.pObject;
                break;
            case Value::kThunkClosure:
            case Value::kVTableClosure:
                object = fallback.Payload.value.VClosure.pObject;
                break;
            default:
                return result;
            }
            Value::AddRefObject(object);
            return result;
        }

        const Value& fallback = Value::GetNull();
        result.CopyPayload(fallback);
        if (!fallback.IsRefCounted())
            return result;

        if (fallback.IsWeakRef())
        {
            fallback.AddRefWeakRef();
            return result;
        }

        GASRefCountBase* object;
        switch (fallback.GetKind())
        {
        case Value::kString:
            fallback.AddRefString();
            return result;
        case Value::kNamespace:
        case Value::kObject:
        case Value::kClass:
        case Value::kFunction:
        case Value::kThunkFunction:
            object = fallback.Payload.value.pObject;
            break;
        case Value::kThunkClosure:
        case Value::kVTableClosure:
            object = fallback.Payload.value.VClosure.pObject;
            break;
        default:
            return result;
        }
        Value::AddRefObject(object);
        break;
    }
    return result;
}
}
}
}
}   // namespace f4m_1420a4310

// @f4 0x1420a4f20
namespace f4m_1420a4f20 {
// Empty stub: returns immediately without touching any state.
void FUN_1420a4f20() {
}
}   // namespace f4m_1420a4f20
