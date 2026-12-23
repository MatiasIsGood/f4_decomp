// BGSPerkEntry::CreatePerkEntryOfType  // src: PDB 1.10.155 0x14056f3c0
// Class names and vtables from the RTTI symbols in the listing.

#include "f4_common.h"

extern int DAT_1438cce00;   // MemoryManager::FlagsMemoryManager
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(char* a_state, int* a_flags);
void* FUN_141b0efd0(void* a_manager, unsigned __int64 a_size, unsigned int a_alignment, bool a_zero);

void* operator new(size_t a_size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, a_size, 0, false);
}

class BGSPerkEntry
{
public:
    BGSPerkEntry() : unk08(0) {}

    virtual void Unk_00() {}
    virtual void Unk_01() {}
    virtual void Unk_02() {}
    virtual void Unk_03() {}
    virtual void Unk_04() {}
    virtual void Unk_05() {}
    virtual void Unk_06() {}
    virtual void Unk_07() {}
    virtual void Unk_08() {}
    virtual void Initialize(void* a_arg) {}
    virtual ~BGSPerkEntry() {}

    uint16_t unk08;  // 0x08
};

class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry() : unk18(0) { unk10 = 0; }

    void* unk10;     // 0x10
    uint16_t unk18;  // 0x18
};

class BGSAbilityPerkEntry : public BGSPerkEntry
{
public:
    BGSAbilityPerkEntry() { unk10 = 0; }

    void* unk10;  // 0x10
};

class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    BGSEntryPointPerkEntry() : unk18(0), unk20(0), unk28(0)
    {
        unk10 = 0;
        unk12 = 0;
    }

    uint16_t unk10;  // 0x10
    uint8_t unk12;   // 0x12
    void* unk18;     // 0x18
    void* unk20;     // 0x20
    void* unk28;     // 0x28
};

BGSPerkEntry* FUN_14056f3c0(uint32_t a_type, void* a_arg)
{
    BGSPerkEntry* entry = 0;
    switch (a_type)
    {
    case 0:
        entry = new BGSQuestPerkEntry;
        break;
    case 1:
        entry = new BGSAbilityPerkEntry;
        break;
    case 2:
        entry = new BGSEntryPointPerkEntry;
        break;
    }
    if (entry)
        entry->Initialize(a_arg);
    return entry;
}
