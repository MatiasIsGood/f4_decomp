// src/f4staging/f4blk_141b50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b55000
namespace f4m_141b55000 {
typedef uint64_t vfunc_t(...);

class BSFile;
class NiFile;
class BSFile {
public:
    bool ChangeBufferSize(unsigned __int64 auiNewSize);
    bool Prefetch(unsigned __int64, unsigned __int64, unsigned int);
protected:
    void AllocateBuffer(unsigned __int64);
};
class NiFile {
    friend class BSFile;
public:
    virtual void Seek(__int64, int);
protected:
    bool Flush();
};

extern uint32_t DAT_143846d28;
extern int DAT_142e0f0b0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141b55000
bool BSFile::ChangeBufferSize(unsigned __int64 auiNewSize)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t v2;
    uint64_t v3;

    v3 = (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x58)))(self);
    if (v3 < 0x2800) {
        v3 = 0x2800;
    }
    if (auiNewSize > v3) {
        auiNewSize = v3;
    }
    if (((self[0x1a9] != (uint8_t)0x0) || (v3 = auiNewSize, *(int64_t *)(self + 0x198) != 0)) && (v3 = (uint64_t)DAT_143846d28, auiNewSize > DAT_143846d28)) {
        v3 = auiNewSize;
    }
    if (v3 == *(uint64_t *)(self + 0x10)) {
        return true;
    }
    MemoryContextScope ctx0(0xb);
    if ((self[0x1a9] == (uint8_t)0x0) && (*(int64_t *)(self + 0x198) == 0)) {
        ((NiFile *)((uint8_t *)self))->NiFile::Seek(0, DAT_142e0f0b0);
    }
    else {
        *(uint64_t *)(self + 0x28) = 0;
        *(uint64_t *)(self + 8) = 0;
    }
    ((NiFile *)((uint8_t *)self))->Flush();
    if (((self[0x1a9] != (uint8_t)0x0) || (*(int64_t *)(self + 0x198) != 0)) && (0x400000 < v3)) {
        ((BSFile *)(self))->Prefetch(0, v3, 1);
        v2 = DAT_143846d28;
        if ((uint32_t)v3 < DAT_143846d28) {
            v2 = (uint32_t)v3;
        }
        v3 = (uint64_t)v2;
        if ((*(int64_t *)(self + 0x30) == 0) || (*(uint64_t *)(self + 0x10) < v3)) {
            ((BSFile *)(self))->AllocateBuffer(v3);
        }
    }
    else {
        ((BSFile *)(self))->AllocateBuffer(v3);
    }
    *(uint64_t *)(self + 0x180) = 0;
    return true;
}
}   // namespace f4m_141b55000

// @f4 0x141b55170
namespace f4m_141b55170 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x140003ec0
    void Deallocate(void* memory) { Deallocate(memory, false); }

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // src: PC_PDB_2019 (enum name)
    enum AccessMode {
        kAccessRead = 0,       // src: reasoned name
        kAccessWrite = 1,      // src: reasoned name
        kAccessReadWrite = 2   // src: reasoned name
    };

    // src: PC_PDB_2019 (enum name)
    enum OpenMode {
        kOpenExisting = 0,     // src: reasoned name
        kOpenCreate = 1,       // src: reasoned name
        kOpenAlways = 2        // src: reasoned name
    };

    // src: PC_PDB_2019 0x141b46f50
    BSSystemFile(const char* path, AccessMode access, OpenMode open, bool async, uint64_t blockSize, bool unbuffered);
    // src: PC_PDB_2019 0x141b46fa0
    ~BSSystemFile();
    // src: PC_PDB_2019 0x141b47420
    BSSystemFile& operator=(BSSystemFile& other);

    uint32_t errorCode : 30;  // src: reasoned name
    uint32_t state : 2;       // src: reasoned name
    void* handle;             // src: modding community
};

