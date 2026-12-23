// src/f4staging/f4blk_141db0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141dba420
namespace f4m_141dba420 {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    hkStructureLayout(const LayoutRules& rules);
    LayoutRules m_rules;
};

class hkPackfileWriter {
public:
    class AddObjectListener;
    struct Options {
        Options() : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0) {}
        hkUint32 m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<hkUint16> m_truePredicates;
    };
};

namespace hkSerializeUtil {
enum SaveOptionBits { SAVE_DEFAULT = 0 };
struct SaveOptions : public hkFlags<SaveOptionBits, int> {
    SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
};
hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
    const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener = 0,
    SaveOptions options = SAVE_DEFAULT);
}

class NiBinaryStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
    unsigned __int64 uiAbsoluteCurrentPos;
    void Write(const void* apBuffer, unsigned int auiBytes) { uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes); }
};

class NiStream {
public:
    unsigned char pad00[0x3a0];
    NiBinaryStream* pOstr;
};

extern unsigned int DAT_1465442c0;
extern const hkStructureLayout::LayoutRules DAT_142dca2b0;
extern const hkStructureLayout::LayoutRules DAT_142dca310;
extern const hkStructureLayout::LayoutRules DAT_142dca2b8;

static __forceinline hkStructureLayout MakeLayout(const hkStructureLayout::LayoutRules& arRules)
{
    hkStructureLayout layout(arRules);
    return layout;
}

namespace bhkStream {
unsigned int SaveBinary(NiStream& arStream, const void* apData, const hkClass& arClass);
}

// src: PC_PDB_2019 0x141dba420
unsigned int bhkStream::SaveBinary(NiStream& arStream, const void* apData, const hkClass& arClass)
{
    unsigned int uitotalSize = 0;
    if (apData) {
        unsigned int uisizeOfPackfile = 0;
        hkPackfileWriter::Options opt;
        switch (DAT_1465442c0) {
        case 1: opt.m_layout = MakeLayout(DAT_142dca2b0); break;
        case 2: opt.m_layout = MakeLayout(DAT_142dca310); break;
        default: opt.m_layout = MakeLayout(DAT_142dca2b8); break;
        }
        hkArray<char> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);
        hkSerializeUtil::savePackfile(apData, arClass, out.getStreamWriter(), opt);
        uisizeOfPackfile = tempPackfileBuffer.getSize();
        arStream.pOstr->Write(&uisizeOfPackfile, 4);
        uitotalSize += 4;
        if (uisizeOfPackfile) {
            arStream.pOstr->Write(tempPackfileBuffer.begin(), uisizeOfPackfile);
            uitotalSize += uisizeOfPackfile;
        }
    } else {
        arStream.pOstr->Write(&uitotalSize, 4);
        uitotalSize += 4;
    }
    return uitotalSize;
}
}   // namespace f4m_141dba420

// @f4 0x141dba610
namespace f4m_141dba610 {
// src: PC_PDB_2019 0x141dba610

template<class T0, int V1> class BSTSmallArray;
template<class T0> class NiPointer;
template<class T0> class NiTLargeObjectArray;
template<class T0> class NiTNewInterface;
template<class T0, class T1> class NiTLargeArray;
template<class T0> class NiTLargePrimitiveArray;
template<class T0> class NiTMallocInterface;
template<class T0, class T1> class NiTPointerMap;
template<class T0> class NiTPointerAllocator;
template<class T0, class T1, class T2> class NiTMapBase;
template<class T0, class T1> class NiTMapItem;
class BSPointerAllocator;
struct BSStreamHeader;
class NiBinaryStream;
class NiObject;
class NiObjectGroup;
class NiSearchPath;
class NiStream;
class hkClass;
class hkClassEnum;
class hkCustomAttributes;
class hkObjectResource;
class hkClassNameRegistry;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;
class hkTypeInfo;

struct BSStreamHeader
{
    unsigned int uiVersion;
    char pAuthor[64];
    char pProcessScript[64];
    char pExportScript[64];
    char pMaxFilePath[260];
};

template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];
};

