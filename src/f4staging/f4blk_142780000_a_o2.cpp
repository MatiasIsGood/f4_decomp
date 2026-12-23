// src/f4staging/f4blk_142780000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include "MemoryManager.h"

// @f4 0x14278a040
namespace f4m_14278a040 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_14278a040(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14278a040

// @f4 0x14278a060
namespace f4m_14278a060 {
void FUN_14278a880();

void FUN_14278a060(void)
{
    FUN_14278a880();
    return;
}
}   // namespace f4m_14278a060

// @f4 0x14278a070
namespace f4m_14278a070 {
extern "C" void FUN_14278a880(void* self);

struct Cls_14278a070 {
    uint32_t f00;
    uint16_t f04;
    uint8_t f06;
    uint8_t f07;
    void* f08;
};

extern "C" uint32_t FUN_14278a070(Cls_14278a070* self, Cls_14278a070* src)
{
    FUN_14278a880(self);
    self->f00 = src->f00;
    self->f04 = src->f04;
    self->f06 = src->f06;
    self->f07 = src->f07;
    self->f08 = src->f08;
    src->f00 = 0;
    src->f04 = 0;
    src->f06 = 0;
    src->f07 = 0;
    src->f08 = nullptr;
    return 0;
}
}   // namespace f4m_14278a070

// @f4 0x14278a0d0
namespace f4m_14278a0d0 {
extern void FUN_14278a1b0(void* context, unsigned int value);
void FUN_14278a0d0(unsigned int* value)
{
    FUN_14278a1b0(value, *value);
}
}   // namespace f4m_14278a0d0

// @f4 0x14278a0e0
namespace f4m_14278a0e0 {
// src: PC_PDB_2019 0x14278a0e0 (BSScript::ByteCode::PackedInstructionStream::GetOffsetForInstructionNumber, BSScript/BSScriptByteCode.cpp)
// Walks the packed instruction bits and returns the bit offset where the given instruction starts
// (the end of the stream if it is past the end or the stream is malformed).

// src: PC_PDB_2019 (BSBitReader: reads a bit stream a 64-bit word at a time)
class BSBitReader
{
public:
    BSBitReader(const void* apData, unsigned int auiBitOffset)
        : pCurrent((const uint64_t*)apData + (auiBitOffset >> 6)), uiBit(auiBitOffset & 63)
    {
    }

    unsigned int GetBitOffset(const void* apStart) const
    {
        return (unsigned int)(((const char*)pCurrent - (const char*)apStart) * 8 + uiBit);
    }

    const uint64_t* pCurrent;   // 00
    uint64_t uiBit;             // 08
};

namespace BSScript
{
namespace ByteCode
{
    // src: PC_PDB_2019 (BSScript::ByteCode::Argument)
    class Argument
    {
    public:
        static void SkipBitStream(BSBitReader& arStream, unsigned int auiA, unsigned int auiB);
    };

    // src: PC_PDB_2019 (BSScript::ByteCode::PackedInstructionStream)
    class PackedInstructionStream
    {
    public:
        unsigned int GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const;

    private:
        bool ScanInstruction(BSBitReader& arStream, void (*apArgumentFunc)(BSBitReader&, unsigned int, unsigned int)) const;

        unsigned int uiNumInstructionBits;      // 00
        unsigned short usJumpTargetBitCount;    // 04
        unsigned char ubLocalVariableBitCount;  // 06
        unsigned char ubMemberVariableBitCount; // 07
        void* pkInstructions;                   // 08
    };

    unsigned int PackedInstructionStream::GetOffsetForInstructionNumber(unsigned int auiInstructionNumber) const
    {
        unsigned int uiInstruction = 0;
        const void* pStart = pkInstructions;
        BSBitReader stream(pStart, 0);
        bool bValid = true;
        while (bValid && stream.GetBitOffset(pStart) < uiNumInstructionBits && uiInstruction < auiInstructionNumber)
        {
            ++uiInstruction;
            bValid = ScanInstruction(stream, Argument::SkipBitStream);
        }

        if (!bValid || stream.GetBitOffset(pStart) >= uiNumInstructionBits)
            stream = BSBitReader(pStart, uiNumInstructionBits);

        return stream.GetBitOffset(pStart);
    }
}
}
}   // namespace f4m_14278a0e0

// @f4 0x14278a1b0
namespace f4m_14278a1b0 {
// src: PDB 1.10.155

class BSBitReader
{
public:
    const uint8_t* m_pData;
    uint64_t m_uiBit;
};

namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    static void SkipBitStream(BSBitReader& reader, uint32_t arg1, uint32_t arg2);
};

class PackedInstructionStream
{
public:
    int32_t GetInstructionNumberForOffset(uint32_t offset) const;

private:
    bool ScanInstruction(BSBitReader& reader, void (*skipBitStream)(BSBitReader&, uint32_t, uint32_t)) const;

    uint8_t m_reserved[8];
    const uint8_t* m_pData;
};

int32_t PackedInstructionStream::GetInstructionNumberForOffset(uint32_t offset) const
{
    const uint8_t* data = m_pData;
    uint32_t number = 0;
    bool ok = true;
    BSBitReader reader = { data, 0 };

    while (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) < offset)
    {
        ++number;
        ok = ScanInstruction(reader, &Argument::SkipBitStream);
    }

    if (ok && static_cast<uint32_t>(static_cast<uint32_t>(reader.m_pData - data) * 8 + reader.m_uiBit) == offset)
        return number;

    return -1;
}
}
}
}   // namespace f4m_14278a1b0

