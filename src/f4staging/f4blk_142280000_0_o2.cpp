// src/f4staging/f4blk_142280000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142280020
namespace f4m_142280020 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226e9b0(uint64_t);

void FUN_142280020(int64_t argument1,int64_t argument2)
{
  int *value1;
  int64_t value2;

  if (argument2 != 0) {
    *(int *)(argument2 + 8) = *(int *)(argument2 + 8) + 1;
  }
  value2 = *(int64_t *)(argument1 + 0x30);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226e9b0((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      *(int64_t *)(argument1 + 0x30) = argument2;
      return;
    }
  }
  *(int64_t *)(argument1 + 0x30) = argument2;
  return;
}
}   // namespace f4m_142280020

// @f4 0x1422801a0
namespace f4m_1422801a0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;
extern void FUN_14226ea00(uint64_t);
extern uint64_t FUN_14226fb00(uint64_t);
extern void FUN_142280090(uint64_t, uint64_t);

void FUN_1422801a0(int64_t argument1,int64_t argument2)
{
  int *value1;
  int64_t value2;

  value2 = FUN_14226fb00((uint64_t)(argument2));
  if (value2 != 0) {
    FUN_142280090((uint64_t)(argument1), (uint64_t)(argument2));
    return;
  }
  if (argument2 != 0) {
    *(int *)(argument2 + 8) = *(int *)(argument2 + 8) + 1;
  }
  value2 = *(int64_t *)(argument1 + 0x38);
  if (value2 != 0) {
    value1 = (int *)(value2 + 8);
    *value1 = *value1 + -1;
    if (*value1 == 0) {
      FUN_14226ea00((uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
    }
  }
  *(int64_t *)(argument1 + 0x38) = argument2;
  return;
}
}   // namespace f4m_1422801a0

// @f4 0x1422802e0
namespace f4m_1422802e0 {
class SysAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* apMemory);
};
extern SysAllocator* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace Text {

class ParagraphFormat
{
public:
    ~ParagraphFormat() throw();
    void Release() throw()
    {
        if (--RefCount == 0)
        {
            this->~ParagraphFormat();
            DAT_146577eb0->Free(this);
        }
    }
    void* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class Paragraph
{
public:
    void SetFormat(const ParagraphFormat* pfmt);
    char Text[24];
    struct FmtPtr {
        ParagraphFormat* pObject;
        void SetPtr(ParagraphFormat* p) throw() {
            if (p) p->RefCount++;
            if (pObject) pObject->Release();
            pObject = p;
        }
    } pFormat;
    char FormatInfo[24];
    unsigned __int64 StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
};

// src: PC_PDB_2019 0x1422802e0
void Paragraph::SetFormat(const ParagraphFormat* pfmt)
{
    pFormat.SetPtr(const_cast<ParagraphFormat*>(pfmt));
    ++ModCounter;
}

} } }
}   // namespace f4m_1422802e0

// @f4 0x142280350
namespace f4m_142280350 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.cpp, StyledText::SetParagraphFormat
// src: PC_PDB_2019 0x142280350

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

extern "C" void* memmove(void* dst, const void* src, UPInt count);

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
    virtual void* v0b();
    virtual void Free(void* p);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class Memory {
public:
    static inline void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <int Stat>
class NewOverrideBase {
public:
    void operator delete(void* p) { Memory::Free(p); }
};

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b)
{
    return (a < b) ? a : b;
}

template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    int RefCount;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl {
};

