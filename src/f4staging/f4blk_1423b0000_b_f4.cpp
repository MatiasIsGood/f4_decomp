// src/f4staging/f4blk_1423b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423bbf80
namespace f4m_1423bbf80 {
// FUN_1423bbf80: a script object's method that is not implemented: it returns an empty object pointer and prints a
// warning (kind 2) through the output of the object's machine. The object, its type, the machine, its output and the
// object pointer are private stand-ins in own words, with untouched fields named by offset.

struct MessageOutput
{
    virtual void unknown000();
    virtual void unknown008(int kind, const char* text);
};

struct ScriptMachine
{
    uint8_t unknown00[0x20];
    MessageOutput* output;
};

struct ScriptType
{
    uint8_t unknown00[0x80];
    ScriptMachine* machine;
};

// A counted pointer to a script object; empty here.
struct ObjectPointer
{
    ObjectPointer() : object(0) {}
    ~ObjectPointer();

    void* object;
};

struct ScriptObject
{
    ObjectPointer FUN_1423bbf80();

    uint8_t unknown00[0x28];
    ScriptType* type;
};

ObjectPointer ScriptObject::FUN_1423bbf80()
{
    ObjectPointer result;
    type->machine->output->unknown008(2, "The method Sound::id3Get() is not implemented\n");
    return result;
}
}   // namespace f4m_1423bbf80
