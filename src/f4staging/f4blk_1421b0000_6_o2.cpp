// src/f4staging/f4blk_1421b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1421b6020
namespace f4m_1421b6020 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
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
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421b6020(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b6020

// @f4 0x1421b6080
namespace f4m_1421b6080 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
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
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421b6080(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421b6080

// @f4 0x1421b6120
namespace f4m_1421b6120 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];

void* FUN_1421b6120(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3f78;
    return DAT_142ec3f78;
}
}   // namespace f4m_1421b6120

// @f4 0x1421b6240
namespace f4m_1421b6240 {
struct Element
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x10];
};

struct Object
{
    unsigned char* unknown000;
    uint8_t unknown008[0x18];
    Element* buffer;
};

struct Allocator
{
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
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Element* buffer) = 0;
};

extern Allocator* DAT_146577eb0;
extern unsigned char DAT_142ec3f78[];

void FUN_1421b6240(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        if (object->buffer != NULL)
            DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
        object->unknown000 = DAT_142ec3f78;
    }
    else
    {
        object->unknown000 = DAT_142ec3f78;
    }
}
}   // namespace f4m_1421b6240

// @f4 0x1421b63c0
namespace f4m_1421b63c0 {
void FUN_140003110(void *object);

extern void *DAT_142ec3f78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1421b63c0(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142ec3f78;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1421b63c0

// @f4 0x1421b63f0
namespace f4m_1421b63f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaf310[];
extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b63f0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eaf310;
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b63f0

// @f4 0x1421b6430
namespace f4m_1421b6430 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b6430(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6430

// @f4 0x1421b6460
namespace f4m_1421b6460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b6460(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6460

// @f4 0x1421b6490
namespace f4m_1421b6490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaf310[];
extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b6490(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = DAT_142eaf310;
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6490

// @f4 0x1421b64d0
namespace f4m_1421b64d0 {
void FUN_140003110(void*);
void FUN_1421b6130(void*, int);

void* FUN_1421b64d0(void* apArg1, int apArg2)
{
    FUN_1421b6130(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421b64d0

// @f4 0x1421b6500
namespace f4m_1421b6500 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b6500(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6500

// @f4 0x1421b6530
namespace f4m_1421b6530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1421b6530(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3f78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1421b6530

// @f4 0x1421b6560
namespace f4m_1421b6560 {
void FUN_140003110(void*);
void FUN_1421b6240(void*, int);

void* FUN_1421b6560(void* apArg1, int apArg2)
{
    FUN_1421b6240(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421b6560

// @f4 0x1421b6590
namespace f4m_1421b6590 {
namespace Scaleform
{
	class StringDataPtr { public: const char* pStr; size_t Size; };

	template <class C>
	class FixedSizeHash
	{
	public:
		static size_t SDBM_Hash(const void* data_in, size_t size, size_t seed = 5381)
		{
			const uint8_t* data = static_cast<const uint8_t*>(data_in);
			size_t h = seed;
			while (size > 0) {
				--size;
				h = (h * 65599) + data[size];
			}
			return h;
		}
		size_t operator()(const C& data) const { return SDBM_Hash(&data, sizeof(C)); }
	};

	template <class T, int SID> struct AllocatorGH {};

	template <class C, class U, class HashF>
	struct HashNode
	{
		struct NodeRef
		{
			NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
			const C* pFirst;
			const U* pSecond;
		};
		struct NodeHashF {};
		struct NodeAltHashF {};
	};

	template <class N, class HashF> class HashsetCachedNodeEntry {};

	template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container> class Hash;

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSetBase
	{
		template <class C1, class U1, class H1, class A1, class N1, class E1, class S1> friend class Hash;

	private:
		template <class CRef> void add(void* pheapAddr, const CRef& key, size_t hashValue);

	public:
		void* pTable;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry>
	class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry> {};

	template <class C, class U, class HashF, class Allocator, class HashNodeT, class Entry, class Container>
	class Hash
	{
	public:
		typedef HashNodeT NodeType;
		void Add(const C& key, const U& value);
		Container mHash;
	};

	typedef HashNode<int, StringDataPtr, FixedSizeHash<int> > IntStrNode;
	typedef HashsetCachedNodeEntry<IntStrNode, IntStrNode::NodeHashF> IntStrEntry;
	typedef HashSet<IntStrNode, IntStrNode::NodeHashF, IntStrNode::NodeAltHashF, AllocatorGH<int, 2>, IntStrEntry> IntStrSet;

	// src: PC_PDB_2019 0x1421b6590
	template <>
	void Hash<int, StringDataPtr, FixedSizeHash<int>, AllocatorGH<int, 2>, IntStrNode, IntStrEntry, IntStrSet>::Add(const int& key, const StringDataPtr& value)
	{
		IntStrNode::NodeRef e(key, value);
		mHash.add(this, e, FixedSizeHash<int>()(key));
	}
}
}   // namespace f4m_1421b6590

// @f4 0x1421b65e0
namespace f4m_1421b65e0 {
// src: PC_PDB_2019 0x1421b65e0 (Scaleform/Kernel/SF_MsgFormat.cpp)
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class Formatter;

template <class T, int SID> struct AllocatorGH_POD {};
struct ArrayDefaultPolicy {};

// src: Scaleform SDK (ArrayDataBase: Data, Size, Policy capacity)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Capacity >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Capacity)
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this, Size + 1);
        Data[Size - 1] = val;
    }

    T* Data;
    UPInt Size;
    UPInt Capacity;
};

class MsgFormat
{
public:
    enum ERecType { eStrType, eParamStrType, eFmtType };

    struct str_ptr
    {
        const char* Str;
        UByte Len;
    };

    struct fmt_ptr
    {
        Formatter* Formatter;
        bool Allocated;
    };

    union RecValue
    {
        str_ptr String;
        fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const RecValue& value) : RecType(type), Value(value) {}

        ERecType RecType;
        RecValue Value;
    };

    template <class T, UPInt N, class A>
    class StackArray
    {
    public:
        void PushBack(const T& val)
        {
            if (Size < N)
                Static[Size] = val;
            else
                Dynamic.PushBack(val);
            ++Size;
        }

        UPInt Size;
        A Dynamic;
        T Static[N];
    };

    void AddFormatterRecord(Formatter* f, bool allocated);

    void* InitStructVtable;
    UByte EscapeChar;
    UByte FirstArgNum;
    unsigned short NonPosParamNum;
    unsigned short UnboundFmtrInd;
    UPInt StrSize;
    __int64 DataInd;
    const void* pLocaleProvider;
    void* ResultSink[3];
    StackArray<fmt_record, 16, ArrayDataBase<fmt_record, AllocatorGH_POD<fmt_record, 2>, ArrayDefaultPolicy> > Data;
};

void MsgFormat::AddFormatterRecord(Formatter* f, bool allocated)
{
    RecValue rv;
    rv.Formatter.Formatter = f;
    rv.Formatter.Allocated = allocated;
    Data.PushBack(fmt_record(eFmtType, rv));
}

}
}   // namespace f4m_1421b65e0

// @f4 0x1421b66c0
namespace f4m_1421b66c0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b66c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
public:
    struct InitStruct
    {
        virtual ~InitStruct() ;
    };
};
class StringDataPtr
{
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform {
class FormatterFactory
{
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};
        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };
        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }
        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };
        DataType            Type;
        SinkDataType        SinkData;
    };
private:
    enum ERecType {eStrType, eParamStrType, eFmtType};
    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
    };
    struct fmt_ptr
    {
    };
    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };
    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };
private:
    void AddStringRecord(const StringDataPtr& str);
private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    public:
        typedef T       ValueType;
    public:
        void PushBack(const ValueType& val)
        {
            if (Size < SS)
                * reinterpret_cast<ValueType*>(StaticArray + Size * sizeof(T)) = val;
            else
                DynamicArray.PushBack(val);
            ++Size;
        }
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };
private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
};
}
namespace Scaleform {
void MsgFormat::AddStringRecord(const StringDataPtr& str)
{
    fmt_value value;
    value.String.Str = str.ToCStr();
    value.String.Len = static_cast<unsigned char>(str.GetSize());
    Data.PushBack(fmt_record(eStrType, value));
}
}
}   // namespace f4m_1421b66c0

