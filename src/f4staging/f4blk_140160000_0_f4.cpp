// src/f4staging/f4blk_140160000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401600f0
namespace f4m_1401600f0 {
enum CHUNK_ID
{
    CHUNK_MODL = 0x4c444f4d,
    CHUNK_MODD = 0x44444f4d,
    CHUNK_MODS = 0x44534f4d,
    CHUNK_MODT = 0x54444f4d,
    CHUNK_PNAM = 0x4d414e50
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool GetChunkData(char* apBuffer);

    char pad000[0x2b8];
    unsigned int m_actualChunkSize;     // 0x2b8
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned long long size, unsigned long long alignment);
        ~AutoScrapBuffer();
        void* Get() const { return pBuffer; }
    private:
        void* pBuffer;
    };
};

class BaseFormComponent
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
    virtual void SetModel(const char* apModel);
};

class TESModel : public BaseFormComponent
{
public:
    static void LoadModelChunk(TESModel* apModel, TESFile* apFile);
    static void LoadModelChildDataChunk(TESModel* apModel, TESFile* apFile);

    char pad08[0x2c - 8];
    unsigned char cFlags;               // 0x2c
};

// src: PC_PDB_2019 0x1401600f0
void TESModel::LoadModelChunk(TESModel* apModel, TESFile* apFile)
{
    if (!apFile)
        return;
    if (!apModel)
        return;
    switch (apFile->GetTESChunk())
    {
    case CHUNK_MODD:
    case CHUNK_MODS:
    {
        unsigned char flags;
        apFile->GetChunkData(&flags, 1);
        apModel->cFlags = flags;
        break;
    }
    case CHUNK_MODL:
    case CHUNK_PNAM:
    {
        MemoryManager::AutoScrapBuffer buff(apFile->m_actualChunkSize, 8);
        char* data = (char*)buff.Get();
        apFile->GetChunkData(data);
        apModel->SetModel(data);
        break;
    }
    case CHUNK_MODT:
        LoadModelChildDataChunk(apModel, apFile);
        break;
    }
}
}   // namespace f4m_1401600f0

// @f4 0x140160a20
namespace f4m_140160a20 {
enum IO_TASK_PRIORITY {};
enum MEM_CONTEXT {};
class QueuedChildren;
template<class T> class NiPointer { public: T* m_pObject; };

class IOTask
{
public:
    virtual ~IOTask();

    // Names inferred from scheduling and tree insertion.
    uint64_t scheduleKey;
    IOTask* left;
    IOTask* right;
    IOTask** parentLink;
    uint64_t treeColor;
    long refCount;
    unsigned int uiUnknown34; // meaning unknown
    bool uiUnknown38; // meaning unknown

    void Release(int auiFlags)
    {
        ((void (__fastcall *)(IOTask*, int))(*(void***)this)[0])(this, auiFlags);
    }

    long DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release(1);
        return count;
    }
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();
    MEM_CONTEXT eContext;
    NiPointer<QueuedFile> spParent;
    QueuedChildren* pChildren;
    volatile unsigned int uiState;
};

namespace BSResource {
class IEntryDB
{
public:
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
        unsigned int uiUnknown08; // meaning unknown
        PostFlushNotify* uiUnknown10; // meaning unknown
    };
};
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    unsigned int uiUnknown78; // meaning unknown
    unsigned int uiUnknown7C; // meaning unknown
    bool uiUnknown80; // meaning unknown
};

namespace BSTextureDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }
namespace BSMaterialDB { class QueuedHandles : public BSQueuedResourceCollectionBase {}; }

struct BSTSmartPointerGamebryoRefCount {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRefCount(); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template<class T>
class BSAutoQueuedResourceCollection
{
public:
    typedef BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> Pointer;
    BSAutoQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent)
        : pParent(parent), ePriority(priority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (handles.pPtr)
            handles->QueueMe();
    }
    const Pointer& operator->();

private:
    Pointer handles;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

class TESModel
{
public:
    void QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const;
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>&, unsigned int) const;
    void QueueMaterials(BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles>&) const;
    void QueueAddons(QueuedFile*, unsigned int) const;
};

// src: PC_PDB_2019 0x140160a20
void TESModel::QueueChildData(QueuedFile* apParent, unsigned int auiLoadLevel) const
{
    if (!apParent)
        return;

    BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles> queuedtex(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedtex->uiUnknown80 = false;
    QueueTextures(queuedtex, auiLoadLevel);

    BSAutoQueuedResourceCollection<BSMaterialDB::QueuedHandles> queuedmat(
        static_cast<IO_TASK_PRIORITY>(apParent->scheduleKey >> 56), apParent);
    queuedmat->uiUnknown80 = false;
    QueueMaterials(queuedmat);
    QueueAddons(apParent, auiLoadLevel);
}
}   // namespace f4m_140160a20

// @f4 0x140160c40
namespace f4m_140160c40 {
// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
};

// src: PC_PDB_2019 (class name)
class QueuedFile;

namespace BSResource {
    // src: PC_PDB_2019 (class name)
    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };
}

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static void Release(T* object) { object->DecRefCount(); }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* oldObject = pObject;
        if (object != oldObject) {
            if (object) {
                RefManager::Acquire(object);
            }
            pObject = object;
            if (oldObject) {
                RefManager::Release(oldObject);
            }
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    bool operator!() const { return pObject == 0; }

    T* pObject;
};

namespace BSTextureDB {
    // src: PC_PDB_2019 (class name)
    class QueuedHandles {
    public:
        void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

        // src: PC_PDB_2019 0x141c97a50
        QueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);

        virtual void DeleteThis(uint32_t flags);

        // src: PC_PDB_2019 0x141c97b30
        void AddRequest(const BSResource::ID& arID, bool abAllowSearch, bool abIsCubeMap, uint32_t auiLoadLevel,
                        bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);

        void IncRefCount() { _InterlockedIncrement(&refCount); }
        void DecRefCount()
        {
            uint32_t newRefCount = _InterlockedDecrement(&refCount);
            if (newRefCount == 0) {
                DeleteThis(1);
            }
        }

        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        long refCount;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSAutoQueuedResourceCollection {
public:
    virtual ~BSAutoQueuedResourceCollection();

    // src: PC_PDB_2019 0x1400eb450
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->()
    {
        if (!spQueue) {
            spQueue = new T(ePriority, pParent);
        }
        return spQueue;
    }

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spQueue;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};

// src: PC_PDB_2019 (class name)
class TESModel {
public:
    void QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const;

    uint64_t unk00;
    uint64_t unk08;
    BSResource::ID* pTextures;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t ucNumTextures;
    uint8_t ucNumSRGBTextures;
};

// src: PC_PDB_2019 0x140160c40
void TESModel::QueueTextures(BSAutoQueuedResourceCollection<BSTextureDB::QueuedHandles>& arQueuedTask, uint32_t auiLoadLevel) const
{
    if (ucNumTextures) {
        uint32_t uiFirstSRGB = ucNumTextures - ucNumSRGBTextures;
        for (uint32_t i = 0; i < uiFirstSRGB; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, false, true);
        }
        for (uint32_t i = uiFirstSRGB; i < ucNumTextures; ++i) {
            arQueuedTask->AddRequest(pTextures[i], true, false, auiLoadLevel, false, true, true);
        }
    }
}
}   // namespace f4m_140160c40
