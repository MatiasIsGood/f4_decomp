// src/f4staging/f4blk_141ba0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x141bae120
namespace f4m_141bae120 {
void FUN_141ba40f0(void*);
void FUN_141badc90(void*);

void FUN_141bae120(void* apArg1)
{
    FUN_141ba40f0(apArg1);
    FUN_141badc90(apArg1);
}
}   // namespace f4m_141bae120

// @f4 0x141bae150
namespace f4m_141bae150 {
// Updates the camera's world bound: its center is the camera's world position.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;     // 00
    NiPoint3 translate;   // 30
    float scale;          // 3C
};

struct NiBound
{
    NiPoint3 center;   // 00
    float radius;      // 0C
};

// src: RTTI (NiAVObject; bases NiObjectNET, NiObject); world and worldBound after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char unknown008[0x68];
    NiTransform world;     // 070
    NiBound worldBound;    // 0B0
};

// src: RTTI (NiCamera)
class NiCamera : public NiAVObject
{
public:
    void FUN_141bae150();   // NiCamera's UpdateWorldBound (src: CommonLibF4 NiAVObject.h, slot 33)
};

void NiCamera::FUN_141bae150()
{
    worldBound.center = world.translate;
}
}   // namespace f4m_141bae150

// @f4 0x141bae180
namespace f4m_141bae180 {
void FUN_141bac360();

void FUN_141bae180(void)
{
    FUN_141bac360();
    return;
}
}   // namespace f4m_141bae180

// @f4 0x141bae190
namespace f4m_141bae190 {
extern const void* const DAT_142e15e38[];
void FUN_141ba3b50(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI NiCamera; REASONED; destroys the object and conditionally releases its storage.
void* DeleteNiCamera(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e15e38;
    FUN_141ba3b50(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141bae190

// @f4 0x141bae1f0
namespace f4m_141bae1f0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a0c8;

class NiCamera {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiCamera::GetRTTI() const
{
    return &DAT_145c0a0c8;
}
}   // namespace f4m_141bae1f0

// @f4 0x141bae200
namespace f4m_141bae200 {
// src: REASONED initializes selected object fields from the argument and defaults.
uint8_t* InitializeFieldsFromArgumentAt18And0And8And10(uint8_t* fields, uint8_t value) {
    fields[24] = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_141bae200

// @f4 0x141bae220
namespace f4m_141bae220 {
struct Result
{
    float value000;
    float value004;
    float value008;
    float value00c;
    float value010;
    float value014;
    uint8_t value018;
};

Result* FUN_141bae220(Result* object, float value000, float value004, float value008, float value00c, float value010, float value014, uint8_t value018)
{
    object->value000 = value000;
    object->value004 = value004;
    object->value008 = value008;
    object->value00c = value00c;
    object->value010 = value010;
    object->value014 = value014;
    object->value018 = value018;
    return object;
}
}   // namespace f4m_141bae220

// @f4 0x141bae260
namespace f4m_141bae260 {
struct NiStream;

struct NiBinaryStream
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual uint64_t Read(void*, uint64_t);

    uint64_t m_uiRead;
};

struct NiBound
{
    float m_x;
    float m_y;
    float m_z;
    float m_radius;
};

class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation() : Ptr(0) {}
        TConstPtrAllocation(T* apPtr) : Ptr(apPtr) {}
        operator T*() const { return Ptr; }
        T* Ptr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    public:
        TPtrAllocation() {}
        TPtrAllocation(T* apPtr) : TConstPtrAllocation<T>(apPtr) {}
    };
    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount, unsigned int auiAlign, bool abClear)
    {
        unsigned int uiSize = auiCount * sizeof(NiPoint3);
        TPtrAllocation<NiPoint3> kAlloc((NiPoint3*)MemoryManager::Instance().Allocate(uiSize, auiAlign, true));
        if (abClear && kAlloc.Ptr && uiSize)
            memset(kAlloc.Ptr, 0, uiSize);
        return kAlloc;
    }
    TPtrAllocation<NiPoint3> AllocateVertices(unsigned int auiCount) const { return AllocateVertices(auiCount, 16, false); }
    void* m_vtable;
    uint64_t m_base;
    uint16_t m_usVertices;
    uint16_t m_usID;
    uint16_t m_usDirtyFlags;
    uint16_t m_usDataFlags;
    uint64_t m_unknown18;
    NiBound m_kBound;
    TPtrAllocation<NiPoint3> VertexA;
    void* NormalA;
    void* ColorA;
    void* TextureA;
    uint64_t VBLock;
    uint32_t m_uiMaterialCRC;
    void* m_spAdditionalGeomData;
    uint8_t m_ucKeepFlags;
    uint8_t m_ucCompressFlags;
    bool m_bSaveVertexData;
    bool m_bIgnoreKeepFlags;

    unsigned short GetTextureSets() const { return m_usDataFlags & 1; }
    void FUN_141bae260(NiStream& kStream);
};

void FUN_141b94a40(void*, void*);
void FUN_141bba2c0(NiStream*, uint32_t);
void FUN_141bb2520(void*, NiStream*);
void FUN_141ba9d20(NiStream*, void*, uint32_t);
void FUN_141bb9fe0(void*);

struct NiStream
{
};

void NiGeometryData::FUN_141bae260(NiStream& kStream)
{
    unsigned int uiID;
    unsigned char bHasVertex;
    unsigned char bHasNormal;
    unsigned char bHasColor;

    FUN_141b94a40(this, &kStream);

    NiBinaryStream* stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    uint64_t read = stream->Read(&uiID, 4);
    stream->m_uiRead += read;
    FUN_141bba2c0(&kStream, uiID);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x10, 2);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x68, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x69, 1);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasVertex, 1);
    stream->m_uiRead += read;

