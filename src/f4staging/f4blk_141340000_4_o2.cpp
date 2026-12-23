// src/f4staging/f4blk_141340000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141344ab0
namespace f4m_141344ab0 {
// FUN_141344ab0
void FUN_141344ab0(char* name, uint32_t length)
{
    if (length >= 0x24) {
        name[0x24] = 0;
        length = 0x24;
    }
    for (uint32_t i = 0; i < length; ++i) {
        char c = name[i];
        if (c != '_' && !isalnum(c)) {
            name[i] = '_';
        }
    }
}
}   // namespace f4m_141344ab0

// @f4 0x141344ca0
namespace f4m_141344ca0 {
void FUN_141344b90(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141344ca0(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        FUN_141344b90(value1, arg2);
    }
    return 1;
}
}   // namespace f4m_141344ca0

// @f4 0x141344ce0
namespace f4m_141344ce0 {
extern "C" {
    void FUN_141344b90(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t FUN_141344ce0(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        FUN_141344b90(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace f4m_141344ce0

// @f4 0x141344d20
namespace f4m_141344d20 {
extern "C" {
    void FUN_141344b90(void* param_rcx, void* param_rdx);
}

struct TargetContainer {
    void* unk_field_0;
};

int32_t FUN_141344d20(TargetContainer* self, void* param_rdx, void* param_r8)
{
    if (param_r8 != nullptr)
    {
        FUN_141344b90(self->unk_field_0, param_r8);
    }

    return 1;
}
}   // namespace f4m_141344d20

// @f4 0x141344d50
namespace f4m_141344d50 {
uint64_t FUN_141b41d70();

uint64_t FUN_141344d50(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    FUN_141b41d70();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace f4m_141344d50

// @f4 0x141344e20
namespace f4m_141344e20 {
namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
    };

    struct Variable
    {
        Variable() : type(0), value(0) {}

        TypeInfo type;      // 0x00
        uint64_t value;     // 0x08
    };
}

void FUN_1426f0960(BSScript::Variable* variable);

class Source_141344e20
{
public:
    virtual void Fill(BSScript::Variable* out);     // 0x00
    virtual uint64_t Get8();                        // 0x08
    virtual uint64_t Get10();                       // 0x10
    virtual uint64_t Get18();                       // 0x18
};

struct Key_141344e20 { void* value; };

void FUN_1413447f0(void* a, uint64_t b, uint32_t c, uint32_t d, BSScript::Variable* var,
                   uint64_t e, uint64_t f, uint64_t g, Key_141344e20** h);
void* FUN_141cf3d20(void* out, Key_141344e20* key, uint64_t flags);

class Lambda_FUN_141344e20
{
public:
    void* FUN_141344e20(void* out);

    Key_141344e20** key;            // 0x00
    Source_141344e20** source;      // 0x08
    void* target;                   // 0x10
    uint64_t* value;                // 0x18
    uint32_t* first;                // 0x20
    uint32_t* second;               // 0x28
};

void* Lambda_FUN_141344e20::FUN_141344e20(void* out)
{
    if (*key == 0)
    {
        BSScript::Variable var;
        (*source)->Fill(&var);
        FUN_1413447f0(target, *value, *first, *second, &var, (*source)->Get8(), (*source)->Get10(), (*source)->Get18(), key);
        FUN_1426f0960(&var);
    }
    return FUN_141cf3d20(out, *key, 0);
}
}   // namespace f4m_141344e20

// @f4 0x141344f30
namespace f4m_141344f30 {
struct Key_141344f30
{
    uint64_t lo;
    uint64_t hi;

    bool operator==(const Key_141344f30& other) const { return lo == other.lo && hi == other.hi; }
};

class KeyArray_141344f30
{
public:
    uint32_t FUN_141344f30(const Key_141344f30* key);

    Key_141344f30* data;        // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

uint32_t FUN_141347230(KeyArray_141344f30* array, const Key_141344f30* key);

uint32_t KeyArray_141344f30::FUN_141344f30(const Key_141344f30* key)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
    {
        if (data[i] == *key)
            found = i;
    }
    uint32_t result = found;
    if (found == 0xffffffff)
        result = FUN_141347230(this, key);
    return result;
}
}   // namespace f4m_141344f30
