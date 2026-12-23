// src/f4staging/f4blk_1418d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x1418d2460
namespace f4m_1418d2460 {
// src: PC_PDB_2019 0x1418d2460  hkbVariableValue::get<short>
struct hkbVariableValue
{
    uint8_t value;            // 0x00
    unsigned short get() const;
};

unsigned short hkbVariableValue::get() const
{
    return value;
}
}   // namespace f4m_1418d2460

// @f4 0x1418d2470
namespace f4m_1418d2470 {
// src: PC_PDB_2019 0x1418d2470  hkbVariableValue::FUN_1418d2470<short>
struct hkbVariableValue
{
    uint16_t value;           // 0x00
    unsigned short FUN_1418d2470() const;
};

unsigned short hkbVariableValue::FUN_1418d2470() const
{
    return value;
}
}   // namespace f4m_1418d2470

// @f4 0x1418d2480
namespace f4m_1418d2480 {
class hkbVariableValue { public: int value; template<class T> void set(T input); };
// src: PC_PDB_2019 0x1418d2480
template<> void hkbVariableValue::set<short>(short input) { value = static_cast<signed char>(input); }
}   // namespace f4m_1418d2480

// @f4 0x1418d2490
namespace f4m_1418d2490 {
struct Obj_1418d2490 { int f; void FUN_1418d2490(short v); };
void Obj_1418d2490::FUN_1418d2490(short v) { f = v; }
}   // namespace f4m_1418d2490

// @f4 0x1418d24a0
namespace f4m_1418d24a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkRefVariant
{
    uint8_t unknown000[8];
};

struct hkbVariableValueSet
{
    uint8_t unknown000[0x10];
    int32_t* unknown010;
    uint8_t unknown018[0x18];
    hkRefVariant* unknown030;
};

hkRefVariant& FUN_1418d24a0(hkbVariableValueSet* object, int index)
{
    int32_t* values = object->unknown010;
    uint64_t offset = (uint64_t)(int64_t)values[index];
    return object->unknown030[offset];
}
}   // namespace f4m_1418d24a0

// @f4 0x1418d24c0
namespace f4m_1418d24c0 {
// Havok flag word over an enum, stored in a storage type.
template <class BITS, class STORAGE>
class hkFlags
{
public:
    unsigned int anyIsSet(STORAGE mask) const;

    STORAGE m_storage;
};

class hkbVariableBindingSet
{
public:
    struct Binding
    {
        enum InternalBindingFlags
        {
            FLAG_NONE = 0
        };
    };
};

// src: PC_PDB_2019 0x1418d24c0
// Nonzero when any bit of mask is set.
template <>
unsigned int hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags, signed char>::anyIsSet(signed char mask) const
{
    return m_storage & mask;
}
}   // namespace f4m_1418d24c0

