// src/f4staging/f4blk_141ac0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ac6030
namespace f4m_141ac6030 {
// src: PC_PDB_2019 0x141ac6030

class hkTrackerTypeTreeNode;
class hkTrackerLayoutCalculator;

class hkTrackerJobQueueLayoutHandler
{
public:
    virtual unsigned __int64 getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator);
};

unsigned __int64 hkTrackerJobQueueLayoutHandler::getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator)
{
    return 0x350;
}
}   // namespace f4m_141ac6030

// @f4 0x141ac6040
namespace f4m_141ac6040 {
extern uint64_t FUN_141654840(uint64_t, uint64_t);
extern uint64_t FUN_141abc640(uint64_t, uint64_t);
extern uint64_t FUN_141abcf10(uint64_t, uint64_t);
extern void FUN_141abd0f0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141ac6040(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5,uint64_t argument6)
{
  uint64_t value1;
  int64_t value2;
  uint32_t *value3;
  int value4;
  int64_t value5;
  uint32_t *value6;
  int64_t value7;
  int value8;

  value1 = *(uint64_t *)(argument5 + 0x30);
  value5 = FUN_141abcf10((uint64_t)(argument5), (uint64_t)(argument4));
  value8 = 0;
  if (0 < *(int *)(value5 + 0x20)) {
    value7 = 0;
    do {
      value6 = (uint32_t *)FUN_141abc640((uint64_t)(value1), (uint64_t)(0x13));
      value2 = *(int64_t *)(value5 + 0x18);
      value3 = *(uint32_t **)(value2 + value7);
      *value6 = *value3;
      *(uint64_t *)(value6 + 2) = *(uint64_t *)(value3 + 2);
      *(uint64_t *)(value6 + 4) = *(uint64_t *)(value3 + 4);
      value6[6] = value3[6];
      *(uint64_t *)(value6 + 8) = *(uint64_t *)(value3 + 8);
      *(uint64_t *)(value6 + 10) = *(uint64_t *)(value3 + 10);
      value4 = (int)FUN_141654840((uint64_t)(*(uint64_t *)(value2 + 0x10 + value7)), (uint64_t)("m_jobQueue"));
      if (value4 == 0) {
        value6[6] = 0x14;
      }
      FUN_141abd0f0((uint64_t)(argument5), (uint64_t)(argument2), (uint64_t)((uint64_t)*(uint16_t *)(value2 + 8 + value7) + argument3), (uint64_t)(value6), (uint64_t)(argument6));
      value8 = value8 + 1;
      value7 = value7 + 0x20;
    } while (value8 < *(int *)(value5 + 0x20));
  }
  return;
}
}   // namespace f4m_141ac6040

// @f4 0x141ac6160
namespace f4m_141ac6160 {
// hkTrackerJobQueueDynamicDataLayoutHandler::getSize - reports the fixed layout size.
unsigned __int64 FUN_141ac6160()
{
    return 0x220;
}
}   // namespace f4m_141ac6160

// @f4 0x141ac6170
namespace f4m_141ac6170 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


Object2* FUN_141ac6170(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    return apArg1;
}
}   // namespace f4m_141ac6170

// @f4 0x141ac61a0
namespace f4m_141ac61a0 {
class hkTrackerLayoutHandler
{
public:
    virtual ~hkTrackerLayoutHandler();
};

class hkTrackerTypeTreeNode;
class hkTrackerLayoutBlock;
class hkTrackerLayoutCalculator;
class hkTrackerTypeTreeCache;

template <class T, class A>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacity;
    A m_allocator;
};

class hkContainerTempAllocator
{
public:
    char pad00[1];
};

struct hkSubString
{
    const char* m_string;
    uint32_t m_length;
    uint32_t m_pad;
};

struct hkTrackerLayoutCalculatorLayout
{
    char pad00[0x30];
    hkTrackerTypeTreeCache* m_typeCache;
    char pad38[0x28];
};

struct hkTrackerTypeTreeNodeLayout
{
    int m_type;
    char pad04[4];
    hkSubString m_name;
    int m_dimension;
    char pad1c[4];
    const hkTrackerTypeTreeNodeLayout* m_contains;
    const hkTrackerTypeTreeNodeLayout* m_next;
};