    if (bHasVertex != 0)
    {
        this->VertexA = AllocateVertices(this->m_usVertices);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read((NiPoint3*)this->VertexA, ((uint64_t)((unsigned int)this->m_usVertices * 3)) << 2);
            stream->m_uiRead += read;
        }
        else
        {
            memset(this->VertexA, 0, sizeof(NiPoint3) * this->m_usVertices);
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    unsigned int vertexCount = this->m_usVertices;
    read = stream->Read((uint8_t*)this + 0x16, 2);
    stream->m_uiRead += read;

    if ((this->m_usDataFlags & 0xf000) != 0)
        vertexCount *= 3;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x58, 4);
    stream->m_uiRead += read;

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasNormal, 1);
    stream->m_uiRead += read;

    if (bHasNormal != 0)
    {
        unsigned int normalSize = vertexCount * 3;
        normalSize <<= 2;
        this->NormalA = MemoryManager::Instance().Allocate(normalSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->NormalA, ((uint64_t)(vertexCount * 3)) << 2);
            stream->m_uiRead += read;
        }
    }

    FUN_141bb2520(&this->m_kBound, &kStream);

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read(&bHasColor, 1);
    stream->m_uiRead += read;

    if (bHasColor != 0)
    {
        unsigned int colorSize = (unsigned int)this->m_usVertices << 4;
        void* color = MemoryManager::Instance().Allocate(colorSize, 4, true);
        if (color != 0 && colorSize != 0)
            memset(color, 0, colorSize);
        this->ColorA = color;

        if (this->m_bSaveVertexData)
            FUN_141ba9d20(&kStream, color, this->m_usVertices);
    }

    if (GetTextureSets() > 0)
    {
        unsigned int textureSize = (unsigned int)this->m_usVertices << 3;
        this->TextureA = MemoryManager::Instance().Allocate(textureSize, 4, true);

        if (this->m_bSaveVertexData)
        {
            stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
            read = stream->Read(this->TextureA, ((uint64_t)((unsigned int)this->m_usVertices * 2)) << 2);
            stream->m_uiRead += read;
        }
    }

    stream = *(NiBinaryStream**)((uint8_t*)&kStream + 0x398);
    read = stream->Read((uint8_t*)this + 0x14, 2);
    stream->m_uiRead += read;
    FUN_141bb9fe0(&kStream);
}
}   // namespace f4m_141bae260