template <class C>
class Ptr {
protected:
    C* pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const { return pObject; }
    inline C* GetPtr() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
private:
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH
{
    enum { StatId = SID };
    static void Free(void* p) { Memory::Free(p); }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;

    ~ArrayDataBase();
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator                                   AllocatorType;
    typedef SizePolicy                                  SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;

    void Resize(UPInt newSize)
    {
        BaseType::ResizeNoConstruct(this, newSize);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    typedef ArrayBase<ArrayData>                SelfType;

    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }

    class Iterator
    {
        SelfType*       pArray;
        SPInt           CurIndex;

    public:
        Iterator() : pArray(0), CurIndex(-1) {}
        Iterator(SelfType* parr, SPInt idx = 0) : pArray(parr), CurIndex(idx) {}

        Iterator& operator++()
        {
            if (pArray)
            {
                if (CurIndex < (SPInt)pArray->GetSize())
                    ++CurIndex;
            }
            return *this;
        }
        Iterator operator+(int delta) const
        {
            return Iterator(pArray, CurIndex + delta);
        }
        ValueType& operator*() const    { return  (*pArray)[CurIndex]; }
        ValueType* operator->() const   { return &(*pArray)[CurIndex]; }

        bool IsFinished() const { return !pArray || CurIndex < 0 || CurIndex >= (int)pArray->GetSize(); }

        void Remove()
        {
            if (!IsFinished())
                pArray->RemoveAt(CurIndex);
        }
    };

    Iterator Begin() { return Iterator(this); }

    ArrayData Data;
};

template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH :
    public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template <class T>
class RangeData
{
public:
    T       Data;
    SPInt   Index;
    UPInt   Length;
};

template <class T, class Array>
class RangeDataArray
{
public:
    Array Ranges;
};

namespace Render { namespace Text {

class TextFormat;
class Allocator;

class ParagraphFormat : public NewOverrideBase<2>
{
    Allocator* pAllocator;
    mutable unsigned RefCount;
public:
    ~ParagraphFormat();
    void Release() const { if (--RefCount == 0) delete this; }
};

class Paragraph : public NewOverrideBase<2>
{
    friend class StyledText;

    typedef RangeDataArray<Ptr<TextFormat>, ArrayLH<RangeData<Ptr<TextFormat> > > > TextFormatArrayType;

    class TextBuffer
    {
        wchar_t* pText;
        UPInt    Size;
        UPInt    Allocated;
    public:
        ~TextBuffer() {}

        UPInt GetSize() const { return Size; }
        const wchar_t* GetCharPtrAt(UPInt pos) const
        {
            if (!pText || pos >= Size)
                return 0;
            return &pText[pos];
        }
        void Free(Allocator* pallocator);
    };
public:
    ~Paragraph() {}

    void SetStartIndex(UPInt i) { StartIndex = i; }
    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetSize() const       { return Text.GetSize(); }

    bool HasTermNull() const
    {
        UPInt l = Text.GetSize();
        return (l > 0 && *Text.GetCharPtrAt(l - 1) == '\0');
    }
    UPInt GetLength() const
    {
        UPInt len = GetSize();
        if (len > 0 && HasTermNull())
            --len;
        return len;
    }
    void SetFormat(Allocator* pallocator, const ParagraphFormat& fmt);
    void Remove(UPInt startPos, UPInt endPos);
    void FreeText(Allocator* pallocator) { Text.Free(pallocator); }
    void Copy(Allocator* pallocator, const Paragraph& psrcPara, UPInt startSrcIndex, UPInt startDestIndex, UPInt length);

    void CheckIntegrity() const {}

private:
    TextBuffer              Text;
    Ptr<ParagraphFormat>    pFormat;
    TextFormatArrayType     FormatInfo;
    UPInt                   StartIndex;
    UInt32                  UniqueId;
    UInt16                  ModCounter;
};

// Allocator::FreeText(pstr) is SF_HEAP_FREE(pHeap, pstr), i.e. Memory::Free(pstr).
inline void Paragraph::TextBuffer::Free(Allocator* pallocator)
{
    Memory::Free(pText);
    pText = 0;
    Size = Allocated = 0;
}

class StyledText : public RefCountBaseNTS<StyledText, 74>
{
public:
    class ParagraphPtrWrapper
    {
        mutable Paragraph* pPara;
    public:
        ~ParagraphPtrWrapper() { delete pPara; }

        Paragraph& operator*() { return *pPara; }
        const Paragraph& operator*() const { return *pPara; }

        Paragraph* operator-> () { return pPara; }
        const Paragraph* operator-> () const { return pPara; }

        Paragraph* GetPtr() { return pPara; }
        const Paragraph* GetPtr() const { return pPara; }

        operator Paragraph*()                { return pPara; }
        operator const Paragraph*() const    { return pPara; }
    };

    typedef ArrayLH<ParagraphPtrWrapper>        ParagraphArrayType;
    typedef ParagraphArrayType::Iterator        ParagraphsIterator;

private:
    struct ParagraphComparator
    {
        static int Compare(const Paragraph* pp1, UPInt index)
        {
            UPInt si1 = pp1->GetStartIndex();
            if (index >= si1 && index < (si1 + pp1->GetSize()))
                return 0;
            return (int)(si1 - index);
        }
        static int Less(const Paragraph* pp1, UPInt index)
        {
            return Compare(pp1, index) < 0;
        }
    };
    void EnsureTermNull();
public:
    UPInt GetLength() const;

    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos);

