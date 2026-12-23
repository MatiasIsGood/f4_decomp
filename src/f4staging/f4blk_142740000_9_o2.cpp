// src/f4staging/f4blk_142740000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>

// @f4 0x142749700
namespace f4m_142749700 {
struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual int vf5(int, void*);
};

struct StreamBuffer
{
    uint8_t pad0[0x10];
    uint32_t* pWrite;
};

struct StorageFields
{
    uint8_t pad0[0x10];
    StreamBuffer* pStreamBuffer;
    uint8_t bUseStreamBuffer;
};

struct VirtualMachineFields
{
    uint8_t pad0[0x18];
    uint8_t saveLoadInterface;
    uint8_t pad19[0x8247];
    uint8_t kFuncMsgQueue;
    uint8_t pad8261[0x27];
    uint8_t kOverflowFuncMsgArray;
    uint8_t pad8289[0x2f];
    uint32_t uiWaitingFunctionMessages;
};

struct VirtualMachine
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61(void*, int);

    bool FUN_142749700(Object& akStorage);
};

struct WriteFunctor
{
    void* pStorage;
    void* pInterface;
    union
    {
        bool bSuccess;
        BSFixedString kText;
    };
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_14307f628[];

int FUN_140466520(Object*, uint64_t) throw();
void* FUN_141b41ca0(void*);
void FUN_141b41e60(void*) throw();
void FUN_14270a120(void*) throw();
void FUN_14270a140(void*) throw();
void FUN_142751130(void*, void*) throw();
void FUN_1427511e0(void*, void*) throw();

bool VirtualMachine::FUN_142749700(Object& akStorage)
{
    VirtualMachineFields* fields = reinterpret_cast<VirtualMachineFields*>(this);
    StorageFields* storage = reinterpret_cast<StorageFields*>(&akStorage);
    uint32_t count = fields->uiWaitingFunctionMessages;
    WriteFunctor kwriteFunctor;
    int result;

    if (storage->bUseStreamBuffer != 0 && storage->pStreamBuffer != 0)
    {
        result = FUN_140466520(&akStorage, 4);
        if (result == 0)
        {
            StreamBuffer* buffer = (&storage->pStreamBuffer)[0];
            *buffer->pWrite = count;
            ++buffer->pWrite;
        }
    }
    else
    {
        result = akStorage.vf5(4, &count);
    }

    bool bSuccess = result == 0;
    if (bSuccess)
    {
        kwriteFunctor.pStorage = &akStorage;
        kwriteFunctor.bSuccess = true;
        kwriteFunctor.pInterface = &fields->saveLoadInterface;
        FUN_1427511e0(&fields->kFuncMsgQueue, &kwriteFunctor);
        FUN_142751130(&fields->kOverflowFuncMsgArray, &kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
        if (!bSuccess)
        {
            FUN_14270a120(&kwriteFunctor);
            kwriteFunctor.pStorage = DAT_142d8dce0;
            kwriteFunctor.pInterface = DAT_14307f628;
            FUN_141b41ca0(&kwriteFunctor.kText);
            vf61(&kwriteFunctor, 2);
            FUN_141b41e60(&kwriteFunctor.kText);
            FUN_14270a140(&kwriteFunctor);
        }
    }
    return bSuccess;
}
}   // namespace f4m_142749700

// @f4 0x142749ac0
namespace f4m_142749ac0 {
struct StreamBuf
{
    uint8_t pad0[0x10];
    int* cur; // +0x10
};

struct Entry
{
    void* obj; // +0x0
    uint32_t value; // +0x8
};

struct Storage
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int s5(int size, void* dst);
    uint8_t pad8[0x8];
    StreamBuf* m10; // +0x10
    unsigned char m18; // +0x18
};

struct SaveLoad
{
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void* l8(void* entry);
};

struct VMBase
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v45();
    virtual void v44();
    
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61(void* message, int severity);
    uint8_t pad18[0x10];
};

struct VM : VMBase, SaveLoad
{
    uint8_t pad20[0xbf78];
    Entry* entries; // +0xbf98
    uint8_t padbfa0[0x8];
    uint32_t count; // +0xbfa8
};

struct StackObj20
{
    void* vptr; // +0x0
    const char* text; // +0x8
};

struct StackObj30
{
    void* data[2];
};

