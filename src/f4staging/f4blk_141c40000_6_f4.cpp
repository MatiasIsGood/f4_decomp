// src/f4staging/f4blk_141c40000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c460e0
namespace f4m_141c460e0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiTransformController : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c460e0
template <>
void NiTArray<NiPointer<NiTransformController>, NiTNewInterface<NiPointer<NiTransformController> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiTransformController>(0)) {
                base[i] = NiPointer<NiTransformController>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiTransformController>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiTransformController> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiTransformController>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiTransformController> >::Deallocate(saved);
}
}   // namespace f4m_141c460e0

// @f4 0x141c46890
namespace f4m_141c46890 {
// src: PC_PDB_2019 0x141c46890

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
private:
    const char* data;
};

class NiTextKey
{
public:
    static void* operator new[](size_t bytes)
    {
        return MemoryManager::GetSingleton()->Allocate(bytes, 0, false);
    }

    void FUN_141c56b10(const BSFixedString& value); // NiTextKey::SetText
    float time;
    BSFixedString text;
};

class NiCloningProcess;
struct NiRTTI;
extern "C" const NiRTTI DAT_145c0bb88;

class NiExtraData
{
public:
    virtual ~NiExtraData();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    void CopyMembers(NiExtraData* pDest, NiCloningProcess& kCloning);
private:
    unsigned int refCount;
    const char* name;
};

class NiTextKeyExtraData : public NiExtraData
{
public:
    void CopyMembers(NiTextKeyExtraData* pDest, NiCloningProcess& kCloning);
private:
    unsigned int m_uiNumKeys;
    NiTextKey* m_pKeys;
};

void NiTextKeyExtraData::CopyMembers(NiTextKeyExtraData* pDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);
    pDest->m_uiNumKeys = m_uiNumKeys;
    if (m_uiNumKeys > 0 && GetRTTI() == &DAT_145c0bb88)
    {
        pDest->m_pKeys = new NiTextKey[m_uiNumKeys];
        for (unsigned int i = 0; i < m_uiNumKeys; ++i)
        {
            pDest->m_pKeys[i].time = m_pKeys[i].time;
            pDest->m_pKeys[i].FUN_141c56b10(m_pKeys[i].text);
        }
    }
    else
        pDest->m_pKeys = 0;
}
}   // namespace f4m_141c46890

// @f4 0x141c469d0
namespace f4m_141c469d0 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41ca0
    BSFixedString();
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    void* data;
};

// A Gamebryo stream over a file or buffer.  src: PC_PDB_2019 (class name)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual size_t DoRead(void* buffer, size_t bytes);  // src: reasoned name

    size_t Read(void* buffer, size_t bytes)
    {
        size_t read = DoRead(buffer, bytes);
        absoluteCurrentPos += read;
        return read;
    }

    size_t absoluteCurrentPos;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiStream {
public:
    virtual ~NiStream();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;

    NiBinaryStream* input;  // src: reasoned name
};

// One named time point of an animation.  src: PC_PDB_2019 (class name)
class NiTextKey {
public:
    NiTextKey() {}

    // src: PC_PDB_2019 0x141c56ba0
    void LoadBinary(NiStream& stream);

    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    float time;
    BSFixedString text;
};

// src: PC_PDB_2019 (class name)
class NiObject : public NiRefObject {
public:
    virtual void LoadBinary(NiStream& stream);
};

// src: PC_PDB_2019 (class name)
class NiExtraData : public NiObject {
public:
    // src: PC_PDB_2019 0x141b96400
    virtual void LoadBinary(NiStream& stream);

    BSFixedString name;
};

// src: PC_PDB_2019 (class name)
class NiTextKeyExtraData : public NiExtraData {
public:
    virtual void LoadBinary(NiStream& stream);

    uint32_t numKeys;  // src: reasoned name
    NiTextKey* keys;   // src: reasoned name
};

// src: PC_PDB_2019 0x141c469d0
void NiTextKeyExtraData::LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);

    uint32_t count;
    stream.input->Read(&count, sizeof(count));
    if (count) {
        NiTextKey* loaded = new NiTextKey[count];
        for (uint32_t i = 0; i < count; ++i) {
            loaded[i].LoadBinary(stream);
        }
        keys = loaded;
        numKeys = count;
    }
}
}   // namespace f4m_141c469d0

// @f4 0x141c46c90
namespace f4m_141c46c90 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiExtraData : public NiObject {
public:
    // NiExtraData::NiExtraData  // src: PC_PDB_2019 0x141b965e0
    NiExtraData();
    uint8_t pad010[0x8];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiTextKeyExtraData : public NiExtraData {
public:
    NiTextKeyExtraData() : field018(0), field020(0) {}
    static NiObject* CreateObject();

    uint32_t field018;  // src: reasoned (+0x18)
    uint32_t unk01c;  // src: reasoned (not set by the constructor)
    void* field020;  // src: reasoned (+0x20)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c46c90
NiObject* NiTextKeyExtraData::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiTextKeyExtraData), 0, false);
    if (memory) {
        return new (memory) NiTextKeyExtraData;
    }
    return 0;
}
}   // namespace f4m_141c46c90
