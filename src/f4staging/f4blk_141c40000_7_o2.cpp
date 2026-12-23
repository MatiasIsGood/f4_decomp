// src/f4staging/f4blk_141c40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c47000
namespace f4m_141c47000 {
class NiBinaryStream {
public:
    struct Methods {
        void* operations[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    } *methods;
    size_t absolutePosition;
    void Read(void* destination, size_t bytes) {
        absolutePosition += methods->read(this, destination, bytes);
    }
};
class NiStream {
public:
    char streamState[0x398];
    NiBinaryStream* m_pkIstr;
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};
class NiFloatKey;
struct NiAnimationKey {
    enum KeyType { NoInterp, Linear, Bezier, TCB, Euler, Step };
};
typedef NiAnimationKey::KeyType KeyType;
typedef NiFloatKey* (*CreateKeys)(NiStream&, unsigned);
typedef void (*FillKeys)(NiFloatKey*, unsigned, unsigned char);
extern unsigned char DAT_145c0b7e0[];
extern CreateKeys DAT_145c0aa60[];
extern FillKeys DAT_145c0b6c0[];
class NiObject {
public:
    virtual void LoadBinary(NiStream&);
    unsigned refCount;
};
class NiUVData : public NiObject {
public:
    virtual void LoadBinary(NiStream& kStream);
    unsigned m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    KeyType m_eUOffsetType;
    unsigned m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    KeyType m_eVOffsetType;
    unsigned m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    KeyType m_eUTilingType;
    unsigned m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};
void FUN_141b94a40(NiObject*, NiStream&);
void FUN_141c477b0(NiUVData*, NiFloatKey*, unsigned, KeyType);
void FUN_141c47840(NiUVData*, NiFloatKey*, unsigned, KeyType);
void FUN_141c47950(NiUVData*, NiFloatKey*, unsigned, KeyType);
void FUN_141c479e0(NiUVData*, NiFloatKey*, unsigned, KeyType);

// src: PC_PDB_2019 0x141c47000
void NiUVData::LoadBinary(NiStream& kStream) {
    FUN_141b94a40(this, kStream);
    unsigned uiNumKeys;
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUOffsetType;
        kStream.Read(eUOffsetType);
        m_ucUOffsetSize = DAT_145c0b7e0[eUOffsetType];
        CreateKeys create = DAT_145c0aa60[eUOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        DAT_145c0b6c0[eUOffsetType](keys, uiNumKeys, m_ucUOffsetSize);
        FUN_141c477b0(this, keys, uiNumKeys, eUOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVOffsetType;
        kStream.Read(eVOffsetType);
        m_ucVOffsetSize = DAT_145c0b7e0[eVOffsetType];
        CreateKeys create = DAT_145c0aa60[eVOffsetType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        DAT_145c0b6c0[eVOffsetType](keys, uiNumKeys, m_ucVOffsetSize);
        FUN_141c47840(this, keys, uiNumKeys, eVOffsetType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eUTilingType;
        kStream.Read(eUTilingType);
        m_ucUTilingSize = DAT_145c0b7e0[eUTilingType];
        CreateKeys create = DAT_145c0aa60[eUTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        DAT_145c0b6c0[eUTilingType](keys, uiNumKeys, m_ucUTilingSize);
        FUN_141c47950(this, keys, uiNumKeys, eUTilingType);
    }
    kStream.Read(uiNumKeys);
    if (uiNumKeys > 0) {
        KeyType eVTilingType;
        kStream.Read(eVTilingType);
        m_ucVTilingSize = DAT_145c0b7e0[eVTilingType];
        CreateKeys create = DAT_145c0aa60[eVTilingType];
        NiFloatKey* keys = create(kStream, uiNumKeys);
        DAT_145c0b6c0[eVTilingType](keys, uiNumKeys, m_ucVTilingSize);
        FUN_141c479e0(this, keys, uiNumKeys, eVTilingType);
    }
}
}   // namespace f4m_141c47000

// @f4 0x141c47280
namespace f4m_141c47280 {
void FUN_141b94a50();

void FUN_141c47280(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c47280

// @f4 0x141c47290
namespace f4m_141c47290 {
void FUN_141b94a60();

void FUN_141c47290(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c47290

// @f4 0x141c472a0
namespace f4m_141c472a0 {
class NiStream;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual size_t WriteBytes(const void* pvBuffer, unsigned int uiBytes);  // +0x30

    size_t m_uiAbsoluteCurrentPos;  // +0x08

    void BinaryWrite(const void* pvBuffer, unsigned int uiBytes)
    {
        m_uiAbsoluteCurrentPos += WriteBytes(pvBuffer, uiBytes);
    }
};

class NiSearchPath;

// Opaque stand-ins for members this function does not touch (sizes from the PDB).
struct BSStreamHeader { uint8_t m_data[0x1c8]; };
struct NiObjectGroupSmallArray { uint8_t m_data[0x30]; };
struct NiTLargeArrayStandIn { void* m_pBase; uint32_t m_uiMaxSize; uint32_t m_uiSize; uint32_t m_uiESize; uint32_t m_uiGrowBy; void* m_pAllocator; };

class NiStream {
public:
    virtual ~NiStream();
    BSStreamHeader m_BSStreamHeader;               // +0x008
    NiObjectGroupSmallArray m_kGroups;             // +0x1d0
    uint32_t m_uiNifFileVersion;                   // +0x200
    uint32_t m_uiNifFileUserDefinedVersion;        // +0x204
    char m_acFileName[260];                        // +0x208
    bool m_bSaveLittleEndian;                      // +0x30c
    bool m_bSourceIsLittleEndian;                  // +0x30d
    NiSearchPath* m_pkSearchPath;                  // +0x310
    NiTLargeArrayStandIn m_kObjects;               // +0x318
    NiTLargeArrayStandIn m_kObjectSizes;           // +0x338
    NiTLargeArrayStandIn m_kTopObjects;            // +0x358
    NiTLargeArrayStandIn m_kFixedStrings;          // +0x378
    NiBinaryStream* m_pkIstr;  // +0x398
    NiBinaryStream* m_pkOstr;  // +0x3a0
};

template <class T>
inline void NiStreamSaveBinary(NiStream& kStream, const T& value)
{
    kStream.m_pkOstr->BinaryWrite(&value, sizeof(T));
}

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    typedef void (*SaveFunction)(NiStream& kStream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

// Save function table of the animation keys, indexed by key type (float keys first).
extern NiAnimationKey::SaveFunction DAT_145c0b5a0[];

class NiFloatKey : public NiAnimationKey {
public:
    static SaveFunction GetSaveFunction(KeyType eType) { return DAT_145c0b5a0[eType]; }
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& kStream);
    uint32_t m_uiRefCount;  // +0x08
};

class NiUVData : public NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);

    uint32_t m_uiNumUOffsetKeys;                 // +0x10
    NiFloatKey* m_pkUOffsetKeys;                 // +0x18
    NiAnimationKey::KeyType m_eUOffsetType;      // +0x20
    uint32_t m_uiNumVOffsetKeys;                 // +0x24
    NiFloatKey* m_pkVOffsetKeys;                 // +0x28
    NiAnimationKey::KeyType m_eVOffsetType;      // +0x30
    uint32_t m_uiNumUTilingKeys;                 // +0x34
    NiFloatKey* m_pkUTilingKeys;                 // +0x38
    NiAnimationKey::KeyType m_eUTilingType;      // +0x40
    uint32_t m_uiNumVTilingKeys;                 // +0x44
    NiFloatKey* m_pkVTilingKeys;                 // +0x48
    NiAnimationKey::KeyType m_eVTilingType;      // +0x50
    float m_fLastUOffset;                        // +0x54
    float m_fLastVOffset;                        // +0x58
    float m_fLastUTiling;                        // +0x5c
    float m_fLastVTiling;                        // +0x60
    uint8_t m_ucUOffsetSize;                     // +0x64
    uint8_t m_ucVOffsetSize;                     // +0x65
    uint8_t m_ucUTilingSize;                     // +0x66
    uint8_t m_ucVTilingSize;                     // +0x67
};

// src: PC_PDB_2019 0x141c472a0
void NiUVData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiNumUOffsetKeys);
    if (m_uiNumUOffsetKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eUOffsetType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eUOffsetType);
        save(kStream, m_pkUOffsetKeys, m_uiNumUOffsetKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumVOffsetKeys);
    if (m_uiNumVOffsetKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eVOffsetType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eVOffsetType);
        save(kStream, m_pkVOffsetKeys, m_uiNumVOffsetKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumUTilingKeys);
    if (m_uiNumUTilingKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eUTilingType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eUTilingType);
        save(kStream, m_pkUTilingKeys, m_uiNumUTilingKeys);
    }

    NiStreamSaveBinary(kStream, m_uiNumVTilingKeys);
    if (m_uiNumVTilingKeys > 0)
    {
        NiStreamSaveBinary(kStream, m_eVTilingType);
        NiAnimationKey::SaveFunction save = NiFloatKey::GetSaveFunction(m_eVTilingType);
        save(kStream, m_pkVTilingKeys, m_uiNumVTilingKeys);
    }
}
}   // namespace f4m_141c472a0

// @f4 0x141c47440
namespace f4m_141c47440 {
// src: PC_PDB_2019 0x141c47440

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        CONSTKEY,
        NUMKEYTYPES
    };
};

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fTime;
};

// Tests two keys of the same type for equality; DAT_145c0b000 is the table of those tests per KeyType.
typedef bool (*NiKeyEqualFunc)(const NiFloatKey* pkKey0, const NiFloatKey* pkKey1);
extern NiKeyEqualFunc DAT_145c0b000[];

class NiUVData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

bool NiUVData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
    {
        return false;
    }