// @f4 0x14278a250
namespace f4m_14278a250 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143082010[];
}

void FUN_14278a250(void* self)
{
    *(void**)self = DAT_143082010;
}
}   // namespace f4m_14278a250

// @f4 0x14278a5f0
namespace f4m_14278a5f0 {
struct BitArrayView
{
    uint32_t bitCount;
    const uint32_t* words;

    uint32_t FUN_14278a5f0() const;
};

void FUN_141b10740(uint32_t* checksum, const void* data, uint32_t bytes, uint32_t seed);

uint32_t BitArrayView::FUN_14278a5f0() const
{
    const uint32_t* data = words;
    uint32_t checksum = 0;
    if (data && bitCount)
    {
        const uint32_t bytes = ((bitCount + 31) >> 3) & ~3u;
        FUN_141b10740(&checksum, data, bytes, 0);
        return checksum;
    }
    return 0;
}
}   // namespace f4m_14278a5f0

// @f4 0x14278a640
namespace f4m_14278a640 {
struct Key_14278a640 {
    uint32_t id;     // 00
    uint16_t index;  // 04
    uint8_t a;       // 06
    uint8_t b;       // 07
    void* object;    // 08
};

// Fills in all the fields.
Key_14278a640* FUN_14278a640(Key_14278a640* key, void* object, uint32_t id, uint16_t index, uint8_t a, uint8_t b)
{
    key->id = id;
    key->index = index;
    key->a = a;
    key->object = object;
    key->b = b;
    return key;
}
}   // namespace f4m_14278a640

// @f4 0x14278a670
namespace f4m_14278a670 {
class BSBitReader {
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;

    unsigned __int64 Read(unsigned __int64 auiBits);

    unsigned __int64 ReadBits(unsigned __int64 auiBits)
    {
        unsigned __int64 end = uiBitOffset + auiBits;
        unsigned __int64 bits = *pPtr >> uiBitOffset;
        if (end > 64)
            bits += pPtr[1] << (64 - uiBitOffset);
        unsigned __int64* next = pPtr + (end >> 6);
        uiBitOffset = end & 0x3f;
        pPtr = next;
        return bits & 0x3f;
    }
};

namespace BSScript {
namespace ByteCode {

class PackedInstructionStream {
public:
    unsigned int uiNumInstructionBits;
    unsigned short usJumpTargetBitCount;
    unsigned char ubLocalVariableBitCount;
    unsigned char ubMemberVariableBitCount;
    void* pkInstructions;

