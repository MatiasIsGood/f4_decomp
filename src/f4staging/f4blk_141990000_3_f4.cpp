// src/f4staging/f4blk_141990000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141993100
namespace f4m_141993100 {
class hkMemoryAllocator;

extern "C" {
    extern unsigned long DAT_145b02960;
    extern hkMemoryAllocator DAT_14382a4d0;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

class hkbAnimationBindingSet;

class hkMemoryAllocator
{
public:
    virtual void* reserve0() = 0;
    virtual void* allocate(int size) = 0;
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class OPS>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& allocator, K key, V value);
};

class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    char padding[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buffer, int bufferSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

struct hkThreadMemory
{
    char padding[0x58];
    hkMemoryAllocator* allocator;
};

class hkbProjectAssetManager
{
    struct CharacterInfo
    {
        char padding[24];
    };

    struct AnimationBindingSetInfo
    {
        void* characterData;
        int characterCount;
        unsigned int characterCapacity;
        CharacterInfo* characterInfo;
    };

    AnimationBindingSetInfo* getAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet);
    AnimationBindingSetInfo* accessAnimationBindingSetInfo(hkbAnimationBindingSet* animationBindingSet,
                                                           CharacterInfo* characterInfo);

    char padding[0x58];
    hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t> > m_animationBindingSetInfos;
};

// src: PC_PDB_2019 0x141993100
hkbProjectAssetManager::AnimationBindingSetInfo* hkbProjectAssetManager::accessAnimationBindingSetInfo(
    hkbAnimationBindingSet* animationBindingSet, CharacterInfo* characterInfo)
{
    if (animationBindingSet == nullptr || characterInfo == nullptr)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, 0x200);
        ostr << "Invalid function input.";
        if (hkError::messageError(0x28958f25, assertBuf, "Utils\\hkbProjectAssetManager.cpp", 0x3f0) != 0)
        {
            __debugbreak();
        }
        return nullptr;
    }

    AnimationBindingSetInfo* info = getAnimationBindingSetInfo(animationBindingSet);
    if (info == nullptr)
    {
        hkThreadMemory* memory = static_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
        info = static_cast<AnimationBindingSetInfo*>(memory->allocator->allocate(sizeof(AnimationBindingSetInfo)));
        if (info != nullptr)
        {
            info->characterData = nullptr;
            info->characterCount = 0;
            info->characterCapacity = 0x80000000u;
        }
        else
        {
            info = nullptr;
        }
        info->characterInfo = characterInfo;
        m_animationBindingSetInfos.insert(DAT_14382a4d0, reinterpret_cast<uint64_t>(animationBindingSet),
                                          reinterpret_cast<uint64_t>(info));
    }
    return info;
}
}   // namespace f4m_141993100

// @f4 0x1419936c0
namespace f4m_1419936c0 {
// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkbCharacterSetup)
class hkbCharacterSetup : public hkReferencedObject
{
};

// src: Havok (hkbRagdollInterface)
class hkbRagdollInterface : public hkReferencedObject
{
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (hkbProjectAssetManager, Havok/Behavior/Utilities/Utils/hkbProjectAssetManager.cpp)
class hkbProjectAssetManager
{
public:
    // src: PC_PDB_2019 (hkbProjectAssetManager::CharacterInfo)
    struct CharacterInfo
    {
        ~CharacterInfo();

        hkRefPtr<hkbCharacterSetup> m_characterSetup;        // 00
        hkRefPtr<hkbRagdollInterface> m_ragdollInterface;    // 08
        hkStringPtr m_projectName;                           // 10
    };
};

// src: PC_PDB_2019 0x1419936c0
// Releases the project name, then the ragdoll interface and character setup references.
hkbProjectAssetManager::CharacterInfo::~CharacterInfo()
{
}
}   // namespace f4m_1419936c0
