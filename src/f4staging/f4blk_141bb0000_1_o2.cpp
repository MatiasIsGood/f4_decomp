// src/f4staging/f4blk_141bb0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141bb1240
namespace f4m_141bb1240 {
class NiObject;
class NiCloningProcess;
class NiNode;
class BSGeometry;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name).  Only the slots this function calls are named (RTTI casts).
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual NiNode* IsNode();               // slot 4
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual BSGeometry* IsGeometry();       // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);   // slot 26
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void PostLinkObject(NiObject* apObject);   // slot 42 (reasoned name)

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(const NiPointer& kPtr)
    {
        if (m_pObject != kPtr.m_pObject) {
            if (kPtr.m_pObject) {
                kPtr.m_pObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = kPtr.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

namespace BSSkin {
    class Instance : public NiObject {
    };
}

class NiProperty : public NiObject {
};

// src: PC_PDB_2019 (class name)
class NiAVObject : public NiObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
};

// src: PC_PDB_2019 (class and member names)
class BSGeometry : public NiAVObject {
public:
    void ProcessClone(NiCloningProcess& kCloning);
    void SetSkinInstance(BSSkin::Instance* apSkinInstance);

    uint8_t unk10[0x130 - 0x10];
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

// src: PC_PDB_2019 0x141bb1240
void BSGeometry::ProcessClone(NiCloningProcess& kCloning)
{
    NiAVObject::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(this, pkClone);
    BSGeometry* pkDest = static_cast<BSGeometry*>(pkClone);

    BSSkin::Instance* pkSkin = spSkinInstance.m_pObject;
    if (pkSkin) {
        NiObject* pkSkinClone = nullptr;
        if (kCloning.m_kCloneMap.GetAt(pkSkin, pkSkinClone)) {
            pkDest->SetSkinInstance(static_cast<BSSkin::Instance*>(pkSkinClone));
        } else {
            pkDest->SetSkinInstance(static_cast<BSSkin::Instance*>(spSkinInstance.m_pObject->CreateClone(kCloning)));
            spSkinInstance.m_pObject->ProcessClone(kCloning);
        }
    }

    if (pkDest->spProperties[1].m_pObject) {
        pkDest->spProperties[1].m_pObject->PostLinkObject(this);
    }
}
}   // namespace f4m_141bb1240

// @f4 0x141bb13a0
namespace f4m_141bb13a0 {
struct GeometryData;

struct GeometryProperty
{
    const void* dispatch;
    uint32_t references;
    uint32_t propertyFlags;
    const void* controller;
    const void* renderData;
};

struct SceneStream
{
    const void* dispatch;
    uint32_t version;
};

struct BSGeometry
{
    uint8_t sceneObjectState[0x108];
    uint64_t flags;
    uintptr_t rendererState;
    uintptr_t vertexDescription;
    uintptr_t boundsState;
    uintptr_t geometryState;
    GeometryProperty* properties[2];
    GeometryData* legacyData;

    void FUN_141bb13a0(SceneStream& stream);
};

void FUN_141b97e60(BSGeometry* geometry, SceneStream& stream);
void FUN_141bb14c0(BSGeometry* geometry, GeometryData* data);

void BSGeometry::FUN_141bb13a0(SceneStream& stream)
{
    FUN_141b97e60(this, stream);
    if (legacyData && stream.version < 0x70)
        FUN_141bb14c0(this, 0);

    const uint64_t hasPropertyRenderData = 1ULL << 46;
    GeometryProperty* property = properties[1];
    if (property && property->renderData)
        flags |= hasPropertyRenderData;
    property = properties[0];
    if (property && property->renderData)
        flags |= hasPropertyRenderData;
}
}   // namespace f4m_141bb13a0

// @f4 0x141bb1420
namespace f4m_141bb1420 {
struct Arg1;
class Object;

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
};

void FUN_141ba4630();

void FUN_141bb1420(Object* apThis, Arg1* apArg1)
{
	++apArg1->u14;
	FUN_141ba4630();
	apThis->V51();
}
}   // namespace f4m_141bb1420

// @f4 0x141bb1450
namespace f4m_141bb1450 {
uint64_t FUN_141ba40f0();

void FUN_141bb1450(uint64_t arg1)
{
    FUN_141ba40f0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value2 + 0x30) = (*reinterpret_cast<const uint64_t*>(value2 + 0x30) | 0x8000000000ULL);
    return;
}
}   // namespace f4m_141bb1450

