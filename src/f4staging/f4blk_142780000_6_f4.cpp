// src/f4staging/f4blk_142780000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x142786160
namespace f4m_142786160 {
// BSFixedString: a pooled engine string, one pointer wide (the game's own constructor and assignment are called).
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	const char* m_data;
};

// A function-local static empty string, guarded by hand: the string, then its guard word.
extern BSFixedString DAT_1458d4170;
extern int DAT_1458d4178;

void FUN_142b57d10();
int FUN_142936bcc(void (*a_function)());

struct ScriptContext
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

struct ScriptOwner
{
	ScriptContext* m_context;
};

void FUN_14270ac20(void* a_source, const char* a_message, int a_kind, char* a_buffer, int a_bufferSize);
void FUN_141b41ed0(void* a_result, BSFixedString* a_value);

// The value it describes: when its name is still the empty string, it is set to an error text for a comparison of
// Boolean values. Then the result is built from the name.
struct BooleanComparisonError
{
	void* m_unk00;
	ScriptOwner* m_owner;
	BSFixedString m_name;

	void FUN_142786160(void* a_result);
};

void BooleanComparisonError::FUN_142786160(void* a_result)
{
	if (!(DAT_1458d4178 & 1))
	{
		DAT_1458d4178 |= 1;
		new (&DAT_1458d4170) BSFixedString("");
		FUN_142936bcc(FUN_142b57d10);
	}

	if (m_name.m_data == DAT_1458d4170.m_data)
	{
		char buffer[1024];
		FUN_14270ac20(m_owner->m_context->m_unk10, "Boolean values cannot be greater than another", 2, buffer, 1024);
		m_name = buffer;
	}
	FUN_141b41ed0(a_result, &m_name);
}
}   // namespace f4m_142786160

// @f4 0x142786290
namespace f4m_142786290 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786290: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786290(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Array start index must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786290

// @f4 0x142786520
namespace f4m_142786520 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786520: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786520(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Struct values cannot be greater than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786520

// @f4 0x1427865d0
namespace f4m_1427865d0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1427865d0: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_1427865d0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Array add count must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_1427865d0

// @f4 0x1427868e0
namespace f4m_1427868e0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1427868e0: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_1427868e0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Variable isn't an array and cannot cleared", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_1427868e0

// @f4 0x142786990
namespace f4m_142786990 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786990: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786990(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Object values cannot be less than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786990

// @f4 0x142786a40
namespace f4m_142786a40 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786a40: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786a40(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Cannot access a variable of a None struct", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786a40

// @f4 0x142786ca0
namespace f4m_142786ca0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786ca0: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786ca0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Object values cannot be greater than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786ca0

// @f4 0x142786d50
namespace f4m_142786d50 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786d50: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786d50(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Array element index must be an integer", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786d50

// @f4 0x142786f60
namespace f4m_142786f60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_142786f60: when the value's text is still the empty string (a static built on first use), replaces it with a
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

void FUN_142786f60(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        FUN_14270ac20(value->source->messages->table, "Struct values cannot be less than another", 2, buffer,
                      sizeof(buffer));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_142786f60