template<> class BSTSmallArray<NiObjectGroup*, 4> : public BSTArray<NiObjectGroup*, BSTSmallArrayHeapAllocator<32> >
{
public:
};

template<> class NiPointer<NiObject>
{
public:
    NiObject* m_pObject;
};

template<> class NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >
{
public:
    virtual ~NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >();
    BSFixedString* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTNewInterface<BSFixedString>
{
public:
};

template<> class NiTLargeObjectArray<BSFixedString> : public NiTLargeArray<BSFixedString, NiTNewInterface<BSFixedString> >
{
public:
};

template<> class NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >
{
public:
    virtual ~NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >();
    NiPointer<NiObject>* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTNewInterface<NiPointer<NiObject> >
{
public:
};

template<> class NiTLargeObjectArray<NiPointer<NiObject> > : public NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > >
{
public:
};

template<> class NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >
{
public:
    virtual ~NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >();
    unsigned int* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<> class NiTMallocInterface<unsigned int>
{
public:
};

template<> class NiTLargePrimitiveArray<unsigned int> : public NiTLargeArray<unsigned int, NiTMallocInterface<unsigned int> >
{
public:
};

class BSPointerAllocator
{
public:
};

template<> class NiTPointerAllocator<unsigned __int64> : public BSPointerAllocator
{
public:
};

template<> class NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>
{
public:
    struct AntiBloatAllocator : public NiTPointerAllocator<unsigned __int64>
    {
        unsigned int m_uiCount;
    };
    virtual ~NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>();
    unsigned int m_uiHashSize;
    NiTMapItem<NiObject const*, unsigned int>** m_ppkHashTable;
    AntiBloatAllocator m_kAllocator;
};

template<> class NiTPointerMap<NiObject const*, unsigned int> : public NiTMapBase<NiTPointerAllocator<unsigned __int64>, NiObject const*, unsigned int>
{
public:
};

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(__int64 iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(void* kInfo);
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    inline unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);
    virtual bool Load(char const* pcFileName);
    virtual bool Save(NiBinaryStream* pkOstr);
    virtual bool Save(char*& apcBuffer, unsigned __int64& auiBufferSize);
    virtual bool Save(char const* pcFileName);
    virtual bool RegisterFixedString(BSFixedString const& kString);
    virtual bool RegisterSaveObject(NiObject* pkObject);
    virtual void ChangeObject(NiObject* pkNewObject);
    virtual unsigned int GetLinkIDFromObject(NiObject const* pkObject) const;
    virtual void SaveLinkID(NiObject const* pkObject);
protected:
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();
    virtual void RegisterObjects();
    virtual void LoadTopLevelObjects();
    virtual void SaveTopLevelObjects();
    virtual bool LoadObject();
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64 auiStartOffset);
    virtual bool LoadObjectSizeTable();
public:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTPointerMap<NiObject const*, unsigned int> m_kRegisterMap;
    unsigned short m_usNiAVObjectFlags;
    unsigned short m_usNiTimeControllerFlags;
    unsigned short m_usNiPropertyFlags;
    unsigned short StreamFlags;
    unsigned int m_uiLoad;
    unsigned int m_uiLink;
    unsigned int m_uiPostLink;
    char m_acLastLoadedRTTI[260];
    unsigned int m_uiLastError;
    char m_acLastErrorMessage[260];
    char m_acFilePath[260];
};

class hkClass
{
public:
    enum FlagValues {};
    char const* getName() const;
    const char* m_name;
    const hkClass* m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const hkClassEnum* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
    const void* m_defaults;
    const hkCustomAttributes* m_attributes;
    hkFlags<hkClass::FlagValues, unsigned int> m_flags;
    int m_describedVersion;
};

// src: hk2014_1_0_r1 Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
    __forceinline T* begin() { return m_data.val(); }
protected:
    __forceinline hkFixedArray() {}
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size.val());
    }
};

