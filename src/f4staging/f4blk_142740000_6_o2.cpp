// src/f4staging/f4blk_142740000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142746380
namespace f4m_142746380 {
struct FixedString_142746380
{
    const char* data;
};

void FUN_141b41ca0(FixedString_142746380* self) throw();
void FUN_141b41e60(FixedString_142746380* self) throw();
void FUN_14270a140(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_FUN_14270a120
{
public:
    ErrorMessageBase_FUN_14270a120() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_FUN_14270a120
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { FUN_141b41ca0(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString_142746380 text;
};

template class CachedErrorMessageImpl<const char*>;

}

// Save-game buffer written through a cursor.
struct SaveBuffer_142746380
{
    char pad00[0x10];
    char* cursor;               // 0x10
};

class SaveStorage_142746380
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(uint32_t size, const void* data);

    char pad08[8];
    SaveBuffer_142746380* buffer;   // 0x10
    bool buffered;                  // 0x18
};

int FUN_140466520(SaveStorage_142746380* storage, uint32_t size);   // reserve buffer space

inline int WriteValue(SaveStorage_142746380* storage, const uint32_t& value)
{
    int result;
    if (storage->buffered && storage->buffer) {
        result = FUN_140466520(storage, sizeof(value));
        if (result == 0) {
            SaveBuffer_142746380* buffer = storage->buffer;
            *reinterpret_cast<uint32_t*>(buffer->cursor) = value;
            buffer->cursor += sizeof(value);
        }
    } else {
        result = storage->Write(sizeof(value), &value);
    }
    return result;
}

class VirtualMachine_142746380;
struct StructType_142746380;

struct StructSaver_142746380
{
    int FUN_14274d910(StructType_142746380* const* type);

    VirtualMachine_142746380* vm;
    bool* success;
    SaveStorage_142746380* storage;
};

class VirtualMachine_142746380
{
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
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void LogError(const void* message, int severity);

    bool FUN_142746380(SaveStorage_142746380* storage);

    StructType_142746380* const* beginTypes() const { return typeCount == 0 ? 0 : types; }
    StructType_142746380* const* endTypes() const { return typeCount == 0 ? 0 : types + typeCount; }

    char pad0008[0xbe68 - 0x08];
    StructType_142746380** types;       // 0xbe68
    uint32_t typeCapacity;              // 0xbe70
    uint32_t pad0be74;
    uint32_t typeCount;                 // 0xbe78
    char pad0be7c[0xbff0 - 0xbe7c];
    uint32_t structCount;               // 0xbff0
};

bool VirtualMachine_142746380::FUN_142746380(SaveStorage_142746380* storage)
{
    uint32_t count = structCount;
    bool success = WriteValue(storage, count) == 0;
    if (success) {
        StructSaver_142746380 saver = { this, &success, storage };
        StructType_142746380* const* it = beginTypes();
        StructType_142746380* const* last = endTypes();
        for (; it != last; ++it) {
            if (saver.FUN_14274d910(it) != 1)
                break;
        }
    }
    if (!success) {
        Internal::CachedErrorMessageImpl<const char*> msg("Unable to write struct table to save game");
        LogError(&msg, 2);
        FUN_141b41e60(&msg.text);
        FUN_14270a140(&msg);
    }
    return success;
}

}
}   // namespace f4m_142746380
