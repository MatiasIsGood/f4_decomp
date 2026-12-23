// src/f4staging/f4blk_1426e0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1426e5b90
namespace f4m_1426e5b90 {
// src: PC_PDB_2019 0x1426e5b90

void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0,
	};

	struct StreamBuffer
	{
		void* pStart;
		void* pEnd;
		char* pCurrent;
	};
}

class BSIntrusiveRefCounted
{
public:
	volatile long uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes);

	template <class T>
	__forceinline BSStorageDefs::ErrorCode WriteValue(T aValue)
	{
		BSStorageDefs::ErrorCode error;
		if (UseStreamBuffer && upStreamBuffer)
		{
			error = PrepareStreamBuffer(sizeof(T));
			if (error == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* buffer = upStreamBuffer;
				memcpy(buffer->pCurrent, &aValue, sizeof(T));
				buffer->pCurrent += sizeof(T);
			}
		}
		else
			error = Write(sizeof(T), reinterpret_cast<const char*>(&aValue));
		return error;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
	BSStorageDefs::StreamBuffer* upStreamBuffer;
	bool UseStreamBuffer;
};

class BSScrapArrayAllocator
{
public:
	BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}
	void Deallocate();

	void* pScrapHeap;
	void* data;
	uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase
{
	BSTArrayBasePart() { FUN_141b10d00(this); }
	~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBasePart
{
public:
	~BSTArray()
	{
		if (this->data)
		{
			T* items = static_cast<T*>(this->data);
			const uint32_t count = size;
			for (uint32_t i = 0; i < count; ++i)
			{
				items->~T();
				++items;
			}
			Allocator::Deallocate();
			size = 0;
		}
	}

	const T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace BSScript
{
	struct IHandleReaderWriter;

	namespace TypeInfo
	{
		enum RawType
		{
			kNoneArray = 10,
			kObjectArray = 11,
			kStructArray = 17,
		};
	}

	namespace BoundScript
	{
		enum DiffType
		{
		};

		class SimpleValue
		{
		public:
			~SimpleValue();
			TypeInfo::RawType GetType() const { return static_cast<TypeInfo::RawType>(eType); }
			void AsArray(BSScrapArray<SimpleValue>& arArray) const;

			unsigned int eType : 16;
			DiffType eDiffType : 16;
			__int64 data[2];
		};
	}

	class ObjectBindPolicy
	{
	protected:
		static bool WriteString(BSStorage& arStorage, const BSFixedString& asString);

	private:
		static bool WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BSFixedString& asName, const BoundScript::SimpleValue& aValue);
		static bool WriteSingleValue(TypeInfo::RawType aType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue);
	};
}

namespace BSScript
{
	// src: PC_PDB_2019 0x1426e5b90
	bool ObjectBindPolicy::WritePropertyValue(BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BSFixedString& asName, const BoundScript::SimpleValue& aValue)
	{
		if (WriteString(arStorage, asName) && arStorage.WriteValue<unsigned char>(static_cast<unsigned char>(aValue.eType)) == BSStorageDefs::kSuccess)
			arStorage.WriteValue<unsigned char>(static_cast<unsigned char>(aValue.eDiffType));
		switch (aValue.eType)
		{
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 17:
			{
				BSScrapArray<BoundScript::SimpleValue> extractedArray;
				aValue.AsArray(extractedArray);
				unsigned int elementType = aValue.eType;
				if (elementType >= TypeInfo::kObjectArray && elementType <= TypeInfo::kStructArray)
					elementType -= 10;
				bool result = arStorage.WriteValue<unsigned int>(extractedArray.size) == BSStorageDefs::kSuccess;
				for (unsigned int i = 0; result && i < extractedArray.size; ++i)
					result = WriteSingleValue(static_cast<TypeInfo::RawType>(elementType), arStorage, aHandleReaderWriter, extractedArray[i]);
				return result;
			}
		default:
			return WriteSingleValue(static_cast<TypeInfo::RawType>(aValue.eType), arStorage, aHandleReaderWriter, aValue);
		}
	}
}
}   // namespace f4m_1426e5b90

// @f4 0x1426e5db0
namespace f4m_1426e5db0 {
class ScrapHeap;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, uint64_t auiVal, unsigned int auiInitValue);
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer;
}

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aiOffset, int aiFrom) const;
    virtual BSStorageDefs::ErrorCode DoRead(uint64_t auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const {
        T temp;
        BSStorageDefs::ErrorCode err = DoRead(sizeof(T), &temp);
        if (err == BSStorageDefs::kNone) {
            arValue = temp;
        }
        return err;
    }

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey);
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString> {
    static unsigned int Hash(const BSFixedString& arKey) {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<uint64_t>(arKey.pData), 0);
        return uiCRC;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef KVStorage kv_storage_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::hash_policy_type, public Traits::kv_storage_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, PreviousValueFunctor& arPrevFunctor);

    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy_type hash_policy_type;

