// src/f4staging/f4blk_1421b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stddef.h>

// @f4 0x1421b91a0
namespace f4m_1421b91a0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421b91a0() {
}
}   // namespace f4m_1421b91a0

// @f4 0x1421b9580
namespace f4m_1421b9580 {
extern "C" int isspace(int);
extern "C" int isdigit(int);
extern "C" int atoi(const char *);
namespace Scaleform {
class StringDataPtr {
public:
  const char *pStr;
  size_t Size;
  StringDataPtr(const char *start, size_t size) : pStr(start), Size(size) {}
};
struct ArrayDefaultPolicy {
  size_t Capacity;
};
template <int Stat> struct AllocatorBaseGH {};
template <class T> struct ConstructorPOD {
  static void Construct(void *dst, const T &val) {
    *static_cast<T *>(dst) = val;
  }
};
template <class T, int Stat>
struct AllocatorGH_POD : AllocatorBaseGH<Stat>, ConstructorPOD<T> {};
template <class T, class Allocator, class SizePolicy> class ArrayDataBase {
public:
  T *Data;
  size_t Size;
  SizePolicy Policy;
  size_t GetSize() const { return Size; }
  void Reserve(const void *, size_t);
  __forceinline void ResizeNoConstruct(const void *heap, size_t newSize) {
    if (newSize < Size) {
      if (newSize < (Policy.Capacity >> 1))
        Reserve(heap, newSize);
    } else if (newSize > Policy.Capacity) {
      Reserve(heap, newSize + (newSize >> 2));
    }
    Size = newSize;
  }
};
template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
  typedef T ValueType;
  __forceinline void PushBack(const T &val) {
    this->ResizeNoConstruct(this, this->GetSize() + 1);
    T *const &data = this->Data;
    Allocator::Construct(&data[this->GetSize() - 1], val);
  }
};
class MsgFormat {
  class fmt_record {
  public:
    enum Type { String, Parameter } RecType;
    struct str_ptr {
      const char *Str;
      unsigned char Len, ArgNum;
    };
    struct fmt_ptr {
      void *Formatter;
      bool Allocated;
    };
    union fmt_value {
      str_ptr String;
      fmt_ptr Formatter;
    } RecValue;
    fmt_record(Type type, const str_ptr &value) : RecType(type) {
      RecValue.String = value;
    }
  };
  struct RecordArray {
    size_t Size;
    ArrayData<fmt_record, AllocatorGH_POD<fmt_record, 2>, ArrayDefaultPolicy>
        Extra;
    fmt_record Fixed[16];
    __forceinline void Push(const fmt_record &value) {
      if (Size < 16)
        Fixed[Size] = value;
      else
        Extra.PushBack(value);
      ++Size;
    }
  };
  virtual ~MsgFormat();
  unsigned char EscapeChar, FirstArgNum;
  unsigned short NonPosParamNum, UnboundFmtrInd;
  char resultState[50];
  RecordArray Data;
  void AddStringRecord(const StringDataPtr &);

public:
  void Parse(const char *);
};
// src: PC_PDB_2019 0x1421b9580
void MsgFormat::Parse(const char *fmt) {
  const char *pos = fmt;
  const char *start = pos;
  int state = 0;
  bool escaped = false;
  UnboundFmtrInd = 0xffff;
  if (!fmt)
    return;
  NonPosParamNum = 0;
  while (*pos) {
    switch (state) {
    case 0:
      if (escaped) {
        escaped = false;
        ++pos;
      } else if (*pos == '{') {
        if (start != pos)
          AddStringRecord(StringDataPtr(start, pos - start));
        start = ++pos;
        state = 1;
      } else if (*pos == EscapeChar && pos[1]) {
        if (start != pos)
          AddStringRecord(StringDataPtr(start, pos - start));
        start = ++pos;
        escaped = true;
      } else
        ++pos;
      break;
    case 1:
      if (*pos == '}') {
        if (start != pos) {
          unsigned arg = 255;
          while (isspace(*start))
            ++start;
          if (isdigit(*start)) {
            arg = atoi(start);
            char c = *start;
            while (c) {
              if (c == ':' || c == '}') {
                if (*start == ':')
                  ++start;
                break;
              }
              c = *++start;
            }
          } else
            ++NonPosParamNum;
          fmt_record::str_ptr value;
          value.Str = start;
          value.Len = static_cast<unsigned char>(pos - start);
          value.ArgNum = static_cast<unsigned char>(arg);
          Data.Push(fmt_record(fmt_record::Parameter, value));
          if (UnboundFmtrInd == 0xffff)
            UnboundFmtrInd = static_cast<unsigned short>(Data.Size - 1);
        }
        start = ++pos;
        state = 0;
      } else
        ++pos;
      break;
    }
  }
  if (!state && start != pos) {
    fmt_record::str_ptr value;
    value.Str = start;
    value.Len = static_cast<unsigned char>(pos - start);
    Data.Push(fmt_record(fmt_record::String, value));
  }
}
} // namespace Scaleform
}   // namespace f4m_1421b9580