extern const char DAT_142dc7408[];

extern "C" hkTrackerTypeTreeNodeLayout* FUN_141abc640(hkTrackerTypeTreeCache* cache, int type);
extern "C" const char* FUN_141abc8c0(hkTrackerTypeTreeCache* cache, const char* text);
extern "C" void FUN_1419416c0(hkSubString* substring, const char* text);
extern "C" void FUN_141abd0f0(hkTrackerLayoutCalculator* calculator, hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);

class hkTrackerSetLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual void getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks);
};

// src: PC_PDB_2019 0x141ac61a0
void hkTrackerSetLayoutHandler::getReferences(hkTrackerLayoutBlock* curBlock, const void* curData, const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc, hkArray<const hkTrackerLayoutBlock*, hkContainerTempAllocator>& newBlocks)
{
    hkTrackerLayoutCalculatorLayout* calc = (hkTrackerLayoutCalculatorLayout*)layoutCalc;
    hkTrackerTypeTreeCache* cache = calc->m_typeCache;
    const hkTrackerTypeTreeNodeLayout* contains = ((const hkTrackerTypeTreeNodeLayout*)curType)->m_contains;
    hkTrackerTypeTreeNodeLayout* node = FUN_141abc640(cache, 3);
    node->m_contains = contains;
    FUN_1419416c0(&node->m_name, FUN_141abc8c0(cache, DAT_142dc7408));
    FUN_141abd0f0(layoutCalc, curBlock, curData, (const hkTrackerTypeTreeNode*)node, newBlocks);
}
}   // namespace f4m_141ac61a0

// @f4 0x141ac6240
namespace f4m_141ac6240 {
// Returns the fixed layout size reported for this handler.
unsigned int FUN_141ac6240()
{
    return 24u;
}
}   // namespace f4m_141ac6240

// @f4 0x141ac6250
namespace f4m_141ac6250 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac6250() {
}
}   // namespace f4m_141ac6250

// @f4 0x141ac6260
namespace f4m_141ac6260 {
// Havok's tracker layout types; the shared headers do not carry them yet.

class hkTrackerTypeTreeNode;
class hkTrackerLayoutCalculator;

// The type record a tracker node points at.
struct hkTrackerTypeInfo
{
    uint8_t m_unused00[0x28];              // 0x00
    const hkTrackerTypeTreeNode* m_pType;  // 0x28
};

// One node of the tracker type tree.
class hkTrackerTypeTreeNode
{
public:
    uint8_t m_unused00[0x20];   // 0x00
    hkTrackerTypeInfo* m_pInfo; // 0x20
};

// Computes the size of one tracker node's type.
class hkTrackerLayoutCalculator
{
public:
    uint64_t calcTypeSize(const hkTrackerTypeTreeNode* node);
};

class hkTrackerFlagsLayoutHandler
{
public:
    virtual uint64_t getSize(const hkTrackerTypeTreeNode* node, hkTrackerLayoutCalculator* calc) const;
};

// src: PC_PDB_2019 0x141ac6260
uint64_t hkTrackerFlagsLayoutHandler::getSize(const hkTrackerTypeTreeNode* node, hkTrackerLayoutCalculator* calc) const
{
    const hkTrackerTypeTreeNode* const pType = node->m_pInfo->m_pType;
    return calc->calcTypeSize(pType);
}
}   // namespace f4m_141ac6260

// @f4 0x141ac6270
namespace f4m_141ac6270 {
// Empty stub: returns immediately without touching any state.
void FUN_141ac6270() {
}
}   // namespace f4m_141ac6270

// @f4 0x141ac6280
namespace f4m_141ac6280 {
// src: PC_PDB_2019 0x141ac6280

class hkSubString
{
public:
    char const* m_start;
    char const* m_end;
};

class hkTrackerTypeTreeNode
{
public:
    enum Type
    {
        TYPE_UNKNOWN = 0
    };

