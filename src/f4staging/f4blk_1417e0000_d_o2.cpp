// src/f4staging/f4blk_1417e0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ed800
namespace f4m_1417ed800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7200(void*, Object2*, int);
void* FUN_1417ed900(void*, void*);
void* FUN_141941fd0(void*, void*);

void* FUN_1417ed800(Object* apArg1)
{
    unsigned char tmp[16];
    void* result = FUN_141941fd0(apArg1, tmp);
    void* result2 = FUN_1417ed900(apArg1, result);
    Object2* sub = (Object2*)&apArg1->m100;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, sub, 8);
    }
    void* value5 = sub->m0;
    ((void**)sub->m0)[(__int64)sub->m8] = result2;
    ++sub->m8;
    return value5;
}
}   // namespace f4m_1417ed800

// @f4 0x1417ed870
namespace f4m_1417ed870 {
struct SubString_1417ed870
{
    uint64_t unk00;              
    uint64_t unk08;              
};

struct Parser_1417ed870
{
    int status;                  
    uint8_t unk04[0xfc];         
    uint64_t* blocks;            
    int blockCount;              
};

int FUN_1417edaf0(Parser_1417ed870* parser);
SubString_1417ed870* FUN_141941fd0(Parser_1417ed870* parser, SubString_1417ed870* out);
uint64_t FUN_1417ed900(Parser_1417ed870* parser, const SubString_1417ed870* name);
int FUN_141941f10(Parser_1417ed870* parser);

Parser_1417ed870* FUN_1417ed870(Parser_1417ed870* parser, Parser_1417ed870* result)
{
    FUN_1417edaf0(parser);

    SubString_1417ed870 name;
    SubString_1417ed870* blockName = FUN_141941fd0(parser, &name);
    uint64_t value = FUN_1417ed900(parser, blockName);

    int* __restrict countPtr = &parser->blockCount;
    if (*countPtr <= 0)
    {
        result->status = 1;
        return result;
    }

    if (value != parser->blocks[parser->blockCount - 1])
    {
        result->status = 1;
        return result;
    }

    FUN_141941f10(parser);
    --parser->blockCount;
    result->status = 0;
    return result;
}
}   // namespace f4m_1417ed870

// @f4 0x1417eda70
namespace f4m_1417eda70 {
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkSubString {
    hkSubString() : m_start(0), m_end(0) {}
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};
class hkXmlStreamParser {
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
};
struct Reader { hkXmlStreamParser m_parser; };
const char* FUN_1417ed900(Reader* apReader, const hkSubString& arString);   // (anonymous namespace)::Reader::_getString

// (anonymous namespace)::Reader::_getAttribute(const char* key)
const char* FUN_1417eda70(Reader* apReader, const char* key) {
    hkSubString value;
    if (apReader->m_parser.getValue(key, value).m_enum == 0) {
        if (value.length() >= 2 && value.m_start[0] == '"' && value.m_end[-1] == '"') {
            value.m_start++;
            value.m_end--;
            return FUN_1417ed900(apReader, value);
        }
    }
    return 0;
}
}   // namespace f4m_1417eda70

// @f4 0x1417edaf0
namespace f4m_1417edaf0 {
class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_INVALID = 0,
        TOKEN_OPEN = 1,
        TOKEN_CLOSE = 2,
        TOKEN_NAME = 3,
        TOKEN_VALUE = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_END = 6
    };

    Token advance();
    Token _skipWhiteSpace();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    Token m_token;
};

// src: PC_PDB_2019 0x1417edaf0
hkXmlStreamParser::Token hkXmlStreamParser::_skipWhiteSpace()
{
    Token token = m_token;
    while (token == TOKEN_WHITESPACE)
        token = advance();
    return token;
}
}   // namespace f4m_1417edaf0

// @f4 0x1417edb20
namespace f4m_1417edb20 {
struct hkSubString {
public:
 const char* m_start;const char* m_end;
 hkSubString():m_start(0),m_end(0){}
 hkBool operator==(const char*)const;
};
class hkXmlStreamParser {public:hkResult getValue(const char*,hkSubString&)const;};
class Reader {
 hkXmlStreamParser m_parser;
protected:hkBool _getBoolAttribute(const char*,hkBool);
};
// src: PC_PDB_2019 0x1417edb20
hkBool Reader::_getBoolAttribute(const char* key,hkBool defaultValue) {
 hkSubString value;
 if(m_parser.getValue(key,value)==HK_SUCCESS){
  if(value=="\"true\"")return true;
  if(value=="\"false\"")return false;
 }
 return defaultValue;
}
}   // namespace f4m_1417edb20

// @f4 0x1417ede90
namespace f4m_1417ede90 {
namespace hkString
{
    int strCmp(const char* a, const char* b);  // src: PC_PDB_2019 0x141654840
    int strNcmp(const char* a, const char* b, int count);  // src: PC_PDB_2019 0x141654870
    int atoi(const char* text, int base);  // src: PC_PDB_2019 0x141654a60
}

// src: PC_PDB_2019 0x141936050
class hkTypeManager
{
public:
    // src: PC_PDB_2019 hkTypeManager::Type
    struct Type;

    Type* addClass(const char* className);  // src: PC_PDB_2019 0x141936050
    Type* makePointer(Type* type);  // src: PC_PDB_2019 0x1419368c0
    Type* makeTuple(Type* type, int count);  // src: PC_PDB_2019 0x141936920

    char pad0[0x18];
    Type* m_builtInTypes[10];
};

class Registry_1417ede90
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual hkTypeManager* unk60();
};

inline bool isNumber_1417ede90(const char* text)
{
    while (*text)
    {
        if (*text < '0' || *text > '9')
        {
            break;
        }
        ++text;
    }
    return *text == 0;
}

namespace
{
// src: PC_PDB_2019 0x1417ede90
class Reader
{
protected:
    hkTypeManager::Type* _getType(const char* name, const char* className);

public:
    char pad0[0xb8];
    Registry_1417ede90* unkB8;
};

// src: PC_PDB_2019 0x1417ede90
hkTypeManager::Type* Reader::_getType(const char* name, const char* className)
{
    hkTypeManager* manager = unkB8->unk60();
    switch (name[0])
    {
    case 'b':
        if (hkString::strCmp(name, "byte") == 0)
        {
            return manager->m_builtInTypes[2];
        }
        break;
    case 'i':
        if (hkString::strCmp(name, "int") == 0)
        {
            return manager->m_builtInTypes[4];
        }
        break;
    case 'r':
        if (hkString::strCmp(name, "real") == 0)
        {
            return manager->m_builtInTypes[3];
        }
        if (hkString::strCmp(name, "ref") == 0)
        {
            return manager->makePointer(manager->addClass(className));
        }
        break;
    case 's':
        if (hkString::strCmp(name, "string") == 0)
        {
            return manager->m_builtInTypes[5];
        }
        if (hkString::strCmp(name, "struct") == 0)
        {
            return manager->addClass(className);
        }
        break;
    case 'v':
        if (hkString::strCmp(name, "void") == 0)
        {
            return manager->m_builtInTypes[1];
        }
        if (hkString::strNcmp(name, "vec", 3) == 0)
        {
            if (isNumber_1417ede90(name + 3))
            {
                return manager->makeTuple(manager->m_builtInTypes[3], hkString::atoi(name + 3, 0));
            }
        }
        break;
    }
    return 0;
}
}
}   // namespace f4m_1417ede90
