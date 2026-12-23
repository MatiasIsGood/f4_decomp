// src/f4staging/f4blk_142180000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142182050
namespace f4m_142182050 {
void FUN_1420c6b30(uint32_t* flags, uint32_t value);
void FUN_1420c6890(uint32_t* flags, uint32_t value);

struct TaskState_142182050
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint32_t flags;   
};

void FUN_142182050(TaskState_142182050* state)
{
    uint32_t flags = state->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        uint32_t value = flags >> 9;
        if ((value & 1) != 0)
            FUN_1420c6b30(&state->flags, value);
        else
            FUN_1420c6890(&state->flags, value);
    }
    state->unk00 = 0xfffffffffffffffeULL;
}
}   // namespace f4m_142182050

// @f4 0x1421820d0
namespace f4m_1421820d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
void FUN_1420c6890(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200, kBoolean = 1 };

    union VU
    {
        bool VBool;
        long long VInt;
        void* VObj;
        long long pad[2];
    };

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool Convert2Boolean() const throw();

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void Assign(bool b)
    {
        Release();
        Flags = (Flags & ~kKindMask) | kBoolean;
        VU tmp;
        tmp.VBool = b;
        value = tmp;
    }

private:
    void ReleaseWeakRef() throw();
public:
    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace ClassTraits { namespace fl {

class Object { public: char pad[208]; };

class Boolean : public Object
{
public:
    virtual bool Coerce(const Value& value, Value& result) const;
};

// src: PC_PDB_2019 0x1421820d0
bool Boolean::Coerce(const Value& value, Value& result) const
{
    result.Assign(value.Convert2Boolean());
    return true;
}

}}

}}}
}   // namespace f4m_1421820d0

// @f4 0x142182140
namespace f4m_142182140 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value { public: void Assign(const Value& other); uint32_t Flags; void* Bonus; void* v[2]; };
class Traits { public: virtual ~Traits(); };
namespace ClassTraits {
class ClassClass : public Traits {
public:
    virtual bool Coerce(const Value& value, Value& result) const;
};
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142182140
bool ClassTraits::ClassClass::Coerce(const Value& value, Value& result) const {
    result.Assign(value);
    return true;
}
}   // namespace f4m_142182140

// @f4 0x142182160
namespace f4m_142182160 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Traits
			{
			public:
				enum TraitsType
				{
					Traits_Function = 9
				};

				// Bit 5 of the flag byte marks traits that are not instance traits.
				bool IsInstanceTraits() const { return ((Flags >> 5) & 1) == 0; }
				TraitsType GetTraitsType() const { return TraitsKind; }

				char pad00[0x70];
				unsigned char Flags;
				char pad71[0x78 - 0x71];
				TraitsType TraitsKind;
			};

			class Object
			{
			public:
				const Traits& GetTraits() const { return *pTraits; }

				char pad00[0x28];
				Traits* pTraits;
			};

			class Value
			{
			public:
				// Kind values from the executable; the names are reasoned from Scaleform 4's AS3 value kinds.
				enum KindType
				{
					kThunk = 5,
					kVTableInd = 7,
					kObject = 12,
					kFunction = 14,
					kThunkFunction = 15,
					kThunkClosure = 16,
					kVTableIndClosure = 17
				};

				KindType GetKind() const { return (KindType)(Flags & 0x1f); }
				Object* GetObject() const { return pObject; }
				void Assign(const Value& other);

				unsigned long Flags;
				void* Bonus;
				Object* pObject;
				void* pExtra;
			};

			namespace ClassTraits
			{
				class Traits
				{
				public:
					virtual ~Traits();
					virtual bool Coerce(const Value& value, Value& result) const;

					bool CoerceValue(const Value& value, Value& result) const;
				};

				class Function : public Traits
				{
				public:
					virtual bool Coerce(const Value& value, Value& result) const;
				};

				// src: PC_PDB_2019 0x142182160
				bool Function::Coerce(const Value& value, Value& result) const
				{
					switch (value.GetKind())
					{
					case Value::kThunk:
					case Value::kVTableInd:
					case Value::kFunction:
					case Value::kThunkFunction:
					case Value::kThunkClosure:
					case Value::kVTableIndClosure:
						result.Assign(value);
						return true;
					case Value::kObject:
						if (value.GetObject())
						{
							const AS3::Traits& tr = value.GetObject()->GetTraits();
							if (tr.GetTraitsType() == AS3::Traits::Traits_Function && tr.IsInstanceTraits())
							{
								result.Assign(value);
								return true;
							}
						}
						break;
					default:
						break;
					}
					return CoerceValue(value, result);
				}
			}
		}
	}
}
}   // namespace f4m_142182160

