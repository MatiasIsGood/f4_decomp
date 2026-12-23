// src/f4staging/f4blk_141b90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b94b00
namespace f4m_141b94b00 {

void FUN_140195230(void* map);
void FUN_1401952f0(void* map);

extern uint32_t DAT_1436d8ca8;
extern uint32_t DAT_1436d8cac;
extern uint32_t DAT_145c08ea0;
extern uint8_t DAT_1438488fc;
extern float DAT_1438487d0;
extern float DAT_1438487d4;
extern float DAT_1438487d8;

// Hash table with an end-of-list sentinel, cleared by FUN_140195230.
struct HashTableA
{
    HashTableA() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436d8ca8), entries(0) {}
    ~HashTableA() { FUN_140195230(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

// Hash table with an end-of-list sentinel, cleared by FUN_1401952f0.
struct HashTableB
{
    HashTableB() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436d8cac), entries(0) {}
    ~HashTableB() { FUN_1401952f0(this); }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint32_t* sentinel;
    uint64_t unk18;
    void* entries;
};

struct RequestData
{
    RequestData()
        : unk60(DAT_145c08ea0), unk64(DAT_1438488fc), unk68(DAT_1438487d0), unk6C(DAT_1438487d4),
          unk70(DAT_1438487d8)
    {
    }

    uint64_t unk00;
    HashTableA unk08;
    uint64_t unk30;
    HashTableB unk38;
    uint32_t unk60;
    uint8_t unk64;
    float unk68;
    float unk6C;
    float unk70;
};

struct RequestTarget
{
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
    virtual void* Unk1A(RequestData& data);
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20(RequestData& data);
};

void* FUN_141b94b00(RequestTarget* target)
{
    RequestData data;
    void* result = target->Unk1A(data);
    target->Unk20(data);
    return result;
}
}   // namespace f4m_141b94b00
