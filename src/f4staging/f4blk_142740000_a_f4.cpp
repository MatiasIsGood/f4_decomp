// src/f4staging/f4blk_142740000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14274a340
namespace f4m_14274a340 {
// src: PC_PDB_2019 0x14274a340

namespace BSStorageDefs {
enum ErrorCode {
    kError_OK = 0
};

struct StreamBuffer {
    char* m_begin;
    char* m_end;
    char* m_write;

    template <class T>
    void Write(T aValue) throw() {
        *(T*)m_write = aValue;
        m_write += sizeof(T);
    }
};
}

class BSIntrusiveRefCounted {
public:
    long m_refCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual BSStorageDefs::ErrorCode Write(size_t aSize, void const* apBuffer) throw();

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue) throw() {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode err = PrepareStreamBuffer(sizeof(T));
            if (err == BSStorageDefs::kError_OK) {
                upStreamBuffer->Write(aValue);
            }
            return err;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned long long aSize) throw();
};

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    void* m_data;
};

namespace BSScript {

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

class IVirtualMachine {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    void* m_ivmPad;
};

class IVMObjectBindInterface {
public:
    virtual void bind_vfn0();
};

class IVMSaveLoadInterface {
public:
    virtual void save_vfn0();
};

class IVMDebugInterface {
public:
    virtual void debug_vfn0();
};

class ErrorLogger {
public:
    enum Severity : unsigned int {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T const& aFunctor) throw() : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const {}

    T m_functor;
    BSFixedString m_msg;
};

namespace {
struct WriteEventRelayFunctor {
    BSStorage* pkStorage;
    IHandleReaderWriter const* pkHandleReaderWriter;
    IVMSaveLoadInterface const* pkSaveLoad;
    bool bSuccess;

    WriteEventRelayFunctor(
        BSStorage& arStorage,
        IHandleReaderWriter const& arHandleReaderWriter,
        IVMSaveLoadInterface const& arSaveLoad) throw()
        : pkStorage(&arStorage)
        , pkHandleReaderWriter(&arHandleReaderWriter)
        , pkSaveLoad(&arSaveLoad)
        , bSuccess(true)
    {}
};
}

struct EventRelayTable {
    unsigned int unk00;
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    char pad0C[0x24];

    unsigned int size() const { return uiCapacity - uiFreeCount; }
};

class VirtualMachine :
    public IVirtualMachine,
    public IVMObjectBindInterface,
    public IVMSaveLoadInterface,
    public IVMDebugInterface
{
public:
    char m_vmPad[0xbfc0 - 0x28];
    EventRelayTable kEventRelays;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const& aMsg, ErrorLogger::Severity aSeverity) const throw();
    bool SaveEventRelays(BSStorage& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter) const;
};

} // namespace Internal
} // namespace BSScript

extern "C" void FUN_1427520c0(BSScript::Internal::EventRelayTable const* table, BSScript::Internal::WriteEventRelayFunctor* functor) throw();

// src: PC_PDB_2019 0x14274a340
bool BSScript::Internal::VirtualMachine::SaveEventRelays(
    BSStorage& akStorage,
    BSScript::IHandleReaderWriter const& akHandleReaderWriter) const
{
    akStorage.Write(kEventRelays.size());
    bool bSuccess;
    {
        WriteEventRelayFunctor kfunctor(akStorage, akHandleReaderWriter, *this);
        FUN_1427520c0(&kEventRelays, &kfunctor);
        bSuccess = kfunctor.bSuccess;
    }
    if (!bSuccess) {
        CachedErrorMessageImpl<char const*> msg("Unable to write event relays to save game");
        PostCachedErrorToLogger(msg, ErrorLogger::kError);
    }
    return bSuccess;
}
}   // namespace f4m_14274a340