// @f4 0x1421821d0
namespace f4m_1421821d0 {
struct Target_1421821d0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unka0;              
    uint8_t flag;                
};

struct Self_1421821d0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    Target_1421821d0* target;    
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unka0;              
    uint64_t unka8;              
    uint64_t unkb0;              
    uint64_t unkb8;              
    uint64_t unkc0;              
    void* source;                
};

struct VirtualObject_1421821d0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* arg, int flag, void* arg2, bool enable) = 0;
};

VirtualObject_1421821d0* FUN_1420a3b70(void* source, void* arg2, void* arg3);

bool FUN_1421821d0(Self_1421821d0* self, void* arg2, void* arg3)
{
    VirtualObject_1421821d0* obj = FUN_1420a3b70(self->source, arg2, arg3);
    obj->unk60(arg3, 1, arg2, false);
    return self->target->flag == 0;
}
}   // namespace f4m_1421821d0

// @f4 0x142182240
namespace f4m_142182240 {
void FUN_142182410();

void FUN_142182240(void)
{
    FUN_142182410();
    return;
}
}   // namespace f4m_142182240

// @f4 0x142182310
namespace f4m_142182310 {
void FUN_142182490();

void FUN_142182310(void)
{
    FUN_142182490();
    return;
}
}   // namespace f4m_142182310

// @f4 0x142182320
namespace f4m_142182320 {
void FUN_142182510();

void FUN_142182320(void)
{
    FUN_142182510();
    return;
}
}   // namespace f4m_142182320

