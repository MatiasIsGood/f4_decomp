// src/f4staging/f4blk_141c90000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141c95ac0
namespace f4m_141c95ac0 {
enum MEM_CONTEXT { kTextureContext = 0x40 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

private:
    const char* m_data;
};

namespace BSResource {
enum ErrorCode : int;
enum SeekMode : int;
class Info;
class AsyncStream;

class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info& info);
    virtual ErrorCode DoClone(Stream*& stream) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t position, uint64_t size, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t size, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t position, SeekMode mode, uint64_t& newPosition) const;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(uint64_t position, uint64_t size, unsigned int priority) const;
    virtual ErrorCode DoCreateAsync(AsyncStream*& stream) const;
    virtual unsigned int DoGetReadAlignment() const;
    virtual ErrorCode DoPrefetchAll(unsigned int priority) const;
    virtual bool DoGetName(BSFixedString& name) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> TextureStreamPtr;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

private:
    volatile long m_uiRefCount;
};

class NiTexture : public NiRefObject {
public:
    static unsigned int QLoadLevel();
    static void SetLoadLevel(unsigned int level);
    static NiTexture* Create(const TextureStreamPtr& stream, const char* path, bool defaultFormat,
                             bool streamable, bool allowDeferredLoading);
};

template <class T> class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* m_pObject;
};

namespace BSTextureDB {
struct DBTraits {
    class ArgsType;
    static void Create(TextureStreamPtr& stream, const char* path, const ArgsType& args, NiPointer<NiTexture>& texture);
};

class DBTraits::ArgsType {
public:
    unsigned int GetLoadLevel() const { return loadLevel; }
    bool IsDefaultFormat() const { return defaultFormat; }
    bool IsStreamable() const { return streamable; }
    bool IsDeferredLoadingAllowed() const { return allowDeferredLoading; }

private:
    unsigned int loadLevel;
    uint16_t loadOptions;
    bool defaultFormat;
    bool streamable;
    bool allowDeferredLoading;
};

// src: PC_PDB_2019 0x141c95ac0
void DBTraits::Create(TextureStreamPtr& stream, const char* path, const ArgsType& args, NiPointer<NiTexture>& texture)
{
    AutoMemContext context(kTextureContext, false, __FILE__, __LINE__);
    const unsigned int previousLevel = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(args.GetLoadLevel());
    if (!path || !*path) {
        BSFixedString streamName;
        if (stream->DoGetName(streamName))
            path = streamName.QString();
    }
    texture = NiTexture::Create(stream, path, args.IsDefaultFormat(), args.IsStreamable(), args.IsDeferredLoadingAllowed());
    NiTexture::SetLoadLevel(previousLevel);
}
}
}   // namespace f4m_141c95ac0

// @f4 0x141c95bc0
namespace f4m_141c95bc0 {
// src: PC_PDB_2019 0x141c95bc0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GB_TEXTURE = 0x40
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named
// local; a private stand-in until include/ has it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

protected:
    unsigned int m_uiRefCount;
};

class NiTexture : public NiRefObject
{
};

// src: PDB 1.10.155 (member, assignment and its parameter): takes a reference to the new object before it lets go of
// the old one
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* previous = m_pObject;
        if (previous != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (Destroy and its parameter)
class BSTextureDB
{
public:
    struct DBTraits
    {
        static void Destroy(NiPointer<NiTexture>& arpTexture);
    };
};

// Lets the database's texture go, inside the texture memory context.
void BSTextureDB::DBTraits::Destroy(NiPointer<NiTexture>& arpTexture)
{
    AutoMemContext memContext(MC_GB_TEXTURE, false, __FILE__, __LINE__);
    arpTexture = 0;
}
}   // namespace f4m_141c95bc0

// @f4 0x141c95c70
namespace f4m_141c95c70 {
class NiTexture;
template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSTextureDB {
    struct DBTraits;
}

namespace BSResource {
    struct ID {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;
    };


    struct EntryBase {
        ID NameID;
        volatile long Ctrl;
        void* pStream;
    };

    template <class T, class A> class Entry : public EntryBase {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType(T* apEntry) {
            _InterlockedIncrement(&apEntry->Ctrl);
            pEntry = apEntry;
        }
        ~RHandleType();
    };
}

typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<TextureEntry, 64> ReleaseQueue;
    };
}

extern "C" TextureDB* DAT_1458d0800;

template <>
inline TextureHandle::~RHandleType() {
    TextureEntry* pEntry = this->pEntry;
    if (pEntry) {
        TextureDB* pDB = DAT_1458d0800;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            pDB->ReleaseQueue.Push(pEntry);
    }
}

namespace BSTextureStreamer {
    bool ExistsIn(const BSResource::ID& arID);
}

// BSTextureStreamer::EscalateHandle
void FUN_141caef40(TextureHandle& arHandle);

namespace BSTextureDB {
    struct DBTraits {
        static bool UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority);
    };
}

// src: PC_PDB_2019 0x141c95c70
bool BSTextureDB::DBTraits::UserWaitForEntry(BSResource::EntryBase* apEntry, unsigned int aMaxPriority) {
    bool bExists = BSTextureStreamer::ExistsIn(apEntry->NameID);
    if (bExists) {
        TextureHandle h(static_cast<TextureEntry*>(apEntry));
        FUN_141caef40(h);
    }
    return bExists;
}
}   // namespace f4m_141c95c70

// @f4 0x141c95d60
namespace f4m_141c95d60 {
class MemoryManager;
namespace BSResource {
class IEntryDB;
class Location;
}
namespace BSResource { void GetLocationRoot(BSResource::Location *&, bool); }
namespace BSResource { void RegisterDBForExtension(unsigned int, BSResource::IEntryDB *); }
namespace BSTextureDB { void InitNullTextures(); }
namespace BSTextureDB { void InitSDM(); }
class MemoryManager {
    friend void BSTextureDB::InitSDM();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142e2e090;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0800;
extern uint64_t * DAT_145c0a220;
extern uint64_t * DAT_145edb748;
extern uint8_t DAT_145edb760;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t * FUN_14036d3e0();

uint64_t FUN_141c99400(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141c95d60
void BSTextureDB::InitSDM()
{
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *home_8;

    home_8 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x11);
    BSResource::GetLocationRoot(*(BSResource::Location * *)(&home_8), false);
    if (DAT_1458d0800 == (uint8_t *)0x0) {
        DAT_1458d0800 = (uint8_t *)FUN_141c99400((uint8_t *)&DAT_145edb760);
    }
    *(uint8_t **)(DAT_1458d0800 + 0x100) = home_8;
    BSTextureDB::InitNullTextures();
    v2 = DAT_1458d0800;
    v3 = FUN_14036d3e0();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 4), (BSResource::IEntryDB *)(v2));
    v2 = DAT_1458d0800;
    v3 = FUN_14036d3e0();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 0x10), (BSResource::IEntryDB *)(v2));
    v2 = DAT_1458d0800;
    v3 = FUN_14036d3e0();
    BSResource::RegisterDBForExtension(*(uint32_t *)(v3 + 0x1c), (BSResource::IEntryDB *)(v2));
    if (DAT_145c0a220 == (uint64_t *)0x0) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        uint64_t *p = (uint64_t *)((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
        if (p != (uint64_t *)0x0) {
            *p = (uint64_t)(&DAT_142e2e090);
        }
        DAT_145edb748 = p;
        DAT_145c0a220 = p;
    }
    return;
}
}   // namespace f4m_141c95d60
