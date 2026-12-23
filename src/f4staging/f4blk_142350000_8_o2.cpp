// src/f4staging/f4blk_142350000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x142358320
namespace f4m_142358320 {
// State of one walk. The layout is offset-derived from what this reads: the value handed to
// the walker on every step, the position the walker reads through, and the result kept for a
// walk that lands where it was meant to.
struct WalkOwner
{
    uint64_t reserved00; // +0x00
    uint64_t reserved08; // +0x08
    uint64_t context;    // +0x10
    void *position;      // +0x18
    void *result;        // +0x20
};

struct Walker;

// Takes one step of a walk. It is given the position to read from and may hand back the
// entry it stopped on through the cursor.
typedef void (*WalkStepFn)(Walker *self, void **cursor, void *wanted, void **position,
                           uint64_t context);

// A walk is driven through a table of entry points; the table itself is the first argument
// of every one of them. Only the step at +0x78 is used here.
struct Walker
{
    void *entries[15]; // +0x00 .. +0x70
    WalkStepFn step;   // +0x78
};

extern "C" {
// Reports whether the walk may be advanced one more step.
bool FUN_1423570d0(WalkOwner *owner);
}

// Advances the walk until the cursor reaches the entry we are looking for, and hands back the
// owner's result. A walk that runs out of steps before that has no result.
void *FUN_142358320(WalkOwner *owner, Walker *walker, void *cursor, void *wanted)
{
    if (owner->position == 0 && !FUN_1423570d0(owner)) {
        return 0;
    }

    walker->step(walker, &cursor, wanted, &owner->position, owner->context);

    while (cursor != wanted) {
        if (!FUN_1423570d0(owner)) {
            return 0;
        }

        walker->step(walker, &cursor, wanted, &owner->position, owner->context);
    }

    return owner->result;
}
}   // namespace f4m_142358320

// @f4 0x1423583c0
namespace f4m_1423583c0 {
uint64_t FUN_1423570d0(uint64_t);

uint64_t FUN_1423583c0(int64_t argument1,char *argument2)

{
  uint64_t value1;
  char value2;
  
  do {
    if (*(int64_t *)(argument1 + 0x18) == *(int64_t *)(argument1 + 0x10)) {
      value2 = (char)(FUN_1423570d0((uint64_t)(argument1)));
      if (value2 == '\0') {
        return 0;
      }
    }
    **(char **)(argument1 + 0x18) = *argument2;
    *(int64_t *)(argument1 + 0x18) = *(int64_t *)(argument1 + 0x18) + 1;
    value2 = *argument2;
    argument2 = argument2 + 1;
  } while (value2 != '\0');
  value1 = *(uint64_t *)(argument1 + 0x20);
  *(uint64_t *)(argument1 + 0x20) = *(uint64_t *)(argument1 + 0x18);
  return value1;
}
}   // namespace f4m_1423583c0

// @f4 0x142358430
namespace f4m_142358430 {
struct Writer_142358430 {
    uint8_t unk00[0x10];
    uint8_t* cur;      
    uint8_t* end;      
    uint8_t* unk20;    
};

bool FUN_1423570d0(Writer_142358430* writer);

void* FUN_142358430(Writer_142358430* writer, const uint8_t* src, int count)
{
    if (writer->end == 0 && !FUN_1423570d0(writer))
        return 0;

    while (count > 0)
    {
        if (writer->end == writer->cur && !FUN_1423570d0(writer))
            return 0;

        *writer->end = *src;
        ++writer->end;
        ++src;
        --count;
    }

    uint8_t* end = writer->end;
    uint8_t* prev = writer->unk20;
    writer->unk20 = end;
    return prev;
}
}   // namespace f4m_142358430

// @f4 0x1423584c0
namespace f4m_1423584c0 {
extern "C" bool FUN_1423570d0(void* self);

struct Cls_1423584c0 {
    uint8_t unk00[0x10];
    void* begin;
    void* end;
    void* result;
};

extern "C" void* FUN_1423584c0(Cls_1423584c0* self, const char* str)
{
    if (*str != 0) {
        do {
            if (self->end == self->begin) {
                if (!FUN_1423570d0(self)) {
                    return nullptr;
                }
            }
            *static_cast<uint8_t*>(self->end) = static_cast<uint8_t>(*str);
            ++str;
            self->end = static_cast<uint8_t*>(self->end) + 1;
        } while (*str != 0);
    }
    return self->result;
}
}   // namespace f4m_1423584c0

