// src/f4staging/f4blk_1425a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1425a4f60
namespace f4m_1425a4f60 {
// A pointer and a 32-bit value.
struct PointerAndValue_1425a4f60
{
	void* m_pointer;       // 00
	unsigned int m_value;  // 08

	PointerAndValue_1425a4f60* FUN_1425a4f60(const PointerAndValue_1425a4f60& a_other);
};

// Copies the other record into this one; returns this.
PointerAndValue_1425a4f60* PointerAndValue_1425a4f60::FUN_1425a4f60(const PointerAndValue_1425a4f60& a_other)
{
	m_pointer = a_other.m_pointer;
	m_value = a_other.m_value;
	return this;
}
}   // namespace f4m_1425a4f60

// @f4 0x1425a4f70
namespace f4m_1425a4f70 {
extern "C" void* FUN_1425a4f70(void* dest, void* src, uint32_t* val)
{
    *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<uint64_t*>(src);
    *reinterpret_cast<uint32_t*>((uint8_t*)dest + 8) = *val;

    return dest;
}
}   // namespace f4m_1425a4f70

// @f4 0x1425a4f80
namespace f4m_1425a4f80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4f80(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4f80

// @f4 0x1425a4f90
namespace f4m_1425a4f90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4f90(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4f90

// @f4 0x1425a4fa0
namespace f4m_1425a4fa0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4fa0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4fa0

// @f4 0x1425a4fb0
namespace f4m_1425a4fb0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4fb0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4fb0

// @f4 0x1425a4fc0
namespace f4m_1425a4fc0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4fc0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4fc0

// @f4 0x1425a4fd0
namespace f4m_1425a4fd0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4fd0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4fd0

// @f4 0x1425a4fe0
namespace f4m_1425a4fe0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4fe0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4fe0

// @f4 0x1425a4ff0
namespace f4m_1425a4ff0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a4ff0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a4ff0
