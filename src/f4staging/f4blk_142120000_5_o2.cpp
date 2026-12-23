// src/f4staging/f4blk_142120000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142125000
namespace f4m_142125000 {
extern uint64_t FUN_14211cf90(uint64_t);

void FUN_142125000(uint64_t argument1,int64_t *argument2)
{
  int value1;

  value1 = (int)FUN_14211cf90((uint64_t)(argument2));
  if (value1 == 0) {
    *argument2 = *argument2 + -1;
  }
  return;
}
}   // namespace f4m_142125000

// @f4 0x142125020
namespace f4m_142125020 {
struct ByteRange_142125020 {
    const uint8_t* data;    
    uint64_t length;        
};

ByteRange_142125020* FUN_142125020(const ByteRange_142125020* input, ByteRange_142125020* result, uint8_t searchChar)
{
    uint64_t index = 0;
    const uint8_t* data = input->data;
    uint64_t length = input->length;

    if (length != 0) {
        do {
            uint8_t ch = *(const uint8_t*)((uintptr_t)index + (uintptr_t)data);
            if (ch == 0)
                break;
            if (ch == searchChar)
                break;
            ++index;
        } while (index < length);
    }

    result->length = index;
    result->data = data;
    return result;
}
}   // namespace f4m_142125020

// @f4 0x142125060
namespace f4m_142125060 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, StringDataPtr::GetTruncateWhitespace
// src: PC_PDB_2019 0x142125060

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

namespace UTF8Util {
    UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
}

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}

    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }

    static bool IsWhiteSpace(UInt32 c);
    StringDataPtr GetTruncateWhitespace() const;

private:
    const char* pStr;
    UPInt       Size;
};

bool StringDataPtr::IsWhiteSpace(UInt32 c)
{
    return (c == ' ' ||  c == '\n' || c == '\r' || c =='\t' || c == '\f' || c == '\v' ||
        (c >= 0x2000 && c <=0x200b) || c == 0x2028 || c == 0x2029 || c == 0x205f || c == 0x3000 );
}

StringDataPtr StringDataPtr::GetTruncateWhitespace() const
{
    const char* s = ToCStr();
    const char* b = s;
    const char* str = s;
    const char* e = s + GetSize();
    bool found_nws = false;

    while (b < e)
    {
        str = b;
        UInt32 c = UTF8Util::DecodeNextChar_Advance0(&b);

        if (!IsWhiteSpace(c))
        {
            found_nws = true;
            break;
        }
    }

    if (b == e && !found_nws)
        return StringDataPtr();

    const char* l = b;
    const char* enw = l;
    while (l < e)
    {
        UInt32 c = UTF8Util::DecodeNextChar_Advance0(&l);

        if (!IsWhiteSpace(c))
            enw = l;
    }

    if (str == ToCStr() && enw == e)
        return *this;

    return StringDataPtr(str, enw - str);
}

}
}   // namespace f4m_142125060

// @f4 0x1421251a0
namespace f4m_1421251a0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
        virtual void vf58();
        virtual void Free(void* p);
        virtual void vf68();
        virtual void vf70();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            UPInt GetLengthFlag() const { return Size & ((UPInt)0x8000000000000000); }
            bool LengthIsSize() const { return GetLengthFlag() != 0; }
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), 1); }
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    DAT_146577eb0->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }
        void SetData(DataDesc* pdesc)
        {
            HeapType ht = GetHeapType();
            pData = pdesc;
            HeapTypeBits |= ht;
        }
        MemoryHeap* GetHeap() const
        {
            MemoryHeap* heap = 0;
            switch (GetHeapType())
            {
            case HT_Global:
                heap = DAT_146577eb0;
                break;
            case HT_Local:
                heap = DAT_146577eb0->GetAllocHeap(this);
                break;
            case HT_Dynamic:
                heap = pHeap;
                break;
            }
            return heap;
        }

        String& Insert(const char* substr, UPInt posAt, __int64 strSize = -1);

    protected:
        DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata1, UPInt size1, const char* pdata2, UPInt size2);

    public:
        DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);


    public:
        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
        // StringDH keeps its heap right after the data pointer
        MemoryHeap* pHeap;
    };

    namespace UTF8Util
    {
        __int64 GetEncodeStringSize(const wchar_t* pchar, __int64 length = -1);
        void EncodeString(char* pbuff, const wchar_t* pchar, __int64 length = -1);
    }
}

// Scaleform::String::NullData (unnamed in the symbol map)
extern Scaleform::String::DataDesc DAT_143867c98;

namespace Scaleform
{
    inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
    {
        DataDesc* pdesc;
        if (size == 0)
        {
            DAT_143867c98.AddRef();
            return &DAT_143867c98;
        }
        pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
        pdesc->Data[size] = 0;
        pdesc->RefCount = 1;
        pdesc->Size = size | lengthIsSize;
        return pdesc;
    }

    namespace UTF8Util
    {
        __int64 GetByteIndex(__int64 index, const char* putf8str, __int64 length);
    }

