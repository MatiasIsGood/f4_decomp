// src/f4staging/f4blk_142120000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142124140
namespace f4m_142124140 {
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

        void AppendString(const char* putf8str, __int64 utf8StrSz = -1);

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

    // src: PC_PDB_2019 0x142124140
    void String::AppendString(const char* putf8str, __int64 utf8StrSz)
    {
        if (!putf8str || !utf8StrSz)
            return;
        if (utf8StrSz == -1)
            utf8StrSz = (__int64)strlen(putf8str);

        DataDesc* pdata = GetData();
        UPInt oldSize = pdata->GetSize();

        SetData(AllocDataCopy2(GetHeap(), oldSize + (UPInt)utf8StrSz, 0, pdata->Data, oldSize, putf8str, (UPInt)utf8StrSz));
        pdata->Release();
    }
}
}   // namespace f4m_142124140

// @f4 0x142124240
namespace f4m_142124240 {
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

        void AppendString(const wchar_t* pstr, __int64 len = -1);

    protected:
        DataDesc* AllocDataCopy1(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize, const char* pdata, UPInt copySize);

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

    // src: PC_PDB_2019 0x142124240
    void String::AppendString(const wchar_t* pstr, __int64 len)
    {
        if (!pstr)
            return;

        DataDesc* pdata = GetData();
        UPInt oldSize = pdata->GetSize();
        UPInt encodeSize = (UPInt)UTF8Util::GetEncodeStringSize(pstr, len);

        DataDesc* pnewData = AllocDataCopy1(GetHeap(), oldSize + encodeSize, 0, pdata->Data, oldSize);
        UTF8Util::EncodeString(pnewData->Data + oldSize, pstr, len);
        SetData(pnewData);
        pdata->Release();
    }
}
}   // namespace f4m_142124240

// @f4 0x142124340
namespace f4m_142124340 {
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_142124340(int64_t *argument1,int64_t argument2,int64_t argument3)
{
  int64_t value1;

  if ((argument2 != 0) && (argument3 != 0)) {
    if (argument3 == -1) {
      argument3 = -1;
      do {
        argument3 = argument3 + 1;
      } while (*(char *)(argument2 + argument3) != '\0');
    }
    value1 = argument1[1];
    FUN_142125710((uint64_t)(argument1), (uint64_t)(value1 + argument3));
    memcpy((void *)(*argument1 + value1), (const void *)(argument2), (size_t)(argument3));
  }
  return;
}
}   // namespace f4m_142124340

// @f4 0x1421243b0
namespace f4m_1421243b0 {
extern void FUN_14211d7a0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_14211e010(uint64_t, uint64_t);
extern void FUN_142125710(uint64_t, uint64_t);

void FUN_1421243b0(int64_t *argument1,int64_t argument2,uint64_t argument3)
{
  int64_t value1;
  int64_t value2;

  if (argument2 != 0) {
    value2 = FUN_14211e010((uint64_t)(argument2), (uint64_t)(argument3));
    value1 = argument1[1];
    FUN_142125710((uint64_t)(argument1), (uint64_t)(value1 + value2));
    FUN_14211d7a0((uint64_t)(*argument1 + value1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  return;
}
}   // namespace f4m_1421243b0

// @f4 0x142124420
namespace f4m_142124420 {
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

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char* pbuffer, UPInt size) const = 0;
        };

        void AssignString(const InitStruct& src, UPInt size);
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

    // src: PC_PDB_2019 0x142124420
    void String::AssignString(const InitStruct& src, UPInt size)
    {
        DataDesc* poldData = GetData();
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        src.InitString(pnewData->Data, size);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace f4m_142124420

// @f4 0x142124510
namespace f4m_142124510 {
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

        void AssignString(const char* putf8str, UPInt size);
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

    // src: PC_PDB_2019 0x142124510
    void String::AssignString(const char* putf8str, UPInt size)
    {
        DataDesc* poldData = GetData();
        DataDesc* pnewData = AllocData(GetHeap(), size, 0);
        memcpy(pnewData->Data, putf8str, size);
        SetData(pnewData);
        poldData->Release();
    }
}
}   // namespace f4m_142124510

// @f4 0x142124600
namespace f4m_142124600 {
struct String
{
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed);
};

// src: PC_PDB_2019 0x142124600
unsigned __int64 String::BernsteinHashFunction(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed)
{
    const unsigned char* data = (const unsigned char*)pdataIn;
    while (size-- > 0)
        seed = ((seed << 5) + seed) ^ data[size];
    return seed;
}
}   // namespace f4m_142124600

// @f4 0x142124630
namespace f4m_142124630 {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

inline int SFtolower(int c) {
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

class String {
public:
    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed);

    void* pData;
};

// src: PC_PDB_2019 0x142124630
UPInt String::BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed) {
    const UByte* pdata = static_cast<const UByte*>(pdataIn);
    UPInt h = seed;
    while (size > 0) {
        size--;
        h = ((h << 5) + h) ^ static_cast<UPInt>(SFtolower(pdata[size]));
    }
    return h;
}

} // namespace Scaleform
}   // namespace f4m_142124630

