// src/f4staging/f4blk_141310000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <memory>

// @f4 0x14131e200
namespace f4m_14131e200 {
// GameScript::ObjectBindPolicy::ReadQuestFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(unsigned __int64 auiNumBytes, unsigned char* apBuffer) const;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pObject;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sClassName;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetQuestFragment(unsigned int auiFormID, unsigned int auiStage, unsigned int auiLogEntry, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* DAT_1458d3308;

// src: PC_PDB_2019 0x14131e200
void GameScript::ObjectBindPolicy::ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rFragmentSystem = DAT_1458d3308->kFragmentSystem;
    AutoMemContext kContext(0x16);
    unsigned short usCount = 0;
    {
        unsigned short usTmp;
        if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
            usCount = usTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    unsigned int uiStage = 0;
    unsigned int uiLogEntry = 0;
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        unsigned int uiStageTmp;
        if (akStorage.Read(4, (unsigned char*)&uiStageTmp) == 0)
            uiStage = uiStageTmp;
        // __declspec(align(8)): the game gives the log-entry temporary its own 8-byte frame slot
        __declspec(align(8)) unsigned int uiLogTmp;
        if (akStorage.Read(4, (unsigned char*)&uiLogTmp) == 0)
            uiLogEntry = uiLogTmp;
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetQuestFragment(auiFormID, uiStage, uiLogEntry, sobjectName, sfunctionName);
    }
}
}   // namespace f4m_14131e200

// @f4 0x14131e510
namespace f4m_14131e510 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSIntrusiveRefCounted
{
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, int aiWhence) const;
    virtual int Read(uint64_t auiBytes, uint8_t* apBuffer) const;

    template <class T>
    bool ReadValue(T& arValue) const
    {
        return Read(sizeof(T), (uint8_t*)&arValue) == 0;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
class BoundScript
{
public:
    void FUN_1426ff320();

    ~BoundScript() { FUN_1426ff320(); }

    volatile long iRefCount;
    BSFixedString sClassName;
};
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
};
}

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pPtr;
};

namespace BSScript
{
class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
    static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, uint16_t ausHandleVersion,
                              BSTSmartPointer<BoundScript>& apBoundScript);
};
}

namespace GameScript
{
class FragmentSystem
{
public:
    void SetFragmentBoundInfo(uint32_t auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
    void SetTopicInfoBeginFragment(uint32_t auiFormID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
    void SetTopicInfoEndFragment(uint32_t auiFormID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
};
}

class GameVM
{
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem kFragmentSystem;
};

extern GameVM* DAT_1458d3308;

namespace GameScript
{
class ObjectBindPolicy : public BSScript::ObjectBindPolicy
{
private:
    static void ReadFragmentNames(const BSStorage& akStorage, BSFixedString& asObjectName, BSFixedString& asFunctionName)
    {
        MemoryContextScope scope(0x16);
        uint8_t ucunused;
        akStorage.ReadValue(ucunused);
        ReadString(akStorage, asObjectName);
        ReadString(akStorage, asFunctionName);
    }
    void ReadTopicInfoFragmentExtraInfo(uint32_t auiFormID, uint8_t ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter,
                                      uint16_t ausHandleVersion, const BSStorage& akStorage);
};
}

void GameScript::ObjectBindPolicy::ReadTopicInfoFragmentExtraInfo(uint32_t auiFormID, uint8_t ucVersion,
                                                                const BSScript::IHandleReaderWriter& akHandleReaderWriter,
                                                                uint16_t ausHandleVersion, const BSStorage& akStorage)
{
    MemoryContextScope scope(0x16);
    FragmentSystem& rfragmentSystem = DAT_1458d3308->kFragmentSystem;

    uint8_t ucflags = 0;
    uint8_t ucread;
    if (akStorage.ReadValue(ucread))
        ucflags = ucread;

    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rfragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }

    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucflags & 1)
    {
        ReadFragmentNames(akStorage, sobjectName, sfunctionName);
        rfragmentSystem.SetTopicInfoBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucflags & 2)
    {
        ReadFragmentNames(akStorage, sobjectName, sfunctionName);
        rfragmentSystem.SetTopicInfoEndFragment(auiFormID, sobjectName, sfunctionName);
    }
}
}   // namespace f4m_14131e510

