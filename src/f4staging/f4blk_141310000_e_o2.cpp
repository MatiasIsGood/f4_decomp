// src/f4staging/f4blk_141310000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14131e460
namespace f4m_14131e460 {
// A stream that saved data is read from.
class SaveReader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t Read(uint32_t size, void* buffer);

    // Reads a 16-bit count; a failed read counts as nothing.
    uint16_t ReadCount()
    {
        uint16_t count = 0;
        uint16_t stored;
        if (Read(sizeof(stored), &stored) == 0) {
            count = stored;
        }
        return count;
    }
};

// Decides what object handles mean.
class HandlePolicy {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
};

// The script machine; only the function that gives the handle policy is used here.
class ScriptMachine {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual HandlePolicy* GetHandlePolicy();
};

struct LoadContext;

void FUN_1426e4960(SaveReader* reader, LoadContext* context, uint16_t version, uint64_t* handle);

// Loads saved objects into the script machine.
struct ObjectLoader {
    void FUN_14131e460(LoadContext* context, uint16_t version, SaveReader* reader);
    void FUN_1426e40e0(uint64_t handle, LoadContext* context, SaveReader* reader);

    uint64_t unk00;
    ScriptMachine* machine;
};

// Reads a count, then that many handles, loading the object behind each one.
void ObjectLoader::FUN_14131e460(LoadContext* context, uint16_t version, SaveReader* reader)
{
    uint16_t count = reader->ReadCount();
    uint64_t handle = machine->GetHandlePolicy()->EmptyHandle();
    for (uint16_t i = 0; i < count; ++i) {
        FUN_1426e4960(reader, context, version, &handle);
        FUN_1426e40e0(handle, context, reader);
    }
}
}   // namespace f4m_14131e460