    // src: PC_PDB_2019 0x1421251a0
    String& String::Insert(const char* substr, UPInt posAt, __int64 strSize)
    {
        DataDesc* poldData = GetData();
        UPInt oldSize = poldData->GetSize();
        UPInt insertSize = (strSize < 0) ? strlen(substr) : (UPInt)strSize;
        UPInt byteIndex = (poldData->LengthIsSize()) ? posAt : (UPInt)UTF8Util::GetByteIndex(posAt, poldData->Data, oldSize);

        DataDesc* pnewData = AllocDataCopy2(GetHeap(), oldSize + insertSize, 0, poldData->Data, byteIndex, substr, insertSize);
        memcpy(pnewData->Data + byteIndex + insertSize, poldData->Data + byteIndex, oldSize - byteIndex);
        SetData(pnewData);
        poldData->Release();
        return *this;
    }
}
}   // namespace f4m_1421251a0

// @f4 0x142125540
namespace f4m_142125540 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, String::Remove
// src: PC_PDB_2019 0x142125540

extern "C" void* memcpy(void*, const void*, size_t);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(UPInt size, void* info);
    virtual void  Slot11() {}
    virtual void  Free(void* p);
    virtual void  Slot13() {}
    virtual void  Slot14() {}
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

namespace UTF8Util {
    SPInt GetLength(const char* putf8str, SPInt length = -1);
    SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length = -1);
}

class StringDH;

class String
{
public:
    struct DataDesc
    {
        UPInt Size;
        long  RefCount;
        char  Data[1];

        enum { Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1) };
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        UPInt GetLengthFlag() const { return Size & GetLengthFlagBit(); }
        bool LengthIsSize() const { return GetLengthFlag() != 0; }
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                DAT_146577eb0->Free(this);
        }
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    inline HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
    inline void SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }


    DataDesc* AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize);
    DataDesc* FUN_142123ee0(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt copySize1,
                             const char* pdata2, UPInt copySize2);
    MemoryHeap* GetHeap() const;
    UPInt GetLength() const;
    void Remove(UPInt posAt, SPInt removeLength);
};

extern String::DataDesc DAT_143867c98;

inline String::DataDesc* String::AllocData(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize)
{
    String::DataDesc* pdesc;
    if (size == 0)
    {
        pdesc = &DAT_143867c98;
        pdesc->AddRef();
        return pdesc;
    }
    pdesc = (DataDesc*)pheap->Alloc(sizeof(DataDesc) + size, 0);
    pdesc->Data[size] = 0;
    pdesc->RefCount = 1;
    pdesc->Size = size | lengthIsSize;
    return pdesc;
}

inline MemoryHeap* String::GetHeap() const
{
    MemoryHeap* pheap = 0;
    switch (GetHeapType())
    {
    case HT_Global:
        pheap = DAT_146577eb0;
        break;
    case HT_Local:
        pheap = DAT_146577eb0->GetHeapByAddress(this);
        break;
    case HT_Dynamic:
        pheap = *(MemoryHeap* const*)((const char*)this + 8);
        break;
    default:;
    }
    return pheap;
}

UPInt String::GetLength() const
{
    DataDesc* pdata = GetData();
    UPInt     length, size = pdata->GetSize();

    if (pdata->LengthIsSize())
        return size;

    length = (UPInt)UTF8Util::GetLength(pdata->Data, (UPInt)size);

    if (length == size)
        pdata->Size |= DataDesc::GetLengthFlagBit();

    return length;
}

void String::Remove(UPInt posAt, SPInt removeLength)
{
    DataDesc*   pdata = GetData();
    UPInt       oldSize = pdata->GetSize();
    UPInt       length = GetLength();

    if (posAt >= length)
        return;
    if ((posAt + removeLength) > length)
        removeLength = length - posAt;

    SPInt bytePos    = UTF8Util::GetByteIndex(posAt, pdata->Data, oldSize);
    SPInt removeSize = UTF8Util::GetByteIndex(removeLength, pdata->Data + bytePos, oldSize-bytePos);

    SetData(FUN_142123ee0(GetHeap(), oldSize - removeSize, pdata->GetLengthFlag(),
                           pdata->Data, bytePos,
                           pData->Data + bytePos + removeSize, (oldSize - bytePos - removeSize)));
    pdata->Release();
}

}
}   // namespace f4m_142125540

// @f4 0x1421256b0
namespace f4m_1421256b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class Allocator
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void* unknown050(uint64_t size, uint64_t flags) = 0;
    virtual void* unknown058(void* oldPointer, uint64_t size) = 0;
};

struct StringBuffer
{
    void* data;
    uint8_t unknown008[0x8];
    uint64_t capacity;
    uint64_t length;
    uint8_t unknown020[0x8];
    Allocator* allocator;
};

extern Allocator* DAT_146577eb0;

void FUN_1421256b0(StringBuffer* object, uint64_t count)
{
    if (count < object->capacity)
        return;
    uint64_t oldLength = object->length;
    void* oldData = object->data;
    uint64_t newCapacity = (count + oldLength) & ~(oldLength - 1);
    object->capacity = newCapacity;
    if (oldData == NULL)
    {
        object->data = object->allocator->unknown050(newCapacity, 0);
        return;
    }
    object->data = DAT_146577eb0->unknown058(oldData, newCapacity);
}
}   // namespace f4m_1421256b0

