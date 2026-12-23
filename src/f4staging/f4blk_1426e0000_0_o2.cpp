// src/f4staging/f4blk_1426e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1426e0130
namespace f4m_1426e0130 {
int32_t FUN_142682470(const void* a, const void* b); // compares two names

// src: reasoned (an entry named at 0x08)
struct Entry_1426e0130
{
    uint64_t unk00;
    uint8_t  name[8]; // 0x08
};

// src: reasoned (a sort predicate)
struct NameLess_1426e0130
{
    bool FUN_1426e0130(const Entry_1426e0130* a, const Entry_1426e0130* b) const;
};

// Whether a's name sorts before b's.
bool NameLess_1426e0130::FUN_1426e0130(const Entry_1426e0130* a, const Entry_1426e0130* b) const
{
    return FUN_142682470(a->name, b->name) < 0;
}
}   // namespace f4m_1426e0130

// @f4 0x1426e0190
namespace f4m_1426e0190 {
struct jReadElement;

namespace bnet {
// src: PDB 1.10.155
struct ElementNode {
    char pad_0x0[0x30];
    __int64 count;         // 0x30
    ElementNode* elements; // 0x38
    char pad_0x40[8];
};
}

// src: PDB 1.10.155
struct __declspec(align(8)) lessThanKey {};

extern "C" {
__int64 FUN_1426e0880(char* a1, char* a2, jReadElement* a3, int* a4, bnet::ElementNode* a5);
void FUN_1426df700(bnet::ElementNode* first, bnet::ElementNode* last, __int64 count, lessThanKey pred);
}

// jRead  // src: PDB 1.10.155
__int64 jRead(char* a1, char* a2, jReadElement* a3, bnet::ElementNode* a4)
{
    __int64 result = FUN_1426e0880(a1, a2, a3, nullptr, a4);
    if (a4 != nullptr) {
        bnet::ElementNode* first = a4->elements;
        bnet::ElementNode* last = first + a4->count;
        FUN_1426df700(first, last, last - first, lessThanKey());
    }
    return result;
}
}   // namespace f4m_1426e0190

// @f4 0x1426e0200
namespace f4m_1426e0200 {
extern uint8_t DAT_142c4bb83;
uint8_t FUN_1426df700(int64_t, int64_t, int64_t, uint64_t);
int64_t FUN_1426e06f0(uint64_t, int *);
int64_t FUN_1426e0880(int64_t, uint8_t *, uint32_t *, uint64_t, int64_t);

int64_t FUN_1426e0200(uint64_t a1,uint32_t *a2,int64_t a3)
{
    int64_t v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    int home_20;

    v3 = FUN_1426e06f0(a1,&home_20);
    if ((home_20 - 2U & 0xfffffff7) != 0) {
        v4 = 0xd;
        if (home_20 != 0xc) {
            v4 = 9;
        }
        *a2 = 0;
        a2[6] = v4;
        return v3;
    }
    v3 = FUN_1426e0880(v3 + 1,&DAT_142c4bb83,a2,0,a3);
    if (a3 != 0) {
        v2 = *(int64_t *)(a3 + 0x38);
        v1 = v2 + *(int64_t *)(a3 + 0x30) * 0x48;
        FUN_1426df700(v2,v1,(v1 - v2) / 0x48,0);
    }
    return v3;
}
}   // namespace f4m_1426e0200

// @f4 0x1426e02c0
namespace f4m_1426e02c0 {
// One parsed JSON value: its kind, the number of array members, the span it
// covers in the text and an error code.
struct jReadElement {
    int dataType;
    int elements;
    int bytelen;
    const char* pValue;
    int error;
};

namespace bnet {
// A counted array of T with its allocator.
template <class T>
struct NodeArray {
    size_t count;
    T* data;
    void* allocator;

