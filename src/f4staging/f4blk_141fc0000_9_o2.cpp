// src/f4staging/f4blk_141fc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141fc9e00
namespace f4m_141fc9e00 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t DAT_145b02960;

struct hkReferencedObject
{
    virtual void unknown000();
};

struct hkbCharacterControllerModifierInternalState : hkReferencedObject
{
    uint32_t unknown008;
};

struct hkbCharacterControllerModifier
{
};

struct Allocator
{
    virtual void unknown000();
    virtual void* unknown008(uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    Allocator* allocator;
};

hkReferencedObject* FUN_141fc9e00(hkbCharacterControllerModifier* object)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(DAT_145b02960);
    void* memory = threadData->allocator->unknown008(0x30);
    if (memory != NULL)
    {
        hkbCharacterControllerModifierInternalState* state = (hkbCharacterControllerModifierInternalState*)memory;
        state->unknown008 = 0xffff0001;
        new (state) hkbCharacterControllerModifierInternalState;
        return state;
    }
    return NULL;
}
}   // namespace f4m_141fc9e00

// @f4 0x141fc9e50
namespace f4m_141fc9e50 {
// src: REASONED 0x141fc9e50: copies a 16-byte vector and two flag bytes between two structures

class SourceRecord {
public:
    char m_pad[0x85];
    unsigned char m_byte85;
    char m_gap[0x90 - 0x86];
    __m128 m_vector;
    unsigned char m_byteA0;
};

class DestinationRecord {
public:
    char m_pad[0x10];
    __m128 m_vector;
    unsigned char m_byte20;
    unsigned char m_byte21;
};

void FUN_141fc9e50(SourceRecord const* source, DestinationRecord* destination) {
    destination->m_vector = source->m_vector;
    destination->m_byte20 = source->m_byteA0;
    destination->m_byte21 = source->m_byte85;
}
}   // namespace f4m_141fc9e50

// @f4 0x141fc9e80
namespace f4m_141fc9e80 {
// src: PC_PDB_2019 0x141fc9e80
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// A 16-byte aligned block the copy moves in one go.
__declspec(align(16)) struct AlignedBlock
{
    float m_values[4]; // 0x00
};

// The state that is copied in.
struct SourceState
{
    unsigned char unknown_00[0x10]; // 0x00
    AlignedBlock m_block;           // 0x10
    unsigned char m_flagA;          // 0x20
    unsigned char m_flagB;          // 0x21
};

// The state that receives the copy.
class TargetState
{
public:
    void CopyFrom(SourceState const& src);

private:
    unsigned char unknown_00[0x85]; // 0x00
    unsigned char m_flagB;          // 0x85
    unsigned char unknown_86[0x0a]; // 0x86
    AlignedBlock m_block;           // 0x90
    unsigned char m_flagA;          // 0xa0
};

// Copies the block and the two flags out of another state object.
void TargetState::CopyFrom(SourceState const& src)
{
    _mm_store_ps(reinterpret_cast<float*>(&m_block), _mm_load_ps(reinterpret_cast<const float*>(&src.m_block)));
    m_flagA = src.m_flagA;
    m_flagB = src.m_flagB;
}
}   // namespace f4m_141fc9e80

// @f4 0x141fc9ea0
namespace f4m_141fc9ea0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e4ae20[];

Object* FUN_141fc9ea0(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e4ae20;
    return apArg1;
}
}   // namespace f4m_141fc9ea0

// @f4 0x141fc9ec0
namespace f4m_141fc9ec0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fc9ec0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fc9ec0