    ParagraphsIterator GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph = 0);
    void CheckIntegrity() const {}

    virtual void OnTextInserting(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnTextInserting(UPInt startPos, UPInt length, const char* ptxt);
    virtual void OnTextRemoving(UPInt startPos, UPInt length);
    virtual void OnTextInserted(UPInt startPos, UPInt length, const wchar_t* ptxt);
    virtual void OnParagraphRemoving(const Paragraph& para);
    virtual void OnDocumentChanged();
protected:
    mutable Ptr<Allocator>  pTextAllocator;
    ParagraphArrayType      Paragraphs;
    Ptr<ParagraphFormat>    pDefaultParagraphFormat;
    Ptr<TextFormat>         pDefaultTextFormat;
    UByte                   RTFlags;
};

StyledText::ParagraphsIterator StyledText::GetParagraphByIndex(UPInt index, UPInt* pindexInParagraph)
{
    UPInt i = Alg::LowerBound(Paragraphs, index, ParagraphComparator::Less);
    if (i < Paragraphs.GetSize() && ParagraphComparator::Compare(Paragraphs[i], index) == 0)
    {
        ParagraphsIterator it(Paragraphs.Begin() + (int)i);
        if (pindexInParagraph)
            *pindexInParagraph = index - it->GetPtr()->GetStartIndex();
        return it;
    }
    return ParagraphsIterator();
}

void StyledText::SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos, UPInt endPos)
{
    UPInt indexInPara, endIndexInPara;
    ParagraphsIterator paraIter = GetParagraphByIndex(startPos, &indexInPara);
    UPInt runLen = endPos - startPos;
    while(!paraIter.IsFinished())
    {
        Paragraph* ppara = *paraIter;
        if (indexInPara == 0)
        {
            ppara->SetFormat(pTextAllocator, fmt);
        }
        if (runLen == 0)
            break;
        UPInt paraLength = ppara->GetLength();
        if (runLen > paraLength)
            endIndexInPara = indexInPara + paraLength - indexInPara;
        else
            endIndexInPara = indexInPara + runLen;
        runLen -= (endIndexInPara - indexInPara);
        indexInPara = 0;
        ++paraIter;
    }
    CheckIntegrity();
}

}}} // Scaleform::Render::Text
}   // namespace f4m_142280350

// @f4 0x142280960
namespace f4m_142280960 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char DAT_146577eb0[];
void FUN_14226ea00(__int64);
void FUN_1422804d0(__int64, __int64);

void FUN_142280960(__int64 index, __int64 length, __int64 data, __int64 dataPtr)
{
    __int64 sourcePtr;
    __int64 rangePtr;
    __int64 oldPtr;
    __int64 releasedPtr;
    __int64 manager;
    __int64 releaseArg;
    sourcePtr = (__int64)(*(__int64*)((char*)((__int64)(dataPtr))));
    {
        struct { __int64 q[3]; } callFrame;
        __int64 frameAddr;
        *(__int64*)((char*)((__int64)&callFrame)) = (__int64)((__int64)(length));
        *(__int64*)((char*)((__int64)&callFrame) + 8) = (__int64)((__int64)(data));
        if (sourcePtr != (__int64)0) {
            *(int*)((char*)(sourcePtr) + 8) += (int)1;
        }
        rangePtr = (__int64)(*(__int64*)((char*)((__int64)(dataPtr))));
        frameAddr = (__int64)((__int64)&callFrame);
        *(__int64*)((char*)((__int64)&callFrame) + 16) = (__int64)(rangePtr);
        FUN_1422804d0((__int64)((__int64)(index)), (__int64)(frameAddr));
        oldPtr = (__int64)(*(__int64*)((char*)((__int64)&callFrame) + 16));
    }
    if (oldPtr != (__int64)0) {
        if (--*(int*)((char*)(oldPtr) + 8) == (int)0) {
            releasedPtr = (__int64)(oldPtr);
            FUN_14226ea00((__int64)(releasedPtr));
            manager = (__int64)((__int64)(*(__int64*)DAT_146577eb0));
            releaseArg = (__int64)(oldPtr);
            return ((vc0*)(manager))->s12((__int64)(releaseArg));
        }
    }
    return;
}
}   // namespace f4m_142280960