// @f4 0x1418d24d0
namespace f4m_1418d24d0 {
// src: PC_PDB_2019 0x1418d24d0  hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter
struct hkbVariableBindingSetUtils
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkbVariableBindingSetUtils::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1418d24d0

// @f4 0x1418d24e0
namespace f4m_1418d24e0 {
// src: PC_PDB_2019 0x1418d24e0  hkbVariableInfo* hkArrayBase<hkbVariableInfo>::begin()
struct FUN_1418d24e0
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_1418d24e0::getPtr() const
{
    return ptr;
}
}   // namespace f4m_1418d24e0

// @f4 0x1418d24f0
namespace f4m_1418d24f0 {
// src: PC_PDB_2019 0x1418d24f0  static signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char,int>::convert(int* member)
struct FUN_1418d24f0
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int FUN_1418d24f0::get() const
{
    return value;
}
}   // namespace f4m_1418d24f0

// @f4 0x1418d2500
namespace f4m_1418d2500 {
// src: PC_PDB_2019 0x1418d2500  static signed char hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<signed char,short>::convert(short* member)
struct FUN_1418d2500
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int FUN_1418d2500::get() const
{
    return value;
}
}   // namespace f4m_1418d2500

// @f4 0x1418d2510
namespace f4m_1418d2510 {
// src: PC_PDB_2019 0x1418d2510  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,signed char>::convert(signed char* member)
struct FUN_1418d2510
{
    uint8_t value;            // 0x00
    unsigned int get() const;
};

unsigned int FUN_1418d2510::get() const
{
    return value;
}
}   // namespace f4m_1418d2510

// @f4 0x1418d2520
namespace f4m_1418d2520 {
signed char FUN_1418d2520(float* m) { return (signed char)*m; }
}   // namespace f4m_1418d2520

// @f4 0x1418d2530
namespace f4m_1418d2530 {
// src: PC_PDB_2019 0x1418d2530  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,int>::convert(int* member)
struct FUN_1418d2530
{
    int8_t value;             // 0x00
    int get() const;
};

int FUN_1418d2530::get() const
{
    return value;
}
}   // namespace f4m_1418d2530

// @f4 0x1418d2540
namespace f4m_1418d2540 {
// src: PC_PDB_2019 0x1418d2540  static short hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<short,short>::convert(short* member)
struct FUN_1418d2540
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int FUN_1418d2540::get() const
{
    return value;
}
}   // namespace f4m_1418d2540

// @f4 0x1418d2550
namespace f4m_1418d2550 {
// src: PC_PDB_2019 0x1418d2550  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,signed char>::convert(signed char* member)
struct FUN_1418d2550
{
    uint16_t value;           // 0x00
    unsigned int get() const;
};

unsigned int FUN_1418d2550::get() const
{
    return value;
}
}   // namespace f4m_1418d2550

// @f4 0x1418d2560
namespace f4m_1418d2560 {
signed char FUN_1418d2560(float* m) { return (signed char)*m; }
}   // namespace f4m_1418d2560

// @f4 0x1418d2570
namespace f4m_1418d2570 {
// src: PC_PDB_2019 0x1418d2570  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,short>::convert(short* member)
struct FUN_1418d2570
{
    int8_t value;             // 0x00
    int get() const;
};

int FUN_1418d2570::get() const
{
    return value;
}
}   // namespace f4m_1418d2570

// @f4 0x1418d2580
namespace f4m_1418d2580 {
// src: PC_PDB_2019 0x1418d2580  static int hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int,short>::convert(short* member)
struct FUN_1418d2580
{
    int16_t value;            // 0x00
    int get() const;
};

int FUN_1418d2580::get() const
{
    return value;
}
}   // namespace f4m_1418d2580

// @f4 0x1418d2590
namespace f4m_1418d2590 {
// src: PC_PDB_2019 (hkbVariableBindingSetUtils), 1 byte
class hkbVariableBindingSetUtils {
public:
    // src: PC_PDB_2019 (MemberTypeToVariableTypeConverter<MemberType,VariableType>)
    template <class MemberType, class VariableType>
    class MemberTypeToVariableTypeConverter {
    public:
        static VariableType convert(MemberType* apMember)
        {
            return *apMember;
        }
    };
};

typedef hkbVariableBindingSetUtils::MemberTypeToVariableTypeConverter<int, int> IntToIntConverter;

// Taking the address emits the conversion out of line.
// src: PC_PDB_2019 0x1418d2590
int (*g_pfnConvertIntToInt)(int*) = &IntToIntConverter::convert;
}   // namespace f4m_1418d2590

// @f4 0x1418d25a0
namespace f4m_1418d25a0 {
signed char FUN_1418d25a0(float* m) { return (signed char)*m; }
}   // namespace f4m_1418d25a0

// @f4 0x1418d25b0
namespace f4m_1418d25b0 {
float FUN_1418d25b0(const int8_t* value)
{
    return (float)*value;
}
}   // namespace f4m_1418d25b0

// @f4 0x1418d25c0
namespace f4m_1418d25c0 {
float FUN_1418d25c0(const int16_t* value)
{
    return (float)*value;
}
}   // namespace f4m_1418d25c0

// @f4 0x1418d25d0
namespace f4m_1418d25d0 {
// Converts the int the pointer refers to into the low lane of a float vector.
__m128 FUN_1418d25d0(const int* value)
{
    return _mm_cvtepi32_ps(_mm_cvtsi32_si128(*value));
}
}   // namespace f4m_1418d25d0

// @f4 0x1418d25e0
namespace f4m_1418d25e0 {
// Returns the float stored at the start of the given object.
float FUN_1418d25e0(const float* value)
{
    return *value;
}
}   // namespace f4m_1418d25e0

// @f4 0x1418d25f0
namespace f4m_1418d25f0 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};


