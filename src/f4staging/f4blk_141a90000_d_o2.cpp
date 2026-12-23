// src/f4staging/f4blk_141a90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141a9d920
namespace f4m_141a9d920 {
extern uint64_t FUN_14174d030(uint64_t, uint64_t);

void FUN_141a9d920(uint64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = FUN_14174d030((uint64_t)(argument2), (uint64_t)("Module( str=r\'\'\'"));
  value1 = FUN_14174d030((uint64_t)(value1), (uint64_t)(argument1));
  FUN_14174d030((uint64_t)(value1), (uint64_t)("\'\'\' )\n"));
  return;
}
}   // namespace f4m_141a9d920

// @f4 0x141a9d960
namespace f4m_141a9d960 {
struct Inner_141a9d960 {
    void** array;            
};

struct Context_141a9d960 {
    void* builder;           
    Inner_141a9d960* inner;  
    int32_t index;           
};

struct StringRange_141a9d960 {
    char* begin;             
    char* end;               
};

extern char DAT_142e04f38;
extern char DAT_142e04f48;
extern char DAT_142e04f54;

int FUN_141654e10(char* buffer, uint8_t radix, void** values, int64_t index);
void* FUN_14174d030(void* builder, const char* text);
void* FUN_14174d5d0(void* builder, void* item);
void* FUN_141941890(void* builder, const StringRange_141a9d960* range);

void FUN_141a9d960(char* text, Context_141a9d960* context)
{
    void** values = context->inner->array;
    int64_t index = context->index;
    void* item = values[index];

    int length = FUN_141654e10(text, 10, values, index);

    StringRange_141a9d960 range;
    range.begin = text;
    range.end = text + length;

    void* builder = FUN_14174d030(context->builder, &DAT_142e04f38);
    builder = FUN_14174d5d0(builder, item);
    builder = FUN_14174d030(builder, &DAT_142e04f48);
    builder = FUN_141941890(builder, &range);
    FUN_14174d030(builder, &DAT_142e04f54);

    ++context->index;
}
}   // namespace f4m_141a9d960

// @f4 0x141a9da00
namespace f4m_141a9da00 {
extern const char DAT_142e04f74[];

class hkOstream
{
public:
    hkOstream& operator<<(const char* text);
    int write(const char* buf, int nbytes);
};

class hkTrackerScanSnapshot
{
public:
    const char* getMemorySystemStatistics() const;
};

const char* FUN_141654bf0(const char* s, int c);   // hkString::strRchr

// src: PC_PDB_2019 0x141a9da00
void _writeMemorySystemStats(const hkTrackerScanSnapshot* scanSnapshot, hkOstream* stream)
{
    const char* stats = scanSnapshot->getMemorySystemStatistics();
    if (stats)
    {
        const char* eol = FUN_141654bf0(stats, '\n');
        while (eol)
        {
            *stream << "Statistics( str='";
            stream->write(stats, (int)(eol - stats));
            *stream << DAT_142e04f74;
            stats = eol + 1;
            eol = FUN_141654bf0(stats, '\n');
        }
    }
}
}   // namespace f4m_141a9da00

// @f4 0x141a9db40
namespace f4m_141a9db40 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141a9db40(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141a9db40

// @f4 0x141a9db70
namespace f4m_141a9db70 {
extern unsigned char DAT_14382a4d0[];
void FUN_1416dc570(void*);
void FUN_1416dc710(void*, void*);

void FUN_141a9db70(void* apArg1)
{
    FUN_1416dc710(apArg1, DAT_14382a4d0);
    FUN_1416dc570(apArg1);
}
}   // namespace f4m_141a9db70

// @f4 0x141a9dbf0
namespace f4m_141a9dbf0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141a9dbf0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkTrackerTypeTreeNode;

typedef const hkTrackerTypeTreeNode* ConstNodePtr;

template hkResult hkPointerMap<ConstNodePtr, int, hkContainerHeapAllocator>::get(ConstNodePtr key, int* out) const;
}   // namespace f4m_141a9dbf0

// @f4 0x141a9dd10
namespace f4m_141a9dd10 {
extern uint64_t FUN_141a9dec0(uint64_t);
extern void FUN_141abbc70(uint64_t);
extern void FUN_141abbdc0(uint64_t);

uint64_t FUN_141a9dd10(void)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  FUN_141abbc70((uint64_t)(buffer98));
  value1 = FUN_141a9dec0((uint64_t)(buffer98));
  FUN_141abbdc0((uint64_t)(buffer98));
  return value1;
}
}   // namespace f4m_141a9dd10

// @f4 0x141a9dd50
namespace f4m_141a9dd50 {
extern uint64_t FUN_141a9dec0(uint64_t);
extern void FUN_141abbcd0(uint64_t, uint64_t);
extern void FUN_141abbdc0(uint64_t);

uint64_t FUN_141a9dd50(uint64_t argument1)
{
  uint64_t value1;
  uint8_t buffer98 [144];

  FUN_141abbcd0((uint64_t)(buffer98), (uint64_t)(argument1));
  value1 = FUN_141a9dec0((uint64_t)(buffer98));
  FUN_141abbdc0((uint64_t)(buffer98));
  return value1;
}
}   // namespace f4m_141a9dd50

// @f4 0x141a9dd90
namespace f4m_141a9dd90 {
class hkTrackerSnapshot;
class hkTrackerScanSnapshot;
class hkTrackerLayoutCalculator;

class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
    hkTrackerTypeTreeCache() throw();
};

class hkTrackerLayoutCalculator : public hkReferencedObject
{
public:
    hkTrackerLayoutCalculator(hkTrackerTypeTreeCache* typeCache) throw();
};

class hkTrackerScanCalculator
{
public:
    hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot* snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

class hkTrackerSnapshotUtil
{
public:
    static hkTrackerScanSnapshot* createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc);
};

// src: PC_PDB_2019 0x141a9dd90
hkTrackerScanSnapshot* hkTrackerSnapshotUtil::createSnapshot(const hkTrackerSnapshot& snapshot, hkTrackerLayoutCalculator* layoutCalc)
{
    hkTrackerScanCalculator scanCalc;
    if (layoutCalc == nullptr) {
        void* cacheMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x170);
        hkTrackerTypeTreeCache* typeCache = cacheMem ? new (cacheMem) hkTrackerTypeTreeCache() : nullptr;

        void* calcMem = hkMemoryRouter::getInstance().heap().blockAlloc(0x60);
        hkTrackerLayoutCalculator* calc = calcMem ? new (calcMem) hkTrackerLayoutCalculator(typeCache) : nullptr;
        typeCache->removeReference();

        hkTrackerScanSnapshot* result = scanCalc.createSnapshot(&snapshot, calc);
        calc->removeReference();
        return result;
    }

    return scanCalc.createSnapshot(&snapshot, layoutCalc);
}
}   // namespace f4m_141a9dd90

// @f4 0x141a9dec0
namespace f4m_141a9dec0 {
extern "C" void FUN_141abb6f0(void* snapshot, void** out, int a, int b);
extern "C" void FUN_141a9dd90(void* snapshot, int zero);

// src: PC_PDB_2019 0x141a9dec0
void FUN_141a9dec0(void* snapshot)
{
    {
        void* out;
        FUN_141abb6f0(snapshot, &out, 0, 0);
    }
    return FUN_141a9dd90(snapshot, 0);
}
}   // namespace f4m_141a9dec0

// @f4 0x141a9def0
namespace f4m_141a9def0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141a9def0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a9def0

// @f4 0x141a9df20
namespace f4m_141a9df20 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141a9df20(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141a9df20
