// src/f4staging/f4blk_142780000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x142787010
namespace f4m_142787010 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142787010: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to FUN_141b41ed0 with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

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

class MessageTable;

struct Messages
{
    uint8_t unknown000[0x10];
    MessageTable* table;
};

struct MessageSource
{
    Messages* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void FUN_14270ac20(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_142787010(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Variable isn't an array and cannot be added to", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142787010

// @f4 0x142787140
namespace f4m_142787140 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142787140: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to FUN_141b41ed0 with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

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

class MessageTable;

struct Messages
{
    uint8_t unknown000[0x10];
    MessageTable* table;
};

struct MessageSource
{
    Messages* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void FUN_14270ac20(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_142787140(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Variable isn't an array and cannot be indexed", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142787140

// @f4 0x1427871f0
namespace f4m_1427871f0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1427871f0: when the value's text is still the empty string (a static built on first use), replaces it with a
// translated error message; then hands the text to FUN_141b41ed0 with the destination. The value, its message source
// and the destination are private stand-ins in own words; BSFixedString's members are bound by name.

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

class MessageTable;

struct Messages
{
    uint8_t unknown000[0x10];
    MessageTable* table;
};

struct MessageSource
{
    Messages* messages;
};

struct ErrorValue
{
    uint8_t unknown000[0x8];
    MessageSource* source;
    BSFixedString text;
};

class Destination;

void FUN_14270ac20(MessageTable* table, const char* key, int unknown, char* buffer, uint32_t size);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_1427871f0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Cannot compare non-identical types", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_1427871f0
