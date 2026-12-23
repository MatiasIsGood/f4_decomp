// src/f4staging/f4blk_140470000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14047ba30
namespace f4m_14047ba30 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14047ba30(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14047ba30

// @f4 0x14047ba80
namespace f4m_14047ba80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14047ba80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14047ba80

// @f4 0x14047baf0
namespace f4m_14047baf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_14047baf0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14047baf0

// @f4 0x14047bb50
namespace f4m_14047bb50 {
// FUN_14047bb50: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_14047bb50;

class Checker_14047bb50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_14047bb50* a_item);  // 20
};

struct Callback_14047bb50 {
    bool*              result;   // 00
    Checker_14047bb50* checker;  // 08

    uint32_t FUN_14047bb50(void* a_key, Item_14047bb50* a_item);
};

uint32_t Callback_14047bb50::FUN_14047bb50(void* a_key, Item_14047bb50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_14047bb50

// @f4 0x14047bb90
namespace f4m_14047bb90 {
struct Buffer {
  uint64_t first;
  uint64_t second;
  uint64_t third;
  uint64_t fourth;
  uint64_t fifth;
  float value;
};

void FUN_140408790(void *object, Buffer *buffer);
float FUN_14019bf80();

bool FUN_14047bb90(void *object) {
  Buffer buffer;
  FUN_140408790(object, &buffer);
  float value = buffer.value;
  float limit = FUN_14019bf80();
  return value >= limit;
}
}   // namespace f4m_14047bb90
