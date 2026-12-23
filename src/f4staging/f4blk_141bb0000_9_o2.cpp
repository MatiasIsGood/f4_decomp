// src/f4staging/f4blk_141bb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141bb94c0
namespace f4m_141bb94c0 {
extern "C" {
__declspec(dllimport) void EnterCriticalSection(void* cs);
__declspec(dllimport) void LeaveCriticalSection(void* cs);
void FUN_141bbea20(void* obj);
void FUN_141bbea90(void* obj);
}

extern char DAT_145c0a238;

struct Context {
    char pad0[0x340];
    uint32_t* array;      // 0x340
    uint32_t capacity;    // 0x348
    uint32_t count;       // 0x34c
    uint32_t field_350;   // 0x350
    char pad354[4];       // 0x354
    char obj358[0x20];    // 0x358
    char obj378[0x40];    // 0x378
};

void FUN_141bb94c0(Context* ctx)
{
    EnterCriticalSection(&DAT_145c0a238);
    FUN_141bbea20(&ctx->obj358);
    FUN_141bbea90(&ctx->obj378);

    for (uint32_t i = 0; i < ctx->count; ++i) {
        ctx->array[i] = 0;
    }

    ctx->count = 0;
    ctx->field_350 = 0;

    LeaveCriticalSection(&DAT_145c0a238);
}
}   // namespace f4m_141bb94c0

// @f4 0x141bb9640
namespace f4m_141bb9640 {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) int strncpy_s(char* dest, size_t size, const char* src, size_t count);
extern "C" void FUN_141b3e530(void* self);
extern "C" void* FUN_141b405a0(void* self, int a, int b);

struct Cls_141bb9640 {
    uint8_t unk00[0x208];
    char buf208[0x104];
    uint8_t unk30c[0x2e4];
    char buf5f0[0x104];
};

extern "C" bool FUN_141bb9640(Cls_141bb9640* self, const char* src)
{
    char* rdi = self->buf208;
    strcpy_s(rdi, 0x104, src);
    FUN_141b3e530(rdi);
    if (rdi != nullptr && rdi[0] != 0) {
        strncpy_s(self->buf5f0, 0x104, rdi, 0x103);
        FUN_141b3e530(self->buf5f0);
    } else {
        self->buf5f0[0] = 0;
    }
    void* obj = FUN_141b405a0(rdi, 1, 0x8000);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        if (reinterpret_cast<bool(*)(void*)>(vtbl[1])(obj)) {
            void** selfVtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void*)>(selfVtbl[4])(self, obj);
            void** objVtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
            return r;
        }
        void** objVtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, int)>(objVtbl[0])(obj, 1);
    }
    return false;
}
}   // namespace f4m_141bb9640

// @f4 0x141bb9730
namespace f4m_141bb9730 {
// The memory stream the target fills.  src: reasoned name
struct NiMemStream {
    char bytes[0x38];
};

// The object whose first virtual consumes the stream.  src: reasoned name
struct StreamConsumer {
    virtual void Unused00();
    virtual bool Consume(NiMemStream* stream);  // slot 1
};

// Initialises a memory stream over the given block.  src: reasoned name
extern "C" void FUN_141b40260(NiMemStream* self, void* data, size_t size);

// Destroys the memory stream.  src: reasoned name
extern "C" void FUN_141b40310(NiMemStream* self);

// Builds a stream over the arguments and hands it to the consumer.
// src: reasoned name
bool FUN_141bb9730(StreamConsumer* self, void* data, size_t size)
{
    NiMemStream stream;
    FUN_141b40260(&stream, data, size);

    bool result = self->Consume(&stream);

    FUN_141b40310(&stream);
    return result;
}
}   // namespace f4m_141bb9730

// @f4 0x141bb97e0
namespace f4m_141bb97e0 {
class NiObject;
class NiSearchPath;

// NiBinaryStream and NiStream are not in the shared headers yet; the layouts are the
// 2019 PDB's.
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;              // 0x08

    unsigned long long m_uiAbsoluteCurrentPos;      // 0x08
};

// Stand-ins for the member types of NiStream: only their sizes matter here.
struct BSStreamHeader { char m_acOpaque[456]; };
struct NiStreamGroupArray { char m_acOpaque[48]; };
struct NiStreamObjectArray { char m_acOpaque[32]; };
struct NiStreamSizeArray { char m_acOpaque[32]; };
struct NiStreamStringArray { char m_acOpaque[32]; };

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(NiBinaryStream* pkIstr);      // 0x08
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual bool LoadStream();                      // 0x70

    BSStreamHeader      m_BSStreamHeader;               // 0x008
    NiStreamGroupArray  m_kGroups;                      // 0x1d0
    unsigned int        m_uiNifFileVersion;             // 0x200
    unsigned int        m_uiNifFileUserDefinedVersion;  // 0x204
    char                m_acFileName[260];              // 0x208
    bool                m_bSaveLittleEndian;            // 0x30c
    bool                m_bSourceIsLittleEndian;        // 0x30d
    NiSearchPath*       m_pkSearchPath;                 // 0x310
    NiStreamObjectArray m_kObjects;                     // 0x318
    NiStreamSizeArray   m_kObjectSizes;                 // 0x338
    NiStreamObjectArray m_kTopObjects;                  // 0x358
    NiStreamStringArray m_kFixedStrings;                // 0x378
    NiBinaryStream*     m_pkIstr;                       // 0x398
    NiBinaryStream*     m_pkOstr;                       // 0x3a0
};