// src: hk2014_1_0_r1 Common/Serialize/Resource/hkResource.h
class hkResource : public hkReferencedObject
{
public:
    struct Export;
    struct Import;
    virtual const char* getName() const = 0;
    virtual ~hkResource() {}
    virtual void callDestructors() {}
    virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const = 0;
    virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;
    virtual const char* getContentsTypeName() const = 0;
};

// src: hk2014_1_0_r1 Common/Serialize/Resource/hkObjectResource.h
class hkObjectResource : public hkResource
{
public:
    virtual ~hkObjectResource();
    virtual void* stealContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry);
};

// src: hk2014_1_0_r1 Common/Serialize/Util/hkBuiltinTypeRegistry.h
class hkBuiltinTypeRegistry : public hkReferencedObject
{
public:
    virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
    inline hkTypeInfoRegistry* getLoadedObjectRegistry() { return getTypeInfoRegistry(); }
};
extern hkBuiltinTypeRegistry* DAT_145b02b90;

// src: hk2014_1_0_r1 Common/Serialize/Util/hkSerializeUtil.h
namespace hkSerializeUtil
{
    struct ErrorDetails
    {
        ErrorDetails() : id(ERRORID_NONE) {}
        enum ErrorID
        {
            ERRORID_NONE,
            ERRORID_READ_FAILED,
            ERRORID_UNSUPPORTED_FORMAT,
            ERRORID_PACKFILE_PLATFORM,
            ERRORID_VERSIONING_FAILED,
            ERRORID_NONHEAP_OBJECT,
            ERRORID_LOAD_FAILED,
            ERRORID_DEPRECATED_NOT_INITIALIZED,
            ERRORID_MAX_ID
        };
        hkEnum<ErrorID, int> id;
        hkStringPtr defaultMessage;
    };

    enum LoadOptionBits
    {
        LOAD_DEFAULT = 0x00,
        LOAD_FAIL_IF_VERSIONING = 0x01,
        LOAD_FORCED = 0x02
    };

    struct LoadOptions : public hkFlags<LoadOptionBits, int>
    {
        LoadOptions(LoadOptionBits b = LOAD_DEFAULT)
            : hkFlags<LoadOptionBits, int>(b), m_classNameReg(0), m_typeInfoReg(0) {}
        const hkClassNameRegistry* m_classNameReg;
        const hkTypeInfoRegistry* m_typeInfoReg;
    };

    hkObjectResource* loadOnHeap(const void* buf, int buflen, ErrorDetails* errorOut = 0, LoadOptions options = LOAD_DEFAULT);
}

extern __declspec(thread) int DAT_146a8c9c0;

struct AllocationTagScope
{
    int previous;
    AllocationTagScope(int tag)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

namespace bhkStream
{
    unsigned int LoadBinary(NiStream& arStream, void*& arpData, const hkClass& arClass)
    {
        AllocationTagScope tagScope(0x32);
        unsigned int uisizeOfPackfile = 0;
        arStream.m_pkIstr->Read(&uisizeOfPackfile, 4);
        unsigned int uiResult;
        if (uisizeOfPackfile != 0)
        {
            hkLocalBuffer<char> buf(uisizeOfPackfile);
            arStream.m_pkIstr->Read(buf.begin(), uisizeOfPackfile);
            hkSerializeUtil::ErrorDetails err;
            hkRefPtr<hkObjectResource> res;
            res.setAndDontIncrementRefCount(hkSerializeUtil::loadOnHeap(buf.begin(), uisizeOfPackfile, &err));
            if (res)
            {
                arpData = res->stealContentsPointer(arClass.getName(), DAT_145b02b90->getLoadedObjectRegistry());
            }
            uiResult = uisizeOfPackfile + 4;
        }
        else
        {
            uiResult = 4;
        }
        return uiResult;
    }
}
}   // namespace f4m_141dba610