// @f4 0x1421b9890
namespace f4m_1421b9890 {
namespace Scaleform {

class MsgFormat;
class Formatter;

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, uint64_t s) : pStr(p), Size(s) {}
    StringDataPtr GetNextToken(char separator) const throw();
    StringDataPtr GetTrimLeft(uint64_t size) const
    {
        if (Size < size)
            size = Size;
        return StringDataPtr(pStr + size, Size - size);
    }
    const char* pStr;
    uint64_t Size;
};

class Formatter
{
public:
    virtual ~Formatter();
    virtual void v1();
    virtual void Parse(const StringDataPtr& str);
    MsgFormat* pMsgFormat;      // 0x08
    char pad10[8];
};

struct FormatterArgs
{
    MsgFormat* pMsg;
    const StringDataPtr* pToken;
    const void* pValue;
};

class ResourceProvider
{
public:
    virtual void v0();
    virtual Formatter* CreateFormatter(const FormatterArgs& args);
};

class MsgFormat
{
public:
    bool ReplaceFormatter(Formatter* pf, Formatter* pnew, bool flag) throw();
    char pad[0x20];
    ResourceProvider* pProvider;
};

class ResourceFormatter : public Formatter
{
public:
    virtual void Parse(const StringDataPtr& str);
    char Value[0x18];       // 0x18
    char pad30[0x10];
};

// src: PC_PDB_2019 0x1421b9890
void ResourceFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr impl_param_str;
    StringDataPtr token = str.GetNextToken(':');
    Formatter* pf = 0;
    if (pMsgFormat->pProvider)
    {
        FormatterArgs args = { pMsgFormat, &token, &Value };
        pf = pMsgFormat->pProvider->CreateFormatter(args);
    }
    impl_param_str = str.GetTrimLeft(token.Size + 1);
    if (pf)
    {
        if (impl_param_str.Size)
            pf->Parse(impl_param_str);
        pMsgFormat->ReplaceFormatter(this, pf, true);
    }
}

}
}   // namespace f4m_1421b9890