// src: PC_PDB_2019 0x141bb97e0
bool NiStream::Load(NiBinaryStream* pkIstr)
{
    // Q14: the result is set to false before the stream is tested, the bad-stream branch
    // comes first, and each branch clears m_pkIstr itself. With one clear after the if, or
    // with the good-stream test first, the result no longer holds its register across the
    // stream test and the first virtual call is made through a different register.
    bool bResult = false;
    if (!*pkIstr)
    {
        m_pkIstr = 0;
    }
    else
    {
        m_pkIstr = pkIstr;
        bResult = LoadStream();
        m_pkIstr = 0;
    }
    return bResult;
}
}   // namespace f4m_141bb97e0

// @f4 0x141bb9830
namespace f4m_141bb9830 {
// Saves the stream's objects to an output stream: the output is set for the save and cleared after it; returns what the save returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0F and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);
    virtual bool LoadHeader();
    virtual void SaveHeader();
    virtual bool LoadStream();
    virtual bool SaveStream();

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// NiStream::Save(NiBinaryStream*): its address is slot 04 of the symbol map's NiStream vtable (src: CommonLibF4 NiStream.h).
bool NiStream::Save(NiBinaryStream* output)
{
    ostr = output;
    bool result = SaveStream();
    ostr = NULL;
    return result;
}
}   // namespace f4m_141bb9830

// @f4 0x141bb9890
namespace f4m_141bb9890 {
namespace crt {
extern "C" __declspec(dllimport) int strcpy_s(char* dest, size_t size, const char* src);
extern "C" __declspec(dllimport) char* strtok_s(char* str, const char* delim, char** context);
extern "C" __declspec(dllimport) int atoi(const char* str);
}

extern "C" const char DAT_142c4bb84[];

// Parses a dotted string such as "1.2.3.4" into one 32-bit value, first part in the top byte.
unsigned int FUN_141bb9890(const char* text)
{
    char buffer[16];
    char* context;
    crt::strcpy_s(buffer, 16, text);
    int shift = 0x18;
    unsigned int result = 0;
    char* token = crt::strtok_s(buffer, DAT_142c4bb84, &context);
    while (token) {
        result |= crt::atoi(token) << shift;
        shift -= 8;
        token = crt::strtok_s(0, DAT_142c4bb84, &context);
    }
    return result;
}
}   // namespace f4m_141bb9890

