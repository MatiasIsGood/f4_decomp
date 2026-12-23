// src/f4staging/f4blk_141ae0000_0_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141ae0280
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ae0280 {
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

// src: PC_PDB_2019 (BSGameSound: its flags at 0x94 and its descriptor's ID at 0x9c)
class BSGameSound
{
public:
    virtual ~BSGameSound();

    void GetEmitterPosition(NiPoint3& arPosition) const;
    void CalcInitialFrequency();
    void Stop(bool abImmediate);
    void UpdateAfterResolve() { DoUpdateAfterResolve(); }

protected:
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void DoUpdateAfterResolve();   // slot 14

public:
    char cData08[0x8c];
    unsigned int uiFlags;          // 0x94
    char cData98[0x4];
    unsigned int uiDescriptorID;   // 0x9c
};

// src: PC_PDB_2019 (BSAudio: the platform audio)
class BSAudio
{
public:
    const NiPoint3& FUN_141aee410();   // BSAudio::GetListenerFront: the listener vector the distance is measured from
};

extern BSAudio* DAT_145b0d210;   // BSAudio::_tPlatformInstanceS, the platform audio

void FUN_141ad3c30(BSGameSound* apSound, const BSISoundDescriptor::Resolution& arResolution);   // (anon)::ApplyResolutionToGameSound

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace
{
// The functor BSAudioManager::ProcessMessage passes to the sound map: it resolves the playing sounds of a descriptor
// again, for their distance from the listener, and stops the ones that no longer resolve.
// src: PC_PDB_2019 (`anonymous namespace'::SourceInvalidator)
class SourceInvalidator
{
public:
    BSContainer::ForEachResult operator()(const unsigned int&, BSGameSound* apSound) const;

    const BSISoundDescriptor& rDescriptor;
    unsigned int uiDescriptorID;
};

// src: PC_PDB_2019 0x141ae0280
BSContainer::ForEachResult SourceInvalidator::operator()(const unsigned int&, BSGameSound* apSound) const
{
    if (apSound && apSound->uiDescriptorID == uiDescriptorID)
    {
        NiPoint3 kemitterPos;
        apSound->GetEmitterPosition(kemitterPos);
        const NiPoint3& rListener = DAT_145b0d210->FUN_141aee410();
        const float fDX = kemitterPos.x - rListener.x;
        const float fDY = kemitterPos.y - rListener.y;
        const float fDZ = kemitterPos.z - rListener.z;
        const float fDistance = sqrtf(fDX * fDX + fDY * fDY + fDZ * fDZ);
        BSISoundDescriptor::Resolution res;
        if (rDescriptor.Resolve(res, fDistance, 0))
        {
            FUN_141ad3c30(apSound, res);
            apSound->CalcInitialFrequency();
            apSound->UpdateAfterResolve();
        }
        else
        {
            apSound->uiFlags |= 0x10;
            apSound->Stop(false);
        }
    }
    return BSContainer::Continue;
}
}
}   // namespace f4m_141ae0280
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