// @f4 0x1421b67b0
namespace f4m_1421b67b0 {
int FUN_14211dfb0(uint32_t codepoint);
void FUN_14211d690(char* dest, uint64_t* outLength, uint32_t codepoint);

char* FUN_1421b67b0(char* buffer, char* end, uint32_t codepoint)
{
    if (codepoint != 0)
    {
        int length = FUN_14211dfb0(codepoint);
        char* start = end - length;
        if (buffer > start)
            return 0;

        uint64_t written = 0;
        FUN_14211d690(start, &written, codepoint);
        end = start;
    }

    return end;
}
}   // namespace f4m_1421b67b0

// @f4 0x1421b6820
namespace f4m_1421b6820 {
struct Formatter_1421b6820;

struct Source_1421b6820 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Inner_1421b6820 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Formatter_1421b6820 {
    uint64_t unk00;
    Source_1421b6820* source;   
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    char* cursor;               
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};
char* FUN_1421b67b0(char*,char*,uint32_t);

void FUN_1421b6820(Formatter_1421b6820* self, uint8_t plus, uint8_t minus)
{
    Source_1421b6820* source = self->source;
    if (source != 0)
    {
        Inner_1421b6820* inner = (Inner_1421b6820*)source->unk20;
        if (inner != 0)
        {
            uint8_t* info = (uint8_t*)inner->unk10();
            if (plus)
            {
                self->cursor = FUN_1421b67b0((char*)&self->unk48, self->cursor, *(uint32_t*)(info + 0x24));
                return;
            }
            if (minus)
            {
                self->cursor = FUN_1421b67b0((char*)&self->unk48, self->cursor, *(uint32_t*)(info + 0x20));
                return;
            }
            return;
        }
    }

    if (plus)
    {
        char* cursor = --self->cursor;
        *cursor = '-';
        return;
    }
    if (minus)
    {
        char* cursor = --self->cursor;
        *cursor = '+';
    }
}
}   // namespace f4m_1421b6820