// src: PC_PDB_2019 (class name)
class BSFile {
public:
    // src: Gamebryo NiFile (enum name)
    enum OpenMode {
        kReadOnly = 0,   // src: modding community
        kWriteOnly = 1,  // src: modding community
        kAppendOnly = 2  // src: modding community
    };

    // src: PC_PDB_2019 0x141b54da0
    virtual ~BSFile();
    // src: PC_PDB_2019 0x141b55170
    virtual bool Open(bool a1, bool a2);

protected:
    // src: PC_PDB_2019 0x141b55e00
    void CheckIsGood();

public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t bufferAllocSize;  // src: modding community
    uint64_t bufferReadSize;   // src: modding community
    uint64_t bufferOffset;     // src: modding community
    char* buffer;              // src: modding community
    BSSystemFile systemFile;   // src: modding community
    uint32_t mode;             // src: modding community
    bool good;                 // src: modding community
    uint8_t unk4D;
    uint16_t unk4E;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    char fileName[260];        // src: modding community
};

// src: PC_PDB_2019 0x141b55170
bool BSFile::Open(bool a1, bool a2)
{
    if (systemFile.errorCode == 0 || systemFile.errorCode == 3) {
        return true;
    }
    bufferReadSize = 0;
    bufferAllocSize = 0;
    if (char* oldBuffer = buffer) {
        MemoryManager::Instance().Deallocate(oldBuffer);
        buffer = 0;
    }
    BSSystemFile::AccessMode access;
    BSSystemFile::OpenMode open;
    switch (mode) {
    case kReadOnly:
        access = BSSystemFile::kAccessRead;
        open = BSSystemFile::kOpenExisting;
        break;
    case kWriteOnly:
        access = BSSystemFile::kAccessReadWrite;
        open = BSSystemFile::kOpenAlways;
        break;
    case kAppendOnly:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenCreate;
        break;
    case 3:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenExisting;
        break;
    default:
        access = BSSystemFile::kAccessWrite;
        open = BSSystemFile::kOpenAlways;
        break;
    }
    BSSystemFile file(fileName, access, open, false, 0, false);
    systemFile = file;
    CheckIsGood();
    return good;
}
}   // namespace f4m_141b55170

// @f4 0x141b55e00
namespace f4m_141b55e00 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141b55e00
{
    explicit ScopedMemoryContext_141b55e00(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141b55e00() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiFile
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
    virtual unsigned __int64 GetDefaultBufferSize();
    unsigned __int64 DiskRead(void* apBuffer, unsigned __int64 auiBytes);

    char pad08[8];
    unsigned __int64 m_uiBufferAllocSize;   // 0x10
    unsigned __int64 m_uiBufferReadSize;    // 0x18
    unsigned __int64 m_uiBufferPos;         // 0x20
    char pad28[8];
    void* m_pBuffer;                        // 0x30
    uint32_t m_eMode;                       // 0x38
    char pad3c[0x4c - 0x3c];
    bool m_bGood;                           // 0x4c
};

class BSFile : public NiFile
{
public:
    void CheckIsGood();
protected:
    void AllocateBuffer(unsigned __int64 auiSize);
};

// src: PC_PDB_2019 0x141b55e00
void BSFile::CheckIsGood()
{
    uint32_t mode = m_eMode & 0x3fffffff;
    if (mode == 0 || mode == 3) {
        m_bGood = true;
        if (m_uiBufferAllocSize > 0 && !m_pBuffer) {
            ScopedMemoryContext_141b55e00 memoryContext(0xb);
            bool bUseDefault = m_uiBufferAllocSize == 0xffffffff;
            if (bUseDefault)
                m_uiBufferAllocSize = GetDefaultBufferSize();
            AllocateBuffer(m_uiBufferAllocSize);
            if (bUseDefault) {
                m_uiBufferReadSize = m_uiBufferAllocSize;
                m_uiBufferPos = 0;
                if (DiskRead(m_pBuffer, m_uiBufferAllocSize) != m_uiBufferAllocSize)
                    m_bGood = false;
            }
        }
    } else {
        m_bGood = false;
    }
}
}   // namespace f4m_141b55e00
