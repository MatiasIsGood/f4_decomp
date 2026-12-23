// src/f4staging/f4blk_1425f0000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425faf40
namespace f4m_1425faf40 {
struct Object
{
    uint8_t pad0[0x1b088];
    void*       m1b088;
    uint8_t pad1b090[0x8c];
    unsigned char m1b11c;

    void FUN_1425faf40();
};

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

RequestText FUN_1425f8e50(void*);

struct Request;
void FUN_142597100(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int kind, const RequestText& text);
    ~Request() { FUN_142597100(this); }

    uint8_t data[32];
};


// FUN_1425faf40: the member twin of 0x1425f5090 (reads the flags from this instead of the global).
void Object::FUN_1425faf40()
{
    uint64_t tmp;
    if (m1b11c != 0 && m1b088 != 0)
    {
        Request(1, FUN_1425f8e50(&tmp));
    }
}
}   // namespace f4m_1425faf40
