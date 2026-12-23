// src/f4staging/f4blk_142780000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x142789020
namespace f4m_142789020 {
uint64_t FUN_141b41ed0(uint64_t);

uint64_t FUN_142789020(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 2;
    FUN_141b41ed0((arg1 + 4));
    return arg1;
}
}   // namespace f4m_142789020

// @f4 0x142789050
namespace f4m_142789050 {
uint64_t FUN_141b41ed0(uint64_t);

uint64_t FUN_142789050(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 4)) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 4)) = 0;
    *reinterpret_cast<uint32_t*>(arg1) = 8;
    FUN_141b41ed0((arg1 + 4));
    return arg1;
}
}   // namespace f4m_142789050

// @f4 0x142789080
namespace f4m_142789080 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* FUN_142789080(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 3;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_142789080

// @f4 0x1427890a0
namespace f4m_1427890a0 {
struct Argument
{
    uint32_t kType;
    char cValBuffer[8];
};

Argument FUN_1427890a0(float afValue)
{
    Argument result;
    memset(result.cValBuffer, 0, sizeof(result.cValBuffer));
    *(uint64_t*)&result.kType = 4;
    *(float*)result.cValBuffer = afValue;
    return result;
}
}   // namespace f4m_1427890a0

// @f4 0x1427890c0
namespace f4m_1427890c0 {
#pragma pack(push, 4)
// Reasoned: a typed value (type word, then an 8-byte payload); built as type 5 from a bool.
struct FUN_1427890c0_Value
{
    FUN_1427890c0_Value* FUN_1427890c0(bool value);

    uint32_t type; // 0x00
    union
    {
        uint64_t raw; // 0x04 (the struct is 4-byte packed)
        uint32_t u32;
    };
};
#pragma pack(pop)

FUN_1427890c0_Value* FUN_1427890c0_Value::FUN_1427890c0(bool value)
{
    raw = 0;
    new (&type) uint32_t(5);
    u32 = value ? 1 : 0;
    return this;
}
}   // namespace f4m_1427890c0

// @f4 0x1427890e0
namespace f4m_1427890e0 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* FUN_1427890e0(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 6;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_1427890e0

// @f4 0x142789100
namespace f4m_142789100 {
struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

Object* FUN_142789100(Object* object, uint32_t value)
{
    memset(&object->unknown004, 0, 8);
    object->unknown000 = 7;
    object->unknown004 = value;
    return object;
}
}   // namespace f4m_142789100

// @f4 0x142789360
namespace f4m_142789360 {
class BSBitWriter;

struct FixedString_142789360
{
    uint64_t handle;
};

extern "C" void FUN_1426fc980(void* writer, int64_t value, int64_t bits);
extern "C" void FUN_141b41d70(FixedString_142789360* dest, const FixedString_142789360* src);

extern uint8_t DAT_140000000[];

// src: PC_PDB_2019 0x142789360
namespace BSScript {
namespace ByteCode {

class Argument {
public:
    int kType;
    char cValBuffer[8];
    static void WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);
};

void Argument::WriteBitStream(BSBitWriter& arDest, Argument const& arArgument, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    FUN_1426fc980(&arDest, arArgument.kType, 4);

    switch (arArgument.kType)
    {
    case 1:
    case 2:
    case 8:
    {
        FixedString_142789360 uitempFixedStringStorage;
        FUN_141b41d70(&uitempFixedStringStorage, (const FixedString_142789360*)arArgument.cValBuffer);
        FUN_1426fc980(&arDest, uitempFixedStringStorage.handle >> 2, 0x3e);
        break;
    }
    case 3:
    {
        int32_t raw = *(int32_t const*)arArgument.cValBuffer;
        uint32_t zipped;
        if (raw >= 0)
            zipped = (uint32_t)raw * 2;
        else
            zipped = 0xffffffffu - (uint32_t)raw * 2;

        if (zipped < 0x20)
        {
            FUN_1426fc980(&arDest, zipped | 0x20, 6);
        }
        else
        {
            FUN_1426fc980(&arDest, zipped & 0x1f, 6);
            uint32_t rest = zipped >> 5;
            if (rest < 0x100)
            {
                FUN_1426fc980(&arDest, rest | 0x100, 9);
            }
            else
            {
                FUN_1426fc980(&arDest, rest & 0xff, 9);
                FUN_1426fc980(&arDest, rest >> 8, 0x13);
            }
        }
        break;
    }
    case 4:
        FUN_1426fc980(&arDest, *(uint32_t const*)arArgument.cValBuffer, 0x20);
        break;
    case 5:
        FUN_1426fc980(&arDest, *(int32_t const*)arArgument.cValBuffer != 0, 1);
        break;
    case 6:
        FUN_1426fc980(&arDest, *(int32_t const*)arArgument.cValBuffer, auiLocalVarBits);
        break;
    case 7:
        FUN_1426fc980(&arDest, *(int32_t const*)arArgument.cValBuffer, auiMemberVarBits);
        break;
    default:
        break;
    }
}

}
}
}   // namespace f4m_142789360

// @f4 0x1427894b0
namespace f4m_1427894b0 {
// BSScript::ByteCode::Argument::ReleaseBitStream: steps a bit reader over one packed instruction argument, releasing the
// pool reference of a string payload.

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    ~BSFixedString();

    BSStringPool::Entry* pData;    // 00
};

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    __forceinline unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x1427894b0
void BSScript::ByteCode::Argument::ReleaseBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
    {
        BSFixedString kString;
        kString.pData = reinterpret_cast<BSStringPool::Entry*>(arStream.ReadInline(62) << 2);
        break;
    }
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = ((unsigned int)arStream.Read(9) << 5) + uiLow;
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace f4m_1427894b0

// @f4 0x142789640
namespace f4m_142789640 {
// BSScript::ByteCode::Argument::SkipBitStream: steps a bit reader over one packed instruction argument (a 4-bit type,
// then the type's payload) without decoding it.

class BSBitReader
{
public:
    unsigned __int64 Read(unsigned __int64 auiBits);

    // Reads up to 64 - 7 bits without a call.
    unsigned __int64 ReadInline(unsigned __int64 auiBits)
    {
        unsigned __int64* pData = pPtr;
        unsigned __int64 uiEnd = uiBitOffset + auiBits;
        unsigned __int64 uiValue = *pData >> uiBitOffset;
        if (uiEnd > 64)
            uiValue += pData[1] << (64 - uiBitOffset);
        uiBitOffset = uiEnd & 63;
        pPtr = pData + (uiEnd >> 6);
        return uiValue & ((1ui64 << auiBits) - 1);
    }

    void Skip(__int64 aiBits)
    {
        __int64 iEnd = uiBitOffset + aiBits;
        pPtr += iEnd >> 6;
        uiBitOffset = iEnd & 63;
    }

    unsigned __int64* pPtr;          // 00
    unsigned __int64 uiBitOffset;    // 08
};

namespace BSScript
{
    namespace ByteCode
    {
        class Argument
        {
        public:
            enum Type
            {
                kNone = 0,
                kNullType = 1,
                kObject = 2,
                kIdentifier = 3,
                kInt = 4,
                kBool = 5,
                kLocalVar = 6,
                kMemberVar = 7,
                kFloat = 8
            };

            static void SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

            Type kType;            // 00
            char cValBuffer[8];    // 04
        };
    }
}

// src: PC_PDB_2019 0x142789640
void BSScript::ByteCode::Argument::SkipBitStream(BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits)
{
    switch ((Type)arStream.ReadInline(4))
    {
    case kNullType:
    case kObject:
    case kFloat:
        arStream.Skip(62);
        break;
    case kIdentifier:
    {
        unsigned int uiLow = (unsigned int)arStream.Read(6);
        if (uiLow & 0x20)
            break;
        unsigned int uiIndex = (unsigned int)((arStream.Read(9) << 5) + uiLow);
        if (uiIndex & 0x2000)
            break;
        arStream.Skip(19);
        break;
    }
    case kInt:
        arStream.Skip(32);
        break;
    case kBool:
        arStream.Skip(1);
        break;
    case kLocalVar:
        arStream.Skip(auiLocalVarBits);
        break;
    case kMemberVar:
        arStream.Skip(auiMemberVarBits);
        break;
    }
}
}   // namespace f4m_142789640

// @f4 0x142789770
namespace f4m_142789770 {
// src: PC_PDB_2019 0x142789770
// BSScript::ByteCode::Argument::GetBitStreamSize

namespace BSScript
{
namespace ByteCode
{

class Argument
{
public:
    int32_t type;
    int32_t value;

    uint32_t GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const;
};

uint32_t Argument::GetBitStreamSize(uint32_t auiLocalVarBits, uint32_t auiMemberVarBits) const
{
    uint32_t uiSize = 4;
    switch (type)
    {
    case 1:
    case 2:
    case 8:
        uiSize = 0x42;
        break;
    case 3:
        {
            int32_t iValue = value;
            uint32_t uiValue;
            if (iValue >= 0)
                uiValue = static_cast<uint32_t>(iValue) * 2;
            else
                uiValue = 0xFFFFFFFE - static_cast<uint32_t>(iValue) * 2;
            uiSize = 0xA;
            if (uiValue >= 0x20)
            {
                uiValue &= 0xFFFFFFE0;
                uiSize = 0x13;
                if (uiValue >= 0x2000)
                    uiSize = 0x26;
            }
        }
        break;
    case 4:
        uiSize = 0x24;
        break;
    case 5:
        uiSize = 5;
        break;
    case 6:
        uiSize = auiLocalVarBits + 4;
        break;
    case 7:
        uiSize = auiMemberVarBits + 4;
        break;
    }
    return uiSize;
}

} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_142789770

// @f4 0x1427898e0
namespace f4m_1427898e0 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
struct StreamBuffer {
  size_t Capacity;
  MemoryManager::AutoScrapBuffer Buffer;
  unsigned char *pHead;
};
} // namespace BSStorageDefs

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  unsigned references;

  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (UseStreamBuffer && upStreamBuffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        BSStorageDefs::StreamBuffer *active = upStreamBuffer;
        *reinterpret_cast<T *>(active->pHead) = value;
        active->pHead += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSScript {
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

} // namespace BSScript

extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41d40(BSFixedString *, const char *);
extern void FUN_141b41e60(BSFixedString *);
extern BSFixedString &FUN_141b41ed0(BSFixedString *, const BSFixedString &);
extern void FUN_142b57d10();
extern unsigned DAT_1458d4178;
extern BSFixedString DAT_1458d4170;

namespace BSScript {
namespace ByteCode {
struct ScopedString : BSFixedString {
  ScopedString() { FUN_141b41ca0(this); }
  ~ScopedString() { FUN_141b41e60(this); }
};

class Argument {
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  char cValBuffer[8];
  template <Type T> __forceinline void GetString(BSFixedString &out) const {
    if (kType != T) {
      if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, "");
        atexit(FUN_142b57d10);
      }
      FUN_141b41ed0(&out, DAT_1458d4170);
    } else
      FUN_141b41ed0(&out, *reinterpret_cast<const BSFixedString *>(cValBuffer));
  }

public:
  bool WriteToStorage(const Internal::WritableStringTable &, BSStorage &) const
      throw(); // Q14: serialization has no unwind frame
};

// src: PC_PDB_2019 0x1427898e0
bool Argument::WriteToStorage(
    const Internal::WritableStringTable &akStringTable,
    BSStorage &arkOutput) const throw() {
  bool success = arkOutput.WriteData(static_cast<unsigned char>(kType)) == 0;
  switch (kType) {
  case None:
    break;
  case Identifier: {
    ScopedString sstring;
    GetString<Identifier>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case String: {
    ScopedString sstring;
    GetString<String>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Property: {
    ScopedString sstring;
    GetString<Property>(sstring);
    success = success && akStringTable.WriteString(arkOutput, sstring);
    break;
  }
  case Integer:
    success =
        success && !arkOutput.Write(*reinterpret_cast<const int *>(cValBuffer));
    break;
  case Float:
    success = success &&
              !arkOutput.Write(*reinterpret_cast<const float *>(cValBuffer));
    break;
  case Boolean: {
    bool value = *reinterpret_cast<const int *>(cValBuffer) != 0;
    success =
        success && !arkOutput.Write(static_cast<unsigned char>(value ? 1 : 0));
    break;
  }
  default:
    success = false;
  }
  return success;
}
} // namespace ByteCode
} // namespace BSScript
}   // namespace f4m_1427898e0