    bool ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const;
};

// src: PC_PDB_2019 0x14278a670
bool PackedInstructionStream::ScanInstruction(BSBitReader& arStream, void (*apFunc)(BSBitReader&, unsigned int, unsigned int)) const
{
    bool ok = true;
    int opcode = (int)arStream.ReadBits(6);

    switch (opcode) {
    case 40:
    case 41:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 34:
    case 35:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 15: case 16: case 17: case 18: case 19:
    case 27: case 28: case 29: case 32: case 33: case 36: case 38: case 39:
    case 42: case 43: case 45:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 10: case 11: case 12: case 13: case 14: case 30: case 31:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 26: case 37: case 44: case 46:
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
    case 0:
        break;
    case 20: {
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 21:
    case 22: {
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        unsigned __int64 off = arStream.uiBitOffset + usJumpTargetBitCount;
        arStream.pPtr += (__int64)off >> 6;
        arStream.uiBitOffset = off & 0x3f;
        break;
    }
    case 23:
    case 24:
    case 25: {
        unsigned __int64 count = arStream.Read(9);
        if (opcode != 24)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        for (unsigned int i = 0; i < count; ++i)
            apFunc(arStream, ubLocalVariableBitCount, ubMemberVariableBitCount);
        break;
    }
    default:
        ok = false;
        break;
    }
    return ok;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_14278a670

// @f4 0x14278a880
namespace f4m_14278a880 {
typedef uint64_t code_t(...);


extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f2e0(uint64_t, uint64_t, int);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_1427894b0(int64_t *a1,uint32_t a2,uint64_t a3);
uint64_t FUN_14278a670(int64_t a1,int64_t *a2,code_t *a3);

void FUN_14278a880(uint32_t *a1)
{
  uint64_t u1;
  char c2;
  uint64_t s18[2];
  
  u1 = *(uint64_t *)(a1 + 2);
  s18[1] = 0;
  s18[0] = u1;
  do {
    if ((uint32_t)((int)s18[1] + ((int)s18[0] - (int)u1) * 8) >= *a1) break;
    c2 = (char)(FUN_14278a670((int64_t)(a1),(int64_t *)(s18),(code_t (__cdecl *))(FUN_1427894b0)));
  } while (c2 != '\0');
  u1 = *(uint64_t *)(a1 + 2);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(&DAT_1438cc980),(uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(&DAT_1438cc980),u1,0);
  a1[2] = 0;
  a1[3] = 0;
  a1[0] = 0;
  a1[1] = 0;
  return;
}
}   // namespace f4m_14278a880

// @f4 0x14278a940
namespace f4m_14278a940 {
namespace BSScript
{
namespace ByteCode
{
class Argument
{
public:
    enum Type
    {
        kNone = 0
    };

    Argument(Argument&& arOther);
    void Swap(Argument& arOther);

    Type kType;                                             // +0x00
    char cValBuffer[8];                                     // +0x04
};
}
}

// src: PC_PDB_2019 0x14278a940
BSScript::ByteCode::Argument::Argument(BSScript::ByteCode::Argument&& arOther)
    : kType(kNone)
{
    memset(cValBuffer, 0, sizeof(cValBuffer));
    Swap(arOther);
}
}   // namespace f4m_14278a940

// @f4 0x14278a970
namespace f4m_14278a970 {
void FUN_142788d80(void* apThis);

void* FUN_14278a970(void* apThis)
{
	FUN_142788d80(apThis);
	return apThis;
}
}   // namespace f4m_14278a970

// @f4 0x14278a990
namespace f4m_14278a990 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143082010[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_14278a990(void** self, uint32_t flags) {
    *self = DAT_143082010;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14278a990

// @f4 0x14278aa00
namespace f4m_14278aa00 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* manager, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b0ecc0(void* array, uint64_t count, uint32_t itemSize);

struct Container_14278aa00
{
    void* scrapHeap;              
    uint32_t count;               
    uint32_t unk0c;               
    uint32_t unk10;               
    uint32_t unk14;               
    void* unk18;                  
    void* begin;                  
    void* end;                    
    uint64_t unk30;               
    uint64_t unk38;               
    void* unk40;                  
};

Container_14278aa00* FUN_14278aa00(Container_14278aa00* container, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* heap = FUN_141b0e470(&DAT_1438cc980);

    container->scrapHeap = heap;
    container->count = count;
    container->unk0c = 0;
    container->unk10 = 0;
    container->unk14 = 0;

    FUN_141b0ecc0(&container->unk18, (uint64_t)count * 12, 8);

    void* data = container->unk18;
    container->begin = data;
    container->end = data;
    container->unk38 = 0;
    container->unk30 = 0;
    container->unk40 = &container->unk30;

    return container;
}
}   // namespace f4m_14278aa00

// @f4 0x14278aaa0
namespace f4m_14278aaa0 {
class ScrapHeap;

struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

struct SourceEntry14278aaa0
{
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t unk08;
};

struct SourceArray14278aaa0
{
    SourceEntry14278aaa0* data;
    uint64_t unk08;
    uint32_t count;
};

struct Node14278aaa0
{
    uint64_t unk00;
    uint64_t unk08;
};

struct ResultObject14278aaa0
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    SourceEntry14278aaa0* buffer;
    SourceEntry14278aaa0* begin;
    SourceEntry14278aaa0* current;
    Node14278aaa0 node;
    void* head;
};

extern "C" {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);
void FUN_141b0ecc0(SourceEntry14278aaa0** buffer, uint64_t size, uint32_t alignment);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void FUN_14278c800(ResultObject14278aaa0* object, const SourceEntry14278aaa0* entry);
}

// src: PC_PDB_2019 0x14278aaa0
ResultObject14278aaa0* FUN_14278aaa0(ResultObject14278aaa0* result,
                                     const SourceArray14278aaa0* first,
                                     const SourceArray14278aaa0* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    result->heap = heap;
    result->count = first->count;
    result->unk0c = 0;
    result->unk10 = 0;
    result->unk14 = 0;

    uint64_t size = (uint64_t)first->count * 12;
    FUN_141b0ecc0(&result->buffer, size, 8);

    SourceEntry14278aaa0* buffer = result->buffer;
    result->begin = buffer;
    result->current = buffer;
    result->node.unk00 = 0;
    result->node.unk08 = 0;
    result->head = &result->node;

    for (uint32_t i = 0; i < first->count; ++i) {
        const SourceEntry14278aaa0* src = &first->data[i];
        SourceEntry14278aaa0* dst = result->current;
        dst->unk00 = src->unk00;
        dst->unk04 = src->unk04;
        dst->unk08 = src->unk08;
        ++result->current;
    }

    for (uint32_t j = 0; j < second->count; ++j)
        FUN_14278c800(result, &second->data[j]);

    return result;
}
}   // namespace f4m_14278aaa0

// @f4 0x14278aca0
namespace f4m_14278aca0 {
namespace BSScript
{
namespace UnlinkedTypes
{
struct InstructionStream
{
	void* pScrapHeap;
	unsigned int uiNumInstructions;
	unsigned int uiNumArguments;
	unsigned int uiLocalVarBitCount;
	unsigned int uiMemberVarBitCount;
	unsigned __int64 ScrapBuffer;
	void* pBaseIntruction;
	void* pCurrentInstruction;
	void* pHead;
	void* pCurrent;
	void* ppTail;

	void Swap(InstructionStream& arOther);
};
}
}

template<class T> inline void SwapValues(T& a, T& b)
{
	T t = a;
	a = b;
	b = t;
}

// src: PC_PDB_2019 0x14278aca0
void BSScript::UnlinkedTypes::InstructionStream::Swap(InstructionStream& arOther)
{
	SwapValues(arOther.pScrapHeap, pScrapHeap);
	SwapValues(arOther.uiNumInstructions, uiNumInstructions);
	SwapValues(arOther.uiNumArguments, uiNumArguments);
	SwapValues(arOther.ScrapBuffer, ScrapBuffer);
	SwapValues(arOther.pBaseIntruction, pBaseIntruction);
	SwapValues(arOther.pCurrentInstruction, pCurrentInstruction);
	SwapValues(arOther.pHead, pHead);
	SwapValues(arOther.pCurrent, pCurrent);
	SwapValues(arOther.ppTail, ppTail);
}
}   // namespace f4m_14278aca0

// @f4 0x14278ad40
namespace f4m_14278ad40 {
// src: PC_PDB_2019 0x14278ad40

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;

extern "C" {
    extern char   DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    void FUN_141b0ecc0(void* output, size_t count, size_t itemSize);
    void* FUN_141b0e470(void* self);
    void FUN_14278abd0(void* self);
}

namespace BSScript {
namespace UnlinkedTypes {

struct ArgumentSeqElem;

class InstructionStream {
public:
    void Clear() throw();

    void*       pScrapHeap;
    uint32_t    uiNumInstructions;
    uint32_t    uiNumArguments;
    uint32_t    uiLocalVarBitCount;
    uint32_t    uiMemberVarBitCount;
    void*       ScrapBuffer;
    void*       pBaseIntruction;
    void*       pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

struct TlsGuard {
    unsigned int prev;
    TlsGuard() throw() { prev = DAT_146a8c9c0; DAT_146a8c9c0 = 0x15; }
    ~TlsGuard() throw() { DAT_146a8c9c0 = prev; }
};

void BSScript::UnlinkedTypes::InstructionStream::Clear() throw()
{
    TlsGuard guard;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    BSScript::UnlinkedTypes::InstructionStream emptyToBeDestructed;
    emptyToBeDestructed.pScrapHeap = FUN_141b0e470(DAT_1438cc980);
    emptyToBeDestructed.uiNumInstructions = 0;
    emptyToBeDestructed.uiNumArguments = 0;
    emptyToBeDestructed.uiLocalVarBitCount = 0;
    emptyToBeDestructed.uiMemberVarBitCount = 0;
    FUN_141b0ecc0(&emptyToBeDestructed.ScrapBuffer, 0, 8);
    emptyToBeDestructed.pBaseIntruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pCurrentInstruction = emptyToBeDestructed.ScrapBuffer;
    emptyToBeDestructed.pHead = 0;
    emptyToBeDestructed.pCurrent = 0;
    emptyToBeDestructed.ppTail = &emptyToBeDestructed.pHead;

    std::swap(emptyToBeDestructed.pScrapHeap, pScrapHeap);
    std::swap(emptyToBeDestructed.uiNumInstructions, uiNumInstructions);
    std::swap(emptyToBeDestructed.uiNumArguments, uiNumArguments);
    std::swap(emptyToBeDestructed.ScrapBuffer, ScrapBuffer);
    std::swap(emptyToBeDestructed.pBaseIntruction, pBaseIntruction);
    std::swap(emptyToBeDestructed.pCurrentInstruction, pCurrentInstruction);
    std::swap(emptyToBeDestructed.pHead, pHead);
    std::swap(emptyToBeDestructed.pCurrent, pCurrent);
    std::swap(emptyToBeDestructed.ppTail, ppTail);

    FUN_14278abd0(&emptyToBeDestructed);
}
}   // namespace f4m_14278ad40

// @f4 0x14278ae70
namespace f4m_14278ae70 {
namespace BSStringPool {
class Entry;
}

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString() throw(); // Q14: The caller has no exception frame.
    ~BSFixedString() throw(); // Q14: The caller has no exception frame.

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed) throw(); // Q14: The caller has no exception frame.
}

// src: reasoned scatter-table layout and chained lookup
template <class Key, class Value>
class BSTScrapHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.pData), 0);

        const Entry* entry = FindEntry(key, crc);
        const bool found = entry != nullptr;
        if (found)
            value = entry->value;
        return found;
    }

private:
    const Entry* FindEntry(const Key& key, unsigned int crc) const
    {
        const Entry* match = nullptr;
        const Entry* entry = pEntries ? &pEntries[(uiCapacity - 1) & crc] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pEnd);
        }
        return match;
    }