// @f4 0x14131e740
namespace f4m_14131e740 {
// GameScript::ObjectBindPolicy::ReadSceneFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(unsigned __int64 auiNumBytes, unsigned char* apBuffer) const;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pObject;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sClassName;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetSceneBeginFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetSceneEndFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetSceneActionFragment(unsigned int auiFormID, unsigned int auiAction, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetScenePhaseBeginFragment(unsigned int auiFormID, unsigned int auiPhase, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetScenePhaseEndFragment(unsigned int auiFormID, unsigned int auiPhase, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* DAT_1458d3308;

// __declspec(align(8)) on the count, entry-index and skipped-byte temporaries: the game gives each its own 8-byte frame slot.
// src: PC_PDB_2019 0x14131e740
void GameScript::ObjectBindPolicy::ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    AutoMemContext kContext(0x16);
    GameScript::FragmentSystem& rFragmentSystem = DAT_1458d3308->kFragmentSystem;
    unsigned char ucFlags = 0;
    {
        unsigned char ucTmp;
        if (akStorage.Read(1, &ucTmp) == 0)
            ucFlags = ucTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucFlags & 1)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetSceneBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 2)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetSceneEndFragment(auiFormID, sobjectName, sfunctionName);
    }
    unsigned short usCount = 0;
    {
        __declspec(align(8)) unsigned short usTmp;
        if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
            usCount = usTmp;
    }
    unsigned char ucType = 0;
    unsigned int uiIndex = 0;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        {
            unsigned char ucTmp;
            if (akStorage.Read(1, &ucTmp) == 0)
                ucType = ucTmp;
        }
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, (unsigned char*)&uiTmp) == 0)
            uiIndex = uiTmp;
        {
            AutoMemContext kReadContext(0x16);
            __declspec(align(8)) unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        switch (ucType)
        {
        case 0:
            rFragmentSystem.SetSceneActionFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        case 1:
            rFragmentSystem.SetScenePhaseBeginFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        case 2:
            rFragmentSystem.SetScenePhaseEndFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        }
    }
}
}   // namespace f4m_14131e740

// @f4 0x14131ea90
namespace f4m_14131ea90 {
// GameScript::ObjectBindPolicy::ReadPackageFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(unsigned __int64 auiNumBytes, unsigned char* apBuffer) const;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pObject;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sClassName;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetPackageBeginFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetPackageEndFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetPackageChangeFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* DAT_1458d3308;

// src: PC_PDB_2019 0x14131ea90
void GameScript::ObjectBindPolicy::ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rFragmentSystem = DAT_1458d3308->kFragmentSystem;
    AutoMemContext kContext(0x16);
    unsigned char ucFlags = 0;
    {
        unsigned char ucTmp;
        if (akStorage.Read(1, &ucTmp) == 0)
            ucFlags = ucTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucFlags & 1)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetPackageBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 2)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetPackageEndFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 4)
    {
        {
            AutoMemContext kReadContext(0x16);
            // __declspec(align(8)): the game gives this skipped byte its own 8-byte frame slot
            __declspec(align(8)) unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetPackageChangeFragment(auiFormID, sobjectName, sfunctionName);
    }
}
}   // namespace f4m_14131ea90

// @f4 0x14131ece0
namespace f4m_14131ece0 {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14131ece0 (GameScript::ObjectBindPolicy::ReadPerkFragmentExtraInfo; the name, the parameters
// and the locals sobjectName, sfunctionName, sautoFragmentObj and pfragmentScript)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (class, the member, the constructor and the destructor)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_BINDING = 0x16
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
        DAT_146a8c9c0 = (uint32_t)memContext;
    }