// @f4 0x141bb1490
namespace f4m_141bb1490 {
class BSGeometry;

BSGeometry* FUN_141bb1490(BSGeometry* self)
{
    return self;
}
}   // namespace f4m_141bb1490

// @f4 0x141bb14a0
namespace f4m_141bb14a0 {
class BSGeometry;

int FUN_141bb14a0(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb14a0

// @f4 0x141bb14b0
namespace f4m_141bb14b0 {
class BSGeometry;

int FUN_141bb14b0(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb14b0

// @f4 0x141bb14c0
namespace f4m_141bb14c0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!_InterlockedDecrement(&m_uiRefCount))
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSSkin {
class Instance : public NiRefObject {};
}

class BSGeometry {
public:
    void SetSkinInstance(BSSkin::Instance* apSkinInstance);

    void* vtable;
    uint8_t objectData[0x28];
    NiTransform m_kLocal;
    uint8_t avObjectData[0xd0];
    NiPointer<BSSkin::Instance> spSkinInstance;
};

// NiTransform::IDENTITY
extern const NiTransform DAT_145c08db0;

// Sets the skin instance; a skinned geometry's local transform is the identity.  src: PC_PDB_2019 0x141bb14c0
void BSGeometry::SetSkinInstance(BSSkin::Instance* apSkinInstance)
{
    spSkinInstance = apSkinInstance;
    if (spSkinInstance)
        m_kLocal = DAT_145c08db0;
}
}   // namespace f4m_141bb14c0

// @f4 0x141bb15e0
namespace f4m_141bb15e0 {
// The object whose two slots are updated.  src: reasoned name
struct HandleHolder {
    char pad00[0x148];
    void* handle;   // +0x148
    void* source;   // +0x150
};

// Stores the handle and, when present, the pointer it carries.  src: reasoned name
void FUN_141bb15e0(HandleHolder* self, void* handle)
{
    self->handle = handle;

    if (handle != NULL)
        self->source = *reinterpret_cast<void**>(handle);
}
}   // namespace f4m_141bb15e0

// @f4 0x141bb1600
namespace f4m_141bb1600 {
// Reasoned: sets the value at 0x150 and mirrors it into the optional slot at 0x148.
struct FUN_141bb1600_Object
{
    void FUN_141bb1600(void* value);

    uint8_t unk000[0x148];
    void**  mirror; // 0x148
    void*   value;  // 0x150
};

void FUN_141bb1600_Object::FUN_141bb1600(void* v)
{
    void** m = mirror;
    value = v;
    if (m)
        *m = v;
}
}   // namespace f4m_141bb1600

// @f4 0x141bb1620
namespace f4m_141bb1620 {
struct Obj_141bb1620 {
    char pad[0x148];
    void** primary;
    void* fallback;
};

void* FUN_141bb1620(Obj_141bb1620* self)
{
    if (self->primary)
        return *self->primary;
    return self->fallback;
}
}   // namespace f4m_141bb1620

// @f4 0x141bb1640
namespace f4m_141bb1640 {
// src: PC_PDB_2019 0x141bb1640 (declaration types; members are read and written at byte offsets)

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint8_t DAT_142e161d8[];
uint8_t* FUN_141ba4850(uint8_t*);

struct Vol141bb1640_138_uint64_t
{
    uint8_t pad0[0x138];
    uint64_t volatile f;
};

uint64_t FUN_141bb1640(uint64_t a0, uint64_t a1, uint64_t a2)
{
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    int32_t r3;
    FUN_141ba4850((uint8_t*)a0);
    *(uint64_t*)((uint8_t*)(uint8_t*)a0) = (uint64_t)DAT_142e161d8;
    *(float*)((uint8_t*)(uint8_t*)a0 + 0x120) = DAT_145c08da0;
    *(float*)((uint8_t*)(uint8_t*)a0 + 0x124) = DAT_145c08da4;
    ((float*)((uint8_t*)(uint8_t*)a0 + 0x128))[0] = DAT_145c08da8;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x12c) = 0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x130) = (uint64_t)0;
    ((Vol141bb1640_138_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x140) = (uint64_t)0;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x148) = a1;
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x150) = a2;
    ((uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x159))[0] = (uint8_t)0x0;
    t0 = ((Vol141bb1640_138_uint64_t*)((uint8_t*)(uint8_t*)a0))->f;
    if ((t0 != (uint64_t)0)) {
        ((Vol141bb1640_138_uint64_t*)((uint8_t*)(uint8_t*)a0))->f = (uint64_t)0;
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))(t0);
        }
    }
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x130);
    if ((t2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x130) = (uint64_t)0;
        r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((r3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    return a0;
}
}   // namespace f4m_141bb1640

// @f4 0x141bb1730
namespace f4m_141bb1730 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<uint64_t>(NiBinaryStream& stream, uint64_t* values, uint32_t count)
{
    stream.Read(values, count * sizeof(uint64_t));
}
}   // namespace f4m_141bb1730

