// src/f4staging/f4blk_141c60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c66140
namespace f4m_141c66140 {
// The thread's current memory context id.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* buffer, uint32_t* initFence) throw();

public:
    // src: PC_PDB_2019 (the singleton lives in a static buffer built on first use)
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    static char DAT_1438cc980[];       // cbuffer
    static uint32_t DAT_1438cce00;     // uiinitFence
};

class NiCloningProcess;
class NiObject;

// src: PC_PDB_2019 (NiPSysData, 0xb0 bytes)
class __declspec(align(16)) NiPSysData
{
public:
    virtual ~NiPSysData();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* p);

protected:
    NiPSysData() throw();

    char m_baseData[0xa8];   // 08 (NiObject, NiGeometryData and particle fields this function does not touch)
};

class NiAVObject;
class NiNode;
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
template <class T> class NiTObjectArray;

// src: PC_PDB_2019 (NiTArray: a growable array; m_usESize counts the used slots)
template <class T>
class __declspec(novtable) NiTArray
{
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) :
        m_usMaxSize(maxSize), m_usSize(0), m_usESize(0), m_usGrowBy(growBy)
    {
        m_pBase = 0;
    }
    virtual ~NiTArray();

    T* m_pBase;            // 08
    uint16_t m_usMaxSize;  // 10
    uint16_t m_usSize;     // 12
    uint16_t m_usESize;    // 14
    uint16_t m_usGrowBy;   // 16
};

// src: PC_PDB_2019 (NiTPrimitiveArray: a growable array of plain values)
template <class T>
class NiTPrimitiveArray : public NiTArray<T>
{
public:
    NiTPrimitiveArray(uint16_t maxSize = 0, uint16_t growBy = 1) : NiTArray<T>(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

// src: PC_PDB_2019 (NiMeshPSysData, Gamebryo/CoreLibs/NiParticle/NiMeshPSysData.h)
class NiMeshPSysData : public NiPSysData
{
public:
    NiMeshPSysData() : m_bFillPoolsOnLoad(false), m_uiDefaultPoolSize(0) {}

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiMeshPSysData* pkDest, NiCloningProcess& kCloning) throw();

    NiPointer<NiNode> m_spParticleMeshes;                                       // B0
    bool m_bFillPoolsOnLoad;                                                    // B8
    uint32_t m_uiDefaultPoolSize;                                               // BC
    NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject> >*> m_kPools;        // C0
};

// src: PC_PDB_2019 0x141c66140
NiObject* NiMeshPSysData::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContextScope scope(0x3e);
    NiMeshPSysData* pkObject = new NiMeshPSysData;
    CopyMembers(pkObject, kCloning);
    return reinterpret_cast<NiObject*>(pkObject);
}
}   // namespace f4m_141c66140

// @f4 0x141c66250
namespace f4m_141c66250 {
uint64_t FUN_141c638b0();
class DispatchInterface141c66250_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c66250_5a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141c66250(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141c638b0();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    const uint64_t callResult421 = reinterpret_cast<DispatchInterface141c66250_2a*>(value291)->Invoke(arg3);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg2 + 0xb0);
    if (!(value481 == callResult421)) {
        if (!(callResult421 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult421)->value);
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0xb0) = callResult421;
        if (!(value481 == 0)) {
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value481);
                reinterpret_cast<DispatchInterface141c66250_5a*>(value481)->Invoke();
            }
        }
    }
    const uint8_t value931 = *reinterpret_cast<const uint8_t*>(arg1 + 0xb8);
    *reinterpret_cast<uint8_t*>(arg2 + 0xb8) = static_cast<uint8_t>(static_cast<uint32_t>(value931));
    return static_cast<uint32_t>(value931);
}
}   // namespace f4m_141c66250

// @f4 0x141c662d0
namespace f4m_141c662d0 {
class NiAVObject;
class NiMeshPSysData;
class NiStream;

template <class T>
class NiPointer {
public:
    T* object;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);

class NiMemObject {
public:
    static void* operator new(size_t size) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(size, 0, false);
    }
};