protected:
    BSTScatterTableBase(uint32_t auiInitialSize);
    ~BSTScatterTableBase();

    bool SetAtImpl(const key_type& arKey, const value_type& arValue) {
        unsigned int uiHash = hash_policy_type::Hash(arKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor prevFunctor;
        while (!this->SetAt(pTable, uiHash, arKey, arValue, prevFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

protected:
    entry_type* pTable;
};

template <class Key, class Value, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTDefaultScrapScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > base_type;

    BSTDefaultScrapScatterTable(uint32_t auiInitialSize) : base_type(auiInitialSize) {}
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::table_type table_type;

    BSTHashMapBase(uint32_t auiInitialSize) : table_type(auiInitialSize) {}

    bool SetAt(const key_type& arKey, const value_type& arValue) {
        return this->SetAtImpl(arKey, arValue);
    }
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScrapScatterTable<Key, Value> > > {
public:
    typedef BSTHashMapBase<BSTHashMapTraits<Key, Value, BSTDefaultScrapScatterTable<Key, Value> > > base_type;

    BSTScrapHashMap(uint32_t auiInitialSize) : base_type(auiInitialSize) {}
};

namespace BSScript {
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7
        };
    };

    struct IHandleReaderWriter {
        virtual ~IHandleReaderWriter();
    };

    class BoundScript {
    public:
        enum DiffType {
            kNoDiff = 0,
            kDefault = 1
        };

        class SimpleValue {
        public:
            SimpleValue() : eType(0), eDiffType(kDefault) {
                data[1] = 0;
                data[0] = 0;
            }
            ~SimpleValue();
            void FromNone();
            void FromObjectHandle(uint64_t ahHandle);
            void FromInt(int aiVal);
            void FromFloat(float afVal);
            void FromString(const BSFixedString& arVal);
            void FromBool(bool abVal);
            void FromStruct(const BSTScrapHashMap<BSFixedString, SimpleValue>& arVal);

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            int64_t data[2];
        };
    };

    class ObjectBindPolicy {
    public:
        virtual ~ObjectBindPolicy();

    protected:
        static bool ReadString(const BSStorage& aStorage, BSFixedString& arString);
        static bool ReadObjectHandle(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, uint64_t& arHandle);

    private:
        static bool ReadPropertyValue(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, BSFixedString& arName, BoundScript::SimpleValue& arValue);
        static bool ReadSingleValue(TypeInfo::RawType aeValueType, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& aStorage, BoundScript::SimpleValue& arValue);
    };

    // src: PC_PDB_2019 0x1426e5db0
    bool ObjectBindPolicy::ReadSingleValue(TypeInfo::RawType aeValueType, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& aStorage, BoundScript::SimpleValue& arValue) {
        bool bSuccess = true;
        if (aeValueType >= TypeInfo::kNone && aeValueType <= TypeInfo::kStruct) {
            switch (aeValueType) {
                case TypeInfo::kNone:
                    arValue.FromNone();
                    break;
                case TypeInfo::kInt: {
                    int ival = 0;
                    bSuccess = (aStorage.Read(ival) == BSStorageDefs::kNone);
                    arValue.FromInt(ival);
                    break;
                }
                case TypeInfo::kFloat: {
                    float fval = 0.0f;
                    bSuccess = (aStorage.Read(fval) == BSStorageDefs::kNone);
                    arValue.FromFloat(fval);
                    break;
                }
                case TypeInfo::kObject: {
                    uint64_t hval;
                    bSuccess = ReadObjectHandle(aStorage, aHandleReaderWriter, ausHandleVersion, hval);
                    arValue.FromObjectHandle(hval);
                    break;
                }
                case TypeInfo::kString: {
                    BSFixedString sval(BSFixedString::QEmptyString());
                    bSuccess = ReadString(aStorage, sval);
                    arValue.FromString(sval);
                    break;
                }
                case TypeInfo::kBool: {
                    uint8_t bval = 0;
                    bSuccess = (aStorage.Read(bval) == BSStorageDefs::kNone);
                    arValue.FromBool(bval != 0);
                    break;
                }
                case TypeInfo::kStruct: {
                    uint32_t uiCount = 0;
                    bSuccess = (aStorage.Read(uiCount) == BSStorageDefs::kNone);
                    BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> elements(uiCount);
                    BSFixedString selementName;
                    BoundScript::SimpleValue elementValue;
                    for (uint32_t i = 0; bSuccess && i < uiCount; ++i) {
                        bSuccess = ReadPropertyValue(aStorage, aHandleReaderWriter, ausHandleVersion, selementName, elementValue);
                        elements.SetAt(selementName, elementValue);
                    }
                    arValue.FromStruct(elements);
                    break;
                }
                default:
                    bSuccess = false;
                    break;
            }
        } else {
            bSuccess = false;
        }
        return bSuccess;
    }
}
}   // namespace f4m_1426e5db0