// @f4 0x1421b68f0
namespace f4m_1421b68f0 {
struct Source_1421b68f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

struct Inner_1421b68f0 {
    uint8_t unk00[0x20];
    Source_1421b68f0* source;
};

struct Value_1421b68f0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Formatter_1421b68f0 {
    uint8_t unk00[0x08];
    Inner_1421b68f0* inner;
    uint8_t unk10[0x15];
    uint8_t flags;              
    uint8_t unk26[0x02];
    char* cursor;               
    uint8_t unk30[0x10];
    uint8_t buffer;             
};
char* FUN_1421b67b0(char*, char*, uint32_t);

void FUN_1421b68f0(Formatter_1421b68f0* formatter, uint8_t forceSign)
{
    Inner_1421b68f0* inner = formatter->inner;
    if (inner != 0)
    {
        Source_1421b68f0* source = inner->source;
        if (source != 0)
        {
            Value_1421b68f0* value = (Value_1421b68f0*)source->unk10();
            if (forceSign)
            {
                formatter->cursor = FUN_1421b67b0(reinterpret_cast<char*>(&formatter->buffer), formatter->cursor, value->unk24);
                return;
            }
            if (formatter->flags & 0x80)
            {
                formatter->cursor = FUN_1421b67b0(reinterpret_cast<char*>(&formatter->buffer), formatter->cursor, value->unk20);
                return;
            }
            return;
        }
    }

    if (forceSign)
    {
        --formatter->cursor;
        *formatter->cursor = '-';
        return;
    }
    if (formatter->flags & 0x80)
    {
        --formatter->cursor;
        *formatter->cursor = '+';
    }
}
}   // namespace f4m_1421b68f0

// @f4 0x1421b69a0
namespace f4m_1421b69a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::Bind
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.h (str_ptr, fmt_ptr, fmt_value, fmt_record, StackArray)
// src: PC_PDB_2019 0x1421b69a0

namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t  SPInt;

class StringDataPtr
{
public:
    const char* Ptr;
    UPInt       Length;
    StringDataPtr(const char* p, UPInt len) : Ptr(p), Length(len) {}
    StringDataPtr(const StringDataPtr& o) : Ptr(o.Ptr), Length(o.Length) {}
};

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Slot1();
    virtual void Parse(const StringDataPtr& s);
};

class MsgFormat
{
public:
    virtual ~MsgFormat();
    enum ERecType { eStrType, eParamStrType, eFmtType };

    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };

    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };

    class fmt_record
    {
    public:
        fmt_record(ERecType type, const fmt_value& value)
        : RecType(type)
        , RecValue(value)
        {
        }
        ERecType GetType() const { return RecType; }
        const fmt_value& GetValue() const { return RecValue; }
    private:
        ERecType RecType;
        fmt_value RecValue;
    };

    template<class T, int SS>
    class StackArrayStub
    {
        UPInt   Size;
        T*      DynamicArray;
        UPInt   DynamicCount;
        UPInt   DynamicCapacity;
        char    StaticArray[SS * sizeof(T)];
    public:
        T& operator[](UPInt index)
        {
            if (index < SS)
                return *reinterpret_cast<T*>(StaticArray + index * sizeof(T));
            return DynamicArray[index - SS];
        }
    };

    void Bind(Formatter* formatter, const bool allocated);

private:
    typedef StackArrayStub<fmt_record, 16> DataType;

    uint8_t     EscapeChar;
    uint8_t     FirstArgNum;
    uint16_t    NonPosParamNum;
    uint16_t    UnboundFmtrInd;
    UPInt       StrSize;
    SPInt       DataInd;
    const void* pLocaleProvider;
    char        ResultPad[0x18];
    DataType    Data;
};

void MsgFormat::Bind(Formatter* formatter, const bool allocated)
{
    const fmt_record& rec = Data[DataInd];
    str_ptr sp = rec.GetValue().String;

    fmt_value value;
    value.Formatter.Formatter = formatter;
    value.Formatter.Allocated = allocated;

    Data[DataInd] = fmt_record(eFmtType, value);

    if (sp.Len > 0)
    {
        formatter->Parse(StringDataPtr(sp.Str, sp.Len));
    }
}

} // Scaleform
}   // namespace f4m_1421b69a0

// @f4 0x1421b6b90
namespace f4m_1421b6b90 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_1421ba600(Container* object, void* context, uint64_t size);

void FUN_1421b6b90(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_1421ba600(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_1421ba600(object, context, capacity * 2 + 2);
}
}   // namespace f4m_1421b6b90

// @f4 0x1421b6be0
namespace f4m_1421b6be0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class StringDataPtr {
public:
    const char* pStr;
    size_t Size;
};

template <typename C>
class FixedSizeHash {
};

template <typename C, typename U, typename HashF>
struct HashNode {
    struct NodeHashF {};
    struct NodeAltHashF {};

    C First;
    U Second;
};

template <typename T, int SID>
struct AllocatorGH {
    static void Free(void* p) {
        if (p) {
            DAT_146577eb0->Free(p);
        }
    }
};

template <typename T, typename HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const {
        return NextInChain == -2;
    }

    void Clear() {
        NextInChain = -2;
    }
};

template <typename C, typename HashF, typename AltHashF, typename Allocator, typename Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();
};

// src: PC_PDB_2019 0x1421b6be0
template <typename C, typename HashF, typename AltHashF, typename Allocator, typename Entry>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear() {
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; i++) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                e->Clear();
            }
        }
        Allocator::Free(pTable);
        pTable = 0;
    }
}

template void HashSetBase<
    HashNode<int, StringDataPtr, FixedSizeHash<int> >,
    HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeHashF,
    HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeAltHashF,
    AllocatorGH<int, 2>,
    HashsetCachedNodeEntry<
        HashNode<int, StringDataPtr, FixedSizeHash<int> >,
        HashNode<int, StringDataPtr, FixedSizeHash<int> >::NodeHashF
    >