// @f4 0x141bb1750
namespace f4m_141bb1750 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual uint64_t Write(const void* buffer, uint32_t bytes);

    uint64_t currentPos;
};

void FUN_141bb1750(NiBinaryStream* __restrict pkStream, const uint64_t* pkValues, unsigned int uiCount) {
    auto pVtbl = *(uint64_t**)pkStream;
auto result = ((uint64_t (__fastcall*)(NiBinaryStream*, const void*, uint64_t))pVtbl[0x6])(pkStream, pkValues, 8u * uiCount);
pkStream->currentPos += result;
}
}   // namespace f4m_141bb1750

// @f4 0x141bb1780
namespace f4m_141bb1780 {
// FUN_141bb1780: writes 8 bytes from the given buffer to the stream at +0x398 (its virtual function 5) and moves the
// stream's position on by what was written.
// src: reasoned (name unknown)

class Stream_141bb1780 {
public:
    virtual void   Unk00();
    virtual void   Unk01();
    virtual void   Unk02();
    virtual void   Unk03();
    virtual void   Unk04();
    virtual size_t Write(const void* a_data, uint32_t a_size);  // 28

    uint64_t position;  // 08
};

struct Object_141bb1780 {
    void FUN_141bb1780(const void* a_data);

    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    Stream_141bb1780* stream;  // 398
};

void Object_141bb1780::FUN_141bb1780(const void* a_data)
{
    Stream_141bb1780* s = stream;
    s->position += s->Write(a_data, 8);
}
}   // namespace f4m_141bb1780

