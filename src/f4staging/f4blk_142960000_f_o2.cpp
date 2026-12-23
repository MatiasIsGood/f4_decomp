// src/f4staging/f4blk_142960000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x14296f030
namespace f4m_14296f030 {
struct StringToken_14296f030 {
    uint8_t unk00[0x30];
};

extern const char* DAT_1438cc710;
extern const char* DAT_1438cc790;

StringToken_14296f030* FUN_141489d30(StringToken_14296f030* self, const char* str);
void* FUN_14148b6d0(void* self, const char* str);
void FUN_14148aae0(void* a, void* b);
void FUN_141489d80(StringToken_14296f030* self, int mode);
void FUN_1429705a0(void* self, StringToken_14296f030* token, int a, int b, int c);
void FUN_14148a8b0(StringToken_14296f030* self);

void* FUN_14296f030(void* self, int arg2, int arg3, int arg4)
{
    StringToken_14296f030 token;
    StringToken_14296f030* result = FUN_141489d30(&token, DAT_1438cc710);
    void* a = FUN_14148b6d0(self, DAT_1438cc790);
    FUN_14148aae0(a, result);
    FUN_141489d80(&token, 0);
    FUN_1429705a0(self, &token, arg2, arg3, arg4);
    FUN_14148a8b0(&token);
    return self;
}
}   // namespace f4m_14296f030

// @f4 0x14296f0e0
namespace f4m_14296f0e0 {
struct StringToken_14296f0e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct StringHolder_14296f0e0 {
    uint8_t unk00[0x100];
};

extern uint64_t DAT_1438cc728;
extern uint64_t DAT_1438cc730;

extern "C" StringToken_14296f0e0* FUN_141489d30(StringToken_14296f0e0* token, const char* text);
extern "C" void* FUN_14148b6d0(StringHolder_14296f0e0* holder, uint64_t key);
extern "C" void FUN_14148aae0(void* object, StringToken_14296f0e0* token);

StringHolder_14296f0e0* FUN_14296f0e0(StringHolder_14296f0e0* holder, const char* first, const char* second)
{
    if (first)
    {
        StringToken_14296f0e0 token;
        StringToken_14296f0e0* firstToken = FUN_141489d30(&token, first);
        void* firstObject = FUN_14148b6d0(holder, DAT_1438cc728);
        FUN_14148aae0(firstObject, firstToken);
    }

    if (second)
    {
        StringToken_14296f0e0 token;
        StringToken_14296f0e0* secondToken = FUN_141489d30(&token, second);
        void* secondObject = FUN_14148b6d0(holder, DAT_1438cc730);
        FUN_14148aae0(secondObject, secondToken);
    }

    return holder;
}
}   // namespace f4m_14296f0e0

// @f4 0x14296f170
namespace f4m_14296f170 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);

extern "C" void* DAT_1438cc6f0;
extern "C" void* DAT_1438cc790;

extern "C" void* FUN_14296f170(void* self)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, (const char*)DAT_1438cc6f0);
    void* obj = FUN_14148b6d0(self, (const char*)DAT_1438cc790);
    FUN_14148aae0(obj, result);
    return self;
}
}   // namespace f4m_14296f170

// @f4 0x14296f1c0
namespace f4m_14296f1c0 {
// FUN_14296f1c0: builds a token from the first registered string and adds it to the list
// selected by the second registered string.

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* a_text);

    unsigned char data[0x30];
};

struct TokenList
{
    void FUN_14148aae0(StringToken141489d30* a_token);
};

extern const char* DAT_1438cc6e8;
extern const char* DAT_1438cc790;

struct TokenRegistry
{
    TokenRegistry* FUN_14296f1c0();
    TokenList* FUN_14148b6d0(const char* a_name);
};

TokenRegistry* TokenRegistry::FUN_14296f1c0()
{
    StringToken141489d30 token;
    StringToken141489d30* initialised = token.InitFromString(DAT_1438cc6e8);
    FUN_14148b6d0(DAT_1438cc790)->FUN_14148aae0(initialised);
    return this;
}
}   // namespace f4m_14296f1c0

// @f4 0x14296f210
namespace f4m_14296f210 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);

extern "C" void* DAT_1438cc708;
extern "C" void* DAT_1438cc790;

extern "C" void* FUN_14296f210(void* self)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, (const char*)DAT_1438cc708);
    void* obj = FUN_14148b6d0(self, (const char*)DAT_1438cc790);
    FUN_14148aae0(obj, result);
    return self;
}
}   // namespace f4m_14296f210