// @f4 0x1421b9970
namespace f4m_1421b9970 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b9970
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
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
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    StringDataPtr  GetTrimLeft(UPInt size) const
    {
        size = Alg::PMin(GetSize(), size);
        return StringDataPtr(ToCStr() + size, GetSize() - size);
    }
    StringDataPtr GetNextToken(char separator = ':') const;
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
class MsgFormat;
class FmtResource
{
public:
    struct TAttrs
    {
    };
public:
    virtual unsigned Reflect(const TAttrs*& attrs) const;
};
class Formatter : public FmtResource
{
public:
    virtual ~Formatter();
public:
    virtual void Parse(const StringDataPtr& str);
protected:
    bool HasParent() const
    {
        return pParentFmt != 0;
    }
    MsgFormat& GetParent()
    {
        return *pParentFmt;
    }
private:
    MsgFormat*  pParentFmt;
};
class StrFormatter : public Formatter
{
public:
    virtual void        Parse(const StringDataPtr& str);
private:
    const StringDataPtr    Value;
};
class ResouceProvider;
class ResourceFormatter : public Formatter
{
public:
    class ValueType
    {
    public:
        ValueType(const char* rc);
    private:
        union ResourceType
        {
            const char*         RStr;
            UPInt               RLong;
        };
        ResourceType            Resource;
        const bool              IsString;
        const ResouceProvider*  RC_Provider;
    };
};
class FormatterFactory
{
public:
    virtual ~FormatterFactory() ;
public:
    struct Args
    {
        Args(MsgFormat&f, const StringDataPtr& n, const ResourceFormatter::ValueType& v)
            : Fmt(f), Name(n), Value(v)
        {
        }
        MsgFormat&                             Fmt;
        const StringDataPtr&                   Name;
        const ResourceFormatter::ValueType&    Value;
    };
public:
    virtual Formatter* MakeFormatter(const Args& args) const = 0;
};
class LocaleProvider : public FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    bool ReplaceFormatter(Formatter* oldf, Formatter* newf, bool allocated);
    const LocaleProvider* GetLocaleProvider() const
    {
        return pLocaleProvider;
    }
private:
    UInt8                   EscapeChar;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
};
}
namespace Scaleform {
void StrFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr token = str.GetNextToken();
    Formatter* impl_ptr = 0;
    if (HasParent() && GetParent().GetLocaleProvider())
    {
        FormatterFactory::Args args(GetParent(), token, ResourceFormatter::ValueType(Value.ToCStr()));
        impl_ptr = GetParent().GetLocaleProvider()->MakeFormatter(args);
    }
    if (impl_ptr)
    {
        StringDataPtr impl_param_str = str.GetTrimLeft(token.GetSize() + 1);
        if (impl_param_str.GetSize() > 0)
        {
            impl_ptr->Parse(impl_param_str);
        }
        if (!GetParent().ReplaceFormatter(this, impl_ptr, true))
        {
        }
    }
}
ResourceFormatter::ValueType::ValueType(const char* rc)
: IsString(true)
, RC_Provider(0)
{
    Resource.RStr = rc;
}
}
}   // namespace f4m_1421b9970