// @f4 0x141bb9910
namespace f4m_141bb9910 {
struct Obj {
    char m_pad[0x4e8];
    int m_value;
};

void FUN_141bb9910(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141bb9910

// @f4 0x141bb9920
namespace f4m_141bb9920 {
extern "C" void* FUN_141b3d6c0(int64_t size);

struct Cls_141bb9920 {
    uint8_t unk00[0x398];
    void* unk398;
};

struct Reader_141bb9920 {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" void FUN_141bb9920(Cls_141bb9920* self, void** out)
{
    Reader_141bb9920* reader = static_cast<Reader_141bb9920*>(self->unk398);
    int32_t count;
    void** vtbl = *reinterpret_cast<void***>(reader);
    uint64_t read = reinterpret_cast<uint64_t(*)(void*, int32_t*, int)>(vtbl[5])(reader, &count, 4);
    reader->unk08 += read;
    if (count > 0) {
        void* buf = FUN_141b3d6c0(static_cast<int64_t>(count + 1));
        *out = buf;
        Reader_141bb9920* reader2 = static_cast<Reader_141bb9920*>(self->unk398);
        void** vtbl2 = *reinterpret_cast<void***>(reader2);
        uint64_t read2 = reinterpret_cast<uint64_t(*)(void*, void*, int64_t)>(vtbl2[5])(reader2, buf, static_cast<int64_t>(count));
        reader2->unk08 += read2;
        reinterpret_cast<uint8_t*>(*out)[static_cast<int64_t>(count)] = 0;
        return;
    }
    *out = nullptr;
}
}   // namespace f4m_141bb9920

// @f4 0x141bb99c0
namespace f4m_141bb99c0 {
// src: PC_PDB_2019 0x141bb99c0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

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
    void SaveCString(const char* pcString);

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

void NiStream::SaveCString(const char* pcString)
{
    unsigned int uiLength = pcString ? (unsigned int)strlen(pcString) : 0;
    NiStreamSaveBinary(*m_pkOstr, uiLength);
    if (uiLength)
        m_pkOstr->Write(pcString, uiLength);
}
}   // namespace f4m_141bb99c0

// @f4 0x141bb9af0
namespace f4m_141bb9af0 {
// src: PC_PDB_2019 0x141bb9af0
// Gamebryo/CoreLibs/NiMain/NiStream.cpp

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

    const char* QString() const;
    unsigned int QLength() const;
    bool operator!() const;
    bool operator==(const BSFixedString& kString) const { return pString == kString.pString; }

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
    void SaveFixedString(const BSFixedString& kString);

    unsigned int GetStringID(const BSFixedString& kString)
    {
        if (kString.QString() == 0)
            return (unsigned int)-1;
        for (unsigned int ui = 0; ui < m_kFixedStrings.GetSize(); ui++)
        {
            if (kString == m_kFixedStrings.GetAt(ui))
                return ui;
        }
        return (unsigned int)-1;
    }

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

// The link ID written for a null string.
extern const unsigned int DAT_142e17110;

void NiStream::SaveFixedString(const BSFixedString& kString)
{
    if (!kString)
    {
        NiStreamSaveBinary(*m_pkOstr, DAT_142e17110);
    }
    else
    {
        unsigned int uiStringID = GetStringID(kString);
        NiStreamSaveBinary(*m_pkOstr, uiStringID);
    }
}
}   // namespace f4m_141bb9af0

// @f4 0x141bb9cd0
namespace f4m_141bb9cd0 {
// Layout of the part of BSStream this function touches: the container at +0x378 receives items that are not
// already in the array at +0x380 (a data pointer, a capacity and a count).
struct BSStream {
    unsigned char prefix[0x378];
    void* insertContainer;
    void** arrayData;
    uint32_t arrayCapacity;
    uint32_t arraySize;
};

// Out-of-line helpers this function calls.
void* FUN_141b41fe0(void** item);
void FUN_141bbe180(void* container, void** item);

// Returns true after either finding the item in the array or adding it to the insert container.
bool FUN_141bb9cd0(BSStream* self, void** item) {
    if (FUN_141b41fe0(item) != NULL) {
        int index = -1;
        for (uint32_t i = 0; i < self->arraySize; ++i) {
            if (*item == self->arrayData[i]) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            return true;
        }
    }
    FUN_141bbe180(&self->insertContainer, item);
    return true;
}
}   // namespace f4m_141bb9cd0

// @f4 0x141bb9f50
namespace f4m_141bb9f50 {
// The link ID registered for an object while saving, or 0xFFFFFFFF when it has none (or no object is given).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's hash map of pointers (layout and virtual slots after CommonLibF4 NiTMapBase.h).
template <class Key, class T>
class NiTPointerMap
{
public:
    struct Item
    {
        Item* next;
        Key first;
        T second;
    };

    virtual ~NiTPointerMap();
    virtual uint32_t hash_function(Key key) const;
    virtual bool key_eq(Key left, Key right) const;

    // Finds the key; on success stores its value and returns true.
    bool Lookup(Key key, T& value) const
    {
        uint32_t bucket = hash_function(key);
        for (Item* item = _data[bucket]; item; item = item->next)
        {
            if (key_eq(key, item->first))
            {
                value = item->second;
                return true;
            }
        }
        return false;
    }

    uint32_t _capacity;
    Item** _data;
};

// src: RTTI (NiStream); registerMap after CommonLibF4 NiStream.h.
class NiStream
{
public:
    virtual ~NiStream();
    uint32_t FUN_141bb9f50(const NiObject* object) const;

    unsigned char unknown008[0x3A8];
    NiTPointerMap<const NiObject*, uint32_t> registerMap;
};

uint32_t NiStream::FUN_141bb9f50(const NiObject* object) const
{
    if (!object)
        return 0xFFFFFFFF;
    uint32_t id = 0xFFFFFFFF;
    registerMap.Lookup(object, id);
    return id;
}
}   // namespace f4m_141bb9f50

// @f4 0x141bb9fe0
namespace f4m_141bb9fe0 {
struct Object;
class Type1_398;
struct Local8;
struct Type_146a8cb08;
struct Elem4_8;

struct Object
{
	char pad00[0x398];
	Type1_398* p398;
};

class Type1_398
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned __int64 V5(void*, unsigned int);
	unsigned __int64 u8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Type_146a8cb08
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem4_8
{
	unsigned int u0;
};

extern __declspec(thread) Type_146a8cb08* DAT_146a8cb08;

void FUN_141bb9fe0(Object* apThis)
{
	Local8 kLocal8;
	Type1_398* v0 = (Type1_398*)apThis->p398;
	unsigned __int64 r0 = v0->V5(&kLocal8, 4);
	v0->u8 = v0->u8 + r0;
	Type_146a8cb08* v1 = (Type_146a8cb08*)DAT_146a8cb08;
	unsigned int v2 = v1->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&v1->k0);
	unsigned int r1 = v1->k18.AddUninitialized(kLocalm18, v2, 4);
	if ((unsigned int)r1 != 0xffffffff)
	{
	Elem4_8* v3 = (Elem4_8*)&((Elem4_8*)v1->k0.data)[(unsigned __int64)((unsigned int)r1)];
	if (v3)
	{
	unsigned int v4 = kLocal8.u0;
	v3->u0 = v4;
	}
	}
}
}   // namespace f4m_141bb9fe0