// @f4 0x141dba830
namespace f4m_141dba830 {
class hkStructureLayout {
public:
    struct LayoutRules {
        unsigned char m_bytesInPointer, m_littleEndian, m_reusePaddingOptimization, m_emptyBaseClassOptimization;
    };
    hkStructureLayout();
    hkStructureLayout(const LayoutRules& rules);
    LayoutRules m_rules;
};

class hkPackfileWriter {
public:
    class AddObjectListener;
    struct Options {
        Options() : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0) {}
        hkUint32 m_userTag;
        hkStructureLayout m_layout;
        hkBool m_writeMetaInfo;
        hkBool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<hkUint16> m_truePredicates;
    };
};

namespace hkSerializeUtil {
enum SaveOptionBits { SAVE_DEFAULT = 0 };
struct SaveOptions : public hkFlags<SaveOptionBits, int> {
    SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
};
hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
    const hkPackfileWriter::Options& packFileOptions, hkPackfileWriter::AddObjectListener* userListener = 0,
    SaveOptions options = SAVE_DEFAULT);
}

class NiBinaryStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05();
    virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
    unsigned __int64 uiAbsoluteCurrentPos;
    void Write(const void* apBuffer, unsigned int auiBytes) { uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes); }
};

class hkRootLevelContainer {
public:
    struct NamedVariant;
    hkArray<NamedVariant> m_namedVariants;
};
extern const hkClass& FUN_14174c640();  // hkRootLevelContainer::NamedVariant::staticClass

class NiStream {
public:
    unsigned char pad00[0x3a0];
    NiBinaryStream* pOstr;
};

extern unsigned int DAT_1465442c0;
extern const hkStructureLayout::LayoutRules DAT_142dca2b0;
extern const hkStructureLayout::LayoutRules DAT_142dca310;
extern const hkStructureLayout::LayoutRules DAT_142dca2b8;

static __forceinline hkStructureLayout MakeLayout(const hkStructureLayout::LayoutRules& arRules)
{
    hkStructureLayout layout(arRules);
    return layout;
}

namespace bhkStream {
unsigned int SaveBinary(NiStream& arStream, const hkRootLevelContainer& arRootContainer);
}

// src: PC_PDB_2019 0x141dba830
unsigned int bhkStream::SaveBinary(NiStream& arStream, const hkRootLevelContainer& arRootContainer)
{
    unsigned int uitotalSize = 0;
    if (arRootContainer.m_namedVariants.getSize()) {
        unsigned int uisizeOfPackfile = 0;
        hkPackfileWriter::Options opt;
        switch (DAT_1465442c0) {
        case 1: opt.m_layout = MakeLayout(DAT_142dca2b0); break;
        case 2: opt.m_layout = MakeLayout(DAT_142dca310); break;
        default: opt.m_layout = MakeLayout(DAT_142dca2b8); break;
        }
        hkArray<char> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);
        hkSerializeUtil::savePackfile(&arRootContainer, FUN_14174c640(), out.getStreamWriter(), opt);
        uisizeOfPackfile = tempPackfileBuffer.getSize();
        arStream.pOstr->Write(&uisizeOfPackfile, 4);
        uitotalSize += 4;
        if (uisizeOfPackfile) {
            arStream.pOstr->Write(tempPackfileBuffer.begin(), uisizeOfPackfile);
            uitotalSize += uisizeOfPackfile;
        }
    } else {
        arStream.pOstr->Write(&uitotalSize, 4);
        uitotalSize += 4;
    }
    return uitotalSize;
}
}   // namespace f4m_141dba830

// @f4 0x141dbada0
namespace f4m_141dbada0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern __declspec(thread) int DAT_146a8c9c0;
extern BSFixedString DAT_1465442d8;
extern uint32_t DAT_143853c8c;
extern void* DAT_143853c98;
extern void* DAT_143854ca0;
extern unsigned char DAT_143853c88[];

void FUN_141b10830(uint32_t*, uint64_t, uint32_t);
void* FUN_141dbbbf0(void*, void*);
void FUN_141dd6350(void*);
void* FUN_141dd62b0(void*, const BSFixedString&, uint32_t, bool, uint32_t);
void FUN_141dbc650(void*);

