// src/f4staging/f4blk_1422c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c8340
namespace f4m_1422c8340 {
extern "C" int32_t DAT_146581628;
extern "C" void (*DAT_146581620)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c8340(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581620(DAT_146581628 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c8340

// @f4 0x1422c8360
namespace f4m_1422c8360 {
extern "C" int32_t DAT_146581638;
extern "C" void (*DAT_146581630)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422c8360(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146581630(DAT_146581638 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422c8360

// @f4 0x1422c8700
namespace f4m_1422c8700 {
struct Record_1422c8700
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int FUN_1422c8700(const Record_1422c8700* record)
{
    return record->value;
}
}   // namespace f4m_1422c8700

// @f4 0x1422c8710
namespace f4m_1422c8710 {
struct Record_1422c8710
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int FUN_1422c8710(const Record_1422c8710* record)
{
    return record->value;
}
}   // namespace f4m_1422c8710

// @f4 0x1422c8720
namespace f4m_1422c8720 {
struct Record_1422c8720
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int FUN_1422c8720(const Record_1422c8720* record)
{
    return record->value;
}
}   // namespace f4m_1422c8720

// @f4 0x1422c8730
namespace f4m_1422c8730 {
struct Record_1422c8730
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int FUN_1422c8730(const Record_1422c8730* record)
{
    return record->value;
}
}   // namespace f4m_1422c8730

// @f4 0x1422c8740
namespace f4m_1422c8740 {
struct Record_1422c8740
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int FUN_1422c8740(const Record_1422c8740* record)
{
    return record->value;
}
}   // namespace f4m_1422c8740

// @f4 0x1422c8750
namespace f4m_1422c8750 {
// FUN_1422c8750: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c8750(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8750

// @f4 0x1422c8760
namespace f4m_1422c8760 {
// FUN_1422c8760: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c8760(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8760

// @f4 0x1422c8770
namespace f4m_1422c8770 {
// FUN_1422c8770: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c8770(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8770

// @f4 0x1422c8780
namespace f4m_1422c8780 {
// FUN_1422c8780: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c8780(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8780

// @f4 0x1422c8790
namespace f4m_1422c8790 {
// FUN_1422c8790: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c8790(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c8790

// @f4 0x1422c87a0
namespace f4m_1422c87a0 {
// FUN_1422c87a0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c87a0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87a0

// @f4 0x1422c87b0
namespace f4m_1422c87b0 {
// FUN_1422c87b0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c87b0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87b0

// @f4 0x1422c87c0
namespace f4m_1422c87c0 {
// FUN_1422c87c0: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t FUN_1422c87c0(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_1422c87c0

// @f4 0x1422c87d0
namespace f4m_1422c87d0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_1422c87d0();
};

int BGSActionData::FUN_1422c87d0() {
    return 0;
}
}   // namespace f4m_1422c87d0

// @f4 0x1422c87e0
namespace f4m_1422c87e0 {
float FUN_1422c87e0()
{
    return 0.0f;
}
}   // namespace f4m_1422c87e0

// @f4 0x1422c87f0
namespace f4m_1422c87f0 {
// src: PC_PDB_2019 0x1422c87f0
//
// VectorBase<Ptr<ASStringNode>>::GetDefaultValue: the default value of a string
// vector is the string the traits' manager keeps, handed out with a reference
// taken on it.

namespace Scaleform
{
class ASStringNode
{
};

template <class T>
class Ptr
{
public:
	Ptr(T* p) : pObject(p)
	{
		if (pObject)
			++*(long*)((char*)pObject + 0x18);
	}

	T* pObject;
};

namespace GFx
{
namespace AS3
{
template <typename T>
class VectorBase
{
public:
	T GetDefaultValue() const;
};

template <typename T>
T VectorBase<T>::GetDefaultValue() const
{
	void* pTraits = *(void* const*)((const char*)this + 0x10);
	void* pGlobals = *(void* const*)((const char*)pTraits + 0x10);
	unsigned char* pManager = *(unsigned char* const*)((const char*)pGlobals + 0x208);
	return T((ASStringNode*)(pManager + 0x68));
}

template Ptr<ASStringNode> VectorBase<Ptr<ASStringNode> >::GetDefaultValue() const;
}
}
}
}   // namespace f4m_1422c87f0

// @f4 0x1422c8810
namespace f4m_1422c8810 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus) {
        value = o.value;
        if (o.IsRefCounted())
            o.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    struct { void* p1; void* p2; } value;
};
class ArrayBase { public: uint64_t a, b, c; };
template <class T>
class VectorBase : public ArrayBase {
public:
    Value GetDefaultValue() const;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c8810
template <>
Value VectorBase<Value>::GetDefaultValue() const {
    return Value::GetNull();
}
}   // namespace f4m_1422c8810

// @f4 0x1422c8870
namespace f4m_1422c8870 {
// src: PC_PDB_2019 0x1422c8870
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty
// Forwards the lookup of a dynamic vector property to the vector base member.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

        private:
            // The vtable pointer and the Object base of the instance precede the
            // vector base member.
            unsigned char m_inheritedState[0x38];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    V.GetDynamicProperty(ind, value);
}
}   // namespace f4m_1422c8870

// @f4 0x1422c8890
namespace f4m_1422c8890 {
// src: PC_PDB_2019 0x1422c8890
// Forwards the lookup of a dynamic vector property to the vector base member.
// This address is the twin of the neighbouring vector getters, whose symbol name it
// shares in the pack; the placeholder name keeps the unit's symbols distinct.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        struct VectorInstance
        {
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void FUN_1422c8890(Scaleform::GFx::AS3::Instances::fl_vec::VectorInstance* self, Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    self->V.GetDynamicProperty(ind, value);
}
}   // namespace f4m_1422c8890

// @f4 0x1422c88b0
namespace f4m_1422c88b0 {
// src: PC_PDB_2019 0x1422c88b0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty(
	Scaleform::GFx::AS3::AbsoluteIndex a_ind, Scaleform::GFx::AS3::Value& a_value)
{
	V.GetDynamicProperty(a_ind, a_value);
}
}   // namespace f4m_1422c88b0

// @f4 0x1422c88d0
namespace f4m_1422c88d0 {
// src: PC_PDB_2019 0x1422c88d0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::FUN_1422c88d0:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void FUN_1422c88d0(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void FUN_1422c88d0(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::FUN_1422c88d0(
	Scaleform::GFx::AS3::AbsoluteIndex a_ind, Scaleform::GFx::AS3::Value& a_value)
{
	V.FUN_1422c88d0(a_ind, a_value);
}
}   // namespace f4m_1422c88d0

// @f4 0x1422c88f0
namespace f4m_1422c88f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class AbsoluteIndex {
public:
    __int64 Index;
};

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

template <typename T>
class VectorBase {
public:
    virtual ~VectorBase();
    virtual void vfn1();
    virtual void Get(AbsoluteIndex ind, Value& v);
};

namespace Instances {
namespace fl_vec {

class Vector_uint {
public:
    uint8_t pad08[0x38];
    VectorBase<unsigned long> V;

    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

// src: PC_PDB_2019 0x1422c88f0
void Vector_uint::GetDynamicProperty(AbsoluteIndex ind, Value& value) {
    V.Get(ind, value);
}

}
}
}
}
}
}   // namespace f4m_1422c88f0

// @f4 0x1422c8970
namespace f4m_1422c8970 {
extern uint64_t FUN_1420a3bb0(uint64_t);

uint64_t FUN_1422c8970(int64_t argument1)
{
  int64_t value1;

  value1 = FUN_1420a3bb0((uint64_t)(*(uint64_t *)(argument1 + 0x28)));
  return *(uint64_t *)(*(int64_t *)(value1 + 0x28) + 0xd0);
}
}   // namespace f4m_1422c8970

// @f4 0x1422c8990
namespace f4m_1422c8990 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAbcFile;

namespace ClassTraits { namespace fl_vec {

struct Traits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual VMAbcFile* unknown038();
};

struct Vector_object
{
    uint8_t unknown000[0xd0];
    Traits* enclosedClassTraits;
};

VMAbcFile* FUN_1422c8990(const Vector_object* object)
{
    Traits* enclosedClassTraits = object->enclosedClassTraits;
    if (enclosedClassTraits != nullptr)
        return enclosedClassTraits->unknown038();
    return nullptr;
}

} } } } }
}   // namespace f4m_1422c8990

// @f4 0x1422c89b0
namespace f4m_1422c89b0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const = 0;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c89b0
AbsoluteIndex ArrayBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned int size = GetSize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex();
    }
    else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
    {
        AbsoluteIndex next = { ind.Get() + 1 };
        return next;
    }
    AbsoluteIndex invalid = { -1 };
    return invalid;
}

} } }
}   // namespace f4m_1422c89b0

