// src/f4staging/f4blk_1421b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421ba080
namespace f4m_1421ba080 {
struct Object;

struct Object
{
    void* m0; // +0x0
};


int FUN_1421ba080(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return 0;
}
}   // namespace f4m_1421ba080

// @f4 0x1421ba090
namespace f4m_1421ba090 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp, MsgFormat::ReplaceFormatter
// src: PC_PDB_2019 0x1421ba090
namespace Scaleform {

typedef size_t UPInt;

class Formatter;

template<class T, UPInt SS> class StackArray
{
public:
    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt index)
    {
        if (index < SS)
            return * reinterpret_cast<T*>(StaticArray + index * sizeof(T));
        return DynamicArray.Data[index - SS];
    }
    const T& operator [] (UPInt index) const
    {
        if (index < SS)
            return * reinterpret_cast<const T*>(StaticArray + index * sizeof(T));
        return DynamicArray.Data[index - SS];
    }
private:
    UPInt   Size;
    struct DynArray
    {
        T*      Data;
        UPInt   Size;
        UPInt   Capacity;
    } DynamicArray;
    char    StaticArray[SS * sizeof(T)];
};

class MsgFormat
{
public:
    enum ERecType {eStrType, eParamStrType, eFmtType};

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

        ERecType GetType() const
        {
            return RecType;
        }
        const fmt_value& GetValue() const
        {
            return RecValue;
        }

    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };

    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);

private:
    char                    pre[0x40];
    typedef StackArray<fmt_record, 16> DataType;
    DataType                Data;
};

bool MsgFormat::ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated)
{
    const UPInt data_size = Data.GetSize();

    for (UPInt i = 0; i < data_size; ++i)
    {
        fmt_record& rec = Data[i];

        if (rec.GetType() == eFmtType && rec.GetValue().Formatter.Formatter == oldf)
        {
            // New value ...
            fmt_value value;

            value.Formatter.Formatter = newf;
            value.Formatter.Allocated = allocated;

            // New fmt_record ...
            rec = fmt_record(eFmtType, value);

            return true;
        }
    }

    return false;
}

}
}   // namespace f4m_1421ba090

// @f4 0x1421ba120
namespace f4m_1421ba120 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421ba120
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Realloc(Data, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        } else {
            Data = (Scaleform::MsgFormat::fmt_record*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::MsgFormat::fmt_record) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421ba120

// @f4 0x1421ba1c0
namespace f4m_1421ba1c0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH_POD
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
class Formatter;

class MsgFormat
{
public:
    enum ERecType : int;

    struct str_ptr
    {
        const char* Str;
        unsigned char Len;
        unsigned char ArgNum;
    };

    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool Allocated;
    };

    union fmt_value
    {
        Scaleform::MsgFormat::str_ptr String;
        Scaleform::MsgFormat::fmt_ptr Formatter;
    };

    class fmt_record
    {
    public:
        Scaleform::MsgFormat::ERecType RecType;
        Scaleform::MsgFormat::fmt_value RecValue;
    };
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421ba1c0
template <>
void ArrayDataBase<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421ba1c0

// @f4 0x1421ba3e0
namespace f4m_1421ba3e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ba3e0() {
}
}   // namespace f4m_1421ba3e0

// @f4 0x1421ba3f0
namespace f4m_1421ba3f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ba3f0() {
}
}   // namespace f4m_1421ba3f0

// @f4 0x1421ba400
namespace f4m_1421ba400 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ba400() {
}
}   // namespace f4m_1421ba400

// @f4 0x1421ba410
namespace f4m_1421ba410 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ba410() {
}
}   // namespace f4m_1421ba410

// @f4 0x1421ba420
namespace f4m_1421ba420 {
struct FlagsObject_1421ba420
{
    uint32_t unk00;   
    uint8_t flags;    
};

void FUN_1421ba420(FlagsObject_1421ba420* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
}
}   // namespace f4m_1421ba420