    Type m_type;
    hkSubString m_name;
    int m_dimension;
    const hkTrackerTypeTreeNode* m_contains;
    const hkTrackerTypeTreeNode* m_next;
};

class hkTrackerLayoutCalculator
{
public:
    unsigned __int64 calcTypeSize(const hkTrackerTypeTreeNode* curType);
};

class hkTrackerLayoutHandler
{
public:
    virtual ~hkTrackerLayoutHandler();

private:
    unsigned __int64 m_reserved;
};

class hkTrackerEnumLayoutHandler : public hkTrackerLayoutHandler
{
public:
    virtual unsigned __int64 getSize(const hkTrackerTypeTreeNode* curType, hkTrackerLayoutCalculator* layoutCalc);
};

unsigned __int64 hkTrackerEnumLayoutHandler::getSize(const hkTrackerTypeTreeNode* curType,
                                                     hkTrackerLayoutCalculator* layoutCalc)
{
    const hkTrackerTypeTreeNode* containedType = curType->m_contains;
    const hkTrackerTypeTreeNode* nextType = containedType->m_next;
    return layoutCalc->calcTypeSize(nextType);
}
}   // namespace f4m_141ac6280

// @f4 0x141ac6290
namespace f4m_141ac6290 {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkSubString
{
    const char* m_start;
    const char* m_end;
};

class hkTrackerTypeTreeNode;

namespace hkString
{
    int strLen(const char* s);
}

class hkTrackerTypeTreeCache
{
public:
    hkBool getTypeExpressionTree(const char* name, const hkTrackerTypeTreeNode** out) const;
    void setTypeExpressionTree(const char* name, const hkTrackerTypeTreeNode* node);
};

class hkTrackerTypeTreeParser
{
public:
    static const hkTrackerTypeTreeNode* parseType(const char* typeName, hkTrackerTypeTreeCache& cache);
    static const hkTrackerTypeTreeNode* parseNewType(const hkSubString& str, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6290
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::parseType(const char* typeName, hkTrackerTypeTreeCache& cache)
{
    const hkTrackerTypeTreeNode* node;
    if (!cache.getTypeExpressionTree(typeName, &node))
    {
        hkSubString str;
        str.m_start = typeName;
        str.m_end = typeName + hkString::strLen(typeName);
        node = parseNewType(str, cache);
        cache.setTypeExpressionTree(typeName, node);
    }
    return node;
}
}   // namespace f4m_141ac6290

// @f4 0x141ac6310
namespace f4m_141ac6310 {
// Copies the string range [begin, end) into a NUL-terminated scratch buffer taken from the thread's LIFO allocator
// (hkAllocateStack / hkDeallocateStack), runs FUN_141ac6290 on it with `context`, frees the buffer and returns the
// result. Real names unknown.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* p = m_cur;
        void* nextCur = (char*)p + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return p;
        }
        return FUN_141506f20(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            FUN_141507190(p, numBytes);
    }

    void* FUN_141506f20(int numBytes);              // hkLifoAllocator::slowBlockAlloc
    void FUN_141507190(void* p, int numBytes);      // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

template <class T>
T* hkAllocateStack141ac6310(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
void hkDeallocateStack141ac6310(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkString::memCpy)
void FUN_1416549c0(void* dst, const void* src, int n);

struct Context141ac6310;
void* FUN_141ac6290(const char* text, Context141ac6310* context);

struct StringRange141ac6310
{
    const char* begin;   // 00
    const char* end;     // 08
};

void* FUN_141ac6310(const StringRange141ac6310& range, Context141ac6310* context)
{
    int size = (int)(range.end - range.begin) + 1;
    char* text = hkAllocateStack141ac6310<char>(size);
    FUN_1416549c0(text, range.begin, (int)(range.end - range.begin));
    text[(int)(range.end - range.begin)] = 0;
    void* result = FUN_141ac6290(text, context);
    hkDeallocateStack141ac6310(text, size);
    return result;
}
}   // namespace f4m_141ac6310

// @f4 0x141ac63f0
namespace f4m_141ac63f0 {
struct Pair_141ac63f0
{
    Pair_141ac63f0() throw() : first(0), second(0) {}
    void* first;
    void* second;
};

struct Entry_141ac63f0
{
    uint64_t key;               // 0x00
    Pair_141ac63f0 pair;        // 0x08
};

struct List_141ac63f0
{
    List_141ac63f0() throw() : count(0) {}