// @f4 0x14296f260
namespace f4m_14296f260 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);

extern "C" void* DAT_1438cc700;
extern "C" void* DAT_1438cc790;

extern "C" void* FUN_14296f260(void* self)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, (const char*)DAT_1438cc700);
    void* obj = FUN_14148b6d0(self, (const char*)DAT_1438cc790);
    FUN_14148aae0(obj, result);
    return self;
}
}   // namespace f4m_14296f260

// @f4 0x14296f2b0
namespace f4m_14296f2b0 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);

extern "C" void* DAT_1438cc710;
extern "C" void* DAT_1438cc790;

extern "C" void* FUN_14296f2b0(void* self)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, (const char*)DAT_1438cc710);
    void* obj = FUN_14148b6d0(self, (const char*)DAT_1438cc790);
    FUN_14148aae0(obj, result);
    return self;
}
}   // namespace f4m_14296f2b0

// @f4 0x14296f300
namespace f4m_14296f300 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, const char* str);
extern "C" void* FUN_14148aae0(void* self, void* token);

extern "C" void* DAT_1438cc718;
extern "C" void* DAT_1438cc790;

extern "C" void* FUN_14296f300(void* self)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, (const char*)DAT_1438cc718);
    void* obj = FUN_14148b6d0(self, (const char*)DAT_1438cc790);
    FUN_14148aae0(obj, result);
    return self;
}
}   // namespace f4m_14296f300

// @f4 0x14296f350
namespace f4m_14296f350 {
extern uint64_t DAT_1438cc780;
extern uint64_t DAT_1438cc788;
extern uint64_t DAT_1438cc790;
uint64_t FUN_141489d30(uint64_t, uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);

uint64_t FUN_14296f350(uint64_t argument1,int64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc780));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc790));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  if (argument2 != 0) {
    value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(argument2));
    value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc788));
    FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace f4m_14296f350

// @f4 0x14296f3e0
namespace f4m_14296f3e0 {
struct StringToken_14296f030;

struct StringToken141489d30
{
    StringToken141489d30* InitFromString(const char* text);
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
};

extern const char* DAT_1438cc790;
extern const char* DAT_1438cc798;
extern const char* DAT_1438cc7a0;

void* FUN_14148b6d0(void* object, const char* name);
void FUN_141490100(void* target, StringToken141489d30* token);
void FUN_14148a8b0(StringToken_14296f030*);
void FUN_14148aae0(void*, void*);

void* FUN_14296f3e0(void* object, const char* text)
{
    StringToken141489d30 token;
    token.InitFromString(text);
    void* first = FUN_14148b6d0(object, DAT_1438cc798);
    FUN_141490100(first, &token);
    FUN_14148a8b0(reinterpret_cast<StringToken_14296f030*>(&token));
    StringToken141489d30* parsed = token.InitFromString(DAT_1438cc7a0);
    void* second = FUN_14148b6d0(object, DAT_1438cc790);
    FUN_14148aae0(second, parsed);
    return object;
}
}   // namespace f4m_14296f3e0

// @f4 0x14296f460
namespace f4m_14296f460 {
// A string token: an interned string with a type tag.  src: reasoned name
struct StringToken
{
    uint8_t m_auData[0x28];
};

// Initialises a token of the given kind.  src: reasoned name
extern "C" StringToken* FUN_141489ea0(StringToken* pToken, char cKind);

// Finds or adds the entry for a string key.  src: reasoned name
extern "C" StringToken* FUN_14148b6d0(void* pTable, const char* pKey);

// Assigns one token to another.  src: reasoned name
extern "C" StringToken* FUN_14148aae0(StringToken* pDst, const StringToken* pSrc);

// Re-initialises a token from a string.  src: reasoned name
extern "C" StringToken* FUN_141489d30(StringToken* pToken, const char* pString);

// The two global key strings and the literal.  src: reasoned name
extern "C" const char* DAT_1438cc738;
extern "C" const char* DAT_1438cc730;
extern "C" char DAT_1430a2e50[];  // "Deprecated."

// Registers the deprecation token in two string tables.  src: reasoned name
void* FUN_14296f460(void* pTable)
{
    StringToken kToken;
    StringToken* pToken = FUN_141489ea0(&kToken, 1);

    StringToken* pFirst = FUN_14148b6d0(pTable, DAT_1438cc738);
    FUN_14148aae0(pFirst, pToken);

    pToken = FUN_141489d30(&kToken, DAT_1430a2e50);

    StringToken* pSecond = FUN_14148b6d0(pTable, DAT_1438cc730);
    FUN_14148aae0(pSecond, pToken);

    return pTable;
}
}   // namespace f4m_14296f460

