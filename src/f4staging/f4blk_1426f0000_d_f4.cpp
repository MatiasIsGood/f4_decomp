// src/f4staging/f4blk_1426f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1426fd360
namespace f4m_1426fd360 {
class BSFixedString;
extern void FUN_141b41d70(BSFixedString *, const BSFixedString&);
extern BSFixedString& FUN_141b41ed0(BSFixedString *, const BSFixedString&);
class BSFixedString {
public:
    const char *data;
    BSFixedString(const BSFixedString& rhs) { FUN_141b41d70(this, rhs); }
    BSFixedString& operator=(const BSFixedString& rhs) { return FUN_141b41ed0(this, rhs); }
};

namespace BSScript {
class BoundScript {
public:
    enum ValueType {
        String = 2, Struct = 7,
        ObjectArray = 11, StringArray, IntegerArray, FloatArray, BoolArray, VariableArray, StructArray
    };
    enum DiffType { Unchanged, Modified, Inherited, Added };
    class SimpleValue {
    public:
        unsigned eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
        SimpleValue(const SimpleValue& arOther);
        void FUN_1426fe470(unsigned auiSize);
        void FUN_1426fe2a0(unsigned auiSize);
        void FUN_1426fe570();
        SimpleValue& operator=(const SimpleValue& rhs) {
            if (&rhs != this) {
                FUN_1426fe570();
                new (this) SimpleValue(rhs);
            }
            return *this;
        }
        static bool IsArrayType(unsigned type) {
            switch (type) {
                case ObjectArray:
                case StringArray:
                case IntegerArray:
                case FloatArray:
                case BoolArray:
                case VariableArray:
                case StructArray:
                    return true;
                default:
                    return false;
            }
        }
        void GetSize(unsigned& size, bool valid) const {
            if (valid) size = static_cast<unsigned>(data[0]);
        }
        template<class T> T *Elements() const { return reinterpret_cast<T *>(data[1]); }
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };
};

// src: PC_PDB_2019 0x1426fd360
BoundScript::SimpleValue::SimpleValue(const SimpleValue& arOther)
    : eType(arOther.eType), eDiffType(arOther.eDiffType) {
    if (eType == String) {
        new (data) BSFixedString(*reinterpret_cast<const BSFixedString *>(arOther.data));
    } else if (eType == Struct) {
        unsigned size = 0;
        arOther.GetSize(size, arOther.eType == Struct);
        FUN_1426fe470(size);
        if (size) {
            PropertySetting *dst = Elements<PropertySetting>();
            for (unsigned i = 0; i < size; ++i)
                dst[i] = arOther.Elements<PropertySetting>()[i];
        } else {
            data[1] = 0;
        }
    } else if (eType >= ObjectArray && eType <= StructArray) {
        unsigned size = 0;
        arOther.GetSize(size, IsArrayType(arOther.eType));
        FUN_1426fe2a0(size);
        if (size) {
            if (eType == ObjectArray) {
                __int64 *dst = Elements<__int64>();
                for (unsigned i = 0; i < size; ++i)
                    dst[i] = arOther.Elements<__int64>()[i];
            } else if (eType == StructArray) {
                SimpleValue *dst = Elements<SimpleValue>();
                for (unsigned i = 0; i < size; ++i)
                    dst[i] = arOther.Elements<SimpleValue>()[i];
            } else {
                __int64 *dst = Elements<__int64>();
                for (unsigned i = 0; i < size; ++i) {
                    if (eType == StringArray)
                        reinterpret_cast<BSFixedString *>(dst)[i] = arOther.Elements<BSFixedString>()[i];
                    else
                        dst[i] = arOther.Elements<__int64>()[i];
                }
            }
        } else {
            data[1] = 0;
        }
    } else {
        data[0] = arOther.data[0];
        data[1] = arOther.data[1];
    }
}
}
}   // namespace f4m_1426fd360

// @f4 0x1426fd800
namespace f4m_1426fd800 {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& aString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aString);

private:
    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

template<class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
class BoundScript
{
public:
    enum DiffType {};