    T& operator[](size_t i) { return data[i]; }
    T* begin() { return data; }
    T* end() { return data + count; }
};

// One node of a parsed JSON tree; its children sit in an array.
class ElementNode {
public:
    char name[0x30];
    NodeArray<ElementNode> children;   // 0x30
};
}


extern char DAT_142c4bb83[];
char* FUN_1426e0880(char* text, char* query, jReadElement* result, int* queryParams, bnet::ElementNode* node);
char* FUN_1426e06f0(char* text, int* token);
void FUN_1426df700(bnet::ElementNode* first, bnet::ElementNode* last, ptrdiff_t count, int less);

// src: PDB 1.10.155
char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* node)
{
    jReadElement jElement;
    int jTok;
    size_t index = 0;

    pResult->dataType = 2;
    pResult->elements = 0;
    pResult->pValue = pJson;
    pResult->error = 0;
    if (pJson[1] == ']')
        return pJson + 2;

    while (1) {
        if (node) {
            bnet::ElementNode* child = &node->children[index];
            pJson = FUN_1426e0880(pJson + 1, DAT_142c4bb83, &jElement, NULL, child);
            if (child) {
                bnet::ElementNode* first = child->children.begin();
                bnet::ElementNode* last = child->children.end();
                FUN_1426df700(first, last, last - first, 0);
            }
        } else {
            pJson = FUN_1426e0880(pJson + 1, DAT_142c4bb83, &jElement, NULL, NULL);
        }
        if (pResult->error != 0)
            break;
        pJson = FUN_1426e06f0(pJson, &jTok);
        pResult->elements++;
        if (jTok == 12) {
            pJson++;
            break;
        }
        if (jTok != 10) {
            pResult->error = 9;
            break;
        }
        index++;
    }
    pResult->bytelen = (int)(pJson - pResult->pValue);
    return pJson;
}
}   // namespace f4m_1426e02c0

// @f4 0x1426e0410
namespace f4m_1426e0410 {
enum JsonType {
  Invalid,
  Object,
  Array,
  String,
  Number,
  Boolean,
  Null,
  MemberName,
  Colon,
  EndOfInput,
  Comma,
  CloseObject,
  CloseArray
};
enum JsonError {
  NoError,
  ExpectedName = 3,
  ExpectedColon,
  ExpectedSeparator = 6,
  MemberNotFound = 11
};

struct JsonToken {
  JsonType type;
  int members;
  int length;
  const char *start;
  JsonError error;
};
struct TextView {
  const char *data;
  size_t length;
  void set(const char *p, size_t n) {
    data = p;
    length = n;
  }
};
struct JsonNode {
  JsonType type;
  TextView name, text;
  size_t capacity, count;
  JsonNode *children;
  void *allocator;

  void sortChildren();
};
extern void FUN_1426df700(JsonNode *first, JsonNode *last, ptrdiff_t distance,
                          char predicate);
inline void JsonNode::sortChildren() {
  JsonNode *last = children + count;
  FUN_1426df700(children, last, last - children, 0);
}
extern const char *FUN_1426e06f0(const char *, JsonType &);
extern const char *FUN_1426e0880(const char *, const char *path, JsonToken &,
                                 unsigned pathLength, JsonNode *);
extern const char DAT_142c4bb83[];

static inline const char *skipSpace(const char *cursor) {
  while (*cursor && *cursor <= ' ')
    ++cursor;
  return cursor;
}
inline const char *FUN_1426e07f0(const char *cursor, JsonToken &token,
                                 char quote) {
  token.type = Invalid;
  token.members = 1;
  token.length = 0;
  cursor = skipSpace(cursor);
  if (*cursor == quote) {
    token.start = ++cursor;
    token.length = 0;
    unsigned short escaped = 0;
    while (*cursor) {
      if (escaped)
        escaped = 0;
      else if (*cursor == '\\')
        escaped = 1;
      else if (*cursor == quote) {
        token.type = String;
        ++cursor;
        break;
      }
      ++token.length;
      ++cursor;
    }
  }
  return cursor;
}

const char *FUN_1426e0410(const char *cursor, JsonToken &token,
                          int requestedMember, JsonNode *node) {
  token.start = cursor;
  token.type = Object;
  token.members = 0;
  token.error = NoError;
  if (cursor[1] == '}') {
    cursor += 2;
  } else {
    JsonToken value;
    size_t index = 0;
    for (;;) {
      cursor = FUN_1426e07f0(cursor + 1, value, '"');
      if (node && node->count > index) {
        node->children[index].name.set(value.start, value.length);
      }
      if (value.type != String) {
        token.error = ExpectedName;
        break;
      }
      if (token.members == requestedMember) {
        token = value;
        token.type = MemberName;
        return cursor;
      }
      JsonType next;
      cursor = FUN_1426e06f0(cursor, next);
      if (next != Colon) {
        token.error = ExpectedColon;
        break;
      }
      if (node) {
        JsonNode *member = &node->children[index];
        cursor = FUN_1426e0880(cursor + 1, DAT_142c4bb83, value, 0, member);
        if (member)
          member->sortChildren();
        if (value.type != Object && value.type != Array) {
          node->children[index].type = value.type;
          node->children[index].text.set(value.start, value.length);
        }
      } else {
        cursor = FUN_1426e0880(cursor + 1, DAT_142c4bb83, value, 0, 0);
      }
      if (token.error != NoError)
        break;
      cursor = FUN_1426e06f0(cursor, next);
      ++token.members;
      if (next == CloseObject) {
        ++cursor;
        break;
      }
      if (next != Comma) {
        token.error = ExpectedSeparator;
        break;
      }
      ++index;
    }
    if (requestedMember >= 0) {
      token.type = Invalid;
      token.error = MemberNotFound;
    } else {
      token.length = static_cast<int>(cursor - token.start);
    }
  }
  if (node) {
    node->text.set(token.start, token.length);
  }
  return cursor;
}
}   // namespace f4m_1426e0410