// @f4 0x14296f4e0
namespace f4m_14296f4e0 {
extern "C" void* FUN_141489ea0(void* self, uint8_t flag);
extern "C" void* FUN_14148b6d0(void* self, void* arg);
extern "C" void* FUN_14148aae0(void* self, void* arg);
extern "C" void* DAT_1438cc740;

extern "C" void* FUN_14296f4e0(void* self)
{
    uint8_t buf[0x28];
    void* tmp = FUN_141489ea0(buf, 1);
    void* a = FUN_14148b6d0(self, DAT_1438cc740);
    FUN_14148aae0(a, tmp);
    return self;
}
}   // namespace f4m_14296f4e0

// @f4 0x14296f530
namespace f4m_14296f530 {
extern "C" void* FUN_141489ea0(void* self, uint8_t flag);
extern "C" void* FUN_14148b6d0(void* self, void* arg);
extern "C" void* FUN_14148aae0(void* self, void* arg);
extern "C" void* DAT_1438cc748;

extern "C" void* FUN_14296f530(void* self)
{
    uint8_t buf[0x28];
    void* tmp = FUN_141489ea0(buf, 1);
    void* a = FUN_14148b6d0(self, DAT_1438cc748);
    FUN_14148aae0(a, tmp);
    return self;
}
}   // namespace f4m_14296f530

// @f4 0x14296f580
namespace f4m_14296f580 {
extern "C" void* FUN_141489d30(void* self, const char* str);
extern "C" void* FUN_14148b6d0(void* self, void* param);
extern "C" void* FUN_14148aae0(void* self, void* param);
extern "C" void* DAT_1438cc768;

extern "C" void* FUN_14296f580(void* self, const char* str)
{
    uint8_t token[0x30];
    void* result = FUN_141489d30(token, str);
    void* a = FUN_14148b6d0(self, DAT_1438cc768);
    FUN_14148aae0(a, result);
    return self;
}
}   // namespace f4m_14296f580

// @f4 0x14296f5d0
namespace f4m_14296f5d0 {
extern uint64_t DAT_1438cc770;
extern uint64_t DAT_1438cc778;
uint64_t FUN_141489d30(uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
uint64_t FUN_141489ea0(uint64_t, uint8_t);

uint64_t FUN_14296f5d0(uint64_t argument1,uint64_t argument2,char argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489d30((uint64_t)(value3));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc770));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  if (argument3 != '\0') {
    value1 = FUN_141489ea0((uint64_t)(value3),(uint8_t)(1));
    value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc778));
    FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  }
  return argument1;
}
}   // namespace f4m_14296f5d0

// @f4 0x14296f660
namespace f4m_14296f660 {
extern uint64_t DAT_1438cc6e8;
extern uint64_t DAT_1438cc790;
extern uint64_t DAT_1438cc7a8;
extern uint64_t DAT_1438cc7b0;
uint64_t FUN_141489d30(uint64_t, uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);

uint64_t FUN_14296f660(uint64_t argument1)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc7a8));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc790));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc6e8));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc7b0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_14296f660

// @f4 0x14296f6e0
namespace f4m_14296f6e0 {
// src: decorated symbol name in the executable
struct StringToken141489d30 {
public:
    StringToken141489d30* InitFromString(const char* text);

    char storage[48];
};

extern "C" const char* DAT_1438cc7a8;
extern "C" const char* DAT_1438cc790;
extern "C" const char* DAT_1438cc708;
extern "C" const char* DAT_1438cc7b0;

extern "C" void* FUN_14148b6d0(void* owner, const char* text);
extern "C" void FUN_14148aae0(void* target, StringToken141489d30* token);

void* FUN_14296f6e0(void* owner) {
    StringToken141489d30 token;

    StringToken141489d30* first = token.InitFromString(DAT_1438cc7a8);
    void* firstTarget = FUN_14148b6d0(owner, DAT_1438cc790);
    FUN_14148aae0(firstTarget, first);

    StringToken141489d30* second = token.InitFromString(DAT_1438cc708);
    void* secondTarget = FUN_14148b6d0(owner, DAT_1438cc7b0);
    FUN_14148aae0(secondTarget, second);

    return owner;
}
}   // namespace f4m_14296f6e0

