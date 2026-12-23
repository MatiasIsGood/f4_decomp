// src/f4staging/f4blk_142710000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x142716430
namespace f4m_142716430 {
struct BSFixedString
{
    void* data;                                    
    ~BSFixedString();
};

struct BSScrapArrayAllocator_142716430
{
    void* unk00;                                   
    void* data;                                    
};

struct ScrapHeader_142716430
{
    void* heap;
};

void FUN_141b114b0(BSScrapArrayAllocator_142716430* allocator);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b14580(void* heap, void* block);

struct BSScrapArray_142716430
{
    BSScrapArrayAllocator_142716430 allocator;
    uint64_t unk10;
    BSTArrayBase base;

    ~BSScrapArray_142716430()
    {
        if (allocator.data != 0)
        {
            FUN_141b114b0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct SaveTypeInfo_142716430
{
    uint64_t unk00;                                
    BSFixedString parentType;                      
    BSScrapArray_142716430 variables;              

    void operator delete(void* p)
    {
        if (p)
        {
            ScrapHeader_142716430* header = reinterpret_cast<ScrapHeader_142716430*>(p) - 1;
            FUN_141b14580(header->heap, header);
        }
    }
};

// src: PC_PDB_2019 0x142716430
void* FUN_142716430(SaveTypeInfo_142716430* object, uint32_t flags)
{
    object->~SaveTypeInfo_142716430();
    if (flags & 1)
        SaveTypeInfo_142716430::operator delete(object);
    return object;
}
}   // namespace f4m_142716430

// @f4 0x1427169a0
namespace f4m_1427169a0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1427169a0: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to FUN_141b41ed0 with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char DAT_142c4bb83[];   // an empty text

extern uint32_t DAT_1458d4178;        // guard bit of the empty text
extern BSFixedString DAT_1458d4170;   // the empty text
void FUN_142b57d10();                  // its destructor, run at exit
int FUN_142936bcc(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307bb30[];   // the message format
const char* FUN_141b41fe0(Owner* owner);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_1427169a0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307bb30, FUN_141b41fe0(owner));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_1427169a0

// @f4 0x142716cd0
namespace f4m_142716cd0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142716cd0: when the value's text is still the empty string (a static built on first use), replaces it with a
// message formatted from the name of the value's owner; then hands the text to FUN_141b41ed0 with the destination. The
// value, its owner and the destination are private stand-ins in own words; BSFixedString's members and
// FormatTextBuffer are bound by name, the format text is a placeholder global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const void* data;
};

extern const char DAT_142c4bb83[];   // an empty text

extern uint32_t DAT_1458d4178;        // guard bit of the empty text
extern BSFixedString DAT_1458d4170;   // the empty text
void FUN_142b57d10();                  // its destructor, run at exit
int FUN_142936bcc(void (*function)()); // atexit

static inline const BSFixedString& EmptyString()
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

class Owner;

struct OwnerLink
{
    Owner* owner;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    OwnerLink* link;
    BSFixedString text;
};

class Destination;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char DAT_14307bad0[];   // the message format
const char* FUN_141b41fe0(Owner* owner);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_142716cd0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307bad0, FUN_141b41fe0(owner));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142716cd0