bool FUN_1418d25f0(Object* apArg1)
{
    return (apArg1->m0 != 0);
}
}   // namespace f4m_1418d25f0

// @f4 0x1418d2600
namespace f4m_1418d2600 {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


bool FUN_1418d2600(Object* apArg1)
{
    return (apArg1->m0 != 0);
}
}   // namespace f4m_1418d2600

// @f4 0x1418d2610
namespace f4m_1418d2610 {
struct Object;

struct Object
{
    int m0; // +0x0
};


bool FUN_1418d2610(Object* apArg1)
{
    return (apArg1->m0 != 0);
}
}   // namespace f4m_1418d2610

// @f4 0x1418d2630
namespace f4m_1418d2630 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Binding
{
    signed char variableIndex;
    uint8_t unknown001[0x3];
    signed char memberValue;
    uint8_t unknown005[0x3];
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    Binding* bindings;
    uint8_t unknown038[0x8];
    int32_t bindingCount;
};

struct hkbVariableValue
{
    uint32_t memberValue;
};

void FUN_1418d2630(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, const bool reverse)
{
    if (reverse)
    {
        Binding* bindings = syncVariableSetup.bindings;
        signed char result = *memberDataPtr;
        if (bindings != NULL && variableIndex < syncVariableSetup.bindingCount)
        {
            Binding& binding = bindings[variableIndex];
            signed char lower = binding.variableIndex;
            signed char upper = binding.memberValue;
            if (result < lower)
                result = lower;
            else if (result > upper)
                result = upper;
        }
        value.memberValue = result;
    }
    else
    {
        *memberDataPtr = static_cast<signed char>(value.memberValue);
    }
}
}   // namespace f4m_1418d2630

// @f4 0x1418d2680
namespace f4m_1418d2680 {
struct TableEntry_1418d2680
{
    uint8_t minValue;               
    uint8_t unk01;                  
    uint8_t unk02;                  
    uint8_t unk03;                  
    uint8_t maxValue;               
    uint8_t unk05;                  
    uint8_t unk06;                  
    uint8_t unk07;                  
};

struct Object_1418d2680
{
    uint8_t unk00[0x30];            
    TableEntry_1418d2680* entries;  
    uint64_t unk38;                 
    int32_t count;                  
};

void FUN_1418d2680(Object_1418d2680* object, int32_t* out, int32_t index, int16_t* buffer, bool readMode)
{
    if (readMode)
    {
        TableEntry_1418d2680* entries = object->entries;
        int8_t value = (int8_t)*(uint8_t*)buffer;
        if (entries != 0 && index < object->count)
        {
            int8_t minValue = (int8_t)entries[index].minValue;
            int8_t maxValue = (int8_t)entries[index].maxValue;
            if (value < minValue)
                value = minValue;
            else if (value > maxValue)
                value = maxValue;
        }
        *out = value;
    }
    else
    {
        *buffer = (int16_t)*(int8_t*)out;
    }
}
}   // namespace f4m_1418d2680

// @f4 0x1418d26d0
namespace f4m_1418d26d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct VariableRange
{
    uint8_t minValue;
    uint8_t unknown001[3];
    uint8_t maxValue;
    uint8_t unknown005[3];
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    VariableRange* ranges;
    uint8_t unknown038[0x8];
    int32_t rangeCount;
};

struct hkbVariableValue
{
    int32_t value;
};

void FUN_1418d26d0(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, int* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VariableRange* ranges = syncVariableSetup.ranges;
        uint8_t member = (uint8_t)*memberDataPtr;
        if (ranges && variableIndex < syncVariableSetup.rangeCount)
        {
            VariableRange& range = ranges[variableIndex];
            uint8_t minValue = range.minValue;
            uint8_t maxValue = range.maxValue;
            if ((int8_t)member < (int8_t)minValue)
            {
                member = minValue;
            }
            else
            {
                member = ((int8_t)member > (int8_t)maxValue) ? maxValue : member;
            }
        }
        value.value = (int8_t)member;
    }
    else
    {
        *memberDataPtr = (int8_t)value.value;
    }
}
}   // namespace f4m_1418d26d0