// @f4 0x14296f760
namespace f4m_14296f760 {
struct Value
{
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* DAT_1438cc7a8;
extern const char* DAT_1438cc790;
extern const char* DAT_1438cc710;
extern const char* DAT_1438cc7b0;

Value* FUN_141489d30(Value* output, const char* text);
Value* FUN_14148b6d0(Value* object, const char* key);
void FUN_14148aae0(Value* target, Value* replacement);

Value* FUN_14296f760(Value* object)
{
    Value temporary;
    Value* text = FUN_141489d30(&temporary, DAT_1438cc7a8);
    FUN_14148aae0(FUN_14148b6d0(object, DAT_1438cc790), text);

    text = FUN_141489d30(&temporary, DAT_1438cc710);
    FUN_14148aae0(FUN_14148b6d0(object, DAT_1438cc7b0), text);
    return object;
}
}   // namespace f4m_14296f760

// @f4 0x14296f7e0
namespace f4m_14296f7e0 {
extern uint64_t DAT_1438cc720;
extern uint64_t DAT_1438cc790;
extern uint64_t DAT_1438cc7a8;
extern uint64_t DAT_1438cc7b0;
extern uint64_t DAT_1438cc7b8;
extern uint64_t DAT_1438cc7c0;
uint64_t FUN_141489d30(uint64_t, uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
uint64_t FUN_141489a10(uint64_t, uint64_t);

uint64_t FUN_14296f7e0(uint64_t argument1,uint64_t argument2,uint64_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint8_t value3 [48];
  
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc7a8));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc790));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489d30((uint64_t)(value3),(uint64_t)(DAT_1438cc720));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc7b0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489a10((uint64_t)(value3),(uint64_t)(argument2));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc7b8));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  value1 = FUN_141489a10((uint64_t)(value3),(uint64_t)(argument3));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc7c0));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  return argument1;
}
}   // namespace f4m_14296f7e0

// @f4 0x14296f8d0
namespace f4m_14296f8d0 {
namespace Json
{
    class Value;
}

extern const char* DAT_1438cc790;
extern const char* DAT_1438cc7a8;
extern const char* DAT_1438cc7b0;
extern const char* DAT_1438cc720;

bool FUN_1414982d0(const Json::Value* self, const char* key);
Json::Value& FUN_14148b6d0(Json::Value* self, const char* key);
const char* FUN_141490280(const Json::Value* self);

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);

class BGSJSONUtil
{
public:
    static bool GetIsTupleArrayType(Json::Value& arHelpData);
};

// src: PC_PDB_2019 0x14296f8d0
bool BGSJSONUtil::GetIsTupleArrayType(Json::Value& arHelpData)
{
    bool isTuple = false;
    if (FUN_1414982d0(&arHelpData, DAT_1438cc790))
    {
        const char* type = FUN_141490280(&FUN_14148b6d0(&arHelpData, DAT_1438cc790));
        if (type)
        {
            isTuple = _stricmp(type, DAT_1438cc7a8) == 0;
            if (isTuple)
            {
                if (FUN_1414982d0(&arHelpData, DAT_1438cc7b0))
                {
                    type = FUN_141490280(&FUN_14148b6d0(&arHelpData, DAT_1438cc7b0));
                }
                if (type)
                {
                    isTuple = _stricmp(type, DAT_1438cc720) == 0;
                }
            }
        }
    }
    return isTuple;
}
}   // namespace f4m_14296f8d0

// @f4 0x14296fa00
namespace f4m_14296fa00 {
extern void* DAT_1438cc798;
void* FUN_14148b960(void* object, void* key);
void FUN_14149fe80(void* entry);

// Looks the global key at 0x1438cc798 up for the object and passes the result to FUN_14149fe80.
void FUN_14296fa00(void* object)
{
    FUN_14149fe80(FUN_14148b960(object, DAT_1438cc798));
}
}   // namespace f4m_14296fa00

// @f4 0x14296fa30
namespace f4m_14296fa30 {
extern void* DAT_1438cc798;
void* FUN_14148b960(void* object, void* key);
void* FUN_14148b810(void* entry, uint32_t index);
void FUN_141490280(void* entry);

// Looks up the global key, then entry index of it, and passes that to FUN_141490280.
void FUN_14296fa30(void* object, uint32_t index)
{
    FUN_141490280(FUN_14148b810(FUN_14148b960(object, DAT_1438cc798), index));
}
}   // namespace f4m_14296fa30

