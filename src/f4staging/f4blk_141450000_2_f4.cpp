// src/f4staging/f4blk_141450000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141452a00
namespace f4m_141452a00 {
// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase_141452a00;

void FUN_14270a120(CachedErrorMessageBase_141452a00* message) throw();
void FUN_14270a140(CachedErrorMessageBase_141452a00* message) throw();
void FUN_141b41ca0(BSFixedString* text) throw();

extern const void* DAT_142d8dce0[];
extern const char DAT_142db3180[];

struct CachedErrorMessageBase_141452a00
{
    CachedErrorMessageBase_141452a00() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_141452a00() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_141452a00 : CachedErrorMessageBase_141452a00
{
    CachedErrorMessageString_141452a00(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_141452a00
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_141452a00* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString FUN_141452a00(VirtualMachine_141452a00* vm, uint32_t stackID)
{
    BSFixedString result;
    FUN_141b41ca0(&result);
    CachedErrorMessageString_141452a00 message(DAT_142db3180);
    vm->ReportError(&message, stackID, 2);
    return result;
}
}   // namespace f4m_141452a00

// @f4 0x141452ba0
namespace f4m_141452ba0 {

// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase_141452a00_141452ba0;

void FUN_14270a120(CachedErrorMessageBase_141452a00_141452ba0* message) throw();
void FUN_14270a140(CachedErrorMessageBase_141452a00_141452ba0* message) throw();
void FUN_141b41ca0(BSFixedString* text) throw();

extern const void* DAT_142d8dce0[];
extern const char DAT_142db3248[];

struct CachedErrorMessageBase_141452a00_141452ba0
{
    CachedErrorMessageBase_141452a00_141452ba0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_141452a00_141452ba0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_141452a00_141452ba0 : CachedErrorMessageBase_141452a00_141452ba0
{
    CachedErrorMessageString_141452a00_141452ba0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_141452a00_141452ba0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_141452a00_141452ba0* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString FUN_141452ba0(VirtualMachine_141452a00_141452ba0* vm, uint32_t stackID)
{
    BSFixedString result;
    FUN_141b41ca0(&result);
    CachedErrorMessageString_141452a00_141452ba0 message(DAT_142db3248);
    vm->ReportError(&message, stackID, 2);
    return result;
}
}   // namespace f4m_141452ba0