// @f4 0x1418d2720
namespace f4m_1418d2720 {
// src: PC_PDB_2019 0x1418d2720
class hkbVariableValue
{
public:
    template <typename T> T get() const { return *(const T*)&m_value; }
    template <typename T> void set(T v) { m_value = v; }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

struct hkbSyncVariableSetup
{
    void* m_variableValues;
    void* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    void* m_variableInfos;
    void* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier
    {
    public:
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse);
    };
};

template <typename VAR_TYPE, typename MEMBER_TYPE>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VAR_TYPE, MEMBER_TYPE>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VAR_TYPE v = (VAR_TYPE)*memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            VAR_TYPE lo = syncVariableSetup.m_variableBounds[variableIndex].m_min.get<VAR_TYPE>();
            VAR_TYPE hi = syncVariableSetup.m_variableBounds[variableIndex].m_max.get<VAR_TYPE>();
            if (v < lo)
                v = lo;
            else if (v > hi)
                v = hi;
        }
        value.set<VAR_TYPE>(v);
    }
    else
    {
        *memberDataPtr = (MEMBER_TYPE)value.get<VAR_TYPE>();
    }
}

template void hkbVariableBindingSetUtils::VariableToMemberCopier<signed char, float>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, float*, bool);
}   // namespace f4m_1418d2720

// @f4 0x1418d27c0
namespace f4m_1418d27c0 {
// src: PC_PDB_2019 0x1418d27c0

class hkbVariableValue
{
public:
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

struct hkbSyncVariableSetup
{
    void* m_variableValues;                 // +0x00
    void* m_characterPropertyValues;        // +0x08
    const int* m_variableIdMap;             // +0x10
    const int* m_characterPropertyIdMap;    // +0x18
    void* m_variableInfos;                  // +0x20
    void* m_characterPropertyInfos;         // +0x28
    hkbVariableBounds* m_variableBounds;    // +0x30
    void* m_variableBoundsArray;            // +0x38
    int m_numVariableBounds;                // +0x40
};

namespace hkbVariableBindingSetUtils {

template<typename VariableType, typename MemberType>
class VariableToMemberCopier
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex,
        MemberType* memberDataPtr, bool reverse);
};

template<typename VariableType, typename MemberType>
void VariableToMemberCopier<VariableType, MemberType>::copy(hkbSyncVariableSetup& syncVariableSetup,
    hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VariableType v = static_cast<VariableType>(*memberDataPtr);
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numVariableBounds)
        {
            const VariableType minValue = static_cast<VariableType>(syncVariableSetup.m_variableBounds[variableIndex].m_min.m_value);
            const VariableType maxValue = static_cast<VariableType>(syncVariableSetup.m_variableBounds[variableIndex].m_max.m_value);
            if (v < minValue)
                v = minValue;
            else if (v > maxValue)
                v = maxValue;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = static_cast<MemberType>(value.m_value);
    }
}

template void VariableToMemberCopier<short, signed char>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, signed char*, bool);

}
}   // namespace f4m_1418d27c0

// @f4 0x1418d2810
namespace f4m_1418d2810 {
struct FUN_1418d2810_Entry {
    uint16_t value;
    uint16_t pad02;
    uint16_t limit;
    uint16_t pad06;
};

struct FUN_1418d2810_Object {
    char pad00[0x30];
    FUN_1418d2810_Entry* entries;
    char pad38[8];
    int count;
};

void FUN_1418d2810(FUN_1418d2810_Object* obj, int* out, int index, uint16_t* value, bool flag)
{
    if (flag) {
        FUN_1418d2810_Entry* entries = obj->entries;
        uint16_t selected = *value;
        if (entries && index < obj->count) {
            FUN_1418d2810_Entry* entry = &entries[index];
            uint16_t low = entry->value;
            uint16_t high = entry->limit;
            if ((int16_t)selected < (int16_t)low)
                selected = low;
            else if ((int16_t)selected > (int16_t)high)
                selected = high;
        }
        *out = (int16_t)selected;
        return;
    }
    *value = (uint16_t)*out;
}
}   // namespace f4m_1418d2810

// @f4 0x1418d2860
namespace f4m_1418d2860 {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[2];
    uint16_t unknown004;
    uint8_t unknown006[2];
};