// @f4 0x141bae5f0
namespace f4m_141bae5f0 {
uint64_t FUN_141b94a50();
uint64_t FUN_141bba1a0(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141bae5f0_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141bae5f0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b94a50();
    const uint64_t callResult241 = FUN_141bba1a0(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (value291 == callResult241) {
        return callResult241;
    } else {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x60) = callResult241;
        if (value291 == 0) {
            return callResult241;
        } else {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (atomicValue561 != 0) {
                return callResult241;
            } else {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                const uint64_t callResult651 = reinterpret_cast<DispatchInterface141bae5f0_41*>(value291)->Invoke();
                return callResult651;
            }
        }
    }
}
}   // namespace f4m_141bae5f0

// @f4 0x141bae650
namespace f4m_141bae650 {
struct NiStream;

struct GeometryDataAttachment_141bae650 {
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
    virtual bool RegisterStreamables(NiStream* stream);
};

struct NiGeometryData {
    char unknown[0x60];
    GeometryDataAttachment_141bae650* attachment;

    bool FUN_141bae650(NiStream* stream);
};

bool FUN_141b94a60(NiGeometryData* geometry, NiStream* stream);

bool NiGeometryData::FUN_141bae650(NiStream* stream)
{
    if (!FUN_141b94a60(this, stream)) {
        return false;
    }
    if (attachment && !attachment->RegisterStreamables(stream)) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bae650

// @f4 0x141bae6b0
namespace f4m_141bae6b0 {
class NiBound;
class NiColorA;
class NiGeometryData;
class NiObject;
class NiStream;
class NiBound {
public:
    void SaveBinary(NiStream &);
};
class NiColorA {
public:
    static void SaveBinary(NiStream &, NiColorA *, unsigned int);
};
class NiGeometryData {
public:
    virtual void SaveBinary(NiStream & kStream);
};
class NiObject {
public:
    virtual void SaveBinary(NiStream &);
};

// src: PC_PDB_2019 0x141bae6b0
void NiGeometryData::SaveBinary(NiStream & kStream)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kStream;
    int64_t *v1;
    int64_t v2;
    int64_t v3;
    uint32_t v4;
    char home_8;
    char home_10;
    char home_18;
    uint16_t home_20;
    uint32_t  s48;

    ((NiObject *)((uint8_t *)self))->NiObject::SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    s48 = 0;
    v2 = (*(int64_t (**)(int64_t *, uint32_t *, uint64_t))(*v1 + 0x30))(v1,&s48,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x10,2);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x68,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x69,1);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_8 = *(int64_t *)(self + 0x30) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_8,1);
    v1[1] = v1[1] + v2;
    if ((home_8 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v2 = (*(int64_t (**)(int64_t *, uint64_t, uint32_t))(*v1 + 0x30))(v1,*(uint64_t *)(self + 0x30), ((uint32_t)*(uint16_t *)(self + 0x10) + (uint32_t)*(uint16_t *)(self + 0x10) * 2) * 4);
        v1[1] = v1[1] + v2;
    }
    if (*(int64_t *)(self + 0x48) == 0) {
        *(uint16_t *)(self + 0x16) = *(uint16_t *)(self + 0x16) & 0xfffe;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x16,2);
    v1[1] = v1[1] + v2;
    v4 = (uint32_t)*(uint16_t *)(self + 0x10);
    if ((*(uint16_t *)(self + 0x16) & 0xf000) != 0) {
        v4 = v4 * 3;
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    v2 = (*(int64_t (**)(int64_t *, uint8_t *, uint64_t))(*v1 + 0x30))(v1,self + 0x58,4);
    v1[1] = v1[1] + v2;
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_10 = *(int64_t *)(self + 0x38) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_10,1);
    v1[1] = v1[1] + v2;
    if ((home_10 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x38), (uint64_t)(uint32_t)(v4 * 12));
    }
    ((NiBound *)((uint8_t *)(self + 0x20)))->SaveBinary(*(NiStream *)(a1));
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_18 = *(int64_t *)(self + 0x40) != 0;
    v2 = (*(int64_t (**)(int64_t *, char *, uint64_t))(*v1 + 0x30))(v1,&home_18,1);
    v1[1] = v1[1] + v2;
    if ((home_18 != '\0') && (self[0x6a] != (uint8_t)0x0)) {
        NiColorA::SaveBinary(*(NiStream *)(a1), (NiColorA *)(*(uint8_t **)(self + 0x40)), (uint32_t)*(uint16_t *)(self + 0x10));
    }
    v3 = (*(uint16_t *)(self + 0x16) & 1) * (uint32_t)*(uint16_t *)(self + 0x10);
    if (((v3 != 0) && (*(int64_t *)(self + 0x48) != 0)) && (self[0x6a] != (uint8_t)0x0)) {
        v1 = *(int64_t **)(a1 + 0x3a0);
        v1[1] += (*(uint64_t (**)(int64_t *, uint64_t, uint64_t))(*v1 + 0x30))(v1, *(uint64_t *)(self + 0x48), (uint64_t)(uint32_t)(v3 * 8));
    }
    v1 = *(int64_t **)(a1 + 0x3a0);
    home_20 = *(uint16_t *)(self + 0x14) & 0x7000;
    v2 = (*(int64_t (**)(int64_t *, uint16_t *, uint64_t))(*v1 + 0x30))(v1,&home_20,2);
    v1[1] = v1[1] + v2;
    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x58))(a1,*(uint64_t *)(self + 0x60));
    return;
}
}   // namespace f4m_141bae6b0

