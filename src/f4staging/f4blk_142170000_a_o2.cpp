// src/f4staging/f4blk_142170000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14217a440
namespace f4m_14217a440 {
extern "C" double FUN_1421ae900();

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Date {
public:
    char pad0[64];
    int LocalTZA;
    bool UseDST;
    double TimeValue;

    void AS3setTime(double& result, double millisecond);
};

static inline double TimeClip(double t) {
    union {
        double d;
        unsigned __int64 u;
    } u;
    u.d = t;
    if ((u.u & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL || fabs(t) > 8.64e15) {
        return FUN_1421ae900();
    }
    return t > 0.0 ? floor(t) : ceil(t);
}

// src: PC_PDB_2019 0x14217a440
void Date::AS3setTime(double& result, double millisecond) {
    TimeValue = TimeClip(millisecond);
    UseDST = false;
    result = TimeValue;
}

}
}
}
}
}
}   // namespace f4m_14217a440

// @f4 0x14217a4c0
namespace f4m_14217a4c0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DATE_ENTRY_DATE = 2
    };
    void applyDateArgs(Value& result, unsigned int count, Value const* const args, DateEntry entry, double value);
};

} } } } }

void FUN_14217a4c0(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& result, unsigned int count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(result, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DATE_ENTRY_DATE, 0.0);
}
}   // namespace f4m_14217a4c0

// @f4 0x14217a4e0
namespace f4m_14217a4e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

namespace Instances { namespace fl {

class Date {
public:
    enum DateEntry {
        DateEntryUnknown000 = 0
    };

    void applyDateArgs(Value& value, uint32_t count, Value const* const args, DateEntry entry, double seconds);
};

} } } } }

void FUN_14217a4e0(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, uint32_t count, Scaleform::GFx::AS3::Value const* const args)
{
    object->applyDateArgs(value, count, args, Scaleform::GFx::AS3::Instances::fl::Date::DateEntryUnknown000, 0.0);
}
}   // namespace f4m_14217a4e0

// @f4 0x14217a500
namespace f4m_14217a500 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void FUN_14217a500(Value& result, unsigned int argc, Value const* argv);

private:
    void FUN_1421a41d0(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a500
void Scaleform::GFx::AS3::Instances::fl::Date::FUN_14217a500(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    FUN_1421a41d0(result, argc, argv, 0, 0.0);
}
}   // namespace f4m_14217a500

// @f4 0x14217a520
namespace f4m_14217a520 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void FUN_14217a520(Value& result, unsigned int argc, Value const* argv);

private:
    void FUN_1421a41d0(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a520
void Scaleform::GFx::AS3::Instances::fl::Date::FUN_14217a520(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    FUN_1421a41d0(result, argc, argv, 3, 0.0);
}
}   // namespace f4m_14217a520

// @f4 0x14217a540
namespace f4m_14217a540 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
namespace Instances {
namespace fl {
class Date {
public:
    enum TimeEntry {
        unknown1 = 1
    };
    void applyTimeArgs(class Value& value, unsigned int count, class Value const* const source, enum TimeEntry entry, double seconds);
};
}
}
}
}
}

void FUN_14217a540(Scaleform::GFx::AS3::Instances::fl::Date* object, Scaleform::GFx::AS3::Value& value, unsigned int count, Scaleform::GFx::AS3::Value const* const source)
{
    object->applyTimeArgs(value, count, source, Scaleform::GFx::AS3::Instances::fl::Date::unknown1, 0.0);
}
}   // namespace f4m_14217a540

// @f4 0x14217a560
namespace f4m_14217a560 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Value
{
};

// The AS3 Date class; the argument appliers do the work.
class Date
{
public:
    void FUN_14217a560(Value& result, unsigned int argc, Value const* argv);

private:
    void FUN_1421a3fa0(Value& result, unsigned int argc, Value const* argv, int entry, double value);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14217a560
void Scaleform::GFx::AS3::Instances::fl::Date::FUN_14217a560(
    Scaleform::GFx::AS3::Instances::fl::Value& result, unsigned int argc, Scaleform::GFx::AS3::Instances::fl::Value const* argv)
{
    FUN_1421a3fa0(result, argc, argv, 1, 0.0);
}
}   // namespace f4m_14217a560