// @f4 0x1422c8a10
namespace f4m_1422c8a10 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a10
AbsoluteIndex Vector_String::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a10

// @f4 0x1422c8a80
namespace f4m_1422c8a80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a80
AbsoluteIndex Vector_double::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8a80

// @f4 0x1422c8af0
namespace f4m_1422c8af0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8af0
AbsoluteIndex Vector_int::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8af0

// @f4 0x1422c8b60
namespace f4m_1422c8b60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_object
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8b60
AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8b60

// @f4 0x1422c8bd0
namespace f4m_1422c8bd0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_uint
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8bd0
AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace f4m_1422c8bd0

// @f4 0x1422c8c40
namespace f4m_1422c8c40 {
// src: PC_PDB_2019 0x1422c8c40
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex_1422c8c40(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex_1422c8c40(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace f4m_1422c8c40

// @f4 0x1422c8cb0
namespace f4m_1422c8cb0 {
// src: PC_PDB_2019 0x1422c8cb0

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace f4m_1422c8cb0

// @f4 0x1422c8d20
namespace f4m_1422c8d20 {
// src: PC_PDB_2019 0x1422c8d20


namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances {
namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
} // namespace fl

namespace fl_vec {

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const;
};

class Vector_int : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<long> V;

    inline AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned long size = V.GetArraySize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex(0);
            return AbsoluteIndex(-1);
        }
        int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
        if (b)
            return AbsoluteIndex(ind.Get() + 1);
        return AbsoluteIndex(-1);
    }

    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8d20
GlobalSlotIndex Vector_int::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c8d20

// @f4 0x1422c8d90
namespace f4m_1422c8d90 {
namespace Scaleform { namespace GFx { namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances { namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
}}

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const { return 0; }
};

class Value {};

namespace Instances { namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<Value> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

// src: PC_PDB_2019 0x1422c8d90
GlobalSlotIndex Vector_object::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

}} // namespace Instances::fl_vec
}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_1422c8d90

// @f4 0x1422c8e00
namespace f4m_1422c8e00 {
#pragma warning(disable: 4806)

// src: PC_PDB_2019 0x1422c8e00

namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef uint32_t UInt32;

class AbsoluteIndex;

class GlobalSlotIndex
{
public:
    unsigned long Index;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
    bool IsValid() const { return Index != 0; }
};

class AbsoluteIndex
{
public:
    SPInt Index;

    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

template <typename T>
class VectorBase
{
public:
    virtual ~VectorBase();
    virtual unsigned long GetArraySize() const;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[56];
};
} // namespace fl

namespace fl_vec {

class Vector_uint : public Instances::fl::Object
{
public:
    VectorBase<unsigned long> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

GlobalSlotIndex Vector_uint::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422c8e00

// @f4 0x1422c8e70
namespace f4m_1422c8e70 {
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
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* apValue);
extern "C" void FUN_1420c6b30(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c8e70
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                FUN_1420c6b30(&name);
            else
                FUN_1420c6890(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            FUN_1420c6b30(&name);
        else
            FUN_1420c6890(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace f4m_1422c8e70

// @f4 0x1422c8f00
namespace f4m_1422c8f00 {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f00
void Vector_double::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace f4m_1422c8f00

// @f4 0x1422c8f90
namespace f4m_1422c8f90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void ReleaseInternal_FUN_1420c6890();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal_FUN_1420c6890();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f90
void Vector_int::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace f4m_1422c8f90