// @f4 0x1422809f0
namespace f4m_1422809f0 {
struct Object_1422809f0 {
    char* data;                                      
    size_t length;                                   
    size_t capacity;                                 
};

struct Allocator_1422809f0 {
    virtual void unk00() = 0;                        
    virtual void unk08() = 0;                        
    virtual void unk10() = 0;                        
    virtual void unk18() = 0;                        
    virtual void unk20() = 0;                        
    virtual void unk28() = 0;                        
    virtual void unk30() = 0;                        
    virtual void unk38() = 0;                        
    virtual void unk40() = 0;                        
    virtual void unk48() = 0;                        
    virtual char* unk50(size_t size, uint32_t flags) = 0; 
    virtual char* unk58(char* oldData, size_t size) = 0;  
};

struct Context_1422809f0 {
    uint64_t unk00;                                  
    uint64_t unk08;                                  
    uint64_t unk10;                                  
    uint64_t unk18;                                  
    uint64_t unk20;                                  
    uint64_t unk28;                                  
    Allocator_1422809f0* allocator;                  
};

extern "C" Allocator_1422809f0* DAT_146577eb0;
size_t FUN_14211e120(const char* str, size_t length);
void FUN_14211d2f0(char* dest, const char* src, size_t length);

void FUN_1422809f0(Object_1422809f0* buffer, Context_1422809f0* context, const char* str, size_t length)
{
    size_t count;
    if (length == (size_t)-1) {
        count = FUN_14211e120(str, strlen(str));
    } else {
        count = length;
    }
    if (buffer->capacity < count) {
        char* newData;
        if (buffer->data == 0)
            newData = context->allocator->unk50(count * 2, 0);
        else
            newData = DAT_146577eb0->unk58(buffer->data, count * 2);
        buffer->data = newData;
        buffer->capacity = count;
    }
    if (count != 0)
        FUN_14211d2f0(buffer->data, str, length);
    buffer->length = count;
}
}   // namespace f4m_1422809f0

// @f4 0x142280ab0
namespace f4m_142280ab0 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern int64_t * DAT_146577eb0;

void FUN_142280ab0(int64_t *argument1,int64_t argument2,short *argument3,uint64_t argument4)
{
  short value1;
  int64_t value2;

  if (argument4 == 0xffffffffffffffff) {
    argument4 = 0;
    value1 = *argument3;
    while (value1 != 0) {
      argument4 = argument4 + 1;
      value1 = argument3[argument4];
    }
  }
  if ((uint64_t)argument1[2] < argument4) {
    if (*argument1 == 0) {
      value2 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument2 + 0x30) + 0x50)))((uint64_t)(*(int64_t **)(argument2 + 0x30)), (uint64_t)(argument4 * 2), (uint64_t)(0));
    }
    else {
      value2 = ((Callback3R)(*(uint64_t *)(*DAT_146577eb0 + 0x58)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1), (uint64_t)(argument4 * 2));
    }
    *argument1 = value2;
    argument1[2] = argument4;
  }
  if (argument4 != 0) {
    memcpy((void *)(*argument1), (const void *)(argument3), (size_t)(argument4 * 2));
  }
  argument1[1] = argument4;
  return;
}
}   // namespace f4m_142280ab0