// @f4 0x14296fa70
namespace f4m_14296fa70 {
extern void* DAT_1438cc6b8;
extern void* DAT_1438cc6c0;
extern void* DAT_1438cc6c8;
extern void* DAT_1438cc750;
extern void* DAT_1438cc760;
void* FUN_141489a10(void*, void*);
void* FUN_141489c90(void*, int);
void* FUN_141489cc0(void*, double);
void* FUN_141489d80(void*, int);
void* FUN_14148a8b0(void*);
void* FUN_14148aae0(void*, void*);
void* FUN_14148b6d0(void*, void*);

struct JsonValue
{
    unsigned char data[40];
};

struct JsonTemp
{
    unsigned char data[40];
};

void* FUN_14296fa70(void* apArg1, float apArg2, float apArg3, float apArg4, int apArg5)
{
    JsonValue root;
    JsonTemp temp;
    FUN_141489d80(&root, 0);
    void* result2 = FUN_141489cc0(&temp, (double)apArg2);
    void* result3 = FUN_14148b6d0(&root, DAT_1438cc6b8);
    FUN_14148aae0(result3, result2);
    void* result5 = FUN_141489cc0(&temp, (double)apArg3);
    void* result6 = FUN_14148b6d0(&root, DAT_1438cc6c0);
    FUN_14148aae0(result6, result5);
    void* result8 = FUN_141489cc0(&temp, (double)apArg4);
    void* result9 = FUN_14148b6d0(&root, DAT_1438cc6c8);
    FUN_14148aae0(result9, result8);
    void* result11 = FUN_141489c90(&temp, apArg5);
    void* result12 = FUN_14148b6d0(&root, DAT_1438cc760);
    FUN_14148aae0(result12, result11);
    void* result14 = FUN_141489a10(&temp, &root);
    void* result15 = FUN_14148b6d0(apArg1, DAT_1438cc750);
    FUN_14148aae0(result15, result14);
    FUN_14148a8b0(&root);
    return apArg1;
}
}   // namespace f4m_14296fa70

// @f4 0x14296fcf0
namespace f4m_14296fcf0 {
extern uint64_t DAT_1438cc790;
extern uint64_t DAT_1438cc798;
extern uint64_t DAT_1438cc7a0;
uint64_t FUN_141489d30(uint64_t, uint64_t);
uint64_t FUN_14148b6d0(uint64_t, uint64_t);
void FUN_14148aae0(uint64_t, uint64_t);
void FUN_141489d80(uint64_t, uint64_t);
void FUN_14149ed30(uint64_t, uint64_t);
uint64_t FUN_14148b470(uint64_t, uint64_t);
uint64_t FUN_141489a10(uint64_t, uint64_t);
void FUN_14148a8b0(uint64_t);

uint64_t FUN_14296fcf0(uint64_t argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;
  uint64_t value2;
  uint32_t value3;
  uint8_t value4 [40];
  uint8_t value5 [40];
  
  value1 = FUN_141489d30((uint64_t)(value5),(uint64_t)(DAT_1438cc7a0));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc790));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  FUN_141489d80((uint64_t)(value4),(uint64_t)(6));
  FUN_14149ed30((uint64_t)(value4),(uint64_t)(argument3));
  value3 = 0;
  if (argument3 != 0) {
    do {
      value1 = FUN_141489d30((uint64_t)(value5),(uint64_t)(*argument2));
      value2 = FUN_14148b470((uint64_t)(value4),(uint64_t)(value3));
      FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
      value3 = value3 + 1;
      argument2 = argument2 + 1;
    } while (value3 < argument3);
  }
  value1 = FUN_141489a10((uint64_t)(value5),(uint64_t)(value4));
  value2 = FUN_14148b6d0((uint64_t)(argument1),(uint64_t)(DAT_1438cc798));
  FUN_14148aae0((uint64_t)(value2),(uint64_t)(value1));
  FUN_14148a8b0((uint64_t)(value4));
  return argument1;
}
}   // namespace f4m_14296fcf0

