// src/f4staging/f4blk_140830000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140833c90
namespace f4m_140833c90 {
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern uint8_t DAT_146542bc0;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct UnkEntry_140833c90
{
    void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(memory, false);
    }

    long refCount;
    uint32_t unk04;
    BSFixedString name08;
    BSFixedString name10;
};

class UnkEntryPtr_140833c90
{
public:
    ~UnkEntryPtr_140833c90()
    {
        UnkEntry_140833c90* entry = ptr;
        if (entry && _InterlockedDecrement(&entry->refCount) == 0)
            delete entry;
    }

    UnkEntryPtr_140833c90& operator=(UnkEntryPtr_140833c90&& other)
    {
        if (ptr != other.ptr)
        {
            UnkEntry_140833c90* old = ptr;
            ptr = other.ptr;
            other.ptr = old;
        }
        return *this;
    }

    UnkEntry_140833c90* ptr;
};

class UnkTable_140833c90
{
public:
    UnkEntryPtr_140833c90 FUN_141d67a30(const BSFixedString& name, uint64_t arg);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t count;
};

struct UnkHolder_140833c90
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    void** entries;
    uint32_t unk130;
    uint16_t entryCount;
};

class UnkObject_140833c90
{
public:
    virtual ~UnkObject_140833c90();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual UnkHolder_140833c90* Unk04();
};

UnkObject_140833c90* FUN_141c93980(void* root, void* key, bool flag, bool flag2);
UnkTable_140833c90* FUN_141b97a10(void* object, void* key);

void FUN_140833c90(void* root, void* key, const char* text, void** out, UnkEntryPtr_140833c90* result)
{
    UnkObject_140833c90* object = FUN_141c93980(root, key, true, true);
    UnkHolder_140833c90* holder;
    *out = object && (holder = object->Unk04()) != 0 && holder->entryCount != 0 ? holder->entries[0] : 0;
    if (*out)
    {
        UnkTable_140833c90* table = FUN_141b97a10(*out, &DAT_146542bc0);
        if (table && table->count != 0)
            *result = table->FUN_141d67a30(BSFixedString(text), 0);
    }
}
}   // namespace f4m_140833c90
