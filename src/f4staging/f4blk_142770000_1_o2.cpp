// src/f4staging/f4blk_142770000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x142771950
namespace f4m_142771950 {
struct BSBitReader;

struct Argument
{
    uint32_t kind;
    uint32_t textLow;
    uint32_t textHigh;
};

struct Variable
{
    uint32_t type;
    uint8_t pad4[0x4];
    uint64_t value;
};

struct ZeroWord
{
    uint64_t value;
};

struct ScrapHead
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Destroy(bool external);
};

struct ScrapFunction
{
    uint64_t storageLow;
    uint64_t storageMiddle;
    uint64_t storageHigh;
    ScrapHead* head;
};

struct AssignFrame
{
    Argument destination;
    Argument source;
    Variable value;
    ScrapFunction second;
    ScrapFunction first;
    ScrapFunction third;
};

namespace BSScript
{
    namespace Internal
    {
        class CodeTasklet
        {
        public:
            void FUN_142771950(BSBitReader& reader);
        };
    }
}

extern Variable DAT_145a69250;
extern uint64_t DAT_145a69258;
extern uint32_t DAT_145a69260;
extern uint8_t DAT_142bd23c0;

int __cdecl FUN_142936bcc(void (__cdecl* callback)());
uint8_t FUN_142789120(Argument& argument, BSBitReader& reader,
                     unsigned int argumentBits, unsigned int indexBits);
bool FUN_142778d10(const BSScript::Internal::CodeTasklet* task,
                  const Argument& argument, Variable& value);
bool FUN_142777850(BSScript::Internal::CodeTasklet* __restrict task,
                  const Argument& argument, const Variable& value,
                  bool converted, const ScrapFunction& first,
                  const ScrapFunction& second, const ScrapFunction& third);
void FUN_1426f0960(Variable* value);
void FUN_141b41e60(BSFixedString* text);

static inline void CleanupScrap(ScrapFunction& scrap)
{
    ScrapHead* head = scrap.head;
    if (head != 0)
        head->Destroy(head != reinterpret_cast<ScrapHead*>(&scrap));
}

static inline void DestroyArgument(Argument& argument)
{
    uint32_t kind = argument.kind;
    if (kind - 1u <= 1u || kind == 8u)
        FUN_141b41e60(reinterpret_cast<BSFixedString*>(&argument.textLow));
}

static inline const Variable& EmptyVariable()
{
    uint32_t flags = DAT_145a69260;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        reinterpret_cast<ZeroWord*>(&DAT_145a69250)->value = 0;
        DAT_145a69250.type = 0;
        DAT_145a69258 = 0;
        DAT_145a69260 = flags;
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)()>(&DAT_142bd23c0));
    }
    return DAT_145a69250;
}

void BSScript::Internal::CodeTasklet::FUN_142771950(BSBitReader& reader)
{
    
    uint8_t* taskBytes = reinterpret_cast<uint8_t*>(this);

    AssignFrame frame;
    reinterpret_cast<ZeroWord*>(&frame.destination)->value = 0;
    reinterpret_cast<ZeroWord*>(&frame.source)->value = 0;
    memset(&frame.destination.textLow, 0, sizeof(BSFixedString));
    memset(&frame.source.textLow, 0, sizeof(BSFixedString));

    bool destinationRead = FUN_142789120(
        frame.destination, reader, taskBytes[0x3d], taskBytes[0x3e]) != 0;
    uint8_t sourceRead = FUN_142789120(
        frame.source, reader, taskBytes[0x3d], taskBytes[0x3e]);

    if (sourceRead != 0 && destinationRead)
    {
        reinterpret_cast<ZeroWord*>(&frame.value)->value = 0;
        frame.value.type = 0;
        frame.value.value = 0;

        bool converted = FUN_142778d10(this, frame.source, frame.value);
        (&frame.third.head)[0] = 0;
        frame.second.head = 0;
        frame.first.head = 0;

        if (converted)
        {
            FUN_142777850(this, frame.destination, frame.value, true,
                          frame.first, frame.second, frame.third);
            CleanupScrap(frame.first);
            CleanupScrap(frame.second);
            CleanupScrap(frame.third);
        }
        else
        {
            FUN_142777850(this, frame.destination, EmptyVariable(), false,
                          frame.third, frame.second, frame.first);
            CleanupScrap(frame.third);
            CleanupScrap(frame.second);
            CleanupScrap(frame.first);
        }

        FUN_1426f0960(&frame.value);
    }

    DestroyArgument(frame.source);
    DestroyArgument(frame.destination);
}
}   // namespace f4m_142771950