    int count;                  // 0x00
    int pad04;
    Entry_141ac63f0 entries[64];    // 0x08
};

struct QueryResult_141ac63f0
{
    bool ok;
    char pad01[7];
};

struct Range_141ac63f0
{
    Entry_141ac63f0* current;
    Entry_141ac63f0* last;
};

struct Owner_141ac63f0;

void FUN_141ac64b0(QueryResult_141ac63f0* result, Owner_141ac63f0* owner, List_141ac63f0* list);
void* FUN_141ac6df0(Range_141ac63f0* range, void* key);

void* FUN_141ac63f0(Owner_141ac63f0* owner, void* key)
{
    List_141ac63f0 list;
    QueryResult_141ac63f0 query;
    FUN_141ac64b0(&query, owner, &list);
    if (!query.ok)
        return 0;
    Range_141ac63f0 range;
    range.current = &list.entries[0];
    range.last = list.entries + list.count - 1;
    void* found = FUN_141ac6df0(&range, key);
    void* result = 0;
    if (range.current == range.last)
        result = found;
    return result;
}
}   // namespace f4m_141ac63f0

// @f4 0x141ac69a0
namespace f4m_141ac69a0 {
struct MatchResult {
    bool equal;
    MatchResult(bool value) : equal(value) {}
    operator bool() const { return equal; }
};


struct TypeName {
    const char* begin;
    const char* end;
    MatchResult FUN_1419417d0(const char*) const;
};

enum BuiltinType {
    Unknown = 0, Signed8 = 4, Signed16, Signed32, Signed64,
    Unsigned8, Unsigned16, Unsigned32, Unsigned64, Float32, Float64, Boolean, Void
};

BuiltinType FUN_141ac69a0(const TypeName* name)
{
    int length = static_cast<int>(name->end - name->begin);
    if (length > 0) {
        switch (*name->begin) {
        case 'f': {
            if (name->FUN_1419417d0("float")) return Float32;
            break;
        }
        case 'd': {
            if (name->FUN_1419417d0("double")) return Float64;
            break;
        }
        case 's': {
            if (name->FUN_1419417d0("short")) return Signed16;
            break;
        }
        case 'i': {
            if (name->FUN_1419417d0("int")) return Signed32;
            break;
        }
        case 'l': {
            if (name->FUN_1419417d0("long")) return Signed32;
            break;
        }
        case 'h': {
            if (length < 2 || name->begin[1] != 'k') break;
            if (name->FUN_1419417d0("hkUint8")) return Unsigned8;
            if (name->FUN_1419417d0("hkInt8")) return Signed8;
            if (name->FUN_1419417d0("hkUint16")) return Unsigned16;
            if (name->FUN_1419417d0("hkInt16")) return Signed16;
            if (name->FUN_1419417d0("hkUint32")) return Unsigned32;
            if (name->FUN_1419417d0("hkInt32")) return Signed32;
            if (name->FUN_1419417d0("hkUint64")) return Unsigned64;
            if (name->FUN_1419417d0("hkInt64")) return Signed64;
            if (name->FUN_1419417d0("hkUlong")) return Unsigned64;
            if (name->FUN_1419417d0("hkLong")) return Signed64;
            if (name->FUN_1419417d0("hkReal")) return Float32;
            if (name->FUN_1419417d0("hkFloat32")) return Float32;
            if (name->FUN_1419417d0("hkDouble64")) return Float64;
            break;
        }
        case '_': {
            if (name->FUN_1419417d0("__int8")) return Signed8;
            if (name->FUN_1419417d0("__int16")) return Signed16;
            if (name->FUN_1419417d0("__int32")) return Signed32;
            if (name->FUN_1419417d0("__int64")) return Signed64;
            if (name->FUN_1419417d0("__uint8")) return Unsigned8;
            if (name->FUN_1419417d0("__uint16")) return Unsigned16;
            if (name->FUN_1419417d0("__uint32")) return Unsigned32;
            if (name->FUN_1419417d0("__uint64")) return Unsigned64;
            break;
        }
        case 'c': {
            if (name->FUN_1419417d0("char")) return Signed8;
            break;
        }
        case 'v': {
            if (name->FUN_1419417d0("void")) return Void;
            break;
        }
        case 'b': {
            if (name->FUN_1419417d0("bool")) return Boolean;
            break;
        }
        }
    }
    return Unknown;
}
}   // namespace f4m_141ac69a0