// @f4 0x1421ba430
namespace f4m_1421ba430 {
// Empty stub: returns immediately without touching any state.
void FUN_1421ba430() {
}
}   // namespace f4m_1421ba430

// @f4 0x1421ba440
namespace f4m_1421ba440 {
struct FlagsObject_1421ba440
{
    uint8_t unk00[0x25];   
    uint8_t flags;         
};

FlagsObject_1421ba440* FUN_1421ba440(FlagsObject_1421ba440* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
    return object;
}
}   // namespace f4m_1421ba440

// @f4 0x1421ba450
namespace f4m_1421ba450 {
struct FlagsObject_1421ba450
{
    uint8_t unk00[0x25];   
    uint8_t flags;         
};

FlagsObject_1421ba450* FUN_1421ba450(FlagsObject_1421ba450* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
    return object;
}
}   // namespace f4m_1421ba450

// @f4 0x1421ba460
namespace f4m_1421ba460 {
struct Flags_1421ba460
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t flags;   
};

void FUN_1421ba460(Flags_1421ba460* object, uint8_t value)
{
    object->flags &= 0x80;
    object->flags |= value & 0x7f;
}
}   // namespace f4m_1421ba460

// @f4 0x1421ba470
namespace f4m_1421ba470 {
struct Flags_1421ba470
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t flags06;   
};

void FUN_1421ba470(Flags_1421ba470* object, uint8_t value)
{
    object->flags06 &= 0xf7;
    object->flags06 |= (uint8_t)((value & 1) << 3);
}
}   // namespace f4m_1421ba470

// @f4 0x1421ba480
namespace f4m_1421ba480 {
struct Flags_1421ba480
{
    uint8_t unk00;   
    uint8_t unk01;   
    uint8_t unk02;   
    uint8_t unk03;   
    uint8_t unk04;   
    uint8_t flags;   
};

void FUN_1421ba480(Flags_1421ba480* object, uint8_t value)
{
    object->flags &= 0x7f;
    object->flags |= (uint8_t)(value << 7);
}
}   // namespace f4m_1421ba480

// @f4 0x1421ba490
namespace f4m_1421ba490 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
    struct NumericBase
    {
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };
}

void FUN_1421ba490(Scaleform::NumericBase* object, unsigned int width)
{
    object->Width = width;
}
}   // namespace f4m_1421ba490

// @f4 0x1421ba4a0
namespace f4m_1421ba4a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421ba4a0

namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
class FmtResource
{
};
class NumericBase
{
protected:
    void    ULong2String(char* buff, UInt32 value, bool separator, unsigned base = 10);
protected:
    unsigned Precision:5;
    char     PrefixChar:7;
    char     SeparatorChar:7;
    bool     ShowSign:1;
    bool     BigLetters:1;
    char*    ValueStr;
};
}
namespace Scaleform {
void NumericBase::ULong2String(char* buff, UInt32 value, bool separator, unsigned base)
{
    typedef UInt32 ValueType;
    const char*   chars;
    ValueType     quotient = value;
    unsigned char rem;
    unsigned      sep_char_left = (separator && base == 10 && SeparatorChar ? 3 : 1000);
    if (BigLetters)
        chars = "0123456789ABCDEF";
    else
        chars = "0123456789abcdef";
    if (base < 2 || base > 16)
        return;
    do
    {
        if (buff == ValueStr)
            return;
        rem = static_cast<unsigned char>(quotient % base);
        quotient /= base;
        if (!sep_char_left)
        {
            sep_char_left = 3;
            *--ValueStr = SeparatorChar;
        }
        --sep_char_left;
        *--ValueStr = chars[rem];
    } while(quotient != 0);
}
}
}   // namespace f4m_1421ba4a0

