// src/f4staging/f4blk_1426e0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1426e60a0
namespace f4m_1426e60a0 {
// src: PC_PDB_2019 0x1426e60a0

// Writes one bound-script property value to a save stream according to its raw type.

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSStorageDefs {
// src: PC_PDB_2019 (enum name)
enum ErrorCode {
    kNoError = 0
};
}

// src: PC_PDB_2019 (class name)
class BSStorage {
public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);
};

// The scatter table's empty-chain sentinel.
extern char DAT_14380e1f8;

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
};

// src: PC_PDB_2019 (class name)
template <class Entry>
class BSTScatterTableScrapAllocator {
public:
    BSTScatterTableScrapAllocator() : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()), pEntries(0) {}

    ScrapHeap* pScrapHeap;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Alloc allocator_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase {
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    void* pSentinel;
    typename Traits::allocator_type kAllocator;

    uint32_t size() const { return uiCapacity - uiFree; }

protected:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&DAT_14380e1f8) {}
    ~BSTScatterTableBase();
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTScrapHashMap : public BSTScatterTableHeader, public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

namespace BSScript {
// src: PC_PDB_2019 (class name)
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void unk01();
    virtual bool WriteHandle(BSStorage& arStorage, unsigned __int64 auiHandle) const;
};

// src: PC_PDB_2019 (class name)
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

// src: PC_PDB_2019 (class name)
class BoundScript {
public:
    // src: PC_PDB_2019 (class name)
    class SimpleValue {
    public:
        void AsObjectHandle(unsigned __int64& aValue) const;
        void AsInt(int& aValue) const;
        void AsFloat(float& aValue) const;
        void AsString(BSFixedString& aValue) const;
        void AsBool(bool& aValue) const;
        void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& aValue) const;

        uint32_t uiType;
        uint64_t data[2];
    };
};

// FUN_1426e7180: the struct elements' ForEach with the writing lambda.
struct WriteStructElementFunctor {
    bool* pbretVal;
    BSStorage* pStorage;
    const IHandleReaderWriter* pHandleReaderWriter;
};
void FUN_1426e7180(void* apTable, WriteStructElementFunctor& aFunctor);

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool WriteString(BSStorage& arStorage, const BSFixedString& aString);

private:
    static bool WriteSingleValue(TypeInfo::RawType aeValueType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue);
};

// src: PC_PDB_2019 0x1426e60a0
bool ObjectBindPolicy::WriteSingleValue(TypeInfo::RawType aeValueType, BSStorage& arStorage, const IHandleReaderWriter& aHandleReaderWriter, const BoundScript::SimpleValue& aValue)
{
    bool bretVal = true;
    switch (aeValueType) {
    case TypeInfo::kNone:
        break;
    case TypeInfo::kInt: {
        int ival = 0;
        aValue.AsInt(ival);
        bretVal = arStorage.Write<int>(ival) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kFloat: {
        float fval = 0.0f;
        aValue.AsFloat(fval);
        bretVal = arStorage.Write<float>(fval) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kObject: {
        unsigned __int64 hval;
        aValue.AsObjectHandle(hval);
        bretVal = aHandleReaderWriter.WriteHandle(arStorage, hval);
    } break;
    case TypeInfo::kString: {
        BSFixedString sval;
        aValue.AsString(sval);
        bretVal = WriteString(arStorage, sval);
    } break;
    case TypeInfo::kBool: {
        bool bval = false;
        aValue.AsBool(bval);
        bretVal = arStorage.Write<unsigned char>(bval ? 1 : 0) == BSStorageDefs::kNoError;
    } break;
    case TypeInfo::kVar:
        break;
    case TypeInfo::kStruct: {
        BSTScrapHashMap<BSFixedString, BoundScript::SimpleValue> structElements;
        aValue.AsStruct(structElements);
        bretVal = arStorage.Write<unsigned int>(structElements.size()) == BSStorageDefs::kNoError;
        WriteStructElementFunctor kFunctor = { &bretVal, &arStorage, &aHandleReaderWriter };
        FUN_1426e7180(static_cast<BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BoundScript::SimpleValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BoundScript::SimpleValue, BSTScatterTableDefaultKVStorage> >, 8> >*>(&structElements),
                      kFunctor);
    } break;
    default:
        bretVal = false;
        break;
    }
    return bretVal;
}
}
}   // namespace f4m_1426e60a0