// @f4 0x1426e06f0
namespace f4m_1426e06f0 {
// src: reasoned from the leading characters recognized for each token
enum TokenKind
{
    TokenUnknown = 0,
    TokenObjectBegin = 1,
    TokenArrayBegin = 2,
    TokenString = 3,
    TokenNumber = 4,
    TokenBoolean = 5,
    TokenNull = 6,
    TokenColon = 8,
    TokenEnd = 9,
    TokenComma = 10,
    TokenObjectEnd = 11,
    TokenArrayEnd = 12,
    TokenAsterisk = 13
};

// src: reasoned from skipping whitespace and classifying the first token character
const char* FUN_1426e06f0(const char* text, TokenKind* kind)
{
    char leading = *text;
    const char* cursor = text;
    while (leading && leading <= ' ')
        leading = *++cursor;

    const char first = *cursor;
    if (first == '\0')
        *kind = TokenEnd;
    else if (first == '"' || first == '\'')
        *kind = TokenString;
    else if (first >= '0' && first <= '9')
        *kind = TokenNumber;
    else if (first == '-')
        *kind = TokenNumber;
    else if (first == '{')
        *kind = TokenObjectBegin;
    else if (first == '[')
        *kind = TokenArrayBegin;
    else if (first == '}')
        *kind = TokenObjectEnd;
    else if (first == ']')
        *kind = TokenArrayEnd;
    else if (first == 't' || first == 'f')
        *kind = TokenBoolean;
    else if (first == 'n')
        *kind = TokenNull;
    else if (first == ':')
        *kind = TokenColon;
    else if (first == ',')
        *kind = TokenComma;
    else
        *kind = first == '*' ? TokenAsterisk : TokenUnknown;
    return cursor;
}
}   // namespace f4m_1426e06f0

// @f4 0x1426e07f0
namespace f4m_1426e07f0 {
struct QuotedToken {
    uint32_t kind;
    uint32_t line;
    uint32_t length;
    const char* text;
};

const char* FUN_1426e07f0(const char* input, QuotedToken* token, char delimiter)
{
    token->kind = 0;
    token->line = 1;
    token->length = 0;

    while (*input && *input <= ' ') {
        ++input;
    }

    if (*input == delimiter) {
        const char* cursor = input + 1;
        token->length = 0;
        token->text = cursor;
        uint16_t escaped = 0;
        while (*cursor) {
            if (escaped) {
                escaped = 0;
            } else if (*cursor == '\\') {
                escaped = 1;
            } else if (*cursor == delimiter) {
                token->kind = 3;
                ++cursor;
                break;
            }
            ++token->length;
            ++cursor;
        }
        return cursor;
    }
    return input;
}
}   // namespace f4m_1426e07f0