template <class T>
class NiTArray : public NiMemObject {
public:
    NiTArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1) {
        maxSize = static_cast<uint16_t>(initialMaxSize);
        size = 0;
        effectiveSize = 0;
        growBy = static_cast<uint16_t>(initialGrowBy);
        base = nullptr;
    }

    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element) {
        if (index >= size) {
            size = static_cast<uint16_t>(index + 1);
            if (element != 0) {
                effectiveSize++;
            }
        } else {
            if (element != 0) {
                if (base[index] == 0) {
                    effectiveSize++;
                }
            } else {
                if (base[index] != 0) {
                    effectiveSize--;
                }
            }
        }
        base[index] = element;
    }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T> {
public:
    NiTObjectArray(uint32_t initialMaxSize = 0, uint32_t initialGrowBy = 1)
        : NiTArray<T>(initialMaxSize, initialGrowBy) {}

    virtual ~NiTObjectArray();
};

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual size_t ReadRaw(void* buffer, uint32_t bytes);

    size_t Read(void* buffer, uint32_t bytes) {
        size_t bytesRead = ReadRaw(buffer, bytes);
        absoluteCurrentPos += bytesRead;
        return bytesRead;
    }

    size_t absoluteCurrentPos;
};

class NiStream {
public:
    uint8_t pad000[0x200];
    uint32_t fileVersion;
    uint8_t pad204[0x194];
    NiBinaryStream* inputStream;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& stream, T& value) {
    stream.inputStream->Read(&value, static_cast<uint32_t>(sizeof(T)));
}

extern "C" void FUN_141c63d40(NiMeshPSysData* data, NiStream& stream);
extern "C" void FUN_141c66e40(NiMeshPSysData* data, uint32_t numGenerations);
extern "C" void FUN_141bb9fe0(NiStream& stream);
extern "C" void FUN_141c67450(void* pools, uint32_t size);
extern "C" void FUN_1403de4c0(NiTObjectArray<NiPointer<NiAVObject>>* pool, uint32_t size);

class NiMeshPSysData {
public:
    virtual void LoadBinary(NiStream& stream);

    uint8_t pad08[0x0a];
    uint16_t maxNumParticles;
    uint8_t pad14[0xa4];
    bool fillPoolsOnLoad;
    uint8_t padB9[3];
    uint32_t defaultPoolSize;
    NiTArray<NiTObjectArray<NiPointer<NiAVObject>>*> pools;
};

// src: RTTI, modding community
void NiMeshPSysData::LoadBinary(NiStream& stream) {
    FUN_141c63d40(this, stream);

    if (stream.fileVersion <= 0x0A010000u) {
        defaultPoolSize = maxNumParticles;
        FUN_141c66e40(this, 1);
    } else {
        NiStreamLoadBinary(stream, defaultPoolSize);

        uint8_t fillPools;
        NiStreamLoadBinary(stream, fillPools);
        fillPoolsOnLoad = (fillPools != 0);

        uint32_t numGenerations;
        NiStreamLoadBinary(stream, numGenerations);
        FUN_141c67450(&pools, numGenerations);

        for (uint32_t i = 0; i < numGenerations; ++i) {
            uint32_t poolSize;
            NiStreamLoadBinary(stream, poolSize);
            if (poolSize > 0) {
                NiTObjectArray<NiPointer<NiAVObject>>* pool =
                    new NiTObjectArray<NiPointer<NiAVObject>>();
                FUN_1403de4c0(pool, poolSize);
                pools.SetAt(i, pool);
            }
        }
    }

    FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c662d0

// @f4 0x141c664e0
namespace f4m_141c664e0 {
uint64_t FUN_141c63f40();
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c664e0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c664e0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c63f40();
    const uint64_t callResult241 = FUN_141bba1a0(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0xb0);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0xb0) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue621 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue621 != 0) {
                return callResult241;
            } else {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult711 = reinterpret_cast<DispatchInterface141c664e0_47*>(value291)->Invoke();
                return callResult711;
            }
        }
    }
}
}   // namespace f4m_141c664e0

// @f4 0x141c66540
namespace f4m_141c66540 {
class BinaryStream;
class GeometryData {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct MeshParticleData {
    char base[0xb0];
    GeometryData* geometry;
};

extern bool FUN_141c63f50(MeshParticleData* particles, BinaryStream* stream);

bool FUN_141c66540(MeshParticleData* particles, BinaryStream* stream)
{
    if (!FUN_141c63f50(particles, stream))
        return false;

    particles->geometry->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c66540

// @f4 0x141c66590
namespace f4m_141c66590 {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* buffer, size_t byteCount);

    size_t bytesWritten;
};

struct NiObject;

struct NiStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void SaveLinkID(NiObject* object);