    NiUVData* pkOther = (NiUVData*)pkObject;

    if (m_uiNumUOffsetKeys != pkOther->m_uiNumUOffsetKeys ||
        m_eUOffsetType != pkOther->m_eUOffsetType ||
        m_uiNumVOffsetKeys != pkOther->m_uiNumVOffsetKeys ||
        m_eVOffsetType != pkOther->m_eVOffsetType ||
        m_uiNumUTilingKeys != pkOther->m_uiNumUTilingKeys ||
        m_eUTilingType != pkOther->m_eUTilingType ||
        m_uiNumVTilingKeys != pkOther->m_uiNumVTilingKeys ||
        m_eVTilingType != pkOther->m_eVTilingType ||
        m_ucUOffsetSize != pkOther->m_ucUOffsetSize ||
        m_ucVOffsetSize != pkOther->m_ucVOffsetSize ||
        m_ucUTilingSize != pkOther->m_ucUTilingSize ||
        m_ucVTilingSize != pkOther->m_ucVTilingSize)
    {
        return false;
    }

    NiKeyEqualFunc pfnUOffset = DAT_145c0b000[m_eUOffsetType];
    for (unsigned int i = 0; i < m_uiNumUOffsetKeys; i++)
    {
        if (!pfnUOffset(
                (const NiFloatKey*)((const char*)m_pkUOffsetKeys + i * m_ucUOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUOffsetKeys + i * m_ucUOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVOffset = DAT_145c0b000[m_eVOffsetType];
    for (unsigned int i = 0; i < m_uiNumVOffsetKeys; i++)
    {
        if (!pfnVOffset(
                (const NiFloatKey*)((const char*)m_pkVOffsetKeys + i * m_ucVOffsetSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVOffsetKeys + i * m_ucVOffsetSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnUTiling = DAT_145c0b000[m_eUTilingType];
    for (unsigned int i = 0; i < m_uiNumUTilingKeys; i++)
    {
        if (!pfnUTiling(
                (const NiFloatKey*)((const char*)m_pkUTilingKeys + i * m_ucUTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkUTilingKeys + i * m_ucUTilingSize)))
        {
            return false;
        }
    }

    NiKeyEqualFunc pfnVTiling = DAT_145c0b000[m_eVTilingType];
    for (unsigned int i = 0; i < m_uiNumVTilingKeys; i++)
    {
        if (!pfnVTiling(
                (const NiFloatKey*)((const char*)m_pkVTilingKeys + i * m_ucVTilingSize),
                (const NiFloatKey*)((const char*)pkOther->m_pkVTilingKeys + i * m_ucVTilingSize)))
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_141c47440

// @f4 0x141c476d0
namespace f4m_141c476d0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned int u58;
	unsigned int u5c;
	unsigned __int64 u60;
};
extern void* DAT_142e24188[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141c476d0(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e24188;
	apThis->u5c = 0x3f800000;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_141c476d0

// @f4 0x141c47730
namespace f4m_141c47730 {
// How many reference-counted scene objects exist.
extern volatile long DAT_145c08e70;

// The base of intrusively reference-counted scene objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    uint32_t refCount;
};

// The base of the scene objects.  src: modding community
class NiObject : public NiRefObject {
};

// The routines that free a key array, by key type.
extern void (*DAT_145c0b360[])(void* keys) throw();

// One animated channel: its keys and their type.
struct UVChannel {
    // Frees the keys with the routine for their type.
    void Free() throw()
    {
        if (keys) {
            DAT_145c0b360[keyType](keys);
        }
    }

    void* keys;
    int32_t keyType;
};

// Texture coordinate animation data: four key channels.  src: RTTI
class NiUVData : public NiObject {
public:
    virtual ~NiUVData() throw();

    uint64_t unk10;
    UVChannel channel0;
    UVChannel channel1;
    UVChannel channel2;
    UVChannel channel3;
};

// Frees the keys of the four channels.
// src: RTTI (the vtable this destructor installs)
NiUVData::~NiUVData() throw()
{
    channel0.Free();
    channel1.Free();
    channel2.Free();
    channel3.Free();
}
}   // namespace f4m_141c47730

// @f4 0x141c477b0
namespace f4m_141c477b0 {
class NiAnimationKey {
public:
    enum KeyType : unsigned int {
        NOINTERP = 0,
        LINEAR = 1,
        BEZIER = 2,
        TV_CUBIC = 3,
        TV_EASE = 4
    };

    unsigned char pad00[4];
};

class NiFloatKey : public NiAnimationKey {
public:
    float m_fValue;
};

class NiObject {
public:
    virtual ~NiObject();
};

class NiUVData : public NiObject {
public:
    unsigned char pad08[8];
    unsigned int m_uiNumUOffsetKeys;
    unsigned char pad14[4];
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned char pad24[0x40];
    unsigned char m_ucUOffsetSize;

    void ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern unsigned char DAT_140000000[];

// src: PC_PDB_2019 0x141c477b0
void NiUVData::ReplaceUOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkUOffsetKeys)
    {
        void** table = (void**)(DAT_140000000 + 0x5c0b360);
        void (__stdcall* release)(NiFloatKey*) = (void (__stdcall*)(NiFloatKey*))table[(int)m_eUOffsetType];
        release(m_pkUOffsetKeys);
    }

    unsigned char size;
    if (pkKeys && uiNumKeys)
    {
        m_uiNumUOffsetKeys = uiNumKeys;
        m_pkUOffsetKeys = pkKeys;
        m_eUOffsetType = eType;
        size = DAT_140000000[0x5c0b7e0 + (uint64_t)(int)eType];
    }
    else
    {
        m_uiNumUOffsetKeys = 0;
        m_pkUOffsetKeys = nullptr;
        m_eUOffsetType = NiAnimationKey::NOINTERP;
        size = 0;
    }
    m_ucUOffsetSize = size;
}
}   // namespace f4m_141c477b0

// @f4 0x141c47840
namespace f4m_141c47840 {
// src: PC_PDB_2019 0x141c47840

class NiAnimationKey {
public:
    enum KeyType {
        NOINTERP = 0,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES,
    };
    typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);

    float m_fTime;
};

// The per-key-type delete functions and key sizes of NiFloatKey (runtime-initialized tables).
extern NiAnimationKey::DeleteFunction DAT_145c0b360[];
extern unsigned char DAT_145c0b7e0[];

class NiFloatKey : public NiAnimationKey {
public:
    static DeleteFunction GetDeleteFunction(KeyType eType) { return DAT_145c0b360[eType]; }
    static unsigned char GetKeySize(KeyType eType) { return DAT_145c0b7e0[eType]; }

    float m_fValue;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

class NiUVData : public NiObject {
public:
    void ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
        if (!pkKeys || !uiNumKeys) {
            m_uiNumVOffsetKeys = 0;
            m_pkVOffsetKeys = 0;
            m_eVOffsetType = NiAnimationKey::NOINTERP;
            m_ucVOffsetSize = 0;
            return;
        }
        m_uiNumVOffsetKeys = uiNumKeys;
        m_pkVOffsetKeys = pkKeys;
        m_eVOffsetType = eType;
        m_ucVOffsetSize = NiFloatKey::GetKeySize(eType);
    }

    unsigned int m_uiNumUOffsetKeys;
    NiFloatKey* m_pkUOffsetKeys;
    NiAnimationKey::KeyType m_eUOffsetType;
    unsigned int m_uiNumVOffsetKeys;
    NiFloatKey* m_pkVOffsetKeys;
    NiAnimationKey::KeyType m_eVOffsetType;
    unsigned int m_uiNumUTilingKeys;
    NiFloatKey* m_pkUTilingKeys;
    NiAnimationKey::KeyType m_eUTilingType;
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey* m_pkVTilingKeys;
    NiAnimationKey::KeyType m_eVTilingType;
    float m_fLastUOffset;
    float m_fLastVOffset;
    float m_fLastUTiling;
    float m_fLastVTiling;
    unsigned char m_ucUOffsetSize;
    unsigned char m_ucVOffsetSize;
    unsigned char m_ucUTilingSize;
    unsigned char m_ucVTilingSize;
};

void NiUVData::ReplaceVOffsetAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (m_pkVOffsetKeys) {
        NiAnimationKey::DeleteFunction pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eVOffsetType);
        pfnDeleteFunc(m_pkVOffsetKeys);
    }
    SetVOffsetAnim(pkKeys, uiNumKeys, eType);
}
}   // namespace f4m_141c47840

// @f4 0x141c47950
namespace f4m_141c47950 {
class NiAnimationKey { public: enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES }; };
class NiFloatKey : public NiAnimationKey {};
typedef void (*DeleteFunction)(NiAnimationKey* pkKeys);
extern DeleteFunction DAT_145c0b360[];    // NiFloatKey::ms_delete
extern unsigned char DAT_145c0b7e0[];     // NiFloatKey key sizes
class NiUVData {
public:
    void ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    unsigned int m_uiNumUTilingKeys;          // 34
    NiFloatKey* m_pkUTilingKeys;              // 38
    NiAnimationKey::KeyType m_eUTilingType;   // 40
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    unsigned char m_ucUTilingSize;            // 66
};

// src: PC_PDB_2019 0x141c47950
void NiUVData::ReplaceUTilingAnim(NiFloatKey* pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType) {
    if (m_pkUTilingKeys)
        DAT_145c0b360[m_eUTilingType](m_pkUTilingKeys);
    if (pkKeys && uiNumKeys) {
        m_uiNumUTilingKeys = uiNumKeys;
        m_pkUTilingKeys = pkKeys;
        m_eUTilingType = eType;
        m_ucUTilingSize = DAT_145c0b7e0[eType];
    } else {
        m_uiNumUTilingKeys = 0;
        m_pkUTilingKeys = 0;
        m_eUTilingType = NiAnimationKey::NOINTERP;
        m_ucUTilingSize = 0;
    }
}
}   // namespace f4m_141c47950

// @f4 0x141c479e0
namespace f4m_141c479e0 {
/* NiFloatKey forward — src: PDB 1.10.155 */
struct NiFloatKey;

/* NiAnimationKey::KeyType — src: PDB 1.10.155 */
enum NiAnimationKeyType {
    NOINTERP = 0,
};

/* NiUVData partial layout (fields used by this function) — src: PDB 1.10.155 */
struct NiUVData {
    char        pad_0[0x44];
    unsigned int m_uiNumVTilingKeys;
    NiFloatKey  *m_pkVTilingKeys;
    int         m_eVTilingType;
    char        pad_54[0x13];
    unsigned __int8 m_ucVTilingSize;
};

/* Image base data block — the original loads address of DAT_140000000 into r14,
   then indexes ms_deletes at +0x5c0b360 and ms_keysizes at +0x5c0b7e0 — src: reasoned */
struct ImageDataBlock {
    char pad_5c0b360[0x5c0b360];
    void (*ms_deletes[16])(NiFloatKey *);
    char pad_5c0b7e0[0x400];
    unsigned __int8 ms_keysizes[16];
};

extern "C" ImageDataBlock DAT_140000000;

/* NiUVData::ReplaceVTilingAnim — src: PDB 1.10.155 */
void FUN_141c479e0(
    NiUVData *thisPtr,
    NiFloatKey *pkKeys,
    unsigned int uiNumKeys,
    int eType)
{
    NiFloatKey *pkVTilingKeys = thisPtr->m_pkVTilingKeys;
    if (pkVTilingKeys != nullptr) {
        DAT_140000000.ms_deletes[thisPtr->m_eVTilingType](pkVTilingKeys);
    }
    if (pkKeys != nullptr && uiNumKeys != 0) {
        thisPtr->m_uiNumVTilingKeys = uiNumKeys;
        thisPtr->m_pkVTilingKeys = pkKeys;
        thisPtr->m_eVTilingType = eType;
        unsigned __int8 size = DAT_140000000.ms_keysizes[eType];
        thisPtr->m_ucVTilingSize = size;
    } else {
        thisPtr->m_uiNumVTilingKeys = 0;
        thisPtr->m_pkVTilingKeys = nullptr;
        thisPtr->m_eVTilingType = NOINTERP;
        thisPtr->m_ucVTilingSize = 0;
    }
}
}   // namespace f4m_141c479e0

// @f4 0x141c47af0
namespace f4m_141c47af0 {
uint64_t FUN_141c2c4b0(uint32_t, uint32_t, uint64_t, uint64_t, float, float);

struct ObservedLayout1 {
    uint8_t unknown0[16];
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint32_t field20;
    uint32_t field24;
    uint64_t field28;
    uint32_t field30;
    uint32_t field34;
    uint64_t field38;
    uint32_t field40;
    uint32_t field44;
    uint64_t field48;
    uint32_t field50;
};

void FUN_141c47af0(ObservedLayout1* typed1, float arg2, float arg3)
{
    uint64_t outputValue1;
    const uint32_t value61 = typed1->field10;
    if (!(value61 == 0)) {
        const uint64_t value351 = typed1->field18;
        const uint32_t value391 = typed1->field20;
        outputValue1 = value351;
        FUN_141c2c4b0(0, value391, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x10, arg2, arg3);
        const uint64_t value711 = outputValue1;
        typed1->field18 = value711;
    }
    const uint32_t value801 = typed1->field24;
    if (!(value801 == 0)) {
        const uint64_t value901 = typed1->field28;
        const uint32_t value941 = typed1->field30;
        outputValue1 = value901;
        FUN_141c2c4b0(0, value941, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x24, arg2, arg3);
        const uint64_t value1261 = outputValue1;
        typed1->field28 = value1261;
    }
    const uint32_t value1351 = typed1->field34;
    if (!(value1351 == 0)) {
        const uint64_t value1451 = typed1->field38;
        const uint32_t value1491 = typed1->field40;
        outputValue1 = value1451;
        FUN_141c2c4b0(0, value1491, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x34, arg2, arg3);
        const uint64_t value1811 = outputValue1;
        typed1->field38 = value1811;
    }
    const uint32_t value1901 = typed1->field44;
    if (!(value1901 == 0)) {
        const uint64_t value2001 = typed1->field48;
        const uint32_t value2041 = typed1->field50;
        outputValue1 = value2001;
        FUN_141c2c4b0(0, value2041, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(typed1) + 0x44, arg2, arg3);
        const uint64_t value2361 = outputValue1;
        typed1->field48 = value2361;
    }
}
}   // namespace f4m_141c47af0

// @f4 0x141c47c00
namespace f4m_141c47c00 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c475f0();

void FUN_141c47c00(void)
{
    FUN_141c475f0();
    return;
}
}   // namespace f4m_141c47c00

// @f4 0x141c47c10
namespace f4m_141c47c10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c47730(void*, int);

void* FUN_141c47c10(void* apArg1, int apArg2)
{
    FUN_141c47730(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c47c10

// @f4 0x141c47c70
namespace f4m_141c47c70 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb98;

class NiUVData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiUVData::GetRTTI() const
{
    return &DAT_145c0bb98;
}
}   // namespace f4m_141c47c70

// @f4 0x141c47c80
namespace f4m_141c47c80 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void FUN_141b94a40(BSAnimNoteView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void LoadBinary(BSAnimNoteView* object, PairStream& stream)
{
    FUN_141b94a40(object, stream);
    PairLoadBinary(stream, object->value10);
    PairLoadBinary(stream, object->value14);
}
}   // namespace f4m_141c47c80

// @f4 0x141c47cf0
namespace f4m_141c47cf0 {
void FUN_141b94a50();

void FUN_141c47cf0(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c47cf0

// @f4 0x141c47d00
namespace f4m_141c47d00 {
unsigned char FUN_141b94a60();

bool FUN_141c47d00()
{
    unsigned char result = FUN_141b94a60();
    return result != 0;
}
}   // namespace f4m_141c47d00

// @f4 0x141c47d20
namespace f4m_141c47d20 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSAnimNote@@); the two fields this function streams
struct BSAnimNoteView {
    void* vtable;
    void* unk08;
    uint32_t value10;  // 10
    uint32_t value14;  // 14
};

void FUN_141b94a80(BSAnimNoteView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSAnimNote) and RTTI. Streams the base part, then
// the fields at +0x10 and +0x14.
void SaveBinary(BSAnimNoteView* object, PairStream& stream)
{
    FUN_141b94a80(object, stream);
    PairSaveBinary(stream, object->value10);
    PairSaveBinary(stream, object->value14);
}
}   // namespace f4m_141c47d20

// @f4 0x141c47de0
namespace f4m_141c47de0 {
class BSAnimNote;

BSAnimNote* FUN_141c47de0(BSAnimNote* self)
{
    return self;
}
}   // namespace f4m_141c47de0

// @f4 0x141c47df0
namespace f4m_141c47df0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void FUN_141b949a0();

void FUN_141c47df0(Object* apThis, Arg1* apArg1)
{
	FUN_141b949a0();
	apArg1->u10 = apThis->u10;
	unsigned int v0 = apThis->u14;
	apArg1->u14 = v0;
}
}   // namespace f4m_141c47df0

// @f4 0x141c47e30
namespace f4m_141c47e30 {
struct Obj {
    void* m_vt;
};
extern "C" char DAT_142c4cc38;
extern "C" long DAT_145c08e70;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void FUN_141c47e30(Obj* self) { self->m_vt = &DAT_142c4cc38; _InterlockedDecrement(&DAT_145c08e70); }
}   // namespace f4m_141c47e30

// @f4 0x141c47e50
namespace f4m_141c47e50 {
// BSAnimNote is not in the shared headers yet; only the fields this
// function touches are declared here.
class BSAnimNote
{
public:
    bool FUN_141c47e50(uint32_t* value);

    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
};

static_assert(offsetof(BSAnimNote, unk14) == 0x14, "field offset");

// Copies a 32-bit value from the caller's buffer into the note and
// reports success.
bool BSAnimNote::FUN_141c47e50(uint32_t* value)
{
    unk14 = *value;
    return true;
}
}   // namespace f4m_141c47e50

// @f4 0x141c47e60
namespace f4m_141c47e60 {
class Stream_141c44600;

class StreamReader_141c47e60
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual uint64_t unk28(void* buffer, uint32_t size);

    uint64_t field08;
};

class Stream_141c47e60
{
public:
    uint64_t unk000[115];
    StreamReader_141c47e60* reader;   // 398
};

struct Holder_141c47e60
{
    uint8_t field00[0x10];
    void** items;       // 10
    uint16_t count;     // 18
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b94a40(void*,Stream_141c44600*);
void FUN_141bb9fe0(Stream_141c47e60* stream);
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ArrayItem_141c47e60
{
    void* value;
    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

static inline void ReadBytes_141c47e60(Stream_141c47e60* stream, void* buffer, uint32_t size)
{
    StreamReader_141c47e60* r = stream->reader;
    r->field08 += r->unk28(buffer, size);
}

void FUN_141c47e60(Holder_141c47e60* self, Stream_141c47e60* stream)
{
    FUN_141b94a40(self, (Stream_141c44600*)stream);
    ReadBytes_141c47e60(stream, &self->count, 2);
    if (self->count != 0)
        self->items = (void**)new ArrayItem_141c47e60[self->count];
    for (int i = 0; i < self->count; ++i)
        FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c47e60

// @f4 0x141c47f30
namespace f4m_141c47f30 {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) and the modding community (NiRefObject: reference count at +0x08)
class BSAnimNote {
public:
    virtual ~BSAnimNote();

    volatile long refCount;  // 08
};

BSAnimNote* FUN_141bba1a0(NiStream& stream);  // NiStream::GetObjectFromLinkID

// src: RTTI (.?AVBSAnimNotes@@); fields from this function
class BSAnimNotes {
public:
    virtual ~BSAnimNotes();

    void* unk08;
    BSAnimNote** notes;   // 10
    uint16_t noteCount;   // 18
};

void FUN_141b94a50(BSAnimNotes* notes, NiStream& stream);  // NiObject::LinkObject

// src: modding community (NiObject::LinkObject, slot 28, overridden by BSAnimNotes) and RTTI. Resolves every note
// from the stream and takes a reference on it.
void LinkObject(BSAnimNotes* notes, NiStream& stream)
{
    FUN_141b94a50(notes, stream);
    for (int i = 0; i < notes->noteCount; ++i) {
        notes->notes[i] = FUN_141bba1a0(stream);
        _InterlockedIncrement(&notes->notes[i]->refCount);
    }
}
}   // namespace f4m_141c47f30

// @f4 0x141c47fb0
namespace f4m_141c47fb0 {
class NiStream;

// src: RTTI (.?AVBSAnimNote@@) seen through NiObject's RegisterStreamables (vtable slot 29); a separate stand-in name
// because another function of this file declares BSAnimNote without its virtual functions.
class StreamableAnimNote {
public:
    virtual ~StreamableAnimNote();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual bool RegisterStreamables(NiStream& stream);
};

// src: RTTI (.?AVBSAnimNotes@@), the same layout another function of this file declares as BSAnimNotes
struct StreamableAnimNotes {
    void* vtable;
    void* unk08;
    StreamableAnimNote** notes;  // 10
    uint16_t noteCount;          // 18
};

bool FUN_141b94a60(StreamableAnimNotes* notes, NiStream& stream);  // NiObject::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by BSAnimNotes) and RTTI. Registers the
// base object, then each note while every registration so far has succeeded.
bool RegisterStreamables(StreamableAnimNotes* notes, NiStream& stream)
{
    bool result = true;
    if (!FUN_141b94a60(notes, stream)) {
        result = false;
    }
    for (int i = 0; i < notes->noteCount && result; ++i) {
        result = notes->notes[i]->RegisterStreamables(stream);
    }
    return result;
}
}   // namespace f4m_141c47fb0
