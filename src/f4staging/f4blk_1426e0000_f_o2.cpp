// src/f4staging/f4blk_1426e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "Setting.h"
#include <new>

// @f4 0x1426ef000
namespace f4m_1426ef000 {
int32_t FUN_1404de1a0(void* value);

// The payload at +8 when the value's type is 2, otherwise null.
void* FUN_1426ef000(char* value)
{
    if (FUN_1404de1a0(value) == 2) {
        return value + 8;
    }
    return 0;
}
}   // namespace f4m_1426ef000

// @f4 0x1426ef030
namespace f4m_1426ef030 {
extern char DAT_14671e5d8[];
int32_t FUN_1404de1a0(void* value);

// The payload at +8 when the value has type 2 and a non-null payload, otherwise the shared empty value.
void* FUN_1426ef030(char* value)
{
    if (FUN_1404de1a0(value) == 2 && *reinterpret_cast<void**>(value + 8)) {
        return value + 8;
    }
    return DAT_14671e5d8;
}
}   // namespace f4m_1426ef030

// @f4 0x1426ef0f0
namespace f4m_1426ef0f0 {
uint64_t FUN_1404de1a0();

extern unsigned char DAT_14671e5e0[];

uint64_t FUN_1426ef0f0(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1404de1a0();
    if (static_cast<uint32_t>(callResult1) == 1) {
        return arg1 + 0x8;
    }
    return reinterpret_cast<uintptr_t>(DAT_14671e5e0);
}
}   // namespace f4m_1426ef0f0

// @f4 0x1426ef120
namespace f4m_1426ef120 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

struct Object_1426ef120;

void FUN_1426ed160(Object_1426ef120* object) throw(); // takes a reference

// A script variable.
struct Variable_1426ef120
{
    void FUN_1426ef120(Object_1426ef120* const& object);

    uint32_t FUN_1404de1a0() throw(); // the stored type's kind
    void     FUN_1426f0960() throw(); // clears the value

    uint64_t          type;   // 0x00
    Object_1426ef120* object; // 0x08
};

// Stores the object when the variable holds an object type, taking a reference to it.
void Variable_1426ef120::FUN_1426ef120(Object_1426ef120* const& value)
{
    if (FUN_1404de1a0() == 1)
    {
        MemoryContextScope scope(0x12);
        FUN_1426f0960();
        Object_1426ef120** slot = &object;
        if (slot)
        {
            *slot = value;
            if (value)
            {
                FUN_1426ed160(value);
            }
        }
    }
}
}   // namespace f4m_1426ef120

// @f4 0x1426ef250
namespace f4m_1426ef250 {
uint64_t FUN_1404de1a0();

extern unsigned char DAT_14671e5e8[];

uint64_t FUN_1426ef250(uint64_t arg1)
{
    const uint64_t callResult1 = FUN_1404de1a0();
    if (static_cast<uint32_t>(callResult1) == 7) {
        return arg1 + 0x8;
    }
    return reinterpret_cast<uintptr_t>(DAT_14671e5e8);
}
}   // namespace f4m_1426ef250

// @f4 0x1426ef280
namespace f4m_1426ef280 {
// src: PC_PDB_2019 0x1426ef280
// BSScript::Variable::FromStruct

struct TypeInfo_1426ef280 {
    unsigned char reserved[8];
};

struct ScriptStruct {
    volatile long refCount;
};

struct StructPtr {
    ScriptStruct* pPtr;
};

struct Variable_1426ef280 {
    TypeInfo_1426ef280 VarType;
    uint64_t uiValue;
};

extern __declspec(thread) int DAT_146a8c9c0[1];

extern "C" int FUN_1404de1a0(const TypeInfo_1426ef280* self);
extern "C" void FUN_1426f0960(Variable_1426ef280* self);

struct GuardHolder { int saved; };

void FUN_1426ef280(Variable_1426ef280* self, const StructPtr* apValue)
{
    if (FUN_1404de1a0(&self->VarType) == 7) {
        GuardHolder holder;
        holder.saved = DAT_146a8c9c0[0];
        DAT_146a8c9c0[0] = 0x12;
        FUN_1426f0960(self);
        if (&self->uiValue) {
            self->uiValue = reinterpret_cast<uint64_t>(apValue->pPtr);
            ScriptStruct* value = apValue->pPtr;
            if (value)
                _InterlockedIncrement(&value->refCount);
        }
        DAT_146a8c9c0[0] = holder.saved;
    }
}
}   // namespace f4m_1426ef280

// @f4 0x1426ef310
namespace f4m_1426ef310 {
int FUN_1404de1a0(void* arg, void* result);
void FUN_1426f0fb0(void* result, const char* text);

extern const char DAT_14671e5f8[];

struct SourceInfo {
    uint64_t reserved;
    const char* label;
};

struct ResultInfo {
    union {
        uint64_t whole;
        uint32_t part;
    };
    uint64_t second;
};

ResultInfo* FUN_1426ef310(SourceInfo* source, ResultInfo* result) {
    int code = FUN_1404de1a0(source, result);
    const char* text;
    if (code == 6 && source->label != nullptr)
        text = source->label;
    else
        text = DAT_14671e5f8;
    result->whole = 0;
    result->part = 0;
    result->second = 0;
    FUN_1426f0fb0(result, text);
    return result;
}
}   // namespace f4m_1426ef310

// @f4 0x1426ef470
namespace f4m_1426ef470 {
extern unsigned char DAT_14671e5f0[];

uint64_t FUN_1426ef470(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) - 0xb) <= 6)) {
        if (!(value1 < 0x12)) {
            if (!((static_cast<uint8_t>(value1) & 1) != 0)) {
                return reinterpret_cast<uintptr_t>(DAT_14671e5f0);
            }
            return arg1 + 0x8;
        }
        return reinterpret_cast<uintptr_t>(DAT_14671e5f0);
    }
    return arg1 + 0x8;
}
}   // namespace f4m_1426ef470

// @f4 0x1426ef4a0
namespace f4m_1426ef4a0 {
// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count is the object's first word)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(apObject)); }
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (arRhs.pPtr)
            RefManager::Acquire(arRhs.pPtr);
    }

    T* pPtr;
};

namespace BSScript
{
    class Array;

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low
    // bit marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        void FromArray(const BSTSmartPointer<Array>& apValue);

    private:
        void Cleanup() throw();

        TypeInfo kVarType;    // 0x00
        void* pValue;         // 0x08
    };
}

// Makes an array variable hold the given array (other variables are left alone).
// src: PC_PDB_2019 0x1426ef4a0
void BSScript::Variable::FromArray(const BSTSmartPointer<Array>& apValue)
{
    if (kVarType.IsArray())
    {
        ScopedMemoryContext kContext(0x12);
        Cleanup();
        new (&pValue) BSTSmartPointer<Array>(apValue);
    }
}
}   // namespace f4m_1426ef4a0
