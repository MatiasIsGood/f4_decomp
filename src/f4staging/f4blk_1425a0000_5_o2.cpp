// src/f4staging/f4blk_1425a0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <utility>

// @f4 0x1425a5000
namespace f4m_1425a5000 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5000(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5000

// @f4 0x1425a5010
namespace f4m_1425a5010 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5010(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5010

// @f4 0x1425a5020
namespace f4m_1425a5020 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5020(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5020

// @f4 0x1425a5030
namespace f4m_1425a5030 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5030(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5030

// @f4 0x1425a5040
namespace f4m_1425a5040 {
void *FUN_1425a5040(void *object, const uint32_t *source, uint64_t second) {
  uint32_t value = *source;
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = second;
  *reinterpret_cast<uint32_t *>(object) = value;
  return object;
}
}   // namespace f4m_1425a5040

// @f4 0x1425a5050
namespace f4m_1425a5050 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5050(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5050

// @f4 0x1425a5060
namespace f4m_1425a5060 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5060(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5060

// @f4 0x1425a5070
namespace f4m_1425a5070 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5070(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5070

// @f4 0x1425a5080
namespace f4m_1425a5080 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5080(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5080

// @f4 0x1425a5090
namespace f4m_1425a5090 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5090(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5090

// @f4 0x1425a50a0
namespace f4m_1425a50a0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50a0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50a0

// @f4 0x1425a50b0
namespace f4m_1425a50b0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50b0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50b0

// @f4 0x1425a50c0
namespace f4m_1425a50c0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50c0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50c0

// @f4 0x1425a50d0
namespace f4m_1425a50d0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50d0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50d0

// @f4 0x1425a50e0
namespace f4m_1425a50e0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50e0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50e0

// @f4 0x1425a50f0
namespace f4m_1425a50f0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a50f0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a50f0

// @f4 0x1425a5100
namespace f4m_1425a5100 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5100(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5100

// @f4 0x1425a5110
namespace f4m_1425a5110 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5110(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5110

// @f4 0x1425a5120
namespace f4m_1425a5120 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5120(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5120

// @f4 0x1425a5130
namespace f4m_1425a5130 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5130(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5130

// @f4 0x1425a5140
namespace f4m_1425a5140 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5140(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5140

// @f4 0x1425a5150
namespace f4m_1425a5150 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5150(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5150

// @f4 0x1425a5160
namespace f4m_1425a5160 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5160(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5160

// @f4 0x1425a5170
namespace f4m_1425a5170 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5170(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5170

// @f4 0x1425a5180
namespace f4m_1425a5180 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5180(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5180

// @f4 0x1425a5190
namespace f4m_1425a5190 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5190(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5190

// @f4 0x1425a51a0
namespace f4m_1425a51a0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51a0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51a0

// @f4 0x1425a51b0
namespace f4m_1425a51b0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51b0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51b0

// @f4 0x1425a51c0
namespace f4m_1425a51c0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51c0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51c0

// @f4 0x1425a51d0
namespace f4m_1425a51d0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51d0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51d0

// @f4 0x1425a51e0
namespace f4m_1425a51e0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51e0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51e0

// @f4 0x1425a51f0
namespace f4m_1425a51f0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a51f0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a51f0

// @f4 0x1425a5200
namespace f4m_1425a5200 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5200(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5200

// @f4 0x1425a5210
namespace f4m_1425a5210 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5210(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5210

// @f4 0x1425a5220
namespace f4m_1425a5220 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5220(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5220

// @f4 0x1425a5230
namespace f4m_1425a5230 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5230(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5230

// @f4 0x1425a5240
namespace f4m_1425a5240 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5240(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5240

// @f4 0x1425a5250
namespace f4m_1425a5250 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5250(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5250

// @f4 0x1425a5260
namespace f4m_1425a5260 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5260(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5260

// @f4 0x1425a5270
namespace f4m_1425a5270 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5270(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5270

// @f4 0x1425a5280
namespace f4m_1425a5280 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5280(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5280

// @f4 0x1425a5290
namespace f4m_1425a5290 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5290(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5290

// @f4 0x1425a52a0
namespace f4m_1425a52a0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a52a0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a52a0

// @f4 0x1425a52b0
namespace f4m_1425a52b0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a52b0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a52b0

// @f4 0x1425a52c0
namespace f4m_1425a52c0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a52c0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a52c0

// @f4 0x1425a52d0
namespace f4m_1425a52d0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a52d0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a52d0

// @f4 0x1425a52e0
namespace f4m_1425a52e0 {
// A 32-bit value and a pointer.
struct ValueAndPointer_1425a52e0
{
	unsigned int m_value;  // 00
	void* m_pointer;       // 08

	ValueAndPointer_1425a52e0* FUN_1425a52e0(const ValueAndPointer_1425a52e0& a_other);
};

// Copies the other record into this one; returns this.
ValueAndPointer_1425a52e0* ValueAndPointer_1425a52e0::FUN_1425a52e0(const ValueAndPointer_1425a52e0& a_other)
{
	m_value = a_other.m_value;
	m_pointer = a_other.m_pointer;
	return this;
}
}   // namespace f4m_1425a52e0

// @f4 0x1425a52f0
namespace f4m_1425a52f0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1425a52f0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1425a52f0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1425a52f0

// @f4 0x1425a5310
namespace f4m_1425a5310 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1425a5310(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1425a5310

// @f4 0x1425a5330
namespace f4m_1425a5330 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_1425a5330(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_1425a5330

// @f4 0x1425a5350
namespace f4m_1425a5350 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1425a5350(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1425a5350

// @f4 0x1425a5370
namespace f4m_1425a5370 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1425a5370(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1425a5370

// @f4 0x1425a53e0
namespace f4m_1425a53e0 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_1425a53e0(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_1425a53e0

// @f4 0x1425a5450
namespace f4m_1425a5450 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1425a5450(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1425a5450

// @f4 0x1425a54e0
namespace f4m_1425a54e0 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1425a54e0(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x3018) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1425a54e0

// @f4 0x1425a5570
namespace f4m_1425a5570 {
struct ScatterEntry_1425a5570 {
    uint64_t key;
    uint32_t value;
    ScatterEntry_1425a5570* next;
    ScatterEntry_1425a5570(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry_1425a5570* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1425a5570;
extern ScatterEntry_1425a5570* FUN_1425a6850(ScatterTable_1425a5570* table, ScatterEntry_1425a5570* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1425a5570 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1425a5570* sentinel;
    bool SetAt(ScatterEntry_1425a5570* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1425a5570
bool ScatterTable_1425a5570::SetAt(ScatterEntry_1425a5570* entries, uint32_t hash, const uint64_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1425a5570* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1425a5570(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1425a5570* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1425a5570* freeEntry = FUN_1425a6850(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1425a5570* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1425a5570(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1425a5570), entry, sizeof(ScatterEntry_1425a5570));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1425a5570(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1425a5570

// @f4 0x1425a56e0
namespace f4m_1425a56e0 {
struct ScatterEntry_1425a56e0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_1425a56e0* next;

    ScatterEntry_1425a56e0(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry_1425a56e0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1425a56e0;
extern ScatterEntry_1425a56e0* FUN_1425a68b0(ScatterTable_1425a56e0* table, ScatterEntry_1425a56e0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1425a56e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1425a56e0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1425a56e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable_1425a56e0::InsertEntry(ScatterEntry_1425a56e0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1425a56e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1425a56e0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1425a56e0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1425a56e0* freeEntry = FUN_1425a68b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1425a56e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1425a56e0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1425a56e0), entry, sizeof(ScatterEntry_1425a56e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1425a56e0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1425a56e0

// @f4 0x1425a5850
namespace f4m_1425a5850 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1425a5570(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1425a6af0(void* self);
}

struct EntryOwner_1425a5850
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1425a5850(EntryOwner_1425a5850* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1425a5570(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1425a6af0(self);
        result = FUN_1425a5570(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1425a5850

// @f4 0x1425a58f0
namespace f4m_1425a58f0 {
extern "C" {
void FUN_141b107a0(unsigned int* outSlot, unsigned int, unsigned int);
unsigned char FUN_1425a56e0(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1425a6ba0(void* self);
}

struct EntryOwner_1425a58f0
{
    char pad_0[0x3018];
    void* entryList_3018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1425a58f0(EntryOwner_1425a58f0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b107a0(&slot, *(unsigned int*)item, 0);
    index = slot;
    result = FUN_1425a56e0(self, self->entryList_3018, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1425a6ba0(self);
        result = FUN_1425a56e0(self, self->entryList_3018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1425a58f0

// @f4 0x1425a5d00
namespace f4m_1425a5d00 {
// A pointer and a 32-bit value, as a pair.
struct PointerAndValue_1425a5d00 : public std::pair<void*, unsigned int>
{
	PointerAndValue_1425a5d00* FUN_1425a5d00(void* const& a_pointer, const unsigned int& a_value);
};

// Sets both members from the arguments; returns this.
PointerAndValue_1425a5d00* PointerAndValue_1425a5d00::FUN_1425a5d00(void* const& a_pointer, const unsigned int& a_value)
{
	std::pair<void*, unsigned int>::operator=(std::pair<void*, unsigned int>(a_pointer, a_value));
	return this;
}
}   // namespace f4m_1425a5d00

// @f4 0x1425a5d10
namespace f4m_1425a5d10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d10(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d10

// @f4 0x1425a5d20
namespace f4m_1425a5d20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d20(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d20

// @f4 0x1425a5d30
namespace f4m_1425a5d30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d30(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d30

// @f4 0x1425a5d40
namespace f4m_1425a5d40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d40(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d40

// @f4 0x1425a5d50
namespace f4m_1425a5d50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d50(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d50

// @f4 0x1425a5d60
namespace f4m_1425a5d60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d60(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d60

// @f4 0x1425a5d70
namespace f4m_1425a5d70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d70(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d70

// @f4 0x1425a5d80
namespace f4m_1425a5d80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d80(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d80

// @f4 0x1425a5d90
namespace f4m_1425a5d90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5d90(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5d90

// @f4 0x1425a5da0
namespace f4m_1425a5da0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5da0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5da0

// @f4 0x1425a5db0
namespace f4m_1425a5db0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5db0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5db0

// @f4 0x1425a5dc0
namespace f4m_1425a5dc0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5dc0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5dc0

// @f4 0x1425a5dd0
namespace f4m_1425a5dd0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5dd0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5dd0

// @f4 0x1425a5de0
namespace f4m_1425a5de0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5de0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5de0

// @f4 0x1425a5df0
namespace f4m_1425a5df0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5df0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5df0

// @f4 0x1425a5e00
namespace f4m_1425a5e00 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e00(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e00

// @f4 0x1425a5e10
namespace f4m_1425a5e10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e10(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e10

// @f4 0x1425a5e20
namespace f4m_1425a5e20 {
// FUN_1425a5e20: fills an (ID, pointer) pair and returns it.

struct IDPointerPair
{
    IDPointerPair* FUN_1425a5e20(const unsigned int& a_id, void* a_pointer);

    unsigned int id;
    void* pointer;
};

IDPointerPair* IDPointerPair::FUN_1425a5e20(const unsigned int& a_id, void* a_pointer)
{
    unsigned int id = a_id;
    pointer = a_pointer;
    this->id = id;
    return this;
}
}   // namespace f4m_1425a5e20

// @f4 0x1425a5e30
namespace f4m_1425a5e30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e30(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e30

// @f4 0x1425a5e40
namespace f4m_1425a5e40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e40(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e40

// @f4 0x1425a5e50
namespace f4m_1425a5e50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e50(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e50

// @f4 0x1425a5e60
namespace f4m_1425a5e60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e60(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e60

// @f4 0x1425a5e70
namespace f4m_1425a5e70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e70(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e70

// @f4 0x1425a5e80
namespace f4m_1425a5e80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e80(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e80

// @f4 0x1425a5e90
namespace f4m_1425a5e90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5e90(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5e90

// @f4 0x1425a5ea0
namespace f4m_1425a5ea0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ea0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ea0

// @f4 0x1425a5eb0
namespace f4m_1425a5eb0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5eb0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5eb0

// @f4 0x1425a5ec0
namespace f4m_1425a5ec0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ec0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ec0

// @f4 0x1425a5ed0
namespace f4m_1425a5ed0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ed0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ed0

// @f4 0x1425a5ee0
namespace f4m_1425a5ee0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ee0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ee0

// @f4 0x1425a5ef0
namespace f4m_1425a5ef0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ef0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ef0

// @f4 0x1425a5f00
namespace f4m_1425a5f00 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f00(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f00

// @f4 0x1425a5f10
namespace f4m_1425a5f10 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f10(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f10

// @f4 0x1425a5f20
namespace f4m_1425a5f20 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f20(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f20

// @f4 0x1425a5f30
namespace f4m_1425a5f30 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f30(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f30

// @f4 0x1425a5f40
namespace f4m_1425a5f40 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f40(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f40

// @f4 0x1425a5f50
namespace f4m_1425a5f50 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f50(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f50

// @f4 0x1425a5f60
namespace f4m_1425a5f60 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f60(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f60

// @f4 0x1425a5f70
namespace f4m_1425a5f70 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f70(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f70

// @f4 0x1425a5f80
namespace f4m_1425a5f80 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f80(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f80

// @f4 0x1425a5f90
namespace f4m_1425a5f90 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5f90(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5f90

// @f4 0x1425a5fa0
namespace f4m_1425a5fa0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5fa0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fa0

// @f4 0x1425a5fb0
namespace f4m_1425a5fb0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5fb0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fb0

// @f4 0x1425a5fc0
namespace f4m_1425a5fc0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5fc0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fc0

// @f4 0x1425a5fd0
namespace f4m_1425a5fd0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5fd0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fd0

// @f4 0x1425a5fe0
namespace f4m_1425a5fe0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5fe0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5fe0

// @f4 0x1425a5ff0
namespace f4m_1425a5ff0 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a5ff0(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a5ff0