// @f4 0x1426e0880
namespace f4m_1426e0880 {
// The Bethesda.net client uses jRead, which builds a tree of ElementNodes while reading a reply.

// Token types (jRead's JREAD_ values).
enum {
    JREAD_ERROR = 0,        // general error, eof etc.
    JREAD_OBJECT = 1,       // "{"
    JREAD_ARRAY = 2,        // "["
    JREAD_STRING = 3,       // "string"
    JREAD_NUMBER = 4,       // number (may be -ve) int or float
    JREAD_BOOL = 5,         // true or false
    JREAD_NULL = 6,         // null
    JREAD_KEY = 7,          // object "key"
    JREAD_COLON = 8,        // ":"
    JREAD_EOL = 9,          // end of input string (ptr at '\0')
    JREAD_COMMA = 10,       // ","
    JREAD_EOBJECT = 11,     // "}"
    JREAD_EARRAY = 12,      // "]"
    JREAD_QPARAM = 13       // "*" query string parameter
};

// The result of a read.
struct jReadElement {
    int dataType;           // one of JREAD_...
    int elements;           // number of elements (e.g. elements in array or object)
    int bytelen;            // byte length of element (e.g. length of string, array text "[ ... ]" etc.)
    void* pValue;           // pointer to value string in JSON text
    int error;              // error value if dataType == JREAD_ERROR
};

namespace bnet {

    // A view into the reply text.
    struct StringRef {
        StringRef() {}
        StringRef(const char* apData, unsigned __int64 auiSize) : pData(apData), uiSize(auiSize) {}

        const char* pData;
        unsigned __int64 uiSize;
    };

    // Contiguous array of child ElementNodes embedded in ElementNode (0x18 bytes).
    template <class T>
    struct ElementArray {
        unsigned __int64 uiReserved;        // 0x00
        unsigned __int64 uiSize;            // 0x08
        T* pData;                           // 0x10

        T* begin() { return pData; }
        T* end() { return &pData[uiSize]; }
    };

    // A node of the parsed reply (0x48 bytes).
    class ElementNode {
    public:
        int iType;                          // 0x00
        StringRef kName;                    // 0x08
        StringRef kValue;                   // 0x18
        ElementArray<ElementNode> kChildren; // 0x28
        ElementNode* pParent;               // 0x40
    };

}  // namespace bnet

// Orders child nodes by key (a global functor in the library).
struct lessThanKey {
};

extern char DAT_142c4bb83[];   // ""

char* FUN_1426e0410(char* pJson, jReadElement* pResult, int keyIndex, bnet::ElementNode* apNode);                // jReadCountObject
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode);
int FUN_1426e0ef0(char* pJson);                                                                                  // jReadTextLen
void FUN_14269f290(bnet::ElementNode* apNode, __int64 aiCount);                                                  // ElementNode::AllocateChildren
void FUN_1426df700(bnet::ElementNode* apFirst, bnet::ElementNode* apLast, __int64 aiCount, lessThanKey);   // std::_Sort

char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode);
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode);

static inline char* FUN_1426e0e90(char* sp);   // jReadSkipWhitespace

// jReadFindTok: skips whitespace and returns the type of the next token.
inline char* FUN_1426e06f0(char* sp, int* tokType)
{
    char c;
    sp = FUN_1426e0e90(sp);
    c = *sp;
    if (c == '\0') *tokType = JREAD_EOL;
    else if ((c == '"') || (c == '\'')) *tokType = JREAD_STRING;
    else if ((c >= '0') && (c <= '9')) *tokType = JREAD_NUMBER;
    else if (c == '-') *tokType = JREAD_NUMBER;
    else if (c == '{') *tokType = JREAD_OBJECT;
    else if (c == '[') *tokType = JREAD_ARRAY;
    else if (c == '}') *tokType = JREAD_EOBJECT;
    else if (c == ']') *tokType = JREAD_EARRAY;
    else if ((c == 't') || (c == 'f')) *tokType = JREAD_BOOL;
    else if (c == 'n') *tokType = JREAD_NULL;
    else if (c == ':') *tokType = JREAD_COLON;
    else if (c == ',') *tokType = JREAD_COMMA;
    else if (c == '*') *tokType = JREAD_QPARAM;
    else *tokType = JREAD_ERROR;
    return sp;
}