// @f4 0x14274a470
namespace f4m_14274a470 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kNoError = 0
};
class StreamBuffer;
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t aOffset, int aMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apData) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        __declspec(align(8)) T kTemp; // Q14: aligned stack temporary matches BSStorage::Read slot layout
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &kTemp);
        if (eErr == BSStorageDefs::kNoError) {
            arValue = kTemp;
        }
        return eErr == BSStorageDefs::kNoError;
    }

    BSIntrusiveRefCounted kRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool bUseStreamBuffer;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInitialCRC);
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObj) {
        if (apObj) {
            _InterlockedIncrement(&apObj->uiRefCount);
        }
    }

    template <class T>
    static void Release(T* apObj) {
        if (apObj && _InterlockedDecrement(&apObj->uiRefCount) == 0) {
            delete apObj;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObj(0) {}
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pObj);
    }

    operator bool() const { return pObj != 0; }

    T* pObj;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry {
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* GetEntries() const { return pEntries; }

    void* pAllocatorState;
    Entry* pEntries;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    static void NoOpFunctor(const key_type&, const mapped_type&);

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, PreviousValueFunctor& arPrevFunctor);

    unsigned int uiTableFlags;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastChecked;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;

    ~BSTScatterTableBase() {
        KillTable(Kernel::NoOpFunctor, true);
    }

    bool SetAt(const key_type& arKey, const mapped_type& arValue) {
        unsigned int uiHash = hash_policy::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->GetEntries(), uiHash, arKey, arValue, kFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template <class Key, class Value, template <class, class> class TableFactory>
class BSTHashMap {
public:
    ~BSTHashMap() {}

    bool SetAt(const Key& arKey, const Value& arValue) {
        return kTable.SetAt(arKey, arValue);
    }

    uint64_t uiTableHeader;
    TableFactory<Key, Value> kTable;
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void SaveHandle(void) const = 0;
    virtual void LoadHandleNoRemap(void) const = 0;
    virtual bool ReadHandle(const BSStorage& akStorage, uint64_t& aruiHandle) const = 0;
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiTypeID, uint64_t auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t auiHandle) const = 0;
    virtual bool ShouldPersistHandle(uint64_t auiHandle) const = 0;
    virtual void PersistHandle(uint64_t auiHandle) = 0;
    virtual void UnpersistHandle(uint64_t auiHandle) = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const = 0;

    uint64_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
};

class ErrorLogger;
class IMemoryPagePolicy;
class ObjectBindPolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aData) : kData(aData), kCachedMsg() {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const {}

    T kData;
    BSFixedString kCachedMsg;
};

class EventRelay {
public:
    class TargetList;

    static void operator delete(void* apMem) {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    static bool Load(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>& arRelay);

    volatile long uiRefCount;
    uint32_t uiFlags;
    BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTargets;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
public:
    uint64_t kStatsEventSource[11];
    ErrorLogger* pkErrorLogger;
    IMemoryPagePolicy* pkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy* pkObjectBindPolicy;
    IClientVM* pkClientVM;
    IStackCallbackSaveInterface* pkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface* pkSavePatcherInterface;
    BSSpinLock kTypeInfoLock;
    uint64_t kVMStateBlocks[6109];
    BSSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;

private:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const {}
    bool LoadEventRelays(BSStorage const& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter, bool& arbDataValid);
};

} // namespace Internal
} // namespace BSScript

// src: PC_PDB_2019 0x14274a470
bool BSScript::Internal::VirtualMachine::LoadEventRelays(BSStorage const& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter, bool& arbDataValid) {
    uint64_t hcobj = rkHandlePolicy.EmptyHandle();
    uint32_t uiNumRelays = 0;
    bool bSuccess = akStorage.Read(uiNumRelays);
    for (uint32_t i = 0; i < uiNumRelays && bSuccess; ++i) {
        bool brelayValid = true;
        BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> prelay;
        if (akHandleReaderWriter.ReadHandle(akStorage, hcobj) && EventRelay::Load(akStorage, *this, *this, brelayValid, prelay)) {
            bSuccess = true;
            if (prelay) {
                kEventRelays.SetAt(hcobj, prelay);
            }
        } else {
            bSuccess = false;
            CachedErrorMessageImpl<const char*> kErrorMsg("Failed to read event registration relay from save game");
            PostCachedErrorToLogger(kErrorMsg, ErrorLogger::kError);
        }
        arbDataValid = arbDataValid && brelayValid;
    }
    return bSuccess;
}
}   // namespace f4m_14274a470
