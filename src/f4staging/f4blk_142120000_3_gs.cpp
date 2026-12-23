// src/f4staging/f4blk_142120000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142123f80
namespace f4m_142123f80 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.cpp, String::AppendChar
// src: PC_PDB_2019 0x142123f80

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
void FUN_14211d690(char* pbuff, __int64* pindex, unsigned ch);

namespace Scaleform {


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
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                             const char* pdata1, UPInt copySize1,
                             const char* pdata2, UPInt copySize2);
    MemoryHeap* GetHeap() const;
    void AppendChar(unsigned long ch);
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

inline String::DataDesc* String::AllocDataCopy2(MemoryHeap* pheap, UPInt size, UPInt lengthIsSize,
                                         const char* pdata1, UPInt copySize1,
                                         const char* pdata2, UPInt copySize2)
{
    String::DataDesc* pdesc = AllocData(pheap, size, lengthIsSize);
    memcpy(pdesc->Data, pdata1, copySize1);
    memcpy(pdesc->Data + copySize1, pdata2, copySize2);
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

void String::AppendChar(unsigned long ch)
{
    DataDesc* pdata = GetData();
    UPInt     size = pdata->GetSize();
    char      buff[8];
    SPInt     encodeSize = 0;

    FUN_14211d690(buff, &encodeSize, ch);

    SetData(AllocDataCopy2(GetHeap(), size + (UPInt)encodeSize, 0,
                           pdata->Data, size, buff, (UPInt)encodeSize));
    pdata->Release();
}

}
}   // namespace f4m_142123f80