// @f4 0x14296fe00
namespace f4m_14296fe00 {
extern void* DAT_1438cc768;

bool FUN_1414982d0(void* object, void* data);
void* FUN_14148b6d0(void* object, void* data);
void* FUN_141490280(void* result);

void* FUN_14296fe00(void* object)
{
    if (FUN_1414982d0(object, DAT_1438cc768))
    {
        void* result = FUN_14148b6d0(object, DAT_1438cc768);
        return FUN_141490280(result);
    }
    return NULL;
}
}   // namespace f4m_14296fe00

// @f4 0x14296fe50
namespace f4m_14296fe50 {
// `anonymous namespace'::DEPENDENCY_JSON_NAME, the JSON key "dependencyName". // src: PDB 1.10.155
extern const char* DAT_1438cc770;

// Json::Value::isMember(Json::Value* self, const char* key) -> bool // src: PDB 1.10.155
extern bool FUN_1414982d0(void* self, const char* key);
// Json::Value::operator[](Json::Value* self, const char* key) -> Json::Value* // src: PDB 1.10.155
extern void* FUN_14148b6d0(void* self, const char* key);
// Json::Value::asCString(Json::Value* self) -> const char* // src: PDB 1.10.155
extern const char* FUN_141490280(void* self);

// BGSJSONUtil::GetDependencyName // src: PDB 1.10.155
const char* FUN_14296fe50(void* arGroup)
{
    if (FUN_1414982d0(arGroup, DAT_1438cc770))
        return FUN_141490280(FUN_14148b6d0(arGroup, DAT_1438cc770));
    return nullptr;
}
}   // namespace f4m_14296fe50

// @f4 0x14296fec0
namespace f4m_14296fec0 {
extern void* DAT_1438cc728;

bool FUN_1414982d0(void* object, void* data);
void* FUN_14148b6d0(void* object, void* data);
void* FUN_141490280(void* result);

void* FUN_14296fec0(void* object)
{
    if (FUN_1414982d0(object, DAT_1438cc728))
    {
        void* result = FUN_14148b6d0(object, DAT_1438cc728);
        return FUN_141490280(result);
    }
    return NULL;
}
}   // namespace f4m_14296fec0

// @f4 0x14296ff10
namespace f4m_14296ff10 {
extern void* DAT_1438cc730;

bool FUN_1414982d0(void* object, void* data);
void* FUN_14148b6d0(void* object, void* data);
void* FUN_141490280(void* result);

void* FUN_14296ff10(void* object)
{
    if (FUN_1414982d0(object, DAT_1438cc730))
    {
        void* result = FUN_14148b6d0(object, DAT_1438cc730);
        return FUN_141490280(result);
    }
    return NULL;
}
}   // namespace f4m_14296ff10

// @f4 0x14296ff60
#pragma push_macro("P")
namespace f4m_14296ff60 {
extern "C"
{
extern unsigned char DAT_1438cc790[];
extern unsigned char DAT_1438cc6f0[];
extern unsigned char DAT_1438cc6e8[];
extern unsigned char DAT_1438cc708[];
extern unsigned char DAT_1438cc700[];
extern unsigned char DAT_1438cc710[];
extern unsigned char DAT_1438cc718[];
extern unsigned char DAT_1438cc780[];
extern unsigned char DAT_1438cc7a0[];
}

#define P(p) (*(char const* const*)(p))

namespace Json
{
class Value
{
public:
	bool isMember(char const*) const;
	Value& operator[](char const*);
	char const* asCString() const;
};
}

enum DataType
{
	TYPE_NONE = 0
};

// src: PC_PDB_2019 0x14296ff60
DataType FUN_14296ff60(Json::Value& help)
{
	int result = 0;
	if (help.isMember(P(DAT_1438cc790)))
	{
		char const* s = help[P(DAT_1438cc790)].asCString();
		if (s)
		{
			if (!_stricmp(s, P(DAT_1438cc6f0))) result = 1;
			else if (!_stricmp(s, P(DAT_1438cc6e8))) result = 2;
			else if (!_stricmp(s, P(DAT_1438cc708))) result = 3;
			else if (!_stricmp(s, P(DAT_1438cc700))) result = 4;
			else if (!_stricmp(s, P(DAT_1438cc710))) result = 5;
			else if (!_stricmp(s, P(DAT_1438cc718))) result = 6;
			else if (!_stricmp(s, P(DAT_1438cc780))) result = 7;
			else if (!_stricmp(s, P(DAT_1438cc7a0))) result = 8;
		}
	}
	return (DataType)result;
}
}   // namespace f4m_14296ff60
#pragma pop_macro("P")
