// src/f4staging/f4blk_140150000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140151e30
namespace f4m_140151e30 {
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The engine's CRC-32.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

// The parts of a scatter table's type.  src: PC_PDB_2019 (class names)
struct BSTScatterTableDefaultKVStorage {
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    // src: reasoned
    static unsigned int GetHash(const Key& arKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};
template <class Entry>
struct BSTScatterTableHeapAllocator {
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxProbe>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel;
// The storage of a scatter table: one block of entries with chains through it.  src: PC_PDB_2019 (class name);
// layout src: modding community (CommonLibF4)
template <class Traits>
class BSTScatterTableBase {
    friend class BSTScatterTableKernel<Traits>;
public:
    typedef typename Traits::EntryType EntryType;
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocator;
    EntryType* pEntries;
private:
    // src: PC_PDB_2019 (bound name)
    void Rehash();
};
// The insertion and lookup code of a scatter table.  src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;
    // Keeps nothing of a replaced value.  src: PC_PDB_2019 (struct name)
    struct NoOpPreviousValueFunctor {
    };
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    template <class Functor>
    bool SetAt(EntryType* apEntries, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue,
               Functor& arFunctor);
    // Adds or replaces a key, growing the table until it fits.  src: reasoned
    void Insert(const KeyType& arKey, const ValueType& arValue)
    {
        unsigned int uiHash = Traits::HashPolicyType::GetHash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, arKey, arValue, kFunctor))
            this->Rehash();
    }
};

class TESForm;
class TESFile;
// The table of all forms by ID.  src: reasoned
struct AllFormsMap {
    void* pUnk00;
    BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned int>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >,
        8> > kTable;
};
// The table of all forms and its lock.  src: reasoned
extern AllFormsMap* DAT_1458d36c8;
extern BSReadWriteLock DAT_1458d4130;

// The data files and everything loaded from them.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetNextID();
    uint8_t pad0000[0xfa8];
    TESFile* pActiveFile;          // +FA8
    uint8_t padFB0[0x60];
    bool bClearingData;            // +1010
};
// The data handler (TESDataHandler::pinstanceS).  src: PC_PDB_2019 (data name)
extern TESDataHandler* DAT_1458cf080;
// Set on a thread that builds forms that do not get IDs.  src: reasoned
extern __declspec(thread) bool DAT_146a8c6fa;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// One form type's name and record signature.  src: reasoned
struct FORM_ENUM_STRING {
    const char* pFormString;
    unsigned int uiFormCode;
    const char* pDescription;
};
extern FORM_ENUM_STRING DAT_1436d67d8[];
// bEnumStringsChecked: set once the signatures are filled in.  src: PC_PDB_2019 (data name)
extern bool DAT_1458d36e4;
// The count of forms built.  src: reasoned
extern int DAT_1458d36c4;

// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4); field names src: PC_PDB_2019
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    virtual void SetFormID(unsigned int auiID, bool abUpdateFile);
    // src: PC_PDB_2019 (bound name)
    void SetFile(TESFile* apFile);
private:
    // src: PC_PDB_2019 (bound name)
    static void InitializeFormDataStructures();
public:
    void* SourceFiles;             // +08  TESFileContainer: the files that define the form
    unsigned int iFormFlags;      // +10
    unsigned int iFormID;         // +14
    uint16_t sInGameFormFlags;    // +18
    uint8_t cFormType;            // +1A
};

// Builds an empty form, fills in the form signatures the first time, and gives the form the next ID of the active
// file and adds it to the table of all forms.
// src: PC_PDB_2019 0x140151e30
TESForm::TESForm() : SourceFiles(0)
{
    MemoryContextScope context(0x62);
    if (!DAT_1458d36c4)
        InitializeFormDataStructures();
    ++DAT_1458d36c4;
    if (!DAT_1458d36e4) {
        for (unsigned int i = 0; i < 0x9f; ++i) {
            const char* pName = DAT_1436d67d8[i].pFormString;
            DAT_1436d67d8[i].uiFormCode = (((((pName[3] << 8) | pName[2]) << 8) | pName[1]) << 8) | pName[0];
        }
        DAT_1458d36e4 = true;
    }
    cFormType = 0;
    iFormFlags = 8;
    iFormID = 0;
    sInGameFormFlags = 0;
    if (DAT_1458cf080 && !DAT_1458cf080->bClearingData && !DAT_146a8c6fa) {
        iFormID = DAT_1458cf080->GetNextID();
        if (DAT_1458cf080->pActiveFile)
            SetFile(DAT_1458cf080->pActiveFile);
        if (iFormID <= 0x7ff)
            SetFormID(0x800, true);
    }
    if (iFormID) {
        DAT_1458d4130.LockForWrite();
        DAT_1458d36c8->kTable.Insert(iFormID, this);
        DAT_1458d4130.UnlockWrite();
    }
}
}   // namespace f4m_140151e30