// @f4 0x142358520
namespace f4m_142358520 {
// A chunked read buffer: blocks are linked through their first qword, carry a
// 32-bit payload length at +8, and the payload starts at +0xc.  The reader keeps
// a cursor and the bounds of the current block.  src: modding community
struct ChunkedReadBuffer {
    void* currentBlock;   // +0x00
    void* nextBlock;      // +0x08
    char* blockEnd;       // +0x10
    char* readPos;        // +0x18
    char* blockData;      // +0x20
    void* allocator;      // +0x28
};

extern "C" {
    bool FUN_1423570d0(void* buffer);
    void* FUN_142358320(void* buffer, void* a, void* b, void* c);
}

// FUN_142358520: consume one byte from the chunked read buffer.
void* FUN_142358520(ChunkedReadBuffer* buffer, void* a, void* b, void* c) {
    if (!FUN_142358320(buffer, a, b, c))
        return nullptr;
    if (buffer->readPos == buffer->blockEnd && !FUN_1423570d0(buffer))
        return nullptr;
    *buffer->readPos = '\0';
    ++buffer->readPos;
    return buffer->blockData;
}
}   // namespace f4m_142358520

// @f4 0x142358570
namespace f4m_142358570 {
// src: reasoned names from the element type lookup and string pool operations.
struct ENCODING;
struct BLOCK;
struct ATTRIBUTE_ID;
struct DEFAULT_ATTRIBUTE;
struct NAMED;
struct PREFIX;
struct XML_Memory_Handling_Suite;

struct HASH_TABLE {
    NAMED** entries;
    unsigned char power;
    size_t size;
    size_t used;
    const XML_Memory_Handling_Suite* memory;
};

struct STRING_POOL {
    BLOCK* blocks;
    BLOCK* freeBlocks;
    const char* end;
    char* ptr;
    char* start;
    const XML_Memory_Handling_Suite* memory;
};

struct DTD {
    HASH_TABLE generalEntities;
    HASH_TABLE elementTypes;
    HASH_TABLE attributeIds;
    HASH_TABLE prefixes;
    STRING_POOL pool;
};

struct XML_ParserStruct {
    // The parser state preceding the DTD is opaque here.
    std::aligned_storage<0x2a8, 8>::type parserState;
    DTD* dtd;
};

struct ELEMENT_TYPE {
    const char* name;
    PREFIX* prefix;
    const ATTRIBUTE_ID* idAttribute;
    int defaultAttributeCount;
    int defaultAttributeCapacity;
    DEFAULT_ATTRIBUTE* defaultAttributes;
};

extern "C" const char* FUN_142358520(STRING_POOL* pool, const ENCODING* encoding,
                                     const char* start, const char* end);
extern "C" ELEMENT_TYPE* FUN_142356be0(XML_ParserStruct* parser, HASH_TABLE* table, const char* name,
                                    size_t createSize);
extern "C" int FUN_142357ba0(XML_ParserStruct* parser, ELEMENT_TYPE* elementType);

// src: reasoned from the element type lookup and initialization.
ELEMENT_TYPE* getElementType(XML_ParserStruct* parser, const ENCODING* encoding, const char* start,
                             const char* end) {
    DTD* dtd = parser->dtd;
    const char* name = FUN_142358520(&dtd->pool, encoding, start, end);
    if (!name) {
        return nullptr;
    }

    ELEMENT_TYPE* elementType = FUN_142356be0(parser, &dtd->elementTypes, name, sizeof(ELEMENT_TYPE));
    if (!elementType) {
        return nullptr;
    }

    if (elementType->name != name) {
        dtd->pool.ptr = dtd->pool.start;
    } else {
        dtd->pool.start = dtd->pool.ptr;
        if (!FUN_142357ba0(parser, elementType)) {
            return nullptr;
        }
    }
    return elementType;
}
}   // namespace f4m_142358570

// @f4 0x1423587e0
namespace f4m_1423587e0 {
extern "C" void* FUN_1423583c0(void* self);

struct Cls_1423587e0 {
    uint8_t unk00[0x2a8];
    void* ptr2a8;
    void* ptr2b0;
};

extern "C" int FUN_1423587e0(Cls_1423587e0* self, void* arg)
{
    if (arg != nullptr) {
        void* result = FUN_1423583c0(static_cast<uint8_t*>(self->ptr2a8) + 0xa0);
        if (result == nullptr) {
            return 0;
        }
        self->ptr2b0 = result;
        return 1;
    }
    self->ptr2b0 = nullptr;
    return 1;
}
}   // namespace f4m_1423587e0