// @f4 0x142182330
namespace f4m_142182330 {
// src: PC_PDB_2019 0x142182330

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    union VU {
        bool VBool;
        uint64_t v[2];
        VU() {}
        VU(bool b) : VBool(b) {}
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    bool Convert2Boolean() const;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void SetBool(bool v) {
        Release();
        Flags = (Flags & 0xffffffe1) | 1;
        value = VU(v);
    }
};

namespace ClassTraits {
namespace fl {

class Boolean {
public:
    bool CoerceValue(const Value& value, Value& result) const;
};

bool Boolean::CoerceValue(const Value& value, Value& result) const
{
    result.SetBool(value.Convert2Boolean());
    return true;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142182330

// @f4 0x1421823a0
namespace f4m_1421823a0 {
namespace Scaleform {
class MemoryHeap;
class ArrayDefaultPolicy { size_t capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
    T* data;
    size_t size;
    Policy policy;
};
template<class T, int Stat, class Policy> class ArrayDH {
    T* data;
    size_t size;
    Policy policy;
    MemoryHeap* heap;
};
template<class T> class AutoPtr { T* pointer; bool owner; };
namespace GFx {
class ASString;
namespace AS3 {
class Value;
class VM;
class VMAbcFile;
class CheckResult;
class Class;
class Object;
class VTable;
namespace Instances { namespace fl { class GlobalObjectScript; } }

template<int Stat> class RefCountCollector;
template<int Stat> class RefCountBaseGC {
    uintptr_t collectorAndGeneration;
    RefCountBaseGC* next;
    RefCountBaseGC* previous;
    mutable unsigned countFlags;
public:
    typedef void (*VisitChild)(RefCountCollector<Stat>*, const RefCountBaseGC**);
    virtual void ForEachChild_GC(RefCountCollector<Stat>*, VisitChild) const;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
};
class GASRefCountBase : public RefCountBaseGC<328> {};
template<class T> class SPtr {
    T* pointer;
public:
    T* GetPtr() const { return pointer; }
};

class AbsoluteIndex { intptr_t index; };
class Slots {
    struct Pair;
    struct NameIndexTable;
    size_t inheritedSlotCount;
    const Slots* parent;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> entries;
    NameIndexTable* nameIndex;
};
enum BuiltinTraitsType { traitsFunction = 9 };
class Traits : public GASRefCountBase, public Slots {
    AbsoluteIndex firstOwnSlot;
    AbsoluteIndex nextValueSlot;
    unsigned memSize;
    uintptr_t flags;
    BuiltinTraitsType builtinType;
    VM& vm;
    SPtr<Class> constructor;
protected:
    SPtr<const Traits> parent;
private:
    AutoPtr<VTable> vtable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> storedScope;
public:
    enum QNameFormat : int;
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
    bool IsClassTraits() const { return (flags >> 5) & 1; }
    bool IsInstanceTraits() const { return !IsClassTraits(); }
    BuiltinTraitsType GetTraitsType() const { return builtinType; }
};
class Object : public GASRefCountBase {
    SPtr<Traits> traits;
public:
    const Traits& GetTraits() const { return *traits.GetPtr(); }
};
class WeakProxy;
struct ThunkInfo;
class Value {
    unsigned flags;
    WeakProxy* weakProxy;
    struct VU {
        union { Object* object; const ThunkInfo* thunk; unsigned index; } first;
        union { Object* receiver; const Traits* traits; } second;
    } value;
public:
    enum KindType {
        kThunk = 5, kVTableInd = 7, kObject = 12, kFunction = 14,
        kThunkFunction, kThunkClosure, kVTableClosure
    };
    KindType GetKind() const { return static_cast<KindType>(flags & 31); }
    Object* GetObject() const { return value.first.object; }
    void Assign(const Value&);
};
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool CoerceValue(const Value&, Value&) const;
};
class Function : public Traits {
public:
    bool CoerceValue(const Value&, Value&) const;
};

// src: PC_PDB_2019 0x1421823a0
bool Function::CoerceValue(const Value& input, Value& result) const
{
    switch (input.GetKind()) {
    case Value::kObject: {
        const Object* object = input.GetObject();
        if (!object || object->GetTraits().GetTraitsType() != traitsFunction ||
            !object->GetTraits().IsInstanceTraits())
            break;
    }
    case Value::kThunk:
    case Value::kVTableInd:
    case Value::kFunction:
    case Value::kThunkFunction:
    case Value::kThunkClosure:
    case Value::kVTableClosure:
        result.Assign(input);
        return true;
    }
    return Traits::CoerceValue(input, result);
}
}}}}
}   // namespace f4m_1421823a0

// @f4 0x142182410
namespace f4m_142182410 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                              // +0x00
};

namespace ClassTraits
{
namespace fl
{
class Number
{
public:
    bool CoerceValue(const Value& value, Value& result) const;
};
}
}
}
}
}

extern "C" void* FUN_1420872e0(const void* apValue, void* apCheckResult, double* apDouble);
extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x142182410
bool Scaleform::GFx::AS3::ClassTraits::fl::Number::CoerceValue(
    const Scaleform::GFx::AS3::Value& value, Scaleform::GFx::AS3::Value& result) const
{
    double dValue;
    CheckResult check;
    if (*reinterpret_cast<unsigned char*>(FUN_1420872e0(&value, &check, &dValue)) != 0)
    {
        const double dSaved = dValue;
        if ((result.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&result);
            else
                FUN_1420c6890(&result);
        }
        result.Flags &= 0xffffffe4;
        result.Flags |= 4;
        Scaleform::GFx::AS3::Value::VU temp;
        temp.dValue = dSaved;
        result.value = temp;
        return true;
    }
    return false;
}
}   // namespace f4m_142182410