    class SimpleValue
    {
    public:
        SimpleValue(const SimpleValue& aValue);
        SimpleValue& operator=(const SimpleValue& aValue);
        void AsObjectHandle(unsigned __int64& arValue) const;
        void AsInt(int& arValue) const;
        void AsFloat(float& arValue) const;
        void AsString(BSFixedString& arValue) const;
        void AsBool(bool& arValue) const;
        void FromArray(const BSScrapArray<SimpleValue>& akValue);

        // src: reasoned (the same inline test-then-read shows in FromArray and AsArray)
        unsigned int GetArraySize() const
        {
            unsigned int uiArraySize = 0;
            if (eType - 11 <= 6)
                uiArraySize = static_cast<unsigned int>(data[0]);
            return uiArraySize;
        }

    private:
        void DestructValue();
        void ConstructArray(unsigned int auiSize);
        unsigned int eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];  // pdb field (16 bytes): a value, or element count and array pointer
    };
};
}


// @f4-second-body 0x1426fd5f0
// src: PC_PDB_2019 0x1426fd5f0
BSScript::BoundScript::SimpleValue& BSScript::BoundScript::SimpleValue::operator=(const SimpleValue& aValue)
{
    if (&aValue != this)
    {
        DestructValue();
        new (this) SimpleValue(aValue);
    }
    return *this;
}

// @f4-second-body 0x1426fdc30
// src: PC_PDB_2019 0x1426fdc30
void BSScript::BoundScript::SimpleValue::AsObjectHandle(unsigned __int64& arValue) const
{
    if (eType == 1)
        arValue = data[0];
    else
        arValue = 0;
}

// @f4-second-body 0x1426fdc50
// src: PC_PDB_2019 0x1426fdc50
void BSScript::BoundScript::SimpleValue::AsInt(int& arValue) const
{
    if (eType == 3)
        arValue = *reinterpret_cast<const int*>(data);
    else
        arValue = 0;
}

// @f4-second-body 0x1426fdc70
// src: PC_PDB_2019 0x1426fdc70
void BSScript::BoundScript::SimpleValue::AsFloat(float& arValue) const
{
    if (eType == 4)
        arValue = *reinterpret_cast<const float*>(data);
    else
        arValue = 0.0f;
}

// @f4-second-body 0x1426fdc90
// src: PC_PDB_2019 0x1426fdc90
void BSScript::BoundScript::SimpleValue::AsString(BSFixedString& arValue) const
{
    arValue = eType == 2 ? *reinterpret_cast<const BSFixedString*>(data) : BSShaderDataEmptyPath();
}

// @f4-second-body 0x1426fdd00
// src: PC_PDB_2019 0x1426fdd00
void BSScript::BoundScript::SimpleValue::AsBool(bool& arValue) const
{
    arValue = eType == 5 && *reinterpret_cast<const bool*>(data);
}

// src: PC_PDB_2019 0x1426fd800
void BSScript::BoundScript::SimpleValue::FromArray(const BSScrapArray<SimpleValue>& akValue)
{
    unsigned int uiSize = akValue.size;
    bool bValid = uiSize != 0;
    int eElementType = 0;
    if (bValid)
    {
        eElementType = akValue[0].eType;
        bValid = eElementType != 0 && eElementType < 8;
    }
    if (bValid)
    {
        unsigned int eArrayType = eElementType;
        if (eElementType - 11u > 6)
            eArrayType = eElementType + 10;
        if (eArrayType != eType || GetArraySize() != uiSize)
        {
            DestructValue();
            eType = eArrayType;
            ConstructArray(uiSize);
        }
        for (unsigned int i = 0; i < uiSize; ++i)
        {
            switch (eElementType)
            {
            case 1:
            {
                unsigned __int64 uiHandle;
                akValue[i].AsObjectHandle(uiHandle);
                reinterpret_cast<unsigned __int64*>(data[1])[i] = uiHandle;
                break;
            }
            case 3:
            {
                int iValue;
                akValue[i].AsInt(iValue);
                reinterpret_cast<__int64*>(data[1])[i] = iValue;
                break;
            }
            case 4:
            {
                float fValue;
                akValue[i].AsFloat(fValue);
                reinterpret_cast<float*>(data[1])[i] = fValue;
                break;
            }
            case 5:
            {
                bool bValue;
                akValue[i].AsBool(bValue);
                reinterpret_cast<__int64*>(data[1])[i] = bValue ? 1 : 0;
                break;
            }
            case 2:
            {
                BSFixedString str;
                akValue[i].AsString(str);
                reinterpret_cast<BSFixedString*>(data[1])[i] = str;
                break;
            }
            case 7:
                reinterpret_cast<SimpleValue*>(data[1])[i] = akValue[i];
                break;
            }
        }
    }
    else
    {
        DestructValue();
        eType = 0;
    }
}
}   // namespace f4m_1426fd800