// @f4 0x142124670
namespace f4m_142124670 {
namespace Scaleform {

// The global allocator interface; Free is its thirteenth virtual function.
class MemoryHeap {
public:
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Free(void* block) = 0;
};

// Memory::pGlobalHeap
extern MemoryHeap* DAT_146577eb0;

class String {
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    struct DataDesc {
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0) {
                DAT_146577eb0->Free(this);
            }
        }

        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)HT_Mask); }
    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }
    void SetData(DataDesc* pdesc)
    {
        HeapType ht = GetHeapType();
        pData = pdesc;
        HeapTypeBits |= ht;
    }

    void Clear();

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// String::NullData
extern String::DataDesc DAT_143867c98;

// src: PC_PDB_2019 0x142124670
void String::Clear()
{
    DAT_143867c98.AddRef();
    GetData()->Release();
    SetData(&DAT_143867c98);
}

} // namespace Scaleform
}   // namespace f4m_142124670

// @f4 0x1421246c0
namespace f4m_1421246c0 {
namespace Scaleform {

class MemoryHeap;

class StringBuffer {
public:
    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;

    void Resize(unsigned __int64 newSize);
};

} // namespace Scaleform

// Clears the buffer by resizing it to zero length; the call is tail-jumped.
void FUN_1421246c0(Scaleform::StringBuffer* pThis)
{
    pThis->Resize(0);
}
}   // namespace f4m_1421246c0

// @f4 0x1421246d0
namespace f4m_1421246d0 {
void FUN_14210fda0();

void FUN_1421246d0(void)
{
    FUN_14210fda0();
    return;
}
}   // namespace f4m_1421246d0

// @f4 0x1421246e0
namespace f4m_1421246e0 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;

    inline int SFtolower(int c)
    {
        return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
    }

    class String
    {
    public:
        struct DataDesc;

        static int CompareNoCase(const char* a, const char* b, SPInt len);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Case-insensitive comparison of at most len bytes; a shorter b compares by length.
// src: PC_PDB_2019 0x1421246e0
int Scaleform::String::CompareNoCase(const char* a, const char* b, SPInt len)
{
    if (len)
    {
        SPInt f, l;
        SPInt slen = len;
        const char* s = b;
        do
        {
            f = (SPInt)SFtolower((int)(*(a++)));
            l = (SPInt)SFtolower((int)(*(b++)));
        } while (--len && f && (f == l) && *b != 0);

        if (f == l && (len != 0 || *b != 0))
        {
            f = (SPInt)slen;
            l = (SPInt)strlen(s);
            return int(f - l);
        }
        return int(f - l);
    }
    else
        return (0 - (int)strlen(b));
}
}   // namespace f4m_1421246e0

// @f4 0x1421247a0
namespace f4m_1421247a0 {
// src: PC_PDB_2019 0x1421247a0

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MemoryHeap {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class String {
public:
    enum FlagConstants {
        Flag_LengthIsSizeShift = (sizeof(size_t) * 8 - 1)
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() {
            _InterlockedExchangeAdd(&RefCount, 1);
        }

        size_t GetSize() const {
            return Size & ~(size_t(1) << Flag_LengthIsSizeShift);
        }

        bool LengthIsSize() const {
            return (Size & (size_t(1) << Flag_LengthIsSizeShift)) != 0;
        }
    };

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };

    HeapType GetHeapType() const {
        return static_cast<HeapType>(HeapTypeBits & HT_Mask);
    }

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~size_t(HT_Mask));
    }

    void SetData(DataDesc* pdata) {
        pData = pdata;
    }

    MemoryHeap* GetHeap() const;