// @f4 0x1421b9b70
namespace f4m_1421b9b70 {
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
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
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

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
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
// src: PC_PDB_2019 0x1421b9b70
template <>
void ArrayData<Scaleform::MsgFormat::fmt_record, AllocatorGH_POD<Scaleform::MsgFormat::fmt_record, 2>, ArrayDefaultPolicy>::PushBack(Scaleform::MsgFormat::fmt_record const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b9b70

// @f4 0x1421b9c00
namespace f4m_1421b9c00 {
struct Item_1421b9c00 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container_1421b9c00 {
    uint64_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Item_1421b9c00 items[16];
};

void FUN_1421b9b70(void* overflow, const Item_1421b9c00* item);

void FUN_1421b9c00(Container_1421b9c00* container, const Item_1421b9c00* item)
{
    uint64_t index = container->count;
    if (index < 16) {
        Item_1421b9c00* slot = &container->items[index];
        slot->unk00 = item->unk00;
        slot->unk08 = item->unk08;
        slot->unk10 = item->unk10;
        container->count++;
    } else {
        FUN_1421b9b70(&container->unk08, item);
        container->count++;
    }
}
}   // namespace f4m_1421b9c00

// @f4 0x1421b9c50
namespace f4m_1421b9c50 {
int FUN_142936e46(int c);
int FUN_142936c86(const char* s);

namespace Scaleform {

class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
    StringDataPtr(const char* p, uint64_t s) : pStr(p), Size(s) {}
    StringDataPtr GetNextToken(char separator) const throw();
    bool IsEmpty() const { return Size == 0; }
    const char* ToCStr() const { return pStr; }
    char operator[](uint64_t i) const { return pStr[i]; }
    void TrimLeft(uint64_t size)
    {
        if (Size < size)
            size = Size;
        pStr += size;
        Size -= size;
    }
    const char* pStr;
    uint64_t Size;
};

// src: PC_PDB_2019 0x1421b9c50
int ReadInteger(StringDataPtr& str, int defaultValue, char separator)
{
    StringDataPtr token = str.GetNextToken(separator);
    const char* p = token.ToCStr();
    if (!token.IsEmpty() && p && FUN_142936e46(p[0]))
    {
        uint64_t i = 1;
        for (; i < token.Size; ++i)
        {
            if (!FUN_142936e46(p[i]))
                break;
        }
        str.TrimLeft(i);
        return FUN_142936c86(p);
    }
    return defaultValue;
}

}
}   // namespace f4m_1421b9c50

// @f4 0x1421b9d00
namespace f4m_1421b9d00 {
namespace Scaleform {
class StringDataPtr {
public:
    const char *pStr;
    size_t Size;
    StringDataPtr(const StringDataPtr& token) : pStr(token.pStr), Size(token.Size) {}
    void TrimLeft(size_t n) {
        if (n > Size) n = Size;
        pStr += n;
        Size -= n;
    }
};
int ReadInteger(StringDataPtr&, int, char);
class NumericBase {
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
protected:
    void ReadWidth(StringDataPtr);
    void ReadPrintFormat(StringDataPtr);
};

// src: PC_PDB_2019 0x1421b9d00
void NumericBase::ReadPrintFormat(StringDataPtr token) {
    if (token.Size && token.pStr) {
        switch (*token.pStr) {
        case '-':
            AlignLeft = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case ' ':
            BlankPrefix = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '.':
            Precision = 0;
            token.TrimLeft(1);
            Precision = ReadInteger(token, Precision, ':');
            break;
        case '+':
            ShowSign = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '#':
            SharpSign = 1;
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        case '0':
            PrefixChar = '0';
            token.TrimLeft(1);
            ReadPrintFormat(token);
            break;
        default:
            ReadWidth(token);
        }
    }
}
}
}   // namespace f4m_1421b9d00

// @f4 0x1421b9f40
namespace f4m_1421b9f40 {
struct StringCursor_1421b9f40 {
    const char* data;   
    size_t length;      
};

extern "C" int isdigit(int c);
extern "C" int atoi(const char* str);

void FUN_142125020(StringCursor_1421b9f40* cursor, StringCursor_1421b9f40* token, char delimiter);
int FUN_1421b9c50(StringCursor_1421b9f40* cursor, uint32_t value, char delimiter);

void FUN_1421b9f40(uint32_t* flags, StringCursor_1421b9f40* cursor)
{
    size_t length = cursor->length;
    if (length == 0)
        return;

    size_t dot = 0;
    for (;;) {
        if (dot >= length) {
            dot = static_cast<size_t>(-1);
            break;
        }
        if (cursor->data[dot] == '.')
            break;
        ++dot;
    }

    uint32_t parsed = (*flags >> 5) & 0x1f;

    StringCursor_1421b9f40 token;
    FUN_142125020(cursor, &token, ':');

    const char* text = token.data;
    if (token.length != 0 && text != 0 && isdigit(text[0])) {
        size_t count = 1;
        while (count < token.length && isdigit(text[count]))
            ++count;

        size_t remaining = cursor->length;
        size_t advance = count;
        if (remaining < advance)
            advance = remaining;
        cursor->data += advance;
        cursor->length -= advance;

        parsed = static_cast<uint32_t>(atoi(text));
    }

    *flags &= 0xfffffc1fu;
    *flags |= (parsed & 0x1f) << 5;

    if (static_cast<int64_t>(dot) >= 0) {
        *flags &= 0xffffffe0u;

        size_t skip = 1;
        size_t remaining = cursor->length;
        if (remaining < skip)
            skip = remaining;
        cursor->data += skip;
        cursor->length -= skip;

        int low = FUN_1421b9c50(cursor, *flags & 0x1f, ':');
        *flags &= 0xffffffe0u;
        *flags |= static_cast<uint32_t>(low) & 0x1f;
    }
}
}   // namespace f4m_1421b9f40