    void Leave() { DAT_146a8c9c0 = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStorageDefs
{
    class StreamBuffer;

    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum SeekMode
    {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}

// src: PDB 1.10.155 (class, the base, the members, the virtual functions GetSize, GetPosition, Seek, Read and Write)
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(__int64 aiOffset, BSStorageDefs::SeekMode aeMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, unsigned char* apBuffer) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const unsigned char* apBuffer) = 0;

    uint8_t unknown004[0x4];
    std::unique_ptr<BSStorageDefs::StreamBuffer, std::default_delete<BSStorageDefs::StreamBuffer> > upStreamBuffer;
    bool UseStreamBuffer;
    uint8_t unknown019[0x7];
};

// src: PDB 1.10.155 (class, the constructor, the destructor, the assignment and the dereference)
template <class TSmartPointerTarget>
struct BSTSmartPointerIntrusiveRefCount
{
    static TSmartPointerTarget* Acquire(TSmartPointerTarget* apPtr)
    {
        if (apPtr) static_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(TSmartPointerTarget* apPtr)
    {
        if (apPtr && static_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructor, the copy constructor, the destructor, the assignment and the member)
template <class TSmartPointerTarget, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { TRefCountPolicy<TSmartPointerTarget>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { TRefCountPolicy<TSmartPointerTarget>::Release(pPtr); }

    const BSTSmartPointer& operator=(TSmartPointerTarget* apPtr)
    {
        TSmartPointerTarget* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            TRefCountPolicy<TSmartPointerTarget>::Acquire(apPtr);
            pPtr = apPtr;
            TRefCountPolicy<TSmartPointerTarget>::Release(pOldPtr);
        }
        return *this;
    }

    TSmartPointerTarget* pPtr;
};

template <class TMapKey, class TMapValue> class BSTScrapHashMap;

namespace BSScript
{
    // src: PC_PDB_2019 0x1426ff320 (ClearProperties); src: PDB 1.10.155 (class, the base, the members, the destructor)
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        ~BoundScript() { ClearProperties(); }

        static void operator delete(void* apMem)
        {
            if (apMem) MemoryManager::Instance().Deallocate(apMem, false);
        }

        void ClearProperties();

        uint8_t unknown004[0x4];
        BSFixedString sType;

        enum DiffType
        {
            DIFF_ADD = 0,
            DIFF_EDIT = 1,
            DIFF_INHERITED = 2,
            DIFF_DELETE = 3
        };

        DiffType eDiffType : 3;
        unsigned int uiPropertyCount : 29;
    };

    struct IHandleReaderWriter;
    class IVirtualMachine;
    class IVMObjectBindInterface;
    class MergedBoundScript;
    class Object;
    struct Variable;

    // src: PDB 1.10.155 (class, the members, ReadString and ReadBoundInfo with their parameters; the other ranges
    // are gaps named by their offset, the virtual slots are named by their offset)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64) = 0;
        virtual void AddBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearAllBoundInfoImpl() = 0;
        virtual void PostBindObject(unsigned __int64) const = 0;
        virtual unsigned int GetExtraInfoSize(unsigned __int64) const = 0;
        virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter&, BSStorage&) const = 0;
        virtual void ReadExtraInfo(unsigned __int64, unsigned short, const BSScript::IHandleReaderWriter&, const BSStorage&) = 0;
        virtual bool IsIgnoringClear() const = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool) = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSScript::MergedBoundScript&, bool) = 0;
        virtual void ConvertProperties(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable>&, unsigned int&) const = 0;
        virtual void ConvertProperties(unsigned __int64, const BSScript::MergedBoundScript&, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable>&, unsigned int&) const = 0;

    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& arsStr);
        static bool ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                                  BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo);

    public:

        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
        BSSpinLock kAttachedScriptsLock;
        unsigned char unknown020[0x30];
    };
}

namespace BSScript
{
    // src: PDB 1.10.155 (struct, the virtual functions with their parameters)
    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual unsigned short GetHandleVersion() const = 0;
        virtual bool WriteHandle(BSStorage& akStorage, unsigned __int64 auiHandle) const = 0;
        virtual bool ReadHandle(const BSStorage& akStorage, unsigned __int64& auiHandle) const = 0;
        virtual bool ReadHandleNoRemap(const BSStorage& akStorage, unsigned __int64& auiHandle) const = 0;
    };
}

namespace GameScript
{
    // src: PDB 1.10.155 (class GameScript::FragmentSystem: its size and the two methods the row calls; the
    // member range the row never reads is one gap named by its offset)
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& akBoundScript);
        void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

        unsigned char unknown000[0x188];
    };
}