protected:
    DataDesc* AllocDataCopy1(MemoryHeap* pheap, size_t size, size_t sizeFlag, const char* pdata, size_t copySize);
};

class StringDH : public String {
    MemoryHeap* pHeap;

    void CopyConstructHelper(const String& src, MemoryHeap* pheap);

public:
    MemoryHeap* GetHeap() const {
        return pHeap;
    }
};

inline MemoryHeap* String::GetHeap() const {
    MemoryHeap* pheap = 0;
    switch (GetHeapType()) {
    case HT_Global:
        pheap = DAT_146577eb0;
        break;
    case HT_Local:
        pheap = DAT_146577eb0->GetAllocHeap(this);
        break;
    case HT_Dynamic:
        pheap = static_cast<const StringDH*>(this)->GetHeap();
        break;
    default:
        break;
    }
    return pheap;
}

void StringDH::CopyConstructHelper(const String& src, MemoryHeap* pheap) {
    DataDesc* pdata = src.GetData();
    MemoryHeap* psrcHeap = src.GetHeap();

    if (!pheap) {
        pheap = psrcHeap;
    }
    pHeap = pheap;

    if (psrcHeap == pheap) {
        pdata->AddRef();
        SetData(pdata);
        HeapTypeBits |= HT_Dynamic;
    } else {
        size_t size = pdata->GetSize();
        size_t sizeFlag = pdata->Size & (size_t(1) << Flag_LengthIsSizeShift);
        SetData(AllocDataCopy1(pheap, size, sizeFlag, pdata->Data, size));
        HeapTypeBits |= HT_Dynamic;
    }
}

}
}   // namespace f4m_1421247a0

// @f4 0x142124880
namespace f4m_142124880 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);
};

class String
{
protected:
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t GetLengthFlag() const { return Size & 0x8000000000000000ULL; }
    };

    DataDesc* AllocDataCopy1(MemoryHeap* pheap, uint64_t size, uint64_t heapType, const char* psrc, uint64_t copySize);

public:
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    void* pHeap;
};

class StringLH : public String
{
public:
    void CopyConstructHelper(const String& src);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x142124880
void Scaleform::StringLH::CopyConstructHelper(const String& src)
{
    DataDesc* pdata = (DataDesc*)(src.HeapTypeBits & ~(uint64_t)3);
    MemoryHeap* pheap = DAT_146577eb0->GetAllocHeap(this);
    MemoryHeap* srcHeap = 0;
    switch ((uint32_t)src.HeapTypeBits & 3)
    {
    case 0:
        srcHeap = DAT_146577eb0;
        break;
    case 1:
        srcHeap = DAT_146577eb0->GetAllocHeap(&src);
        break;
    case 2:
        srcHeap = (MemoryHeap*)src.pHeap;
        break;
    }
    if (srcHeap == pheap)
    {
        _InterlockedExchangeAdd((long*)&pdata->RefCount, 1);
        pData = (DataDesc*)((uint64_t)pdata | 1);
    }
    else
    {
        pData = (DataDesc*)((uint64_t)AllocDataCopy1(pheap, pdata->GetSize(), pdata->GetLengthFlag(), pdata->Data, pdata->GetSize()) | 1);
    }
}
}   // namespace f4m_142124880

// @f4 0x142124d40
namespace f4m_142124d40 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

class StringDataPtr {
public:
    SPInt FindLastChar(char c, UPInt init_ind) const;

    const char* pStr;
    UPInt Size;
};

// src: PC_PDB_2019 0x142124d40
SPInt StringDataPtr::FindLastChar(char c, UPInt init_ind) const {
    if (init_ind == ~UPInt(0) || init_ind > Size) {
        init_ind = Size;
    } else {
        ++init_ind;
    }
    for (UPInt i = init_ind; i > 0; --i) {
        if (pStr[i - 1] == c) {
            return SPInt(i - 1);
        }
    }
    return -1;
}

} // namespace Scaleform
}   // namespace f4m_142124d40

// @f4 0x142124d80
namespace f4m_142124d80 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;

    class StringDataPtr
    {
    public:
        UPInt GetSize() const { return Size; }
        bool IsEmpty() const { return GetSize() == 0; }
        const char& operator[](UPInt index) const { return pStr[index]; }

        SPInt FindSubstring(const StringDataPtr& s, UPInt init_ind) const;

        const char* pStr;
        UPInt Size;
    };
}