struct Object
{
    uint8_t unknown000[0x30];
    Entry* entries;
    uint8_t unknown038[8];
    int32_t count;
};

void FUN_1418d2860(Object* object, int32_t* out, int32_t index, int32_t* valuePtr, bool flag)
{
    if (flag)
    {
        Entry* entries = object->entries;
        uint16_t value = (uint16_t)*valuePtr;
        if (entries != NULL && index < object->count)
        {
            uint16_t low = entries[index].unknown000;
            uint16_t high = entries[index].unknown004;
            if ((int16_t)value < (int16_t)low)
                value = low;
            else if ((int16_t)value > (int16_t)high)
                value = high;
        }
        *out = (int16_t)value;
    }
    else
    {
        *valuePtr = (int16_t)*out;
    }
}
}   // namespace f4m_1418d2860

// @f4 0x1418d28b0
namespace f4m_1418d28b0 {
// src: PC_PDB_2019 0x1418d28b0
class hkbVariableValue
{
public:
    template <typename T> T get() const { return *(const T*)&m_value; }
    template <typename T> void set(T v) { m_value = v; }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

struct hkbSyncVariableSetup
{
    void* m_variableValues;
    void* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    void* m_variableInfos;
    void* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier
    {
    public:
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse);
    };
};

template <typename VAR_TYPE, typename MEMBER_TYPE>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VAR_TYPE, MEMBER_TYPE>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        VAR_TYPE v = (VAR_TYPE)*memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            VAR_TYPE lo = syncVariableSetup.m_variableBounds[variableIndex].m_min.get<VAR_TYPE>();
            VAR_TYPE hi = syncVariableSetup.m_variableBounds[variableIndex].m_max.get<VAR_TYPE>();
            if (v < lo)
                v = lo;
            else if (v > hi)
                v = hi;
        }
        value.set<VAR_TYPE>(v);
    }
    else
    {
        *memberDataPtr = (MEMBER_TYPE)value.get<VAR_TYPE>();
    }
}

template void hkbVariableBindingSetUtils::VariableToMemberCopier<short, float>::copy(hkbSyncVariableSetup&, hkbVariableValue&, int, float*, bool);
}   // namespace f4m_1418d28b0

// @f4 0x1418d2950
namespace f4m_1418d2950 {
struct hkbVariableInfo;
struct hkbVariableValueSet;

struct hkbVariableBounds
{
    int m_min;
    int m_max;
};

struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;          // 0x00
    hkbVariableValueSet* m_characterPropertyValues; // 0x08
    const int* m_variableIdMap;                     // 0x10
    const int* m_characterPropertyIdMap;            // 0x18
    hkbVariableInfo* m_variableInfos;               // 0x20
    hkbVariableInfo* m_characterPropertyInfos;      // 0x28
    hkbVariableBounds* m_variableBounds;            // 0x30
    int m_numVariableInfos;                         // 0x38
    int m_numCharacterPropertyInfos;                // 0x3c
    int m_numMinMaxVariableValues;                  // 0x40
    bool m_hasEnableChanged;                        // 0x44
};

class hkbVariableValue
{
public:
    int m_value;
};

namespace hkbVariableBindingSetUtils
{
    template <typename M, typename V>
    struct VariableToMemberCopier
    {
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, V* memberDataPtr, bool reverse);
    };
}

// src: PC_PDB_2019 0x1418d2950
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, signed char>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int v = *memberDataPtr;
        const hkbVariableBounds* bounds = syncVariableSetup.m_variableBounds;
        if (bounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            int mn = bounds[variableIndex].m_min;
            int mx = bounds[variableIndex].m_max;
            if (v < mn)
                v = mn;
            else if (v > mx)
                v = mx;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = (signed char)value.m_value;
    }
}
}   // namespace f4m_1418d2950

// @f4 0x1418d29a0
namespace f4m_1418d29a0 {
class hkbVariableValue
{
public:
    template <class T>
    T get() const
    {
        return *reinterpret_cast<const T*>(&m_value);
    }

    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

class hkbVariableValueSet;
struct hkbVariableInfo;

struct __declspec(align(16)) hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    hkbVariableInfo* m_variableInfos;
    hkbVariableInfo* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <class Variable, class Member>
    class VariableToMemberCopier;
};

template <>
class hkbVariableBindingSetUtils::VariableToMemberCopier<int, short>
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value,
        int variableIndex, short* memberDataPtr, bool reverse);
};