// src: PDB 1.10.155 (class GameVM: its size and the fragment-system member at its offset; the ranges the row
// never reads are gaps named by their offsets)
class GameVM
{
public:
    unsigned char unknown000[0x368];
    GameScript::FragmentSystem kFragmentSystem;
    unsigned char unknown4f0[0x82b8];
};

// The script VM singleton pointer, kept at this address (no shared-map name).
extern GameVM* DAT_1458d3308;

namespace GameScript
{
    // src: PDB 1.10.155 (base, virtual slots, the extra members at their offsets, the size, 0xd8; ranges no member
    // names are gaps named by their offset)
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
        virtual void ObjectNoLongerNeeded(unsigned __int64 aCObjHandle);
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearAllBoundInfoImpl();
        virtual void PostBindObject(unsigned __int64 aCObjHandle) const;
        virtual unsigned int GetExtraInfoSize(unsigned __int64) const;
        virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter&, BSStorage&) const;
        virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle, unsigned short ausHandleVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, const BSStorage& akStorage);
        virtual bool IsIgnoringClear() const;

    public:
        void InitScripts(unsigned __int64 auiCObjHandle);

    private:
        void ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);

    public:
        BSSpinLock kQueueLock;
        bool bResolveCalled;
        bool bIgnoringClear;
        bool bInitialLoadDone;
        unsigned char unknown05b[0x5];
        unsigned char unknown060[0x30];
        unsigned char unknown090[0x18];
        unsigned char unknown0a8[0x30];
    };
}

// src: PC_PDB_2019 0x14131ece0
void GameScript::ObjectBindPolicy::ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rFragmentSystem = DAT_1458d3308->kFragmentSystem;
    AutoMemContext memContext(MC_VM_BINDING, false, __FILE__, __LINE__);
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }

    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    unsigned short usFragmentCount = 0;
    {
        unsigned short usTmp;
        if (akStorage.Read(2, reinterpret_cast<unsigned char*>(&usTmp)) == BSStorageDefs::NONE)
            usFragmentCount = usTmp;
    }
    unsigned int uiEntryID = 0;
    for (unsigned short uiIndex = 0; uiIndex < usFragmentCount; ++uiIndex)
    {
        // The entry identifier read gets its own eight-byte frame slot.
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, reinterpret_cast<unsigned char*>(&uiTmp)) == BSStorageDefs::NONE)
            uiEntryID = uiTmp;

        {
            AutoMemContext aFragmentContext(MC_VM_BINDING, false, __FILE__, __LINE__);
            unsigned char ucSkipped; // the skipped byte: the read's destination, discarded
            akStorage.Read(1, &ucSkipped);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetPerkEntryFragment(auiFormID, uiEntryID, sobjectName, sfunctionName);
    }
}
}   // namespace f4m_14131ece0

// @f4 0x14131ef10
namespace f4m_14131ef10 {
// GameScript::ObjectBindPolicy::ReadTerminalFragmentExtraInfo.
// Builds on the frame and call map of an earlier contributor's best_1 (server best attempt, 2026-12-03).

extern __declspec(thread) int DAT_146a8c9c0;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~AutoMemContext() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(unsigned __int64 auiNumBytes, unsigned char* apBuffer) const;   // +0x20
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pObject;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sClassName;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetTerminalMenuItemFragment(unsigned int auiFormID, unsigned int auiIndex, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* DAT_1458d3308;

// src: PC_PDB_2019 0x14131ef10
void GameScript::ObjectBindPolicy::ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameVM* pVM = DAT_1458d3308;
    AutoMemContext kContext(0x16);
    BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
    ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
    pVM->kFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    unsigned short usCount = 0;
    unsigned short usTmp;
    if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
        usCount = usTmp;
    unsigned int uiIndex = 0;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        // __declspec(align(8)): the game gives the entry-index temporary its own 8-byte frame slot
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, (unsigned char*)&uiTmp) == 0)
            uiIndex = uiTmp;
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        pVM->kFragmentSystem.SetTerminalMenuItemFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
    }
}
}   // namespace f4m_14131ef10