extern unsigned char DAT_142d8dce0[];
extern "C" int FUN_140466520(void*, unsigned __int64);
void FUN_14270a120(void*) throw();
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_14270a140(void*);

static inline bool WriteInt(Storage* storage, int& value)
{
    int err;
    if (storage->m18 == 0 || storage->m10 == 0)
    {
        err = storage->s5(4, &value);
    }
    else
    {
        err = FUN_140466520(storage, 4);
        if (err == 0)
        {
            StreamBuf* buf = storage->m10;
            buf->cur[0] = value;
            (&buf->cur)[0] = (int*)((uint8_t*)buf->cur + 4);
        }
    }
    return err == 0;
}

static inline bool WritePtr(Storage* storage, void*& p)
{
    int err;
    if (storage->m18 == 0 || storage->m10 == 0)
    {
        err = storage->s5(8, &p);
    }
    else
    {
        err = FUN_140466520(storage, 8);
        if (err == 0)
        {
            StreamBuf* buf = storage->m10;
            *(void**)buf->cur = p;
            buf->cur = (int*)((uint8_t*)buf->cur + 8);
        }
    }
    return err == 0;
}

static inline bool WriteField(VM* vm, Storage* storage, unsigned int i, int& value)
{
    value = *(int*)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4) + 8);
    return WriteInt(storage, value);
}

static __forceinline bool DoSave(VM* vm, Storage* storage)
{
    int value = (int)vm->count;
    bool ok = WriteInt(storage, value);
    for (unsigned int i = 0; i < vm->count; i++)
    {
        if (!ok)
            break;
        void* entryObj = *(void**)((uint8_t*)vm->entries + (((unsigned __int64)i) << 4));
        void* p = vm->l8(entryObj);
        ok = WritePtr(storage, p) && WriteField(vm, storage, i, value);
    }
    if (!ok)
    {
        StackObj20 message;
        StackObj30 fixedString;
        FUN_14270a120(&message);
        message.vptr = DAT_142d8dce0;
        message.text = "Failed to write queued unbind array to save game";
        FUN_141b41ca0(&fixedString);
        vm->v61(&message, 2);
        FUN_141b41e60(&fixedString);
        FUN_14270a140(&message);
    }
    return ok;
}

bool FUN_142749ac0(VM* vm, Storage* storage)
{
    return DoSave(vm, storage);
}
}   // namespace f4m_142749ac0

// @f4 0x142749f90
namespace f4m_142749f90 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one (by value: the map names Write<unsigned int>(unsigned int) 0x1404447e0).
    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace BSScript
{
namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine; only the pending latent returns are used here)
class VirtualMachine
{
public:
    struct PendingLatentReturn;

    bool SavePendingLatentReturns(BSStorage& arStorage) const;

    unsigned char unk0000[0xbdd0];   // 0x0000-0xbdcf, not used here
    BSTArray<std::unique_ptr<PendingLatentReturn> > PendingLatentReturns;   // 0xbdd0
};
}
}

// src: PC_PDB_2019 (<lambda_7749ac3992c77a9bda53d67a638dc77c>, BSScriptInternalVirtualMachine.cpp: saves one pending latent
// return; its operator() is 0x14274e100)
struct lambda_7749ac3992c77a9bda53d67a638dc77c
{
    bool& bSuccess;                                       // 0x00
    BSStorage& arStorage;                                 // 0x08
    const BSScript::Internal::VirtualMachine* pThis;      // 0x10

    BSContainer::ForEachResult operator()(const std::unique_ptr<BSScript::Internal::VirtualMachine::PendingLatentReturn>& arpReturn) const;
};

// src: PC_PDB_2019 0x142749f90
bool BSScript::Internal::VirtualMachine::SavePendingLatentReturns(BSStorage& arStorage) const
{
    unsigned int retVal = 0;
    for (BSTArray<std::unique_ptr<PendingLatentReturn> >::const_iterator it = PendingLatentReturns.begin(), itEnd = PendingLatentReturns.end(); it != itEnd; ++it)
    {
        if (*it)
            ++retVal;
    }

    bool bSuccess = arStorage.Write(retVal) == BSStorageDefs::kSuccess;
    if (bSuccess && retVal)
    {
        const lambda_7749ac3992c77a9bda53d67a638dc77c kSave = { bSuccess, arStorage, this };
        PendingLatentReturns.ForEach(kSave);
    }
    return bSuccess;
}
}   // namespace f4m_142749f90