// src: PC_PDB_2019 0x1418d29a0
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, short>::copy(
    hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value,
    int variableIndex, short* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int memberValue = *memberDataPtr;
        if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
            const int minimum = bounds.m_min.get<int>();
            const int maximum = bounds.m_max.get<int>();
            if (memberValue < minimum)
                memberValue = minimum;
            else if (memberValue > maximum)
                memberValue = maximum;
        }
        value.m_value = memberValue;
    }
    else
    {
        *memberDataPtr = static_cast<short>(value.get<int>());
    }
}
}   // namespace f4m_1418d29a0

// @f4 0x1418d29f0
namespace f4m_1418d29f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbVariableValue
{
    int value;
};

struct VariableRange
{
    int unknown000;
    int unknown004;
};

struct hkbSyncVariableSetup
{
    uint8_t unknown000[0x30];
    VariableRange* unknown030;
    uint8_t unknown038[0x8];
    int unknown040;
};

void FUN_1418d29f0(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, int* memberDataPtr, const bool reverse)
{
    if (reverse)
    {
        VariableRange* range = syncVariableSetup.unknown030;
        int memberValue = *memberDataPtr;
        if (range != nullptr && variableIndex < syncVariableSetup.unknown040)
        {
            int lower = range[variableIndex].unknown000;
            int upper = range[variableIndex].unknown004;
            if (memberValue < lower)
                memberValue = lower;
            else if (memberValue > upper)
                memberValue = upper;
        }
        value.value = memberValue;
    }
    else
    {
        *memberDataPtr = value.value;
    }
}
}   // namespace f4m_1418d29f0

// @f4 0x1418d2a40
namespace f4m_1418d2a40 {
struct hkbVariableInfo;
struct hkbVariableValueSet;

struct hkbVariableBounds
{
    int m_min;
    int m_max;
};

struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;          // 0x00
    hkbVariableValueSet* m_characterPropertyValues; // 0x08
    const int* m_variableIdMap;                     // 0x10
    const int* m_characterPropertyIdMap;            // 0x18
    hkbVariableInfo* m_variableInfos;               // 0x20
    hkbVariableInfo* m_characterPropertyInfos;      // 0x28
    hkbVariableBounds* m_variableBounds;            // 0x30
    int m_numVariableInfos;                         // 0x38
    int m_numCharacterPropertyInfos;                // 0x3c
    int m_numMinMaxVariableValues;                  // 0x40
    bool m_hasEnableChanged;                        // 0x44
};

class hkbVariableValue
{
public:
    int m_value;
};

namespace hkbVariableBindingSetUtils
{
    template <typename M, typename V>
    struct VariableToMemberCopier
    {
        static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, V* memberDataPtr, bool reverse);
    };
}

// src: PC_PDB_2019 0x1418d2a40
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<int, float>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, float* memberDataPtr, bool reverse)
{
    if (reverse)
    {
        int v = (int)*memberDataPtr;
        const hkbVariableBounds* bounds = syncVariableSetup.m_variableBounds;
        if (bounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
        {
            int mn = bounds[variableIndex].m_min;
            int mx = bounds[variableIndex].m_max;
            if (v < mn)
                v = mn;
            else if (v > mx)
                v = mx;
        }
        value.m_value = v;
    }
    else
    {
        *memberDataPtr = (float)value.m_value;
    }
}
}   // namespace f4m_1418d2a40

// @f4 0x1418d2ad0
namespace f4m_1418d2ad0 {
struct hkbVariableValue {
	int m_word;
	float getFloat() const { union { int i; float f; } u; u.i = m_word; return u.f; }
	void setFloat(float f) { union { int i; float f; } u; u.f = f; m_word = u.i; }
};
struct hkbVariableBounds { hkbVariableValue m_min; hkbVariableValue m_max; };
struct hkbSyncVariableSetup {
	char pad[0x30];
	hkbVariableBounds* m_bounds;
	char pad1[0x40 - 0x38];
	int m_boundsSize;
};
struct hkbVariableBindingSetUtils {
	template <typename VariableType, typename MemberType>
	struct VariableToMemberCopier {
		static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MemberType* memberDataPtr, const bool reverse);
	};
};