// @f4 0x1421ba550
namespace f4m_1421ba550 {
extern char DAT_142ec4340[];
extern char DAT_142ec4358[];

struct Flags0 {
    unsigned int Precision : 5;
    unsigned int Width : 5;
    unsigned int pad : 22;
};

struct Byte4 {
    char PrefixChar : 7;
};

struct Byte5 {
    char SeparatorChar : 7;
    bool ShowSign : 1;
};

struct Byte6 {
    bool BigLetters : 1;
    bool BlankPrefix : 1;
    bool AlignLeft : 1;
    bool SharpSign : 1;
    unsigned char pad : 4;
};

struct NumericBase {
    Flags0 f0;
    Byte4 b4;
    Byte5 b5;
    Byte6 b6;
    char* ValueStr;

    void FUN_1421ba550(char* buff, uint64_t value, bool separator, uint32_t base);
};

void NumericBase::FUN_1421ba550(char* buff, uint64_t value, bool separator, uint32_t base)
{
    uint32_t baselocal = base;
    char* buf = buff;
    uint64_t val = value;
    uint32_t group;
    if (separator && baselocal == 10 && this->b5.SeparatorChar != 0)
        group = baselocal - 7;
    else
        group = 1000;
    char* digits;
    if (this->b6.BigLetters)
        digits = DAT_142ec4340;
    else
        digits = DAT_142ec4358;
    if (baselocal - 2 > 14)
        return;
    do {
        if (buf == this->ValueStr)
            return;
        uint64_t q = val / baselocal;
        uint32_t rem = (uint32_t)(val % baselocal);
        if (group == 0) {
            group = 3;
            char* p = this->ValueStr - 1;
            this->ValueStr = p;
            *p = this->b5.SeparatorChar;
        }
        this->ValueStr = this->ValueStr - 1;
        group = group - 1;
        *(this->ValueStr) = digits[(uint8_t)rem];
        val = q;
    } while (val != 0);
}
}   // namespace f4m_1421ba550

// @f4 0x1421ba600
namespace f4m_1421ba600 {
// src: PC_PDB_2019 0x1421ba600
// Scaleform/Kernel/SF_MsgFormat.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<int, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace f4m_1421ba600

// @f4 0x1421ba950
namespace f4m_1421ba950 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657e850;
extern void (*DAT_14657e848)(uint64_t target, void* context, uint32_t flag);

void FUN_1421ba950(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657e848(target + DAT_14657e850, context, flag);
}
}   // namespace f4m_1421ba950

// @f4 0x1421bab60
namespace f4m_1421bab60 {
// src: PC_PDB_2019 0x1421bab60
// Scaleform AS3 thunk for Socket method 31 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance Socket;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bab60)(Value& result, long a0);
extern SocketMethod1421bab60 DAT_14657e858;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 31, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e858)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bab60

// @f4 0x1421bacb0
namespace f4m_1421bacb0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ec48c0;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ec7df0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class Responder : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_net
{
class Responder;
}
}

namespace ClassTraits
{
namespace fl_net
{
class Responder : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Responder(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec7df0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bacb0
Pickable<Traits> Responder::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Responder), 0)) Responder(vm, DAT_142ec48c0));
    InstanceTraits::fl_net::Responder* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::Responder), 0)) InstanceTraits::fl_net::Responder;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ec48c0) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bacb0

// @f4 0x1421baf40
namespace f4m_1421baf40 {
struct CheckResult
{
    uint8_t ok;
    CheckResult(bool v) : ok(v ? 1 : 0) {}
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult FUN_142088350(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char DAT_142ee1c10[];
extern int DAT_14657e870;
extern void (*DAT_14657e868)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);
void FUN_1420852c0(VM*, void*, Value*, const Value*);

void FUN_1421baf40(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        FUN_1420852c0(vm, DAT_142ee1c10, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                FUN_1420c6b30(&v);
            }
            else
            {
                FUN_1420c6890(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].FUN_142088350(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].FUN_142088350(args.arg2);
    }
    if (vm->exception == 0)
    {
        DAT_14657e868((uint8_t*)target + (int64_t)DAT_14657e870, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace f4m_1421baf40