// Searches for s from init_ind on; restarts the match at the next byte after a mismatch.
// src: PC_PDB_2019 0x142124d80
Scaleform::SPInt Scaleform::StringDataPtr::FindSubstring(const StringDataPtr& s, UPInt init_ind) const
{
    if (s.IsEmpty())
        return -1;

    UPInt j = 0;
    char c = s[0];
    const UPInt last = s.GetSize() - 1;
    for (UPInt i = init_ind; i < GetSize(); ++i)
    {
        if (pStr[i] == c)
        {
            if (j == last)
                return i - s.GetSize();
            c = s[++j];
        }
        else if (j != 0)
        {
            j = 0;
            c = s[0];
        }
    }
    return -1;
}
}   // namespace f4m_142124d80

// @f4 0x142124e00
namespace f4m_142124e00 {
namespace Scaleform
{
    typedef size_t UPInt;
    typedef __int64 SPInt;
    typedef int SInt32;
    typedef unsigned long UInt32;

    namespace UTF8Util
    {
        UInt32 DecodeNextChar_Advance0(const char** putf8Buffer);
        UInt32 GetCharAt(SPInt index, const char* putf8str, SPInt length);
    }

    class String
    {
    public:
        enum FlagConstants
        {
            HeapTypeMask = 3
        };

        struct DataDesc
        {
            UPInt GetSize() const { return Size & 0x7fffffffffffffffULL; }
            bool LengthIsSize() const { return (Size & 0x8000000000000000ULL) != 0; }

            UPInt Size;
            volatile SInt32 RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~UPInt(HeapTypeMask)); }

        UInt32 GetCharAt(UPInt index) const;

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };
}

// Returns the character at the given character index (a byte index when the string is known to be all one-byte).
// src: PC_PDB_2019 0x142124e00
Scaleform::UInt32 Scaleform::String::GetCharAt(UPInt index) const
{
    SPInt i = (SPInt)index;
    DataDesc* data = GetData();
    const char* buf = data->Data;
    if (data->LengthIsSize())
    {
        buf += i;
        return UTF8Util::DecodeNextChar_Advance0(&buf);
    }
    return UTF8Util::GetCharAt(i, buf, data->GetSize());
}
}   // namespace f4m_142124e00

// @f4 0x142124e60
namespace f4m_142124e60 {
namespace Scaleform {

namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & ~(1ull << 63); }
    };

    unsigned long GetFirstCharAt(unsigned __int64 index, const char** offset) const;

    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~3ull); }
};

// src: PC_PDB_2019 0x142124e60
unsigned long String::GetFirstCharAt(unsigned __int64 index, const char** offset) const
{
    DataDesc* pdata = GetData();
    const char* buf = pdata->Data;
    const char* end = buf + pdata->GetSize();
    unsigned long c;
    do
    {
        c = UTF8Util::DecodeNextChar_Advance0(&buf);
        index--;
        if (buf >= end)
            return c;
    } while ((__int64)index >= 0);
    *offset = buf;
    return c;
}

}
}   // namespace f4m_142124e60

// @f4 0x142124f30
namespace f4m_142124f30 {
extern uint64_t FUN_14211e120(uint64_t, uint64_t);

uint64_t FUN_142124f30(uint64_t *argument1)
{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value2 = (uint64_t *)(*argument1 & 0xfffffffffffffffc);
  value3 = *value2 & 0x7fffffffffffffff;
  if ((*value2 & 0x8000000000000000) != 0) {
    return value3;
  }
  value1 = FUN_14211e120((uint64_t)((int64_t)value2 + 0xc), (uint64_t)(value3));
  if (value1 == value3) {
    *value2 = *value2 | 0x8000000000000000;
  }
  return value1;
}
}   // namespace f4m_142124f30

// @f4 0x142124fa0
namespace f4m_142124fa0 {
extern uint64_t FUN_14211e120(uint64_t, uint64_t);

int64_t FUN_142124fa0(uint64_t *argument1)
{
  int64_t value1;

  if (*(char *)(argument1 + 4) != '\0') {
    return argument1[1];
  }
  value1 = FUN_14211e120((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  if (value1 == argument1[1]) {
    *(uint8_t *)(argument1 + 4) = 1;
  }
  return value1;
}
}   // namespace f4m_142124fa0