class BSThread;

struct ThreadContextScope
{
    ThreadContextScope(int context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ThreadContextScope() { DAT_146a8c9c0 = saved; }
    int saved;
};

struct ThreadMapLock
{
    void Lock()
    {
        struct { uint32_t v; } count = { 0 };
        while (_InterlockedCompareExchange((long*)&uiLock, 1, 0) != 0) {
            if (count.v < 0x2710) {
                ++count.v;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange((long*)&uiLock, 0);
    }
    volatile long uiLock;
};

extern ThreadMapLock DAT_1465442d4;

class ThreadMemoryRouterPtr
{
public:
    ThreadMemoryRouterPtr() : pPtr(0) {}
    ~ThreadMemoryRouterPtr()
    {
        if (pPtr) {
            long count = _InterlockedDecrement((long*)pPtr);
            if (count == 0) {
                void* router = pPtr;
                FUN_141dd6350(router);
                MemoryManager::Instance().Deallocate(router, false);
            }
        }
    }
    void* pPtr;
};

struct ThreadMemoryRouterValue
{
    ThreadMemoryRouterPtr First;
    uint32_t Second;
};

struct ScatterEntry
{
    const BSThread* key;
    ThreadMemoryRouterValue value;
    ScatterEntry* next;
};

struct NoOpPreviousValueFunctor
{
};

bool FUN_141dbb320(void*, void*, uint32_t, const BSThread* const*, ThreadMemoryRouterValue*, NoOpPreviousValueFunctor*);

static inline bool FindThreadValue(const BSThread* apThread, uint32_t crc, ThreadMemoryRouterPtr& outValue)
{
    ScatterEntry* foundEntry = 0;
    if (DAT_143854ca0 != 0) {
        ScatterEntry* bucket = (ScatterEntry*)((uint8_t*)DAT_143854ca0 + (((uint64_t)(DAT_143853c8c - 1) & crc) << 5));
        if (bucket != 0 && bucket->next != 0) {
            ScatterEntry* sentinel = (ScatterEntry*)DAT_143853c98;
            do {
                if (bucket->key == apThread) {
                    foundEntry = bucket;
                    break;
                }
                bucket = bucket->next;
                if (bucket == 0)
                    break;
            } while (bucket != sentinel);
        }
    }
    bool found = foundEntry != 0;
    if (found) {
        if ((void*)&foundEntry->value.First != (void*)&outValue)
            FUN_141dbbbf0(&outValue, &foundEntry->value.First);
    }
    return found;
}

void FUN_141dbada0(const BSThread* apThread, uint32_t auiSize, uint32_t auiHavokWorkerThreadNumber)
{
    ThreadContextScope context(0x32);
    {
        ThreadMemoryRouterValue entry;
        DAT_1465442d4.Lock();
        uint32_t crcs[2];
        const BSThread* thread = apThread;
        FUN_141b10830(&crcs[0], (uint64_t)thread, 0);
        if (!FindThreadValue(thread, crcs[0], entry.First)) {
            void* router = MemoryManager::Instance().Allocate(0x260, 0, false);
            if (router != 0) {
                router = FUN_141dd62b0(router, DAT_1465442d8, auiSize, true, 3);
                if (router != 0) {
                    _InterlockedIncrement((long*)router);
                    thread = apThread;
                    entry.First.pPtr = router;
                }
            }
            entry.Second = auiHavokWorkerThreadNumber;
            FUN_141b10830(&crcs[1], (uint64_t)thread, 0);
            uint32_t hash = crcs[1];
            NoOpPreviousValueFunctor functor;
            while (!FUN_141dbb320(DAT_143853c88, DAT_143854ca0, hash, &apThread, &entry, &functor)) {
                FUN_141dbc650(DAT_143853c88);
            }
        }
        DAT_1465442d4.Unlock();
    }
}
}   // namespace f4m_141dbada0