    uint64_t tablePolicy;
    unsigned int uiGrowthCount;
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const Entry* pEnd;
    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

namespace BSScript {

// src: RTTI identifies the cached diagnostic specialization.
struct CachedErrorMessageVTable;
extern const CachedErrorMessageVTable DAT_143082708;

class ICachedErrorMessage;
void FUN_14270a120(ICachedErrorMessage* message) throw();
void FUN_14270a140(ICachedErrorMessage* message) throw();

// src: PC_PDB_2019 0x14270a120
class ICachedErrorMessage {
public:
    explicit ICachedErrorMessage(const CachedErrorMessageVTable& dispatch)
    {
        FUN_14270a120(this);
        pDispatch = &dispatch;
    }
    ~ICachedErrorMessage() { FUN_14270a140(this); }

private:
    const CachedErrorMessageVTable* pDispatch;
};

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError };

    template <class Formatter>
    void PostError(const Formatter& formatter, Severity severity);

private:
    void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw(); // Q14: The caller has no exception frame.
};

namespace Internal {

// src: PC_PDB_2019 0x14278ae70
class VDescTable {
public:
    struct Entry;
    Entry* pEntries;
    unsigned short usParamCount;
    unsigned short usTotalEntries;
};

// src: PC_PDB_2019 0x1427943f0
class StackIndexMap {
public:
    bool GetIndex(const VDescTable& desc, const BSFixedString& name, unsigned int& index) const throw(); // Q14: The caller has no exception frame.
};

// src: RTTI
template <class Formatter>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    // Q14: Use the original diagnostic specialization for dispatch.
    explicit CachedErrorMessageImpl(const Formatter& formatter)
        : ICachedErrorMessage(DAT_143082708), formatter(formatter)
    {}

private:
    const Formatter& formatter;
    BSFixedString message;
};

} // namespace Internal