// jReadString: reads a quoted string into pElem.
inline char* FUN_1426e07f0(char* pJson, jReadElement* pElem, char quote)
{
    short skipch;
    pElem->dataType = JREAD_ERROR;
    pElem->elements = 1;
    pElem->bytelen = 0;
    pJson = FUN_1426e0e90(pJson);
    if (*pJson == quote) {
        pJson++;
        pElem->pValue = pJson;   // -> start of actual string
        pElem->bytelen = 0;
        skipch = 0;
        while (*pJson != '\0') {
            if (skipch)
                skipch = 0;
            else if (*pJson == '\\')   // "\" escape character
                skipch = 1;
            else if (*pJson == quote) {
                pElem->dataType = JREAD_STRING;
                ++pJson;
                break;
            }
            ++pElem->bytelen;
            ++pJson;
        }
    }
    return pJson;
}

static inline int FUN_1426e0eb0(jReadElement* j1, jReadElement* j2);   // jReadStrcmp

static inline char* FUN_1426e0fe0(char* p, unsigned int* result);   // jRead_atoi

// std::sort over the child nodes (the library's sort, with its _Sort instance).
template <class RanIt, class Pr>
inline void SortNodes(RanIt first, RanIt last, Pr pred)
{
    FUN_1426df700(first, last, last - first, pred);
}