>::Clear();

} // namespace Scaleform
}   // namespace f4m_1421b6be0

// @f4 0x1421b6c70
namespace f4m_1421b6c70 {
struct StringValue_1421b6c70
{
    const char* data;   
    size_t length;      

    StringValue_1421b6c70(const char* text, size_t count) : data(text), length(count) {}
};

struct Holder_1421b6c70
{
    uint8_t unk00[0x10];           
    uint8_t initialized;           
    uint8_t unk11[7];              
    uint8_t flags;                 
    uint8_t unk19[7];              
    StringValue_1421b6c70 value;   
};

void FUN_1421b6c70(Holder_1421b6c70* holder)
{
    if (holder->initialized)
        return;

    uint8_t flags = holder->flags;
    if (!(flags & 2))
        holder->value = (flags & 1)
            ? StringValue_1421b6c70("true", 4)
            : StringValue_1421b6c70("false", 5);

    holder->initialized = 1;
}
}   // namespace f4m_1421b6c70

// @f4 0x1421b6e50
namespace f4m_1421b6e50 {
extern "C" void* __cdecl memmove(void*, const void*, size_t);

namespace Scaleform {
class Formatter {
public:
    virtual void Convert() = 0;
    void *pParentFmt;
    bool IsConverted;
};
class NumericBase {
protected:
    unsigned Precision : 5;
    unsigned Width : 5;
    char PrefixChar : 7;
    char SeparatorChar : 7;
    bool ShowSign : 1;
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    char *ValueStr;
    void ULongLong2String(char*, unsigned __int64, bool, unsigned);
    void ULong2String(char*, unsigned long, bool, unsigned);
};
class String {
public:
    struct InitStruct { virtual ~InitStruct(); };
};
class LongFormatter : public Formatter, public String::InitStruct, public NumericBase {
    unsigned Base : 5;
    bool SignedValue : 1;
    bool IsLongLong : 1;
    __int64 Value;
    char Buff[29];
    size_t GetLength() const { return sizeof(Buff) - 1 - (ValueStr - Buff); }
    void AppendSignCharLeft(bool);
public:
    virtual void Convert();
};

// src: PC_PDB_2019 0x1421b6e50
void LongFormatter::Convert() {
    if (IsConverted)
        return;
    if (Precision || Value != 0) {
        if (IsLongLong)
            ULongLong2String(Buff, _abs64(Value), true, Base);
        else if (SignedValue)
            ULong2String(Buff, labs(static_cast<long>(Value)), true, Base);
        else
            ULong2String(Buff, static_cast<unsigned long>(Value), true, Base);
    }
    size_t length = GetLength();
    while (length < Precision) {
        *--ValueStr = '0';
        ++length;
    }
    if (!Precision)
        PrefixChar = ' ';
    if (Value < 0) {
        if (PrefixChar == '0') {
            length = GetLength();
            while (length < Width - (ShowSign || BlankPrefix ? 1u : 0u)) {
                *--ValueStr = PrefixChar;
                ++length;
            }
        }
        AppendSignCharLeft(Value < 0);
    } else if ((Base == 8 || Base == 16) && Value && SharpSign) {
        if (Base == 16)
            *--ValueStr = BigLetters ? 'X' : 'x';
        *--ValueStr = '0';
    }
    if (BlankPrefix && !ShowSign) {
        PrefixChar = ' ';
        if (SignedValue && Value >= 0)
            *--ValueStr = ' ';
    }
    length = GetLength();
    if (AlignLeft) {
        if (length < Width) {
            char *dest = Buff + (sizeof(Buff) - 1 - Width);
            memmove(dest, ValueStr, length);
            ValueStr = dest;
            dest += length;
            while (length < Width) {
                *dest++ = PrefixChar;
                ++length;
            }
        }
    } else {
        while (length < Width) {
            *--ValueStr = PrefixChar;
            ++length;
        }
    }
    IsConverted = true;
}
}
}   // namespace f4m_1421b6e50