template <class Formatter>
inline void ErrorLogger::PostError(const Formatter& formatter, Severity severity)
{
    Internal::CachedErrorMessageImpl<Formatter> message(formatter);
    PostCachedError(message, severity);
}

namespace ByteCode {

// src: reasoned argument kinds and packed payload layout
#pragma pack(push, 4)
class Argument {
public:
    enum Kind {
        kVariable = 1,
        kString = 2,
        kTypeName = 8
    };

    ~Argument()
    {
        if (kind == kVariable || kind == kString || kind == kTypeName)
            reinterpret_cast<BSFixedString&>(payload).~BSFixedString();
    }

    void Swap(Argument& other) throw(); // Q14: The caller has no exception frame.
    void GetVarName(BSFixedString& name) const throw(); // Q14: The caller has no exception frame.

    Kind kind;
    union Payload {
        BSStringPool::Entry* pName;
        uint64_t data;
    } payload;
};
#pragma pack(pop)

class PackedInstructionStream {
public:
    struct InstructionInfo;
};

// src: PC_PDB_2019 identifies the argument factories
Argument FUN_1427890e0(unsigned int index) throw(); // Q14: The caller has no exception frame.
Argument FUN_142789100(unsigned int index) throw(); // Q14: The caller has no exception frame.

} // namespace ByteCode

