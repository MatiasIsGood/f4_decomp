// src/f4staging/f4blk_1402c0000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>
#include <stdlib.h>

// @f4 0x1402ceb60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1402ceb60 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BGSSoundDescriptorForm;
class BSISoundOutputModel;
class BSISoundCategory;

namespace BSStringPool
{
    class Entry;
}

// the function-local static `empty` of BSFixedString::QEmptyString (src: PDB 1.10.155), read through placeholders: its init guard (public ??_B?1??QEmptyString@BSFixedString@@SAAEBV1@XZ@51),
// its dynamic atexit destructor (the function QEmptyString::`2'::`dynamic atexit destructor for 'empty'; the shared map names this stub under BSShaderDataEmptyPath) and its storage
// (public ?empty@?1??QEmptyString@BSFixedString@@SAAEBV2@XZ@4V2@A)
extern unsigned int DAT_1458d4178;      // the init guard
extern "C" void DAT_142b57d10();       // the atexit destructor
class BSFixedString;
extern BSFixedString DAT_1458d4170;     // the storage

// src: PC_PDB_2019 0x141b41d40, 0x141b41fe0; src: PDB 1.10.155 (member, the constructor, the destructor, QString and QEmptyString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

    static const BSFixedString& QEmptyString()
    {
        if (!(DAT_1458d4178 & 1))
        {
            DAT_1458d4178 |= 1;
            ::new (static_cast<void*>(&DAT_1458d4170)) BSFixedString("");
            atexit(DAT_142b57d10);
        }
        return DAT_1458d4170;
    }

    BSStringPool::Entry* pData;
};

namespace BSResource
{
    // src: PDB 1.10.155 (struct FileID: the file identifier members and size, 0x8; the assignment)
    struct FileID
    {
        unsigned __int64 QFileAndExt() const
        {
            return static_cast<unsigned __int64>(uiFile) | (static_cast<unsigned __int64>(uiExt) << 32);
        }

        void SetFileAndExt(unsigned __int64 aulFileAndExt)
        {
            uiFile = static_cast<unsigned int>(aulFileAndExt);
            uiExt = static_cast<unsigned int>(aulFileAndExt >> 32);
        }

        const FileID& operator=(const FileID& aRhs)
        {
            uiFile = aRhs.uiFile;
            uiExt = aRhs.uiExt;
            return *this;
        }

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PC_PDB_2019 0x141b6f0e0; src: PDB 1.10.155 (struct ID: the base and dir member and the size, 0xc; the assignment)
    struct ID : public FileID
    {
        ID(const char* apPath);

        const ID& operator=(const ID& aRhs)
        {
            uiDir = aRhs.uiDir;
            SetFileAndExt(aRhs.QFileAndExt());
            return *this;
        }

        unsigned int uiDir;
    };
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSAudioMonitor
{
    // src: PDB 1.10.155 (class Request: the members and the size, 0x8)
    class Request
    {
    public:
        float fSendLevel;
        unsigned short usMonitorID;
        unsigned char unknown006[2];
    };
}

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (struct template BSTSmallArrayHeapAllocator: the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArray: the protected allocator base, the array base, the constructors, the destructor,
// Clear, operator[], Add, AddUninitialized and ConstructDefaultItems)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    unsigned int Add()
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            ConstructDefaultItems(uiIndex, 1);
        return uiIndex;
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = Add();
        (*this)[uiIndex] = arItem;
        return uiIndex;
    }

    template <class TDestElement, class TDestAllocator>
    bool CopyTo(BSTArray<TDestElement, TDestAllocator>& arDestArray) const;

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (class template BSScrapArray: base and constructors)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
};

// src: PDB 1.10.155 (class template BSTSmallArray: the base and the default constructor)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class BSISoundDescriptor: the nested types, the virtual slots, Resolve and the size, 0x8)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData
    {
        unsigned int uiTypeID;
        unsigned char unknown004[4];
        void* pPayload;
    };

    struct BSIPlaybackCharacteristics;

    struct Resolution
    {
        Resolution()
            : File(BSFixedString::QEmptyString().QString()), uiSourceID(0), uiAlternateID(0), uiFlags(0), pPlayback(0), pOutput(0),
              pCategory(0)
        {
        }

        Resolution(const Resolution& arOther);

        void CopyTo(Resolution& arkOther) const
        {
            arkOther.File = File;
            arkOther.uiSourceID = uiSourceID;
            arkOther.uiAlternateID = uiAlternateID;
            arkOther.uiFlags = uiFlags;
            arkOther.pPlayback = pPlayback;
            arkOther.pOutput = pOutput;
            arkOther.pCategory = pCategory;
            MonitorsA.CopyTo(arkOther.MonitorsA);
        }

        Resolution& operator=(const Resolution& arOther)
        {
            arOther.CopyTo(*this);
            return *this;
        }

        BSResource::ID File;
        unsigned int uiSourceID;
        unsigned int uiAlternateID;
        unsigned int uiFlags;
        const BSIPlaybackCharacteristics* pPlayback;
        const BSISoundOutputModel* pOutput;
        const BSISoundCategory* pCategory;
        BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    };

    virtual ~BSISoundDescriptor();
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const = 0;
    virtual bool DoMultiResolve(BSScrapArray<Resolution>& arResolutionA, ExtraResolutionData* apData) const = 0;
    virtual bool DoAudibilityTest(float afDistance) const = 0;
    virtual bool DoGetMultiResolves() const = 0;

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const
    {
        return DoResolve(arResolution, afDistance, apData);
    }
};

// src: PDB 1.10.155 (bases)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSCompoundSoundDef::DoMultiResolve.
// src: PDB 1.10.155 (the lambda type and its captures)
class lambda_9a949e21a00a02c892d18425be3d9c13
{
public:
    BSISoundDescriptor::ExtraResolutionData*& apData;
    BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA;
    bool& bresult;

    BSContainer::ForEachResult operator()(BGSSoundDescriptorForm* apDesc) const;
};

// src: PDB 1.10.155 0x1402ceb60
BSContainer::ForEachResult lambda_9a949e21a00a02c892d18425be3d9c13::operator()(BGSSoundDescriptorForm* apDesc) const
{
    BSISoundDescriptor::Resolution res;
    if (apDesc->Resolve(res, 0.0f, apData))
    {
        arResolutionA[arResolutionA.Add()] = res;
        bresult = true;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1402ceb60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