// @f4 0x1426fdad0
namespace f4m_1426fdad0 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    BSFixedString(BSFixedString&&);
    BSFixedString& operator=(BSFixedString&&);
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

class ScrapHeap;

template <class T>
void BSSwap(T& a, T& b);

template <>
inline void BSSwap<BSFixedString>(BSFixedString& a, BSFixedString& b)
{
    BSFixedString tmp(static_cast<BSFixedString&&>(a));
    a = static_cast<BSFixedString&&>(b);
    b = static_cast<BSFixedString&&>(tmp);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;

    BSTTuple(const T1& aFirst, const T2& aSecond)
        : first(aFirst), second(aSecond) {}

    BSTTuple& operator=(BSTTuple&& aOther)
    {
        BSSwap(aOther.first, first);
        BSSwap(second, aOther.second);
        return *this;
    }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    ScrapHeap* pScrapHeap;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    class const_iterator
    {
    public:
        static inline bool IsEmpty(const entry_type* p, const entry_type* end)
        {
            return p < end && !p->pNext;
        }

        static inline const entry_type* Seek(const entry_type* p, const entry_type* end)
        {
            while (IsEmpty(p, end))
                ++p;
            return p;
        }

        const_iterator(const entry_type* apCur, const entry_type* apEnd)
            : pCur(apCur), pEnd(apEnd)
        {
        }

        const_iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& aOther) const
        {
            return pCur != aOther.pCur;
        }

        BSTTuple<key_type, mapped_type> operator*() const
        {
            return BSTTuple<key_type, mapped_type>(pCur->key, pCur->value);
        }

    private:
        const entry_type* pCur;
        const entry_type* pEnd;
    };

    const_iterator begin() const
    {
        const entry_type* pCur = 0;
        const entry_type* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + this->uiSize;
            pCur = const_iterator::Seek(pTable, pEnd);
        }
        return const_iterator(pCur, pEnd);
    }

    const_iterator end() const
    {
        const entry_type* pEnd = 0;
        if (pTable)
            pEnd = pTable + this->uiSize;
        return const_iterator(pEnd, pEnd);
    }

    unsigned int QSize() const
    {
        return this->uiSize - this->uiFree;
    }

    entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScrapScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > > {};

namespace BSScript
{
class BoundScript
{
public:
    class SimpleValue
    {
    public:
        SimpleValue(const SimpleValue&);
        ~SimpleValue() { DestructValue(); }
        void FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& aValue);

    private:
        void DestructValue();
        void ConstructStruct(unsigned int auiCount);

        unsigned short eType;
        unsigned short eDiffType;
        struct
        {
            unsigned int uiCount;
            BSTTuple<BSFixedString, SimpleValue>* pElements;
        } data;
    };
};

// src: PC_PDB_2019 0x1426fdad0
void BoundScript::SimpleValue::FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& aValue)
{
    unsigned int uiCount = aValue.QSize();
    if (eType != 7 || data.uiCount != uiCount)
    {
        DestructValue();
        eType = 7;
        ConstructStruct(uiCount);
    }
    if (uiCount > 0)
    {
        BSTTuple<BSFixedString, SimpleValue>* pstructElementsA = data.pElements;
        unsigned int uicurElement = 0;
        auto fn = [&pstructElementsA, &uicurElement](BSTTuple<BSFixedString, SimpleValue>&& entry) {
            pstructElementsA[uicurElement] = static_cast<BSTTuple<BSFixedString, SimpleValue>&&>(entry);
        };
        for (auto it = aValue.begin(), end = aValue.end(); it != end; ++it)
        {
            fn(*it);
            ++uicurElement;
        }
    }
}
}
}   // namespace f4m_1426fdad0