namespace UnlinkedTypes {

// src: PC_PDB_2019 0x14278ae70
class InstructionStream {
public:
    void LookupVariables(const Internal::VDescTable& arLocalDesc,
                         const Internal::StackIndexMap& arLocalMap,
                         const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
                         ErrorLogger& arErrorLogger, const BSFixedString& asTypeName,
                         const BSFixedString& asFunctionName);

private:
    // src: reasoned argument block layout
    struct ArgumentSeqElem {
        ScrapHeap* pHeap;
        ArgumentSeqElem* pNext;
        unsigned int uiSize;
        ByteCode::Argument* pArguments;
    };

    ScrapHeap* pScrapHeap;
    unsigned int uiNumInstructions;
    unsigned int uiNumArguments;
    unsigned int uiLocalVarBitCount;
    unsigned int uiMemberVarBitCount;
    MemoryManager::AutoScrapBuffer ScrapBuffer;
    ByteCode::PackedInstructionStream::InstructionInfo* pBaseIntruction;
    ByteCode::PackedInstructionStream::InstructionInfo* pCurrentInstruction;
    ArgumentSeqElem* pHead;
    ArgumentSeqElem* pCurrent;
    ArgumentSeqElem** ppTail;
};

} // namespace UnlinkedTypes
} // namespace BSScript