// src: PC_PDB_2019 0x1418d2ad0
template <>
void hkbVariableBindingSetUtils::VariableToMemberCopier<float, signed char>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, signed char* memberDataPtr, const bool reverse)
{
	if (reverse) {
		float memberValue = static_cast<float>(*memberDataPtr);
		if (hkMath::isFinite(memberValue)) {
			if (syncVariableSetup.m_bounds && variableIndex < syncVariableSetup.m_boundsSize) {
				const hkbVariableBounds& bounds = syncVariableSetup.m_bounds[variableIndex];
				memberValue = hkMath::clamp(memberValue, bounds.m_min.getFloat(), bounds.m_max.getFloat());
			}
			value.setFloat(memberValue);
		}
	} else {
		*memberDataPtr = static_cast<signed char>(value.getFloat());
	}
}
}   // namespace f4m_1418d2ad0

// @f4 0x1418d2b70
namespace f4m_1418d2b70 {
// src: PC_PDB_2019 0x1418d2b70
namespace hkMath {
inline bool isFinite(float r)
{
    union { float f; unsigned int i; } u;
    u.f = r;
    return (u.i & 0x7f800000) != 0x7f800000;
}
inline float clamp(float x, float mi, float ma)
{
    __m128 r = _mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi));
    r = _mm_min_ss(r, _mm_load_ss(&ma));
    return _mm_cvtss_f32(r);
}
}

class hkbVariableValue
{
public:
    float getReal() const
    {
        union { int i; float f; } u;
        u.i = m_value;
        return u.f;
    }
    void setReal(float v)
    {
        union { int i; float f; } u;
        u.f = v;
        m_value = u.i;
    }
    int m_value;
};

struct hkbVariableBounds
{
    hkbVariableValue m_min;
    hkbVariableValue m_max;
};

struct hkbSyncVariableSetup
{
    void* m_variableValues;
    void* m_characterPropertyValues;
    const int* m_variableIdMap;
    const int* m_characterPropertyIdMap;
    void* m_variableInfos;
    void* m_characterPropertyInfos;
    hkbVariableBounds* m_variableBounds;
    int m_numVariableInfos;
    int m_numCharacterPropertyInfos;
    int m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
};

class hkbVariableBindingSetUtils
{
public:
    template <typename VAR_TYPE, typename MEMBER_TYPE> class VariableToMemberCopier;
};

template <typename MEMBER_TYPE>
class hkbVariableBindingSetUtils::VariableToMemberCopier<float, MEMBER_TYPE>
{
public:
    static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MEMBER_TYPE* memberDataPtr, bool reverse)
    {
        if (reverse)
        {
            float v = (float)*memberDataPtr;
            if (hkMath::isFinite(v))
            {
                if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
                {
                    v = hkMath::clamp(v, syncVariableSetup.m_variableBounds[variableIndex].m_min.getReal(),
                                      syncVariableSetup.m_variableBounds[variableIndex].m_max.getReal());
                }
                value.setReal(v);
            }
        }
        else
        {
            *memberDataPtr = (MEMBER_TYPE)value.getReal();
        }
    }
};

template class hkbVariableBindingSetUtils::VariableToMemberCopier<float, short>;
}   // namespace f4m_1418d2b70

// @f4 0x1418d2c10
namespace f4m_1418d2c10 {
typedef float hkReal;
typedef unsigned int hkUint32;

namespace hkMath
{
	inline bool isFinite(hkReal r)
	{
		union
		{
			hkReal f;
			hkUint32 i;
		} u;
		u.f = r;
		return (u.i & 0x7f800000) != 0x7f800000;
	}

	template <typename T>
	inline T max2(T x, T y) { return x > y ? x : y; }
	template <typename T>
	inline T min2(T x, T y) { return x < y ? x : y; }

	template <typename T>
	inline T clamp(T x, T mi, T ma) { return min2(max2(x, mi), ma); }

	template <>
	inline hkReal clamp<hkReal>(hkReal x, hkReal mi, hkReal ma) { return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&mi)), _mm_load_ss(&ma))); }
}