// Follow a query through the JSON text and fill the selected tree node.
// src: PDB 1.10.155
char* jReadParam(char* pJson, char* pQuery, jReadElement* pResult, int* queryParams, bnet::ElementNode* apNode)
{
    int qTok, jTok, bytelen;
    unsigned int index, count;
    jReadElement jElement;

    pJson = FUN_1426e06f0(pJson, &jTok);
    pQuery = FUN_1426e06f0(pQuery, &qTok);

    pResult->dataType = jTok;
    pResult->bytelen = pResult->elements = pResult->error = 0;
    pResult->pValue = pJson;

    if ((qTok != JREAD_EOL) && (qTok != jTok)) {
        pResult->error = 1;   // JSON does not match Query
        return pJson;
    }

    switch (jTok) {
    case JREAD_ERROR:   // general error, eof etc.
        pResult->error = 2;   // Error reading JSON value
        break;

    case JREAD_OBJECT:   // "{"
        if (qTok == JREAD_EOL) {
            if (apNode) {
                FUN_1426e0410(pJson, pResult, -1, NULL);
                FUN_14269f290(apNode, pResult->elements);
            }
            return FUN_1426e0410(pJson, pResult, -1, apNode);   // return length of object
        }

        pQuery = FUN_1426e06f0(++pQuery, &qTok);   // "('key'...", "{NUMBER", "{*" or EOL
        if (qTok != JREAD_STRING) {
            index = 0;
            switch (qTok) {
            case JREAD_NUMBER:
                pQuery = FUN_1426e0fe0(pQuery, &index);   // get value of index
                break;
            case JREAD_QPARAM:
                pQuery++;
                index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
                break;
            default:
                pResult->error = 12;   // Bad Object Key
                return pJson;
            }
            if (apNode) {
                FUN_1426e0410(pJson, pResult, -1, NULL);
                FUN_14269f290(apNode, pResult->elements);
            }
            return FUN_1426e0410(pJson, pResult, index, apNode);
        }

        jReadElement jElement2;
        pQuery = FUN_1426e07f0(pQuery, &jElement2, '\'');   // Extract query key
        while (1) {
            pJson = FUN_1426e07f0(++pJson, &jElement, '\"');
            if (jElement.dataType != JREAD_STRING) {
                pResult->error = 3;   // Expected "key"
                break;
            }
            pJson = FUN_1426e06f0(pJson, &jTok);
            if (jTok != JREAD_COLON) {
                pResult->error = 4;   // Expected ":"
                break;
            }
            // compare object keyname with query string
            if (FUN_1426e0eb0(&jElement2, &jElement) == 0) {
                // found object key
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);
            }
            // no key match... skip this value
            pJson = jRead(++pJson, DAT_142c4bb83, pResult, apNode);
            pJson = FUN_1426e06f0(pJson, &jTok);
            if (jTok == JREAD_EOBJECT) {
                pResult->error = 5;   // Object key not found
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 6;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_ARRAY:   // "[NUMBER" or "[*"
        if (apNode)
            apNode->iType = JREAD_ARRAY;
        if (qTok == JREAD_EOL) {
            if (apNode) {
                jReadCountArray(pJson, pResult, NULL);
                FUN_14269f290(apNode, pResult->elements);
            }
            return jReadCountArray(pJson, pResult, apNode);   // return length of array
        }

        index = 0;
        pQuery = FUN_1426e06f0(++pQuery, &qTok);   // "[NUMBER" or "[*"
        if (qTok == JREAD_NUMBER) {
            pQuery = FUN_1426e0fe0(pQuery, &index);   // get array index
        } else if (qTok == JREAD_QPARAM) {
            pQuery++;
            index = (queryParams != NULL) ? *queryParams++ : 0;   // substitute parameter
        }

        count = 0;
        while (1) {
            if (count == index)
                return jReadParam(++pJson, pQuery, pResult, queryParams, apNode);   // return value at index
            // not this index... skip this value
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, apNode);
            if (pResult->error)
                break;
            count++;
            pJson = FUN_1426e06f0(pJson, &jTok);   // , or ]
            if (jTok == JREAD_EARRAY) {
                pResult->error = 10;   // Array element not found (bad index)
                break;
            }
            if (jTok != JREAD_COMMA) {
                pResult->error = 9;   // Expected comma
                break;
            }
        }
        break;

    case JREAD_STRING:   // "string"
        pJson = FUN_1426e07f0(pJson, pResult, '\"');
        if (apNode) {
            apNode->iType = pResult->dataType;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    case JREAD_NUMBER:   // number (may be -ve) int or float
    case JREAD_BOOL:     // true or false
    case JREAD_NULL:     // null
        bytelen = FUN_1426e0ef0(pJson);
        pResult->dataType = jTok;
        pResult->bytelen = bytelen;
        pResult->pValue = pJson;
        pResult->elements = 1;
        pJson += bytelen;
        if (apNode) {
            apNode->iType = jTok;
            apNode->kValue = bnet::StringRef((const char*)pResult->pValue, pResult->bytelen);
        }
        break;

    default:
        pResult->error = 8;   // unexpected character (in pResult->dataType)
    }
    // A terminal value must also be the end of the query.
    pQuery = FUN_1426e06f0(pQuery, &qTok);
    if (!pResult->error && (qTok != JREAD_EOL))
        pResult->error = 7;   // terminal value found before end of query
    if (pResult->error) {
        pResult->dataType = JREAD_ERROR;
        pResult->elements = pResult->bytelen = 0;
        pResult->pValue = pJson;   // return pointer into JSON at error point
    }
    return pJson;
}

// jReadSkipWhitespace: skips whitespace characters.
static inline char* FUN_1426e0e90(char* sp)
{
    while ((*sp != '\0') && (*sp <= ' '))
        sp++;
    return sp;
}

// jReadStrcmp: compares two string elements, 0 if they are the same.
static inline int FUN_1426e0eb0(jReadElement* j1, jReadElement* j2)
{
    int i;
    if ((j1->dataType != JREAD_STRING) ||
        (j2->dataType != JREAD_STRING) ||
        (j1->bytelen != j2->bytelen))
        return 1;

    char* p2 = (char*)j2->pValue;
    char* p1 = (char*)j1->pValue;
    for (i = 0; i < j1->bytelen; i++)
        if (p1[i] != p2[i])
            return 1;
    return 0;
}

// jRead_atoi: reads an unsigned number.
static inline char* FUN_1426e0fe0(char* p, unsigned int* result)
{
    unsigned int x = 0;
    while (*p >= '0' && *p <= '9') {
        x = (x * 10) + (*p - '0');
        ++p;
    }
    *result = x;
    return p;
}

// jRead: reads the value at the query, then sorts the children of the node it filled by key.
inline char* jRead(char* pJson, char* pQuery, jReadElement* pResult, bnet::ElementNode* apNode)
{
    char* pResultJson = jReadParam(pJson, pQuery, pResult, NULL, apNode);
    if (apNode)
        SortNodes(apNode->kChildren.begin(), apNode->kChildren.end(), lessThanKey());
    return pResultJson;
}

// jReadCountArray: counts the elements of an array, reading each one into the matching child node.
inline char* jReadCountArray(char* pJson, jReadElement* pResult, bnet::ElementNode* apNode)
{
    jReadElement jElement;
    int jTok;
    unsigned __int64 i = 0;

    pResult->dataType = JREAD_ARRAY;
    pResult->elements = 0;
    pResult->error = 0;
    pResult->pValue = pJson;
    if (pJson[1] == ']')   // empty array
        return pJson + 2;

    while (1) {
        if (apNode)
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, &apNode->kChildren.pData[i]);   // array value
        else
            pJson = jRead(++pJson, DAT_142c4bb83, &jElement, NULL);
        if (pResult->error)
            break;
        pJson = FUN_1426e06f0(pJson, &jTok);   // , or ]
        pResult->elements++;
        if (jTok == JREAD_EARRAY) {
            ++pJson;
            break;
        }
        if (jTok != JREAD_COMMA) {
            pResult->error = 9;   // Expected comma
            break;
        }
        ++i;
    }
    pResult->bytelen = (int)(pJson - (char*)pResult->pValue);
    return pJson;
}
}   // namespace f4m_1426e0880

