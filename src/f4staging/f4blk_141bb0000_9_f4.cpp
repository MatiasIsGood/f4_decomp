// src/f4staging/f4blk_141bb0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>

// @f4 0x141bb91c0
namespace f4m_141bb91c0 {
class NiObject;
class BSFixedString;

void NiFree(void* ptr);
void ClearResourceBucketChains(void* map);
void FUN_141b10fc0(BSTArrayBase* arrayBase);
void FUN_141b11be0(void* allocator);
void FUN_141b95850(void* array);
void FUN_141bbe410(void* array);

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T>
class NiTNewInterface {
public:
    static void Deallocate(T* array);
};

template <>
inline void NiTNewInterface<BSFixedString>::Deallocate(BSFixedString* array) {
    FUN_141bbe410(array);
}

template <>
inline void NiTNewInterface<NiPointer<NiObject> >::Deallocate(NiPointer<NiObject>* array) {
    FUN_141b95850(array);
}

template <class T>
class NiTMallocInterface {
public:
    static void Deallocate(T* array) {
        NiFree(array);
    }
};

template <class T, class TAlloc>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray() {
        TAlloc::Deallocate(m_pBase);
    }

    T* m_pBase;
    uint32_t m_uiMaxSize;
    uint32_t m_uiESize;
    uint32_t m_uiSize;
    uint32_t m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> > {
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> > {
};

template <class T>
class NiTPointerAllocator {
};

template <class TAllocator, class TKey, class TVal>
class NiTMapBase {
public:
    virtual ~NiTMapBase() {
        RemoveAll();
        NiFree(m_ppkHashTable);
    }

    void RemoveAll() {
        ClearResourceBucketChains(this);
    }

    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
    uint32_t m_uiCount;
};

template <class TKey, class TVal>
class NiTPointerMap : public NiTMapBase<NiTPointerAllocator<size_t>, TKey, TVal> {
public:
    virtual ~NiTPointerMap() {
        this->RemoveAll();
    }
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() {
        return (capacity & 0x80000000) ? static_cast<void*>(localBuffer) : data;
    }

    void Deallocate() {
        FUN_141b11be0(this);
    }

    uint32_t capacity;
    union {
        void* data;
        uint8_t localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray {
public:
    ~BSTArray() {
        if (allocator.GetData()) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class NiStream {
public:
    virtual ~NiStream();
    void FUN_141bb94c0();

    uint32_t m_uiSaveFlags;
    char m_acHeaderAuthor[64];
    char m_acHeaderProcessScript[64];
    char m_acHeaderExportScript[64];
    char m_acHeaderExtra[260];
    BSTArray<void*, BSTSmallArrayHeapAllocator<32> > m_kSmallArray;
    uint32_t m_uiLoadVersion;
    uint32_t m_uiLoadUserVersion;
    char m_acFileName[260];
    uint16_t unk30C;
    uint16_t unk30E;
    void* unk310;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<uint32_t> m_kTopObjects;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kLinkIDs;
    NiTLargeObjectArray<BSFixedString> m_kStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    void* unk3A8;
    NiTPointerMap<const NiObject*, uint32_t> m_kRegisterMap;
};

// src: RTTI
NiStream::~NiStream() {
    delete m_pkIstr;
    delete m_pkOstr;
    FUN_141bb94c0();
}
}   // namespace f4m_141bb91c0

// @f4 0x141bb92f0
namespace f4m_141bb92f0 {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    bool operator==(const NiPointer& object) const { return m_pObject == object.m_pObject; }
    bool operator==(const T* object) const { return m_pObject == object; }
    bool operator!=(const NiPointer& object) const { return m_pObject != object.m_pObject; }
    bool operator!=(const T* object) const { return m_pObject != object; }
    NiPointer& operator=(const NiPointer& other) {
        T* object = other.m_pObject;
        if (m_pObject != object) {
            T* oldObject = m_pObject;
            if (object) object->IncRefCount();
            m_pObject = object;
            if (oldObject) oldObject->DecRefCount();
        }
        return *this;
    }
};
template<class T> inline bool NiTIsEmpty(const T& object) { return object == T(0); }
template<class T> class NiTNewInterface;
template<class T, class Allocator = NiTNewInterface<T> > class NiTLargeArray {
public:
    virtual ~NiTLargeArray();
    T* m_pBase;
    unsigned int m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void SetSize(unsigned int);
    void Add(const T& object) {
        unsigned int index = m_uiSize;
        if (index >= m_uiMaxSize) SetSize(index + m_uiGrowBy);
        if (index >= m_uiSize) {
            m_uiSize = index + 1;
            if (object != 0) ++m_uiESize;
        } else {
            if (object != 0) {
                if (NiTIsEmpty(m_pBase[index])) ++m_uiESize;
            } else {
                if (m_pBase[index] != T(0)) --m_uiESize;
            }
        }
        m_pBase[index] = object;
    }
};
class NiStream {
public:
    void InsertObject(NiObject* pkObject);
    NiTLargeArray<NiPointer<NiObject> >& TopObjects() {
        return *reinterpret_cast<NiTLargeArray<NiPointer<NiObject> >*>(reinterpret_cast<char*>(this) + 0x358);
    }
};
// src: PC_PDB_2019 0x141bb92f0
void NiStream::InsertObject(NiObject* pkObject) {
    TopObjects().Add(pkObject);
}
}   // namespace f4m_141bb92f0

// @f4 0x141bb93c0
namespace f4m_141bb93c0 {
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts and virtual slots of the stand-in types)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
};

// src: PDB 1.10.155 (the class template and its members; template parameter name ours)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) 
    {
        T* pObject = arPtr.m_pObject; // Q14: local pointer
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject; // Q14: stored after the reference is taken
    }
    ~NiPointer()
    {
        T* pObject = m_pObject; // Q14: local pointer
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject);
    NiPointer& operator=(const NiPointer& arPtr)
    {
        T* pNewObject = arPtr.m_pObject;
        T* pOldObject = m_pObject;
        if (pOldObject != pNewObject)
        {
            if (pNewObject)
                pNewObject->IncRefCount();
            m_pObject = pNewObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator==(T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const NiPointer& ptr) const { return m_pObject != ptr.m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

// src: PDB 1.10.155 (the class template, its members and method parameter names; template parameter names ours)
template <class T0, class T1>
class NiTLargeArray
{
public:
    NiTLargeArray(const NiTLargeArray<T0, T1>&);
    NiTLargeArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
    NiTLargeArray<T0, T1>& operator=(const NiTLargeArray<T0, T1>&);

    virtual ~NiTLargeArray();

    unsigned int GetSize() const { return m_uiSize; }
    const T0& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T0 RemoveAt(unsigned int uiIndex);

    T0* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: PDB 1.10.155 (the class template, its base and constructor parameter names; template parameter name ours)
template <class T0>
class NiTLargeObjectArray : public NiTLargeArray<T0, NiTNewInterface<T0> >
{
public:
    NiTLargeObjectArray(unsigned int uiMaxSize, unsigned int uiGrowBy);
};

// src: PC_PDB_2019 0x141bbed70
template <class T0, class T1>
T0 NiTLargeArray<T0, T1>::RemoveAt(unsigned int uiIndex)
{
    if (uiIndex >= m_uiSize)
        return T0(0);

    T0 kElement = GetAt(uiIndex);
    m_pBase[uiIndex] = T0(0);
    if (kElement != T0(0))
        m_uiESize--;
    if (uiIndex == m_uiSize - 1)
        m_uiSize--;
    return kElement;
}

class NiBinaryStream;

// src: PDB 1.10.155 (class, member, method and parameter names, layouts and virtual slots of the stand-in type)
class NiStream
{
public:
    NiStream();

    virtual ~NiStream();
    virtual bool Load(const char* pcFileName);
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);
    virtual bool Load(NiBinaryStream* pkIstr);
    virtual bool Save(const char* pcFileName);
    virtual bool Save(char*& apcBuffer, unsigned __int64& auiBufferSize);
    virtual bool Save(NiBinaryStream* pkOstr);
    virtual bool RegisterFixedString(const class BSFixedString& kString);
    virtual bool RegisterSaveObject(NiObject* pkObject);
    virtual void ChangeObject(NiObject* pkNewObject);
    virtual unsigned int GetLinkIDFromObject(const NiObject* pkObject) const;
    virtual void SaveLinkID(const NiObject* pkObject);
    virtual bool LoadHeader();
    virtual void SaveHeader();
protected:
    virtual bool LoadStream();
    virtual bool SaveStream();
public:
    virtual void RegisterObjects();
protected:
    virtual void LoadTopLevelObjects();
public:
    virtual void SaveTopLevelObjects();
protected:
    virtual bool LoadObject();
public:
    virtual unsigned __int64 PreSaveObjectSizeTable();
    virtual bool SaveObjectSizeTable(unsigned __int64 auiStartOffset);
    virtual bool LoadObjectSizeTable();

    void RemoveObject(NiObject* pkObject);

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    unsigned char unknown378[0x20];
    NiBinaryStream* m_pkIstr;
    unsigned char unknown3a0[0x358];
};

// src: PC_PDB_2019 0x141bb93c0
void NiStream::RemoveObject(NiObject* pkObject)
{
    unsigned int uiSize = m_kTopObjects.GetSize();
    for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
    {
        if (pkObject == m_kTopObjects.GetAt(uiIndex).m_pObject) // Q14: operand order
        {
            m_kTopObjects.RemoveAt(uiIndex);
            break;
        }
    }
}
}   // namespace f4m_141bb93c0

// @f4 0x141bb9540
namespace f4m_141bb9540 {
// src: PC_PDB_2019 0x141b3e530
class NiPath {
public:
    static bool Standardize(char* pcPath);
};

// src: modding community (Gamebryo binary stream interface)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const;
};

// src: modding community (Gamebryo file stream interface)
class NiFile : public NiBinaryStream {
public:
    enum OpenMode { READ_ONLY };

    virtual ~NiFile();
    virtual operator bool() const;
};
class NiObject;
class NiObjectGroup;
class NiSearchPath;

// NiFile factory used to open a binary stream.
// src: reasoned signature (path, mode, and buffer size)
NiFile* FUN_141b405a0(const char* pcFileName, NiFile::OpenMode eMode, size_t stBufferSize);

// src: modding community (Bethesda NIF export metadata)
struct BSStreamHeader {
    unsigned int version;
    char author[64];
    char processScript[64];
    char exportScript[64];
    char maxFilePath[260];
};

// src: modding community (Bethesda small array layout)
template <class T, unsigned int LocalCount>
class BSTSmallArray {
    unsigned int capacityAndLocalFlag;
    union {
        T* heap;
        T local[LocalCount];
    };
    unsigned int size;
};

// src: modding community (Gamebryo large array layout)
template <class T>
class NiTLargeArray {
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

// src: modding community (Gamebryo pointer map layout)
template <class Key, class Value>
class NiTPointerMap {
    struct Item {
        Item* next;
        Key key;
        Value value;
    };

    virtual ~NiTPointerMap();

    unsigned int m_uiHashSize;
    Item** m_ppkHashTable;
    unsigned int m_uiCount;
};

// src: PC_PDB_2019 0x141bb9540
class NiStream {
public:
    virtual ~NiStream();
    virtual bool Load(const char* pcFileName);
    virtual bool Load(char* pcBuffer, size_t stBufferSize);
    virtual bool Load(NiBinaryStream* pkStream);

private:
    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup*, 4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiObject*> m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiObject*> m_kTopObjects;
    NiTLargeArray<const char*> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned int m_uiLinkIndex;
    unsigned int m_uiLinkBlockIndex;
    NiTPointerMap<const NiObject*, unsigned int> m_kRegisterMap;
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

// src: PC_PDB_2019 0x141bb9540
bool NiStream::Load(const char* pcFileName)
{
    char* pcLocalName = m_acFileName;
    strcpy_s(pcLocalName, sizeof(m_acFileName), pcFileName);
    NiPath::Standardize(pcLocalName);

    if (pcLocalName && *pcLocalName) {
        strncpy_s(m_acFilePath, sizeof(m_acFilePath), pcLocalName, sizeof(m_acFilePath) - 1);
        NiPath::Standardize(m_acFilePath);
    } else {
        m_acFilePath[0] = '\0';
    }

    std::unique_ptr<NiFile> file(FUN_141b405a0(pcLocalName, NiFile::READ_ONLY, 32768));
    bool bLoaded = false;
    if (file && *file) {
        bLoaded = Load(file.get());
    } else {
        m_uiLastError = 1;
        strcpy_s(m_acLastErrorMessage, sizeof(m_acLastErrorMessage), "Cannot open file.");
    }

    return bLoaded;
}
}   // namespace f4m_141bb9540

// @f4 0x141bb9770
namespace f4m_141bb9770 {
struct Query {
    char pad[0x20];
    uint64_t value;
    char pad2[0x18];
};

void FUN_141b402c0(Query* q);
void* FUN_141b403c0(Query* q);
void FUN_141b40310(Query* q);

struct Guard {
    Query q;
    Guard() { FUN_141b402c0(&q); }
    ~Guard() { FUN_141b40310(&q); }
};

struct Provider {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual bool Run(Query* query);
};

bool FUN_141bb9770(Provider* provider, void** result, uint64_t* value) {
    Guard g;
    bool ok = provider->Run(&g.q);
    *value = g.q.value;
    *result = FUN_141b403c0(&g.q);
    return ok;
}
}   // namespace f4m_141bb9770

// @f4 0x141bb9a50
namespace f4m_141bb9a50 {
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(BSFixedString&& other);

private:
    const char* m_text;
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
    virtual void GetStatus() = 0;
    virtual void SetStatus() = 0;
    virtual void GetMode() = 0;
    virtual void SetMode() = 0;
    virtual size_t Read(void* buffer, uint32_t byteCount) = 0;

    uint64_t position;
};

class NiStream {
public:
    NiBinaryStream* GetStream() const { return *(NiBinaryStream**)((const char*)this + 0x398); }
    BSFixedString* GetStrings() const { return *(BSFixedString**)((const char*)this + 0x380); }
};

void FUN_141bb9a50(NiStream* self, BSFixedString& out)
{
    uint32_t index;
    NiBinaryStream* stream = self->GetStream();
    size_t bytesRead = stream->Read(&index, 4);
    stream->position += bytesRead;
    if (index == (uint32_t)-1) {
        out = BSFixedString(nullptr);
        return;
    }
    out = self->GetStrings()[index];
}
}   // namespace f4m_141bb9a50

// @f4 0x141bb9b80
namespace f4m_141bb9b80 {
// src: PC_PDB_2019 0x141bb9b80
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

void* NiMalloc(unsigned __int64 stSize);
void NiFree(void* pvMem);

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 uiSize, unsigned __int64 uiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};

class BSFixedString
{
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);
    BSFixedString& operator=(BSFixedString&& kString);
    static const BSFixedString& QEmptyString();

    const char* QString() const;
    unsigned int QLength() const;

    const char* pString;
};

class NiBinaryStream
{
public:
    struct BufferInfo;

    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& kInfo);

    unsigned __int64 Read(void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesRead = DoRead(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }

    unsigned __int64 Write(const void* pvBuffer, unsigned __int64 uiBytes)
    {
        unsigned __int64 uiBytesWritten = DoWrite(pvBuffer, uiBytes);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }

protected:
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned __int64 uiBytes) = 0;
    virtual unsigned __int64 DoWrite(const void* pvBuffer, unsigned __int64 uiBytes) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& kStream, T& kValue)
{
    kStream.Read(&kValue, sizeof(T));
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& kStream, const T& kValue)
{
    kStream.Write(&kValue, sizeof(T));
}

template <class T>
class NiTNewInterface
{
};

template <class T>
class NiTMallocInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    void SetSize(unsigned int uiSize);
    void SetAt(unsigned int uiIndex, const T& element);

    unsigned int GetSize() const { return m_uiSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    T* GetBase() const { return m_pBase; }

protected:
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template <class T>
class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template <class T>
class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    unsigned int uiCapacityAndLocalFlag;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kData;
    unsigned int uiSize;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject;
class NiObjectGroup;
class NiSearchPath;

// Export information written after the NIF header (NiStream::SaveHeader writes the four strings).
struct BSStreamHeader
{
    unsigned int uiVersion;
    char acAuthor[64];
    char acProcessScript[64];
    char acExportScript[64];
    char acMaxFilePath[64];
    char acExtraInfo[196];  // not identified yet
};

class NiStream
{
public:
    virtual ~NiStream();

protected:
    void LoadCStringAsFixedString(BSFixedString& kString);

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
};

void NiStream::LoadCStringAsFixedString(BSFixedString& kString)
{
    int iLength;
    NiStreamLoadBinary(*m_pkIstr, iLength);

    if (iLength >= 1024)
    {
        char* pcString = (char*)NiMalloc(iLength + 1);
        m_pkIstr->Read(pcString, iLength);
        pcString[iLength] = 0;
        kString = BSFixedString(pcString);
        NiFree(pcString);
    }
    else if (iLength > 0)
    {
        char acString[1024];
        m_pkIstr->Read(acString, iLength);
        acString[iLength] = 0;
        kString = BSFixedString(acString);
    }
    else
    {
        kString = BSFixedString::QEmptyString();
    }
}
}   // namespace f4m_141bb9b80

// @f4 0x141bb9d40
namespace f4m_141bb9d40 {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    bool operator==(const NiPointer& other) const { return m_pObject == other.m_pObject; }
    bool operator!=(const NiPointer& other) const { return m_pObject != other.m_pObject; }
    NiPointer& operator=(const NiPointer& other) {
        T* old = m_pObject;
        if (old != other.m_pObject) {
            if (other.m_pObject) other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

extern void FUN_141b96230(void *self, unsigned int uiMaxSize);

template<class T> class NiTLargeObjectArray {
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned m_uiMaxSize, m_uiSize, m_uiESize, m_uiGrowBy;
    void Add(const T& element) {
        unsigned index = m_uiSize;
        if (index >= m_uiMaxSize)
            FUN_141b96230(this, index + m_uiGrowBy);
        SetAt(index, element);
    }
    void SetAt(unsigned i, const T& element) {
        if (i >= m_uiSize) {
            m_uiSize = i + 1;
            if (element != T(0)) ++m_uiESize;
        } else if (element != T(0)) {
            if (m_pBase[i] == T(0)) ++m_uiESize;
        } else if (m_pBase[i] != T(0)) {
            --m_uiESize;
        }
        m_pBase[i] = element;
    }
};

class RegisterMap {
public:
    struct Entry {
        Entry* next;
        const NiObject* key;
        unsigned value;
    };
    virtual ~RegisterMap();
    virtual unsigned Hash(const NiObject*) const;
    virtual bool Equal(const NiObject*, const NiObject*) const;
    unsigned bucketCount;
    Entry** buckets;
    unsigned count;
    bool GetAt(const NiObject* key, unsigned& value) const {
        for (Entry* p = buckets[Hash(key)]; p; p = p->next) {
            if (Equal(key, p->key)) {
                value = p->value;
                return true;
            }
        }
        return false;
    }
};
extern void FUN_141bbf1c0(void *self, NiObject const* key, unsigned int val);
class NiStream {
    char headerAndSearchPath[784];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    char objectSizesAndStreams[120];
    RegisterMap m_kRegisterMap;
public:
    virtual bool RegisterSaveObject(NiObject*);
};

// src: PC_PDB_2019 0x141bb9d40
bool NiStream::RegisterSaveObject(NiObject* pkObject)
{
    unsigned uiLinkID;
    if (m_kRegisterMap.GetAt(pkObject, uiLinkID)) return false;
    FUN_141bbf1c0(&m_kRegisterMap, pkObject, m_kObjects.m_uiSize);
    m_kObjects.Add(pkObject);
    return true;
}
}   // namespace f4m_141bb9d40

// @f4 0x141bb9e80
namespace f4m_141bb9e80 {
// NiStream::ChangeObject
// src: PC_PDB_2019 0x141bb9e80
// src: New Vegas twin NiStream::ChangeObject (fnv_decomp gamebryo2.2/corelibs/nimain/nistream.cpp), CC0

class NiObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(const NiPointer& arPtr)
	{
		T* pNew = arPtr.m_pObject;
		T* pOld = m_pObject;
		if (pOld != pNew)
		{
			if (pNew)
				pNew->IncRefCount();
			m_pObject = pNew;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
	bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }
	T* m_pObject;
};

template <class T>
class NiTNewInterface
{
};

template <class T, class TAlloc>
class NiTLargeArray
{
public:
	virtual ~NiTLargeArray();
	void SetAt(unsigned int uiIndex, const T& element);


	T* m_pBase;
	unsigned int m_uiMaxSize;
	unsigned int m_uiSize;
	unsigned int m_uiESize;
	unsigned int m_uiGrowBy;
};

template <class T, class TAlloc>
void NiTLargeArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
	if (uiIndex >= m_uiSize)
	{
		m_uiSize = uiIndex + 1;
		if (element != T(0))
			m_uiESize++;
	}
	else
	{
		if (element != T(0))
		{
			if (m_pBase[uiIndex] == T(0))
				m_uiESize++;
		}
		else
		{
			if (m_pBase[uiIndex] != T(0))
				m_uiESize--;
		}
	}
	m_pBase[uiIndex] = element;
}

class NiStream
{
public:
	virtual ~NiStream();
	virtual void ChangeObject(NiObject* pkNewObject);

	unsigned char pad_0008[0x318 - 0x8];
	NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > > m_kObjects;   // 318
	unsigned char pad_0338[0x3d8 - 0x338];
	unsigned int m_uiLoad;   // 3d8
};

void NiStream::ChangeObject(NiObject* pkNewObject)
{
	m_kObjects.SetAt(m_uiLoad, pkNewObject);
}
}   // namespace f4m_141bb9e80
