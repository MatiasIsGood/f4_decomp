// src/f4staging/f4blk_141c50000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <type_traits>
#include <new>
#include "NiPoint3.h"

// @f4 0x141c52340
namespace f4m_141c52340 {
extern MemoryManager DAT_1438cc980;
extern long DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, long* state);

// src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Seek(int32_t offset);
    virtual uint32_t GetPosition() const;
    virtual bool IsValid() const;
    virtual void Flush();
    virtual size_t DoRead(void* buffer, uint32_t size);
    
    void Read(void* buffer, uint32_t size)
    {
        position += DoRead(buffer, size);
    }

    size_t position;
};

// src: RTTI
class NiStream {
public:
    std::aligned_storage<0x398, 8>::type streamState;
    NiBinaryStream* input;

    void ReadFloat(float& value)
    {
        input->Read(&value, sizeof(value));
    }
};

// src: reasoned from the streamed value and the three interpolation parameters
struct TCBFloatKey {
    TCBFloatKey() throw() : time(-1.0f) {}
    ~TCBFloatKey() {}

    static void* operator new[](size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete[](void* memory, size_t size);

    float time;
    float value;
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

void FUN_141c2d0b0(TCBFloatKey* key, NiStream* stream);

// src: reasoned as loading an array of interpolation keys
TCBFloatKey* FUN_141c52340(NiStream* stream, uint32_t count)
{
    TCBFloatKey* keys = new TCBFloatKey[count];
    for (uint32_t index = 0; index < count; ++index) {
        TCBFloatKey& key = keys[index];
        FUN_141c2d0b0(&key, stream);
        stream->ReadFloat(key.tension);
        stream->ReadFloat(key.continuity);
        stream->ReadFloat(key.bias);
    }
    return keys;
}
}   // namespace f4m_141c52340

// @f4 0x141c526a0
namespace f4m_141c526a0 {
extern "C" {
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    void FUN_141b0f450(void* mm, uint32_t* flag);
}

struct Elem_141c526a0 {
    void* operator new[](size_t bytes)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return ((MemoryManager*)DAT_1438cc980)->Allocate(bytes, 0, false);
    }

    void operator delete[](void*) {}

    uint32_t value;
    uint32_t pad[6];

    Elem_141c526a0() : value(0xbf800000U) {}
    ~Elem_141c526a0() {}
};

// Allocates an array of 28-byte elements initialized to -1.0f using MemoryManager.
// src: reasoned name
Elem_141c526a0* AllocFloatElemArray_141c526a0(uint32_t count)
{
    return new Elem_141c526a0[count];
}
}   // namespace f4m_141c526a0

// @f4 0x141c52eb0
namespace f4m_141c52eb0 {
class MemoryManager
{
    friend MemoryManager& GetMemoryManager();

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    void Read(void* buffer, uint64_t bytes)
    {
        m_uiAbsoluteCurrentPos += DoRead(buffer, bytes);
    }
};

class NiSearchPath;

class NiStream
{
public:
    virtual ~NiStream();

    uint8_t m_BSStreamHeader[0x1c8];
    uint8_t m_kGroups[0x30];
    uint32_t m_uiNifFileVersion;
    uint32_t m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    uint8_t m_kObjects[0x20];
    uint8_t m_kObjectSizes[0x20];
    uint8_t m_kTopObjects[0x20];
    uint8_t m_kFixedStrings[0x20];
    NiBinaryStream* m_pkIstr;
};

inline void NiStreamLoadBinary(NiStream& stream, float& value)
{
    stream.m_pkIstr->Read(&value, 4);
}

class NiAnimationKey
{
public:
    NiAnimationKey() : m_fTime(-1.0f) {}
    ~NiAnimationKey() {}

    void* operator new[](size_t size)
    {
        return GetMemoryManager().Allocate(size, 0, false);
    }
    void operator delete[](void* memory);

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
protected:
    void LoadBinary(NiStream& stream);

public:
    NiPoint3 m_Pos;
};

class NiTCBPosKey : public NiPosKey
{
protected:
    static NiAnimationKey* CreateFromStream(NiStream& stream, unsigned int uiNumKeys);

    void LoadBinary(NiStream& stream)
    {
        NiPosKey::LoadBinary(stream);
        NiStreamLoadBinary(stream, m_fTension);
        NiStreamLoadBinary(stream, m_fContinuity);
        NiStreamLoadBinary(stream, m_fBias);
    }

public:
    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    NiPoint3 m_DS;
    NiPoint3 m_DD;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

// src: PC_PDB_2019 0x141c52eb0
NiAnimationKey* NiTCBPosKey::CreateFromStream(NiStream& stream, unsigned int uiNumKeys)
{
    NiTCBPosKey* pkKeys = new NiTCBPosKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
        pkKeys[ui].LoadBinary(stream);
    return pkKeys;
}
}   // namespace f4m_141c52eb0