// @f4 0x14217a580
namespace f4m_14217a580 {
// src: PC_PDB_2019 0x14217a580

void FUN_1421a41d0(void* apThis, void* apResult, unsigned int auiArgCount, const void* apArgs, int aiTimeEntry, double aValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Date
{
public:
    void AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs);
};

void Date::AS3setUTCSeconds(void* apResult, unsigned int auiArgCount, const void* apArgs)
{
    FUN_1421a41d0(this, apResult, auiArgCount, apArgs, 2, 0.0);
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217a580

// @f4 0x14217a880
namespace f4m_14217a880 {
// Scaleform GFx AS3 array support. The shared headers do not declare these GFx classes yet, so the
// members this function touches are declared here.

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

// Frees the object kept alive by a strong reference (not bound by a name in the shared symbols).
void FUN_1420c6890(Value* value);

// An AS3 value: the type tag and the value flags share Flags, the payload follows it.
class Value
{
public:
    // The value's type, in the low five bits of Flags.
    enum Type
    {
        T_Undefined = 0,
        T_Class = 9                 // the last type that does not own a reference
    };

    enum
    {
        TypeMask = 0x1f,
        WeakRefShift = 9            // the value holds a weak reference to an object
    };

    // Drops the value it holds and leaves it undefined.
    void SetUndefined()
    {
        Release();
        Flags &= ~TypeMask;
    }

    void Assign(const Value& other);

    Type GetType() const { return (Type)(Flags & TypeMask); }

    // True when the value refers to its object weakly.
    bool IsWeakRef() const { return bool((Flags >> WeakRefShift) & 1); }

    uint32_t Flags;                 // 0x00 the type and the flags
    void*    Bonus;                 // 0x08
    uint64_t value[2];              // 0x10

private:
    // Drops the reference an object type holds.
    void Release()
    {
        if (GetType() > T_Class)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void ReleaseWeakRef();
};

namespace Impl {

class ValueArray;

// Removes one element of a value array (bound to the original address by its placeholder name).
void FUN_14219b4f0(ValueArray* array, uint64_t index);

// The dense element storage of a sparse array: the heap block, its element count and its capacity.
class ValueArray
{
public:
    uint64_t GetSize() const { return Size; }

    Scaleform::GFx::AS3::Value* pData;  // 0x00
    uint64_t Size;                      // 0x08
    uint64_t Capacity;                  // 0x10
};

// The storage an AS3 array instance keeps its elements in: a count, the hash table for the sparse
// indexes and the array of the values themselves.
class SparseArray
{
public:
    uint64_t GetSize() const { return Size; }
    const Scaleform::GFx::AS3::Value& At(uint64_t index) const;

    void RemoveAt(uint64_t index)
    {
        if (Size != 0)
        {
            if (index < Values.GetSize())
                FUN_14219b4f0(&Values, index);
            CutHash(index, 1, 0);
            Optimize();
            Size--;
        }
    }

private:
    void CutHash(uint64_t index, uint64_t count, SparseArray* pArray);
    void Optimize();

    uint64_t  Size;                     // 0x00 the number of elements
    uint8_t   HashStorage[0x30];        // 0x08 the hash table of the sparse indexes
    ValueArray Values;                  // 0x38 the dense elements
};

} // namespace Impl

namespace Instances {
namespace fl {

// The base of every AS3 object; only its size matters to the array, whose storage follows it.
class Object
{
public:
    uint8_t InstanceStorage[0x40];
};

// An AS3 Array instance and the storage of its elements.
class Array : public Object
{
public:
    void AS3shift(Scaleform::GFx::AS3::Value& result);

private:
    Scaleform::GFx::AS3::Impl::SparseArray SA;   // 0x40
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// Removes and returns the first element of the array, or returns undefined when the array is empty.
// src: PC_PDB_2019 0x14217a880
void Scaleform::GFx::AS3::Instances::fl::Array::AS3shift(Scaleform::GFx::AS3::Value& result)
{
    if (SA.GetSize() == 0)
    {
        result.SetUndefined();
        return;
    }

    result.Assign(SA.At(0));
    SA.RemoveAt(0);
}
}   // namespace f4m_14217a880