// @f4 0x1426e0ef0
namespace f4m_1426e0ef0 {
// The length of the token at text: up to a space/control character, ',', '}' or ']'.
int FUN_1426e0ef0(const char* text)
{
    int length = 0;
    for (char c = *text; c > ' ' && c != ',' && c != '}' && c != ']'; c = *++text) {
        ++length;
    }
    return length;
}
}   // namespace f4m_1426e0ef0

// @f4 0x1426e0f20
namespace f4m_1426e0f20 {
extern void* DAT_1438bce60[];

void* FUN_1426e0f20(int32_t index)
{
    return DAT_1438bce60[index];
}
}   // namespace f4m_1426e0f20

// @f4 0x1426e0f30
namespace f4m_1426e0f30 {
extern double DAT_142c5ac18;
extern double DAT_142d1eee8;
extern double DAT_142f0f6f0;

const char* FUN_1426e0f30(const char* text, double* result)
{
    double sign = DAT_142c5ac18;
    int8_t ch = static_cast<int8_t>(text[0]);
    if (static_cast<uint8_t>(ch) == '-') {
        sign = DAT_142d1eee8;
        ++text;
    } else if (static_cast<uint8_t>(ch) == '+') {
        ++text;
    }

    const double base = DAT_142f0f6f0;
    double value = 0.0;

    ch = static_cast<int8_t>(text[0]);
    while (ch >= '0' && ch <= '9') {
        value = value * base + (ch - '0');
        ++text;
        ch = static_cast<int8_t>(text[0]);
    }

    if (*text == '.') {
        ch = static_cast<int8_t>(text[1]);
        ++text;
        double divisor = base;
        while (ch >= '0' && ch <= '9') {
            value += (ch - '0') / divisor;
            divisor = divisor * base;
            ++text;
            ch = static_cast<int8_t>(text[0]);
        }
    }

    *result = value * sign;
    return text;
}
}   // namespace f4m_1426e0f30

// @f4 0x1426e0fe0
namespace f4m_1426e0fe0 {
extern "C" const char* FUN_1426e0fe0(const char* p, int* out)
{
    uint32_t value = 0;
    char c = *p;
    if (c >= '0') {
        do {
            if (c > '9') {
                break;
            }
            value = value * 10 + (uint32_t)(c - '0');
            ++p;
            c = *p;
        } while (c >= '0');
    }
    *out = (int)value;
    return p;
}
}   // namespace f4m_1426e0fe0