// src: reasoned captures for the executable's missing-variable diagnostic
struct MissingVariableFormatter {
    const BSFixedString& name;
    const BSFixedString& type;
    const BSFixedString& function;
};

extern const BSFixedString DAT_14671eb00; // src: PC_PDB_2019 state variable name
extern const BSFixedString DAT_14671eb08; // src: PC_PDB_2019 self variable name

// src: PC_PDB_2019 0x14278ae70
void BSScript::UnlinkedTypes::InstructionStream::LookupVariables(
    const Internal::VDescTable& arLocalDesc, const Internal::StackIndexMap& arLocalMap,
    const BSTScrapHashMap<BSFixedString, unsigned int>* apMemberVariableLookup,
    ErrorLogger& arErrorLogger, const BSFixedString& asTypeName, const BSFixedString& asFunctionName)
{
    ArgumentSeqElem* block = pHead;
    unsigned int maxLocalIndex = 0;
    unsigned int maxMemberIndex = 0;

    for (; block; block = block->pNext) {
        for (unsigned int index = 0; index < block->uiSize; ++index) {
            ByteCode::Argument& argument = block->pArguments[index];
            if (argument.kind != ByteCode::Argument::kVariable)
                continue;

            BSFixedString svarName;
            argument.GetVarName(svarName);

            if (svarName == DAT_14671eb08) {
                argument.Swap(ByteCode::FUN_142789100(0));
            } else if (svarName == DAT_14671eb00) {
                argument.Swap(ByteCode::FUN_142789100(1));
            } else {
                unsigned int uistackIndex = 0;
                unsigned int memberIndex;
                if (arLocalMap.GetIndex(arLocalDesc, svarName, uistackIndex)) {
                    maxLocalIndex = maxLocalIndex > uistackIndex ? maxLocalIndex : uistackIndex;
                    argument.Swap(ByteCode::FUN_1427890e0(uistackIndex));
                } else if (apMemberVariableLookup && apMemberVariableLookup->GetAt(svarName, memberIndex)) {
                    memberIndex += 2;
                    maxMemberIndex = maxMemberIndex > memberIndex ? maxMemberIndex : memberIndex;
                    argument.Swap(ByteCode::FUN_142789100(memberIndex));
                } else {
                    const MissingVariableFormatter formatter = {svarName, asTypeName, asFunctionName};
                    arErrorLogger.PostError(formatter, ErrorLogger::kError);
                }
            }
        }
    }

    uiLocalVarBitCount = 0;
    uiMemberVarBitCount = 0;
    if (arLocalDesc.usTotalEntries != 0) {
        const unsigned int count = maxLocalIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiLocalVarBitCount = bits;
    }
    if (apMemberVariableLookup) {
        const unsigned int count = maxMemberIndex + 1;
        unsigned int bits = 0;
        do {
            ++bits;
        } while ((1u << bits) < count);
        uiMemberVarBitCount = bits;
    }
}
}   // namespace f4m_14278ae70