// @f4 0x141bb17b0
namespace f4m_141bb17b0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<uint64_t>(NiStream& stream, uint64_t& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace f4m_141bb17b0

// @f4 0x141bb1830
namespace f4m_141bb1830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141bb0ca0(void*, int);

void* FUN_141bb1830(void* apArg1, int apArg2)
{
    FUN_141bb0ca0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141bb1830

// @f4 0x141bb18a0
namespace f4m_141bb18a0 {
class ParticleData {
public:
    virtual void Reserved();
    virtual void Destroy();

    long referenceCount;
};

struct Particles {
    char base[0x130];
    ParticleData* data;
};

void FUN_141bb18a0(Particles* particles, ParticleData* replacement)
{
    ParticleData* previous = particles->data;
    if (previous == replacement)
        return;

    if (replacement)
        _InterlockedIncrement(&replacement->referenceCount);

    particles->data = replacement;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
        previous->Destroy();
}
}   // namespace f4m_141bb18a0

// @f4 0x141bb18e0
namespace f4m_141bb18e0 {
class BSGeometry;

int FUN_141bb18e0(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb18e0

// @f4 0x141bb18f0
namespace f4m_141bb18f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a0f0;

class BSGeometry {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSGeometry::GetRTTI() const
{
    return &DAT_145c0a0f0;
}
}   // namespace f4m_141bb18f0

// @f4 0x141bb1900
namespace f4m_141bb1900 {
class BSGeometry;

int FUN_141bb1900(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb1900

// @f4 0x141bb1910
namespace f4m_141bb1910 {
class BSGeometry;

int FUN_141bb1910(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb1910

// @f4 0x141bb1920
namespace f4m_141bb1920 {
class BSGeometry;

int FUN_141bb1920(const BSGeometry*)
{
    return 0;
}
}   // namespace f4m_141bb1920

// @f4 0x141bb1930
namespace f4m_141bb1930 {
// A game object whose header carries a packed bitfield at offset 0x108.
struct FlagHolder {
    char prefix[0x108];
    uint64_t flags;
};

// get_packed_flag_bit46: reads bit 46 of the packed flags word (src: reasoned name).
uint64_t get_packed_flag_bit46(const FlagHolder* holder)
{
    return (holder->flags >> 46) & 1;
}
}   // namespace f4m_141bb1930

// @f4 0x141bb1940
namespace f4m_141bb1940 {
// name: set/clear bit at +0x30

// src: reasoned name (sets or clears one bit of a 64-bit flag word at offset 0x30)
void SetFlagBit64_141bb1940(void* object, uint32_t bit, bool set)
{
    uint64_t mask = static_cast<uint64_t>(1) << bit;
    if (set) {
        *(uint64_t*)((char*)object + 0x30) |= mask;
    } else {
        *(uint64_t*)((char*)object + 0x30) &= ~mask;
    }
}
}   // namespace f4m_141bb1940

// @f4 0x141bb1960
namespace f4m_141bb1960 {
uint64_t FUN_141bb1960(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) | 0x400000000000ULL);
        return 0x400000000000ULL;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x108) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x108) & 0xffffbfffffffffffULL);
    return 0xffffbfffffffffffULL;
}
}   // namespace f4m_141bb1960

// @f4 0x141bb1990
namespace f4m_141bb1990 {
class BSGeometry;

void FUN_141bb1990(BSGeometry*)
{
}
}   // namespace f4m_141bb1990

// @f4 0x141bb19a0
namespace f4m_141bb19a0 {
struct __declspec(align(16)) NiPoint3Temp
{
    float x, y, z, w;
};

struct NiTransform
{
    float m[3][4];
    NiPoint3 translate;
    float scale;
};

class NiBound
{
public:
    void Update(const NiBound& bound, const NiTransform& xform);

    NiPoint3 center;
    float radius;
};

// src: PC_PDB_2019 0x141bb19a0
void NiBound::Update(const NiBound& bound, const NiTransform& xform)
{
    NiPoint3Temp t;
    t.x = bound.center.y * xform.m[1][0] + bound.center.x * xform.m[0][0] + bound.center.z * xform.m[2][0];
    t.y = bound.center.x * xform.m[0][1] + bound.center.y * xform.m[1][1] + bound.center.z * xform.m[2][1];
    t.z = bound.center.x * xform.m[0][2] + bound.center.y * xform.m[1][2] + bound.center.z * xform.m[2][2];
    __m128 r = _mm_mul_ps(_mm_load_ps(&t.x), _mm_set1_ps(xform.scale));
    center.x = _mm_cvtss_f32(r);
    center.y = _mm_cvtss_f32(_mm_shuffle_ps(r, r, 0x55));
    center.z = _mm_cvtss_f32(_mm_shuffle_ps(r, r, 0xaa));
    center.x += xform.translate.x;
    center.y += xform.translate.y;
    center.z += xform.translate.z;
    radius = bound.radius * xform.scale;
}
}   // namespace f4m_141bb19a0

// @f4 0x141bb1f80
namespace f4m_141bb1f80 {
extern "C" void FUN_141bc67a0(void* self, void* item);

struct Cls_141bb1f80 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Arg_141bb1f80 {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" void FUN_141bb1f80(Cls_141bb1f80* self, Arg_141bb1f80* arg)
{
    void* r8 = *arg->data;
    self->unk00 = *static_cast<uint32_t*>(r8);
    self->unk04 = *(static_cast<uint32_t*>(r8) + 1);
    self->unk08 = *(static_cast<uint32_t*>(r8) + 2);
    self->unk0c = *(static_cast<uint32_t*>(r8) + 3);
    uint32_t bx = 1;
    if (bx < arg->unk12) {
        do {
            void* rdx = arg->data[bx];
            FUN_141bc67a0(self, rdx);
            uint32_t n = arg->unk12;
            ++bx;
            if (bx >= n) break;
        } while (true);
    }
}
}   // namespace f4m_141bb1f80