class hkbVariableValue
{
public:
	template <typename T>
	T get() const;
	template <typename T>
	void set(T value);

	int m_value;
};

template <>
inline hkReal hkbVariableValue::get<hkReal>() const
{
	union
	{
		int i;
		hkReal f;
	} u;
	u.i = m_value;
	return u.f;
}

template <>
inline void hkbVariableValue::set<hkReal>(hkReal value)
{
	union
	{
		hkReal f;
		int i;
	} u;
	u.f = value;
	m_value = u.i;
}

struct hkbVariableBounds
{
	hkbVariableValue m_min;
	hkbVariableValue m_max;
};

class hkbVariableValueSet;
class hkbVariableInfo;

struct hkbSyncVariableSetup
{
	hkbVariableValueSet* m_variableValues;
	hkbVariableValueSet* m_characterPropertyValues;
	const int* m_variableIdMap;
	const int* m_characterPropertyIdMap;
	hkbVariableInfo* m_variableInfos;
	hkbVariableInfo* m_characterPropertyInfos;
	hkbVariableBounds* m_variableBounds;
	int m_numVariableInfos;
	int m_numCharacterPropertyInfos;
	int m_numMinMaxVariableValues;
	bool m_hasEnableChanged;
};

namespace hkbVariableBindingSetUtils
{
	template <typename VT, typename MT>
	struct VariableToMemberCopier
	{
		static void copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MT* memberDataPtr, bool reverse);
	};
}

// src: PC_PDB_2019 0x1418d2c10
template <typename VT, typename MT>
void hkbVariableBindingSetUtils::VariableToMemberCopier<VT, MT>::copy(hkbSyncVariableSetup& syncVariableSetup, hkbVariableValue& value, int variableIndex, MT* memberDataPtr, bool reverse)
{
	if (reverse)
	{
		VT newValue = VT(*memberDataPtr);
		if (hkMath::isFinite(newValue))
		{
			if (syncVariableSetup.m_variableBounds && variableIndex < syncVariableSetup.m_numMinMaxVariableValues)
			{
				const hkbVariableBounds& bounds = syncVariableSetup.m_variableBounds[variableIndex];
				newValue = hkMath::clamp(newValue, bounds.m_min.get<VT>(), bounds.m_max.get<VT>());
			}
			value.set<VT>(newValue);
		}
	}
	else
	{
		*memberDataPtr = MT(value.get<VT>());
	}
}

template struct hkbVariableBindingSetUtils::VariableToMemberCopier<float, int>;
}   // namespace f4m_1418d2c10

// @f4 0x1418d2cb0
namespace f4m_1418d2cb0 {
struct hkbVariableValue { int m_value; template<typename T> T get() const { union { int i; T t; } u; u.i = m_value; return u.t; } template<typename T> void set(T v) { union { int i; T t; } u; u.t = v; m_value = u.i; } };
struct hkbVariableBounds { hkbVariableValue m_min, m_max; };
struct hkbSyncVariableSetup {
    char pad[0x30];
    hkbVariableBounds* m_data;
    int m_size;
    int m_cap;
    int m_count;
};
class hkbVariableBindingSetUtils {
public:
    template<typename V, typename M>
    class VariableToMemberCopier {
    public:
        static void copy(hkbSyncVariableSetup& setup, hkbVariableValue& value, int variableIndex, M* memberDataPtr, const bool reverse);
    };
};


// src: PC_PDB_2019 0x1418d2cb0
template<>
void hkbVariableBindingSetUtils::VariableToMemberCopier<float, float>::copy(hkbSyncVariableSetup& setup, hkbVariableValue& value, int variableIndex, float* memberDataPtr, const bool reverse)
{
    if (reverse) {
        float memberValue = *memberDataPtr;
        if (hkMath::isFinite(memberValue)) {
            if (setup.m_data && variableIndex < setup.m_count) {
                const hkbVariableBounds& b = setup.m_data[variableIndex];
                memberValue = hkMath::clamp(memberValue, b.m_min.get<float>(), b.m_max.get<float>());
            }
            value.set<float>(memberValue);
        }
    } else {
        *memberDataPtr = value.get<float>();
    }
}
}   // namespace f4m_1418d2cb0