// @f4 0x141baec60
namespace f4m_141baec60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x10];
    Object2* m60; // +0x60
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e16038[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);

void* FUN_141baec60(Object* apArg1)
{
    apArg1->m0 = DAT_142e16038;
    if (apArg1->m60 != 0)
    {
        Object2* value = apArg1->m60;
        apArg1->m60 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    void* value5 = apArg1->m30;
    if (DAT_1438cce00 != 2)
    {
        void* value3 = apArg1->m30;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value5 = value3;
    }
    FUN_141b0f2e0(DAT_1438cc980, value5, 1);
    apArg1->m30 = 0;
    void* value9 = (&apArg1->m38)[0];
    if (DAT_1438cce00 != 2)
    {
        void* value7 = (&apArg1->m38)[0];
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value9 = value7;
    }
    FUN_141b0f2e0(DAT_1438cc980, value9, 1);
    (&apArg1->m38)[0] = 0;
    void* value13 = apArg1->m40;
    if (DAT_1438cce00 != 2)
    {
        void* value11 = apArg1->m40;
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value13 = value11;
    }
    FUN_141b0f2e0(DAT_1438cc980, value13, 1);
    apArg1->m40 = 0;
    void* value17 = (&apArg1->m48)[0];
    if (DAT_1438cce00 != 2)
    {
        void* value15 = (&apArg1->m48)[0];
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        value17 = value15;
    }
    FUN_141b0f2e0(DAT_1438cc980, value17, 1);
    (&apArg1->m48)[0] = 0;
    if (apArg1->m60 != 0)
    {
        Object2* value19 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value19->vf1();
        }
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
    return DAT_142c4cc38;
}
}   // namespace f4m_141baec60

// @f4 0x141baedc0
namespace f4m_141baedc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* FUN_142936d38(void* dst, int val, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baedc0 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[0x1e];
    void* unk30;
};

extern "C" void FUN_141baedc0(Cls_141baedc0* self, uint8_t flag)
{
    if (self->unk30 == nullptr) {
        uint32_t size = static_cast<uint32_t>(self->unk10) * 12;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->unk30 = FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    }
    if (flag != 0) {
        uint64_t size = static_cast<uint64_t>(self->unk10) * 12;
        FUN_142936d38(self->unk30, 0, size);
    }
}
}   // namespace f4m_141baedc0

// @f4 0x141baee60
namespace f4m_141baee60 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* FUN_142936d38(void* dst, int value, uint64_t size);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141baee60 {
    uint8_t unk00[0x10];
    uint16_t unk10;
    uint8_t unk12[4];
    uint16_t unk16;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" void FUN_141baee60(Cls_141baee60* self, uint8_t clear)
{
    uint32_t stride = 1;
    if ((self->unk16 & 0xf000U) != 0) {
        stride = 3;
    }
    if (self->unk38 == nullptr) {
        uint32_t count = self->unk10;
        uint32_t size = count * stride;
        size = size * 3;
        size = size << 2;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->unk38 = FUN_141b0efd0(&DAT_1438cc980, size, 4, true);
    }
    if (clear != 0) {
        uint64_t count = self->unk10;
        uint64_t size = count * stride;
        size = size * 3;
        size = size << 2;
        FUN_142936d38(self->unk38, 0, size);
    }
}
}   // namespace f4m_141baee60
