// src/f4staging/f4blk_1423e0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1423e35b0
namespace f4m_1423e35b0 {
// src: PC_PDB_2019 0x1423e35b0 (declaration types; members are read and written at byte offsets)
// Scaleform::ConstructorMov<Scaleform::Render::Text::SGMLStackElemDesc<wchar_t>>::ConstructArray(void*, unsigned __int64) (symbols file)

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t UByte;

// src: RTTI
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr);     // 0x78
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;    // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

// Scaleform::Memory
class Memory1423e35b0
{
public:
    static MemoryHeap* GetHeapByAddress(const void* p) { return DAT_146577eb0->GetAllocHeap(p); }
};

namespace Render {
namespace Text {

// src: RTTI
class TextFormat
{
public:
    TextFormat(MemoryHeap* heap);
    ~TextFormat();

    uint8_t pad00[0x50];
};

// src: RTTI
class ParagraphFormat
{
public:
    ParagraphFormat() { unk00 = 0; RefCount = 1; unk10 = 0; unk18 = 0; unk20 = 0; }

    void* unk00;
    int RefCount;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

// src: PC_PDB_2019
template<typename Char>
struct SGMLStackElemDesc
{
    const Char*     pElemName;
    UPInt           ElemNameSize;
    UPInt           StartPos;
    UPInt           unk18;
    TextFormat      TextFmt;
    ParagraphFormat ParaFmt;

    SGMLStackElemDesc() : pElemName(0), ElemNameSize(0), StartPos(0), TextFmt(Memory1423e35b0::GetHeapByAddress(this)) {}
};

} // namespace Text
} // namespace Render

template<class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new(p) T; }
    static void ConstructArray(void* p, UPInt count);
};

template<class T>
void ConstructorMov<T>::ConstructArray(void* p, UPInt count)
{
    UByte* pdata = (UByte*)p;
    for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
        Construct(pdata);
}

template void ConstructorMov<Render::Text::SGMLStackElemDesc<wchar_t> >::ConstructArray(void*, UPInt);

} // namespace Scaleform
}   // namespace f4m_1423e35b0

// @f4 0x1423e3aa0
namespace f4m_1423e3aa0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* apMemory);
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C> class Ptr
{
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct StringData
{
    char pad0[8];
    volatile long RefCount;
};

class String
{
public:
    ~String()
    {
        StringData* pData = (StringData*)(HeapTypeBits & ~(uintptr_t)3);
        if (_InterlockedDecrement(&pData->RefCount) == 0)
            DAT_146577eb0->Free(pData);
    }
    uintptr_t HeapTypeBits;
};

class ImageBase : public RefCountNTSImpl {};

namespace Render { namespace Text {
class StyledText
{
public:
    struct HTMLImageTagInfo
    {
        Ptr<ImageBase> pImage;
        String Url;
        uint64_t Size;
        String Id;
    };
};
}}

struct ImageTagDestructor
{
    static void FUN_1423e3aa0(Render::Text::StyledText::HTMLImageTagInfo* p);
};

void ImageTagDestructor::FUN_1423e3aa0(Render::Text::StyledText::HTMLImageTagInfo* p)
{
    p->~HTMLImageTagInfo();
}

}
}   // namespace f4m_1423e3aa0