// @f4 0x1426fdd20
namespace f4m_1426fdd20 {
class BSScrapArrayAllocator {
public:
  void *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  void Deallocate();
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(pBuffer)[index]; }
  void Clear() {
    T *elements = static_cast<T *>(pBuffer);
    if (elements) {
      if (size) {
        size_t count = size;
        do {
          elements->~T();
          ++elements;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern bool FUN_1426ebd40(void *, unsigned);
extern void FUN_1426fd750(void *, const BSFixedString &);

namespace BSScript {
namespace BoundScript {
class SimpleValue {
  unsigned eType : 16;
  unsigned eDiffType : 16;
  union {
    unsigned __int64 data[2];
    int intValue;
    bool boolValue;
    float floatValue;
    struct {
      unsigned count;
      void *array;
    } values;
  };

public:
  SimpleValue(const SimpleValue &);

private:
  void DestructValue();

public:
  ~SimpleValue() { DestructValue(); }
  void FromObjectHandle(unsigned __int64 value) {
    DestructValue();
    eType = ObjectHandle;
    data[0] = value;
  }
  void FromInt(int value) {
    DestructValue();
    eType = Integer;
    intValue = value;
  }
  void FromBool(bool value) {
    DestructValue();
    eType = Boolean;
    boolValue = value;
  }
  enum RawType {
    ObjectHandle = 1,
    Integer = 3,
    Float = 4,
    Boolean = 5,
    ArrayObject = 11,
    ArrayString,
    ArrayInt,
    ArrayFloat,
    ArrayBool,
    ArrayVar,
    ArrayStruct
  };
  RawType GetType() const { return static_cast<RawType>(eType); }
  bool IsArray() const { return eType >= ArrayObject && eType <= ArrayStruct; }
  void GetArraySize(unsigned &count) const {
    unsigned type = GetType();
    if (type >= ArrayObject && type <= ArrayStruct)
      count = values.count;
  }
  void AsArray(BSScrapArray<SimpleValue> &arkValue) const;
};

// src: PC_PDB_2019 0x1426fdd20
void SimpleValue::AsArray(BSScrapArray<SimpleValue> &arkValue) const {
  arkValue.Clear();
  if (IsArray() && values.array) {
    unsigned count = 0;
    GetArraySize(count);
    FUN_1426ebd40(&arkValue, count);
    for (unsigned i = 0; i < count; ++i) {
      switch (eType) {
      case ArrayObject:
        arkValue[i].FromObjectHandle(
            static_cast<unsigned __int64 *>(values.array)[i]);
        break;
      case ArrayInt:
        arkValue[i].FromInt(
            static_cast<int>(static_cast<unsigned __int64 *>(values.array)[i]));
        break;
      case ArrayFloat: {
        float value = static_cast<float *>(values.array)[i];
        SimpleValue &dest = arkValue[i];
        dest.DestructValue();
        dest.eType = Float;
        dest.floatValue = value;
        break;
      }
      case ArrayBool:
        arkValue[i].FromBool(static_cast<unsigned __int64 *>(values.array)[i] !=
                             0);
        break;
      case ArrayString:
        FUN_1426fd750(&arkValue[i],
                      static_cast<BSFixedString *>(values.array)[i]);
        break;
      case ArrayStruct: {
        const SimpleValue &source = static_cast<SimpleValue *>(values.array)[i];
        SimpleValue &dest = arkValue[i];
        if (&source != &dest) {
          dest.~SimpleValue();
          new (&dest) SimpleValue(source);
        }
        break;
      }
      }
    }
  }
}
} // namespace BoundScript
} // namespace BSScript
}   // namespace f4m_1426fdd20
