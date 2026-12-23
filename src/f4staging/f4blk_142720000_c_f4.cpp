// src/f4staging/f4blk_142720000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x14272c3e0
namespace f4m_14272c3e0 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void FUN_14272c3e0(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c3e0

// @f4 0x14272c430
namespace f4m_14272c430 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void FUN_14272c430(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c430

// @f4 0x14272c480
namespace f4m_14272c480 {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void FUN_14272c480(void* a_memory, void* a_owner, const BSFixedString& a_name, const uint64_t& a_value)
{
    new (a_memory) NamedEntry(a_owner, a_name, a_value);
}
}   // namespace f4m_14272c480

// @f4 0x14272c4d0
namespace f4m_14272c4d0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}


struct ObjVariableEntry
{
    ObjVariableEntry(ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue)
        : kKey(aKey), kValue(aValue), pNext(apNext) {}

    BSFixedString kKey;
    BSScript::UnlinkedTypes::ObjVariable kValue;
    ObjVariableEntry* pNext;
};

struct ObjVariableTableKernel
{
    static void FUN_14272c4d0(ObjVariableEntry* apEntry, ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue);
};

void ObjVariableTableKernel::FUN_14272c4d0(ObjVariableEntry* apEntry, ObjVariableEntry* apNext, const BSFixedString& aKey, const BSScript::UnlinkedTypes::ObjVariable& aValue)
{
    new (apEntry) ObjVariableEntry(apNext, aKey, aValue);
}
}   // namespace f4m_14272c4d0

// @f4 0x14272ce20
namespace f4m_14272ce20 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_14272ce20: when the value's text is still the empty string (a static built on first use), replaces it with a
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
extern const char DAT_14307d248[];   // the message format
const char* FUN_141b41fe0(Owner* owner);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_14272ce20(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307d248, FUN_141b41fe0(owner));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_14272ce20

// @f4 0x14272ced0
namespace f4m_14272ced0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_14272ced0: when the value's text is still the empty string (a static built on first use), replaces it with a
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
extern const char DAT_14307d1d8[];   // the message format
const char* FUN_141b41fe0(Owner* owner);
void FUN_141b41ed0(Destination* destination, const BSFixedString* text);

void FUN_14272ced0(ErrorValue* value, Destination* destination)
{
    if (value->text == EmptyString())
    {
        char buffer[0x400];
        Owner* owner = value->link->owner;
        FormatTextBuffer(buffer, sizeof(buffer), DAT_14307d1d8, FUN_141b41fe0(owner));
        value->text = buffer;
    }
    FUN_141b41ed0(destination, &value->text);
}
}   // namespace f4m_14272ced0