// @f4 0x142125710
namespace f4m_142125710 {
namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    // Memory::pGlobalHeap
    extern MemoryHeap* DAT_146577eb0;

    class StringBuffer
    {
    public:
        void Reserve(UPInt _size)
        {
            if (_size >= BufferSize)
            {
                BufferSize = (_size + 1 + GrowSize - 1) & ~(GrowSize - 1);
                if (!pData)
                    pData = static_cast<char*>(pHeap->Alloc(BufferSize));
                else
                    pData = static_cast<char*>(DAT_146577eb0->Realloc(pData, BufferSize));
            }
        }

        void Resize(UPInt _size);

        char* pData;
        UPInt Size;
        UPInt BufferSize;
        UPInt GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };
}

// Sets the byte size, growing the buffer in GrowSize steps, and keeps the text zero-terminated.
// src: PC_PDB_2019 0x142125710
void Scaleform::StringBuffer::Resize(UPInt _size)
{
    Reserve(_size);
    LengthIsSize = false;
    Size = _size;
    if (pData)
        pData[Size] = 0;
}
}   // namespace f4m_142125710

// @f4 0x1421257d0
namespace f4m_1421257d0 {
struct CapacityHolder_1421257d0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

uint8_t FUN_142040390(uint32_t value);

void FUN_1421257d0(CapacityHolder_1421257d0* self, uint64_t requested)
{
    if (requested <= 0x10)
    {
        self->capacity = 0x10;
        return;
    }

    uint8_t shift = FUN_142040390((uint32_t)(requested - 1));
    int64_t rounded = (int64_t)(1 << shift);
    if (rounded == (int64_t)requested)
        rounded = (int64_t)requested;
    self->capacity = (uint64_t)rounded;
}
}   // namespace f4m_1421257d0

// @f4 0x142125830
namespace f4m_142125830 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
        SPInt GetByteIndex(SPInt index, const char* putf8str, SPInt length);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt GetSize() const { return Size & 0x7fffffffffffffffULL; }
            bool LengthIsSize() const { return (Size & 0x8000000000000000ULL) != 0; }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String()
        {
            pData = &DAT_143867c98;
            DAT_143867c98.AddRef();
        }

        UPInt GetLength() const;
        String Substring(UPInt start, UPInt end) const;

        // String::NullData
        static DataDesc DAT_143867c98;


        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* filename = url;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
            *pfilename = filename;
        if (pext)
            *pext = lastDot;
    }
}

// Returns the characters [start, end) as a new string (empty when the range is empty or starts past the end).
// src: PC_PDB_2019 0x142125830
Scaleform::String Scaleform::String::Substring(UPInt start, UPInt end) const
{
    UPInt length = GetLength();
    if ((start >= length) || (start >= end))
        return String();

    DataDesc* pdata = GetData();
    if (pdata->LengthIsSize())
        return String(pdata->Data + start, end - start);

    SPInt byteStart = UTF8Util::GetByteIndex(start, pdata->Data, pdata->GetSize());
    SPInt byteCount = UTF8Util::GetByteIndex(end - start, pdata->Data + byteStart, pdata->GetSize() - byteStart);
    return String(pdata->Data + byteStart, byteCount);
}
}   // namespace f4m_142125830

// @f4 0x142125fc0
namespace f4m_142125fc0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);

        inline UInt32 DecodeNextChar(const char** putf8Buffer)
        {
            UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
                (*putf8Buffer)--;
            return ch;
        }
    }

    const char* ScanPathProtocol(const char* url);

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            void AddRef() { _InterlockedExchangeAdd(reinterpret_cast<long*>(const_cast<SInt32*>(&RefCount)), 1); }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        String(const char* data);
        String(const char* data, UPInt buflen);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }
        const char* ToCStr() const { return GetData()->Data; }

        String GetExtension() const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    // Finds where the file name and its extension (the last dot after the last slash) begin.
    inline void ScanFilePath(const char* url, const char** pfilename, const char** pext)
    {
        const char* urlStart = url;
        const char* filename = 0;
        const char* lastDot = 0;

        UInt32 charVal = UTF8Util::DecodeNextChar(&url);
        while (charVal != 0)
        {
            if ((charVal == '/') || (charVal == 0x5C)) // '/' or backslash
            {
                filename = url;
                lastDot = 0;
            }
            else if (charVal == '.')
            {
                lastDot = url - 1;
            }
            charVal = UTF8Util::DecodeNextChar(&url);
        }

        if (pfilename)
        {
            if (filename)
                *pfilename = filename;
            else
                *pfilename = urlStart;
        }
        if (pext)
            *pext = lastDot;
    }
}

// src: PC_PDB_2019 0x142125fc0
Scaleform::String Scaleform::String::GetExtension() const
{
    const char* ext = 0;
    ScanFilePath(ToCStr(), 0, &ext);
    return String(ext);
}
}   // namespace f4m_142125fc0