// @f4 0x142182490
namespace f4m_142182490 {
struct CheckResult {
    bool success;
    CheckResult(bool ok) : success(ok) {}
    operator bool() const { return success; }
};
struct Payload {
    union { int32_t integer; void* object; } first;
    void* second;
    Payload(int32_t value) { first.integer = value; }
};
struct Value {
    uint32_t flags;
    void* weakProxy;
    Payload payload;
    CheckResult FUN_142087060(int32_t& converted) const;
    void FUN_1420c6b30();
    void FUN_1420c6890();
    enum Kind { Undefined, LastSimple = 9 };
    Kind kind() const { return static_cast<Kind>(flags & 31); }
    void setInt(int32_t number) {
        const uint32_t state = flags;
        if (kind() > LastSimple) {
            if ((static_cast<uint8_t>(state >> 9) & 1) != 0)
                FUN_1420c6b30();
            else
                FUN_1420c6890();
        }
        flags = (flags & ~31u) | 2;
        payload = Payload(number);
    }
};
struct IntTraits { bool FUN_142182490(const Value&, Value&) const; };

bool IntTraits::FUN_142182490(const Value& value, Value& result) const {
    int32_t number;
    if (value.FUN_142087060(number)) {
        result.setInt(number);
        return true;
    }
    return false;
}
}   // namespace f4m_142182490

// @f4 0x142182510
namespace f4m_142182510 {
// src: PC_PDB_2019 0x142182510

extern "C" void FUN_1420c6890(void*);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    bool Ok;
    operator bool() const { return Ok; }
};

class Value {
public:
    union VU {
        uint32_t VUInt;
        uint64_t v[2];
        VU() {}
        VU(uint32_t u) : VUInt(u) {}
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    CheckResult Convert2UInt32(unsigned long& r) const;

    int GetKind() const { return Flags & 0x1f; }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void SetUInt(uint32_t v) {
        Release();
        Flags = (Flags & 0xffffffe3) | 3;
        value = VU(v);
    }
};

namespace ClassTraits {
namespace fl {

class uint {
public:
    bool CoerceValue(const Value& value, Value& result) const;
};

bool uint::CoerceValue(const Value& value, Value& result) const
{
    unsigned long r;
    if (value.Convert2UInt32(r)) {
        result.SetUInt(r);
        return true;
    }
    return false;
}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142182510

// @f4 0x142182760
namespace f4m_142182760 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform (String)
    class String
    {
    public:
        static int CompareNoCase(const char* a, const char* b);
    };

    namespace GFx
    {
        // src: Scaleform (ASStringNode)
        struct ASStringNode
        {
            const char* pData;      // 00
        };

        // src: Scaleform (ASConstString)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetLength() const;
            int LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const;
            int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const
            {
                return LocaleCompare_CaseCheck(str.ToCStr(), str.GetLength(), caseSensitive);
            }

            ASStringNode* pNode;    // 00
        };

        // src: Scaleform (ASString)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            namespace Impl
            {
                // src: PC_PDB_2019 (CompareAsString)
                class CompareAsString
                {
                public:
                    int Compare(const ASString& a, const ASString& b) const;

                    const bool Desc;                // 00
                    const bool CaseInsensitive;     // 01
                    const bool UseLocale;           // 02
                };

                // src: PC_PDB_2019 0x142182760
                int CompareAsString::Compare(const ASString& a, const ASString& b) const
                {
                    if (UseLocale)
                    {
                        if (Desc)
                            return b.LocaleCompare_CaseCheck(a, !CaseInsensitive);
                        return a.LocaleCompare_CaseCheck(b, !CaseInsensitive);
                    }

                    int result;
                    if (CaseInsensitive)
                        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
                    else
                        result = strcmp(a.ToCStr(), b.ToCStr());
                    return Desc ? -result : result;
                }
            }
        }
    }
}
}   // namespace f4m_142182760