// @f4 0x142280b50
namespace f4m_142280b50 {
namespace Scaleform {
template<class T> class Ptr { T* pObject; };
template<class T> class RangeData;
struct ArrayDefaultPolicy;
template<class T, int Stat, class Policy> class ArrayLH {
    T* Data;
    size_t Size, Capacity;
};
template<class T, class Array = ArrayLH<RangeData<T>, 2, ArrayDefaultPolicy> > class RangeDataArray {
    Array Ranges;
public:
    void ExpandRange(__int64 pos, size_t length);
    void RemoveRange(__int64 pos, size_t length);
};
namespace Render { namespace Text {
class ParagraphFormat;
class TextFormat;
class Paragraph {
    struct TextBuffer {
        wchar_t* pText;
        size_t Size, Capacity;
        const wchar_t* GetCharPtr(size_t index) const {
            return pText && index < Size ? pText + index : 0;
        }
        // Q14: Both queries take a local copy of the buffer size.
        bool HasTermNull() const {
            const size_t size = Size;
            return size && *GetCharPtr(size - 1) == 0;
        }
        size_t GetLength() const {
            const size_t size = Size;
            return HasTermNull() ? size - 1 : size;
        }
    } Text;
    Ptr<ParagraphFormat> pFormat;
    RangeDataArray<Ptr<TextFormat> > FormatInfo;
    size_t StartIndex;
    unsigned long UniqueId;
    unsigned short ModCounter;
public:
    void SetTermNullFormat();
};

// src: PC_PDB_2019 0x142280b50
void Paragraph::SetTermNullFormat()
{
    if (Text.HasTermNull()) {
        const size_t pos = Text.GetLength();
        FormatInfo.ExpandRange(pos, 1);
        FormatInfo.RemoveRange(pos + 1, 1);
    }
}
} } }
}   // namespace f4m_142280b50

// @f4 0x142280be0
namespace f4m_142280be0 {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef ptrdiff_t SPInt;

	const UPInt SF_MAX_UPINT = ~(UPInt)0;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
	};

	extern MemoryHeap* DAT_146577eb0;

	inline UPInt SFwcslen(const wchar_t* str)
	{
		UPInt i = 0;
		while (str[i] != 0)
			++i;
		return i;
	}

	namespace Render
	{
		namespace Text
		{
			class Allocator
			{
			public:
				wchar_t* AllocText(UPInt numChar) { return (wchar_t*)pHeap->Alloc(numChar * sizeof(wchar_t)); }
				wchar_t* ReallocText(wchar_t* pstr, UPInt oldLength, UPInt newLength)
				{
					(void)oldLength;
					return (wchar_t*)DAT_146577eb0->Realloc(pstr, newLength * sizeof(wchar_t));
				}

				virtual ~Allocator();
				int RefCount;
				void* TextFormatStorage;
				void* ParagraphFormatStorage;
				unsigned int TextFormatStorageCap;
				unsigned int ParagraphFormatStorageCap;
				unsigned long NewParagraphId;
				MemoryHeap* pHeap;
			};

			class ParagraphFormat;

			class Paragraph
			{
			public:
				class TextBuffer
				{
				public:
					void SetString(Allocator* pallocator, const wchar_t* pstr, UPInt length)
					{
						if (length == SF_MAX_UPINT)
							length = SFwcslen(pstr);
						if (Allocated < length)
						{
							pText = (!pText) ? pallocator->AllocText(length) : pallocator->ReallocText(pText, Allocated, length);
							Allocated = length;
						}
						if (length > 0)
							memcpy(pText, pstr, length * sizeof(wchar_t));
						Size = length;
					}

					wchar_t* pText;
					UPInt Size;
					UPInt Allocated;
				};

				void SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length);

				TextBuffer Text;
				ParagraphFormat* pFormat;
				void* FormatInfo[3];
				UPInt StartIndex;
				unsigned long UniqueId;
				unsigned short ModCounter;
			};

			// src: PC_PDB_2019 0x142280be0
			void Paragraph::SetText(Allocator* pallocator, const wchar_t* pstring, UPInt length)
			{
				if (length != SF_MAX_UPINT)
				{
					// stop at a terminating zero inside the given length
					for (SPInt i = (SPInt)length - 1; i >= 0; --i)
					{
						if (pstring[i] == 0)
						{
							length = (UPInt)i;
							break;
						}
					}
				}
				Text.SetString(pallocator, pstring, length);
				++ModCounter;
			}
		}
	}
}
}   // namespace f4m_142280be0

// @f4 0x142280ca0
namespace f4m_142280ca0 {
extern void FUN_142278750(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1422790a0(void);

void FUN_142280ca0(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_1422790a0();
  FUN_142278750((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(1), (uint64_t)(*(uint64_t *)(argument1 + 0x38)), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_142280ca0

// @f4 0x142280d00
namespace f4m_142280d00 {
extern void FUN_142278aa0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_1422790a0(void);

void FUN_142280d00(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  FUN_1422790a0();
  FUN_142278aa0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(1), (uint64_t)(*(uint64_t *)(argument1 + 0x38)), (uint64_t)(*(uint64_t *)(argument1 + 0x30)));
  return;
}
}   // namespace f4m_142280d00
