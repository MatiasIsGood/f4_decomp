// src/f4staging/f4blk_141ac0000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x141acd290
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141acd290 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

extern unsigned int DAT_1458d4178;      // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void FUN_142b57d10();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: the hashed file, extension and directory)
    struct ID
    {
        ID(const char* apPath);

        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace BSAudioMonitor
{
    class Request;
}

class BSGameSound;

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    // The sound a descriptor resolves to.  src: PC_PDB_2019 (BSISoundDescriptor::Resolution, 88 bytes)
    struct Resolution
    {
        Resolution() : kID(QEmptyString().QString()), uiValue0C(0), uiValue10(0), uiFlags(0), pData18(0), pData20(0), pData28(0) {}

        BSResource::ID kID;                                                                   // 0x00
        unsigned int uiValue0C;                                                               // 0x0c
        unsigned int uiValue10;                                                               // 0x10
        unsigned int uiFlags;                                                                 // 0x14
        void* pData18;                                                                        // 0x18
        void* pData20;                                                                        // 0x20
        void* pData28;                                                                        // 0x28
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > kRequests;          // 0x30
    };

    virtual ~BSISoundDescriptor();

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const { return DoResolve(arResolution, afDistance, apData); }

protected:
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const;   // slot 1
};

// src: PC_PDB_2019 (BSGameSound: its handle ID at 0x90 and flags at 0x94)
class BSGameSound
{
public:
    char cData00[0x90];
    unsigned int uiID;      // 0x90
    unsigned int uiFlags;   // 0x94
};

// src: PC_PDB_2019 (BSAudio: the platform audio; slots 3 and 4 make and free a game sound)
class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual BSGameSound* CreateSound(const BSISoundDescriptor::Resolution& arResolution);   // slot 3
    virtual void DestroySound(BSGameSound* apSound);                                       // slot 4
};

extern BSAudio* DAT_145b0d210;   // BSAudio::_tPlatformInstanceS, the platform audio
extern long DAT_145b0d218;       // uiNextID, the last sound ID handed out

void FUN_141ad3c30(BSGameSound* apSound, const BSISoundDescriptor::Resolution& arResolution);   // (anon)::ApplyResolutionToGameSound

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);

protected:
    bool Precache(BSGameSound* apSound);
};

// Resolves the descriptor at the distance and precaches the sound it resolves to.
// src: PC_PDB_2019 0x141acd290
void BSAudioManager::PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    BSISoundDescriptor::Resolution res;
    if (arDescriptor.Resolve(res, afDistance, apData))
    {
        const unsigned int uiID = _InterlockedIncrement(&DAT_145b0d218);
        BSGameSound* pSound = DAT_145b0d210->CreateSound(res);
        if (pSound)
        {
            unsigned int uiFlags = res.uiFlags;
            if (auiUsageFlags & 7)
                uiFlags &= ~7u;
            if (auiUsageFlags & 0x3800)
                uiFlags &= ~0x3800u;
            pSound->uiID = uiID;
            pSound->uiFlags = uiFlags | auiUsageFlags;
            FUN_141ad3c30(pSound, res);
            if (!Precache(pSound))
                DAT_145b0d210->DestroySound(pSound);
        }
    }
}
}   // namespace f4m_141acd290
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