    uint8_t padding_8[0x398];
    NiBinaryStream* binaryStream;

    template <class T> void WriteValue(T value) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(&value, sizeof(T));
    }

    void WriteBytes(const void* buffer, size_t byteCount) {
        NiBinaryStream* sink = binaryStream;
        sink->bytesWritten += sink->Write(buffer, byteCount);
    }
};

struct NiMeshPSysData;

void FUN_141c63f60(NiMeshPSysData* data, NiStream* stream);

struct PoolEntry {
    uint8_t padding_0[0x10];
    uint16_t maxSize;
};

struct NiMeshPSysData {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void SaveBinary(NiStream* stream);

    uint8_t base_8[0xa8];
    NiObject* particleMeshes;
    bool fillPoolsOnLoad;
    uint8_t padding_b9[3];
    uint32_t defaultPoolSize;
    uint8_t padding_c0[8];
    PoolEntry** pools;
    uint8_t padding_d0[2];
    uint16_t poolCount;
};

// src: RTTI (NiMeshPSysData, virtual function slot 30); the method name and field names come from the New Vegas twin
void NiMeshPSysData::SaveBinary(NiStream* stream)
{
    FUN_141c63f60(this, stream);
    stream->WriteBytes(&defaultPoolSize, 4);
    stream->WriteValue(fillPoolsOnLoad);
    stream->WriteValue<uint32_t>(poolCount);
    for (uint32_t i = 0; i < poolCount; ++i) {
        if (pools[i]) {
            stream->WriteValue<uint32_t>(pools[i]->maxSize);
        } else {
            stream->WriteValue<uint32_t>(0);
        }
    }
    stream->SaveLinkID(particleMeshes);
}
}   // namespace f4m_141c66590

// @f4 0x141c666b0
namespace f4m_141c666b0 {
class ParticleGeometry {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual bool IsEqual(const ParticleGeometry* other);
};

struct MeshParticleData {
    char base[0xb0];
    ParticleGeometry* geometry;
};

extern bool FUN_141c63fc0(const MeshParticleData*, const MeshParticleData*);

bool FUN_141c666b0(const MeshParticleData* data, const MeshParticleData* other)
{
    if (!FUN_141c63fc0(data, other))
        return false;

    return data->geometry->IsEqual(other->geometry) != false;
}
}   // namespace f4m_141c666b0

// @f4 0x141c66cd0
namespace f4m_141c66cd0 {
// src: RTTI (.?AVNiAVObject@@); vtable slot 45 takes one bool (reasoned)
class NiAVObject {
public:
    virtual ~NiAVObject();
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
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Slot45(bool value);
};

// src: reasoned layout. The node holding the particle meshes (its child array storage at +0x128, NiNode's).
struct ParticleMeshNode {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    NiAVObject** children;  // 128
};

// src: RTTI (.?AVNiMeshPSysData@@); fields from this function
class NiMeshPSysData {
public:
    virtual ~NiMeshPSysData();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    uint16_t addedCount;        // A0
    uint16_t activeCount;       // A2
    uint32_t unkA4;
    void* unkA8;
    ParticleMeshNode* meshes;   // B0
};

void FUN_141c644a0(NiMeshPSysData* data);  // the base data's reset

// src: RTTI (slot 45 of NiMeshPSysData's vtable) and a reasoned name. Passes false to every particle mesh beyond the
// active ones, then runs the base data's reset.
void ResetMeshes(NiMeshPSysData* data)
{
    for (uint16_t i = data->activeCount; i < data->addedCount + data->activeCount; ++i) {
        NiAVObject* mesh = data->meshes->children[i];
        if (mesh) {
            mesh->Slot45(false);
        }
    }
    FUN_141c644a0(data);
}
}   // namespace f4m_141c66cd0

// @f4 0x141c66d50
namespace f4m_141c66d50 {
uint64_t FUN_141c66d50(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0xd2);
    if (!(static_cast<uint32_t>(arg2) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        return value3;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_141c66d50
