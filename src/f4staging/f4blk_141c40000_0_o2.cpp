// src/f4staging/f4blk_141c40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSFixedString.h"

// @f4 0x141c40060
namespace f4m_141c40060 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c3fa50();

void FUN_141c40060(void)
{
    FUN_141c3fa50();
    return;
}
}   // namespace f4m_141c40060

// @f4 0x141c40070
namespace f4m_141c40070 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern "C" void FUN_141b0f2e0(__int64, __int64, int);
extern "C" void FUN_141b0f450(__int64, __int64);
extern "C" void FUN_141b41e60(__int64);
extern "C" void FUN_141c3fbe0();

__int64 FUN_141c40070(__int64 a0, int a1)
{
    unsigned int v1006;
    __int64 v1007;
    int count;
    __int64 offset;
    __int64 v1010;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1031;
    unsigned int v1032;
    __int64 v1033;
    __int64 v1047;
    __int64 v1048;
    __int64 v1062;
    __int64 v1078;
    __int64 v1079;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1095;
    __int64 v1109;
    __int64 v1126;
    __int64 v1127;
    __int64 v1141;
    unsigned int v1142;
    __int64 v1143;
    __int64 v1157;
    unsigned char t1;
    __int64 t11;
    int t13;
    unsigned char t18;
    unsigned char t26;
    v1006 = (unsigned int)((unsigned int)(a1));
    v1007 = (__int64)((__int64)(a0));
    t1 = (unsigned char)((unsigned char)(a1) & (unsigned char)2);
    if (t1 != (unsigned char)0) {
        count = *(int*)((char*)((__int64)(a0)) - 8);
        offset = (__int64)(count);
        v1010 = (__int64)((__int64)(a0) + (__int64)(-8));
        offset = (__int64)((__int64)(offset << (unsigned char)5) + (__int64)8);
        if (--count >= (int)0) {
            v1014 = (__int64)(v1007 + offset);
            do {
                v1015 = (__int64)(*(__int64*)((char*)(v1014) - 40));
                v1014 = (__int64)(v1014 - (__int64)32);
                if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                    v1016 = (__int64)((__int64)DAT_1438cce00);
                    v1017 = (__int64)((__int64)DAT_1438cc980);
                    FUN_141b0f450((__int64)(v1017), (__int64)(v1016));
                }
                v1031 = (__int64)((__int64)DAT_1438cc980);
                v1032 = (unsigned int)((unsigned int)0);
                v1033 = (__int64)(v1015);
                FUN_141b0f2e0((__int64)(v1031), (__int64)(v1033), (int)((int)(v1032)));
                v1047 = (__int64)(*(__int64*)((char*)(v1014) + 16));
                if (v1047 != (__int64)0) {
                    t11 = (__int64)((__int64)&*(int*)((char*)(v1047) + 8));
                    t13 = (int)_InterlockedDecrement((long*)(t11));
                    if (t13 == (int)0) {
                        v1048 = (__int64)(*(__int64*)((char*)(v1047)));
                        ((vc0*)(v1047))->s1();
                    }
                }
                v1062 = (__int64)(v1014);
                FUN_141b41e60((__int64)(v1062));
            } while (--count >= (int)0);
        }
        t18 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
        if (t18 != (unsigned char)0) {
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1078 = (__int64)((__int64)DAT_1438cce00);
                v1079 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1079), (__int64)(v1078));
            }
            v1093 = (__int64)((__int64)DAT_1438cc980);
            v1094 = (unsigned int)((unsigned int)0);
            v1095 = (__int64)(v1010);
            FUN_141b0f2e0((__int64)(v1093), (__int64)(v1095), (int)((int)(v1094)));
        }
        v1109 = (__int64)(v1010);
        return (__int64)(v1109);
    }
    FUN_141c3fbe0();
    t26 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
    if (t26 != (unsigned char)0) {
        if ((int)(*(int*)DAT_1438cce00) != (int)2) {
            v1126 = (__int64)((__int64)DAT_1438cce00);
            v1127 = (__int64)((__int64)DAT_1438cc980);
            FUN_141b0f450((__int64)(v1127), (__int64)(v1126));
        }
        v1141 = (__int64)((__int64)DAT_1438cc980);
        v1142 = (unsigned int)((unsigned int)0);
        v1143 = (__int64)(v1007);
        FUN_141b0f2e0((__int64)(v1141), (__int64)(v1143), (int)((int)(v1142)));
    }
    v1157 = (__int64)(v1007);
    return (__int64)(v1157);
}
}   // namespace f4m_141c40070

// @f4 0x141c401a0
namespace f4m_141c401a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e22fa8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141c40070(void*, int);

void* FUN_141c401a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e22fa8;
    if (apArg1->m18 != 0)
    {
        FUN_141c40070(apArg1->m18, 3);
    }
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_141c401a0

// @f4 0x141c40220
namespace f4m_141c40220 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bac0;

class NiMorphData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMorphData::GetRTTI() const
{
    return &DAT_145c0bac0;
}
}   // namespace f4m_141c40220

// @f4 0x141c40230
namespace f4m_141c40230 {
struct Record
{
    uint8_t storage[32];
};

struct RecordArray
{
    const void* dispatch;
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    Record* records;

    Record* FUN_141c40230(uint32_t index) const;
};

Record* RecordArray::FUN_141c40230(uint32_t index) const
{
    if (index < count)
        return records + index;
    return 0;
}
}   // namespace f4m_141c40230

// @f4 0x141c40250
namespace f4m_141c40250 {
struct Triple_141c40250
{
    uint32_t a, b, c;
};

struct TripleArray_141c40250
{
    uint32_t* data;
};

Triple_141c40250* FUN_141c40250(TripleArray_141c40250* array, Triple_141c40250* out, uint32_t index)
{
    uint64_t i = (uint64_t)index * 3;
    uint32_t* d = array->data;
    out->a = d[i];
    out->b = d[i + 1];
    out->c = d[i + 2];
    return out;
}
}   // namespace f4m_141c40250

// @f4 0x141c40280
namespace f4m_141c40280 {
__int64 FUN_141c40280(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141c40280

// @f4 0x141c40290
namespace f4m_141c40290 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char unk20;
};
void FUN_141c40290(UnknownRecord* record, unsigned char value)
{
    record->unk20 = value;
}
}   // namespace f4m_141c40290

// @f4 0x141c402a0
namespace f4m_141c402a0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kAnimationController = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiTimeController : public NiObject
{
public:
    NiTimeController();

private:
    unsigned char m_controllerState[56];
};

static_assert(sizeof(NiTimeController) == 72, "layout");

class NiPathData : public NiObject
{
};

class NiFloatData : public NiObject
{
};

class NiCloningProcess;

struct NiTFlags
{
    unsigned short m_uiFlags;

    void ClearBits(unsigned short mask) { m_uiFlags &= mask; }
    void SetBits(unsigned short mask) { m_uiFlags |= mask; }
};

class NiPathController;
extern "C" void FUN_141c403c0(NiPathController* source, NiPathController* clone,
    NiCloningProcess& kCloning);

class NiPathController : public NiTimeController
{
public:
    enum BankDir
    {
        BD_XAXIS,
        BD_YAXIS,
        BD_ZAXIS
    };

    __forceinline __declspec(nothrow) NiPathController() : NiTimeController()
    {
        unsigned short* pFlags = &m_uFlags.m_uiFlags;
        m_spPathData = nullptr;
        m_spPctData = nullptr;
        *pFlags = 0;
        m_uiLastPathIdx = 0;
        m_uiLastPctIdx = 0;
        *pFlags &= 0xffcb;
        m_fMaxBankAngle = 0.0f;
        m_fSmoothing = 0.0f;
        m_eBankDir = static_cast<BankDir>(1);
        m_sFollowAxis = 0;
        *pFlags &= 0xffbf;
        *pFlags |= 2;
        m_fMaxCurvature = 0.0f;
        m_pfPartialLength = nullptr;
        m_fTotalLength = -1.0f;
        *pFlags |= 1;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    NiTFlags m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPathData* m_spPathData;
    NiFloatData* m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

static_assert(sizeof(NiPathController) == 136, "layout");

// src: PC_PDB_2019 0x141c402a0
NiObject* NiPathController::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kAnimationController);
    NiPathController* clone = new NiPathController;
    FUN_141c403c0(this, clone, kCloning);
    return clone;
}
}   // namespace f4m_141c402a0

// @f4 0x141c403c0
namespace f4m_141c403c0 {
// src: PC_PDB_2019 0x141c403c0

class NiCloningProcess;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class NiObject : public NiRefObject {
protected:
    NiObject();
public:
    void CopyMembers(NiObject* dest, NiCloningProcess& data);
    virtual const class NiRTTI* GetRTTI() const;
    virtual class NiNode* IsNode();
    virtual const class NiNode* IsNode() const;
    virtual class NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual class BSGeometry* IsGeometry();
    virtual class NiTriStrips* IsTriStrips();
    virtual class BSTriShape* IsTriShape();
    virtual class BSDynamicTriShape* IsDynamicTriShape();
    virtual class BSSegmentedTriShape* IsSegmentedTriShape();
    virtual class BSSubIndexTriShape* IsSubIndexTriShape();
    virtual class NiGeometry* IsNiGeometry();
    virtual class NiTriBasedGeom* IsNiTriBasedGeom();
    virtual class NiTriShape* IsNiTriShape();
    virtual class NiParticles* IsParticlesGeom();
    virtual class NiParticleSystem* IsParticleSystem();
    virtual class BSLines* IsLinesGeom();
    virtual class NiLight* IsLight();
    virtual class bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual class bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual class bhkRigidBody* IsBhkRigidBody();
    virtual class bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual class bhkNPCollisionObject* IsBhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
};

template<class T> class NiPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void operator=(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value)
                _InterlockedIncrement(&value->refCount);
            ptr = value;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
private:
    T* ptr;
};


class NiPosData : public NiObject
{
public:
    unsigned int keyCount;
};
class NiFloatData : public NiObject {};

class NiTimeController : public NiObject
{
public:
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
private:
    unsigned char controllerState[56];
};

template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = static_cast<T>(1u << bit);
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};

void* NiMalloc(size_t size);

class NiPathController : public NiTimeController
{
public:
    void CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning);
    float GetTotalPathLength() const;

private:
    void SetConstVelocity(bool value)
    {
        m_uFlags.Set(4, value);
        if (value && m_uFlags.Get(0))
        {
            m_fTotalLength = GetTotalPathLength();
            m_uFlags.Set(0, false);
        }
    }

    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

void NiPathController::CopyMembers(NiPathController* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
    pkDest->m_uFlags = m_uFlags;
    if (m_spPathData)
        pkDest->m_spPathData = static_cast<NiPosData*>(m_spPathData->CreateClone(kCloning));
    if (m_spPctData)
        pkDest->m_spPctData = static_cast<NiFloatData*>(m_spPctData->CreateClone(kCloning));

    pkDest->m_uFlags.Set(2, m_uFlags.Get(2));
    pkDest->m_uFlags.Set(3, m_uFlags.Get(3));
    pkDest->m_eBankDir = m_eBankDir;
    pkDest->SetConstVelocity(m_uFlags.Get(4));
    pkDest->m_uFlags.Set(5, m_uFlags.Get(5));
    pkDest->m_fMaxBankAngle = m_fMaxBankAngle;
    pkDest->m_fSmoothing = m_fSmoothing;
    pkDest->m_sFollowAxis = m_sFollowAxis;
    pkDest->m_uFlags.Set(6, m_uFlags.Get(6));
    pkDest->m_uFlags.Set(1, m_uFlags.Get(1));

    if (m_pfPartialLength)
    {
        unsigned int count = m_spPathData ? m_spPathData->keyCount : 0;
        size_t bytes = sizeof(float) * count;
        pkDest->m_pfPartialLength = static_cast<float*>(NiMalloc(bytes));
        memcpy_s(pkDest->m_pfPartialLength, count * static_cast<unsigned int>(sizeof(float)), m_pfPartialLength, bytes);
    }
    pkDest->m_fTotalLength = m_fTotalLength;
}
}   // namespace f4m_141c403c0

// @f4 0x141c405a0
namespace f4m_141c405a0 {
// The part of the writer's vtable this function uses.  src: reasoned name
struct ChunkWriter;

struct ChunkWriterVtable
{
    void* m_pUnused[0x28 / 8];
    unsigned long long (*m_pWrite)(ChunkWriter* aSelf, const void* aData, unsigned int aSize);
};

// The writer the chunk fields are handed to.  src: reasoned name
struct ChunkWriter
{
    ChunkWriterVtable* m_pVtable;  // +0x00
    unsigned long long m_uiOffset; // +0x08
};

// The record that carries the writer.  src: reasoned name
struct ChunkRecord
{
    char pad0[0x398];
    ChunkWriter* m_pWriter;  // +0x398
};

// The chunk data being written.  src: reasoned name
struct Chunk
{
    char pad0[0x84];
    char m_data[0x08];
};

extern "C" void FUN_141ba6580(void* aChunk);
extern "C" void FUN_141bb9fe0(ChunkRecord* aRecord);

// Writes one field of the chunk through the record's writer.
// src: reasoned name
static __forceinline void WriteField(ChunkRecord* aRecord, Chunk* aChunk, unsigned int aOffset, unsigned int aSize)
{
    ChunkWriter* writer = aRecord->m_pWriter;
    writer->m_uiOffset += writer->m_pVtable->m_pWrite(writer, (char*)aChunk + aOffset, aSize);
}

// Writes the chunk's five fields and flushes the record twice.
// src: reasoned name
void FUN_141c405a0(Chunk* aChunk, ChunkRecord* aRecord)
{
    FUN_141ba6580(aChunk);
    WriteField(aRecord, aChunk, 0x48, 2);
    WriteField(aRecord, aChunk, 0x84, 4);
    WriteField(aRecord, aChunk, 0x74, 4);
    WriteField(aRecord, aChunk, 0x78, 4);
    WriteField(aRecord, aChunk, 0x7C, 2);
    FUN_141bb9fe0(aRecord);
    FUN_141bb9fe0(aRecord);
}
}   // namespace f4m_141c405a0

// @f4 0x141c40680
namespace f4m_141c40680 {
struct NiObject_141c40680
{
    virtual void vf0();
    virtual void release();
    long refCount;
};

struct NiPosData_141c40680
{
    uint8_t pad0[0x10];
    uint32_t count;
    uint8_t pad14[0x4];
    void* context;
    int32_t index;
};

struct NiStream_141c40680;

struct NiPathController_141c40680
{
    uint8_t pad0[0x48];
    uint16_t flags;
    uint8_t pad4a[0xe];
    NiObject_141c40680* pathData;
    NiObject_141c40680* pctData;
    uint8_t pad68[0x8];
    float totalLength;
    uint8_t pad74[0xc];
    float maxCurvature;
};

typedef float (*GetterFunc_141c40680)(void*, uint32_t);

extern GetterFunc_141c40680 DAT_145c0abb0[];

void FUN_141ba6680(void*);
NiObject_141c40680* FUN_141bba1a0(void*);
float FUN_141c41100(const NiPathController_141c40680*);

void FUN_141c40680(NiPathController_141c40680* object, NiStream_141c40680* stream)
{
    FUN_141ba6680(object);

    NiObject_141c40680* pathData = FUN_141bba1a0(stream);
    NiObject_141c40680* oldPathData = object->pathData;
    if (oldPathData != pathData)
    {
        if (pathData)
            _InterlockedIncrement(&pathData->refCount);
        object->pathData = pathData;
        if (oldPathData)
        {
            long count0 = _InterlockedDecrement(&oldPathData->refCount);
            if (count0 == 0)
            {
                oldPathData->release();
            }
        }
    }

    NiObject_141c40680* pctData = FUN_141bba1a0(stream);
    NiObject_141c40680* oldPctData = object->pctData;
    if (oldPctData != pctData)
    {
        if (pctData)
            _InterlockedIncrement(&pctData->refCount);
        object->pctData = pctData;
        if (oldPctData)
        {
            long count1 = _InterlockedDecrement(&oldPctData->refCount);
            if (count1 == 0)
            {
                oldPctData->release();
            }
        }
    }

    object->flags |= 1;
    if (((((uint8_t)(object->flags >> 4)) & 1) != 0) && ((((uint8_t)object->flags) & 1) != 0))
    {
        object->totalLength = FUN_141c41100(object);
        (&object->flags)[0] &= 0xfffe;
    }

    NiObject_141c40680* data = object->pathData;
    if (data)
    {
        NiPosData_141c40680* posData = (NiPosData_141c40680*)data;
        uint32_t count = posData->count;
        void* context = posData->context;
        if (count)
        {
            int32_t index = posData->index;
            GetterFunc_141c40680 getter = DAT_145c0abb0[index];
            object->maxCurvature = getter(context, count);
        }
    }
}
}   // namespace f4m_141c40680

// @f4 0x141c40770
namespace f4m_141c40770 {
// Registers the path controller with the stream: its base class's objects, then its position data and its float
// data when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    bool FUN_141ba66e0(NiStream& stream);   // NiTimeController::RegisterStreamables, the base class's own
};

// src: RTTI (NiPosData, NiFloatData)
class NiPosData : public NiObject
{
};

class NiFloatData : public NiObject
{
};

// src: RTTI (NiPathController); its two data fields named by their RTTI types.
class NiPathController : public NiTimeController
{
public:
    bool FUN_141c40770(NiStream& stream);

    unsigned char unknown010[0x48];
    NiPosData* posData;
    NiFloatData* floatData;
};

bool NiPathController::FUN_141c40770(NiStream& stream)
{
    if (!NiTimeController::FUN_141ba66e0(stream))
        return false;
    if (posData)
        posData->RegisterStreamables(stream);
    if (floatData)
        floatData->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c40770

// @f4 0x141c407e0
namespace f4m_141c407e0 {
uint64_t FUN_141ba6730();
class DispatchInterface141c407e0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_70 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_8e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_ac {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c407e0_bd {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141c407e0_d9 {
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
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c407e0(uint64_t arg1, uint64_t arg2)
{
    FUN_141ba6730();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c407e0_31*>(value2)->Invoke(arg1 + 0x48, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c407e0_52*>(value6)->Invoke(arg1 + 0x84, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c407e0_70*>(value10)->Invoke(arg1 + 0x74, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface141c407e0_8e*>(value14)->Invoke(arg1 + 0x78, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141c407e0_ac*>(value18)->Invoke(arg1 + 0x7c, 2);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value23 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    reinterpret_cast<DispatchInterface141c407e0_bd*>(arg2)->Invoke(value23);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    return reinterpret_cast<DispatchInterface141c407e0_d9*>(arg2)->Invoke(value26);
}
}   // namespace f4m_141c407e0

// @f4 0x141c40b60
namespace f4m_141c40b60 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    Object2* m58; // +0x58
    Object3* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142e23118[];
void FUN_141b3d920(void*);
void FUN_141ba6950(void*);

void FUN_141c40b60(Object* apArg1)
{
    apArg1->m0 = DAT_142e23118;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        apArg1->m58 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value3 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    FUN_141b3d920(apArg1->m68);
    if (apArg1->m60 != 0)
    {
        Object3* value6 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value6->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object2* value8 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m8) == 0)
        {
            value8->vf1();
        }
    }
    FUN_141ba6950(apArg1);
}
}   // namespace f4m_141c40b60

// @f4 0x141c40c00
namespace f4m_141c40c00 {
// src: PC_PDB_2019 0x141c40c00 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, virtual
// slots and template arguments of the stand-in types; template parameter names are ours)
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class NiTimeController;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiExtraDataContainer;
class NiFloatKey;
class NiPosKey;
class NiCamera;
class NiCollisionObject;

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x20)
class NiUpdateData
{
public:
    float fTime;
    unsigned char unknown004[0x4];
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 (overload groups in descending slot
// order), static member, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (the class template, from its instance NiPointer<NiPosData> (the parameter names are ours),
// members at their offsets, the size, 0x8)
template <class T0>
class NiPointer
{
public:
    T0* operator->() const { return m_pObject; }
    operator T0*() const { return m_pObject; }

    T0* m_pObject;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 27 to 39 overrides, members at their offsets, static
// member, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);

    static const NiRTTI ms_RTTI;

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned short, NiTimeController> (the
// parameter names are ours); the size, 0x2)
template <class T0, class T1>
class NiTFlags
{
public:
    bool GetBit(unsigned short uBit) const { return (Flags >> uBit) & 1; }

    T0 Flags;
};

// src: PDB 1.10.155 (class enum NiAnimationKey::KeyType, member m_fTime, GetKeyAt and its parameters, the size, 0x4)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

// The POSKEY entries of NiAnimationKey::ms_interps (src: PDB 1.10.155, the static table); the shared map does
// not name the table, so it is read through its placeholder at the POSKEY entries.
extern void (*DAT_145c0acd0[])(float, const NiAnimationKey*, const NiAnimationKey*, void*);   // DAT_145c0acd0

// src: PDB 1.10.155 (base, member m_Pos, static members, GetInterpFunction and its parameter, the size, 0x10)
class NiPosKey : public NiAnimationKey
{
public:
    static void (*GetInterpFunction(NiAnimationKey::KeyType eType))(float, const NiAnimationKey*, const NiAnimationKey*, void*)
    {
        return DAT_145c0acd0[eType];
    }

    static int ms_iSampleSize;
    static float ms_fSampleDelta;
    static NiPoint3 ms_kDefault;

    NiPoint3 m_Pos;
};

// src: PDB 1.10.155 (base, member m_fValue, static member, GenInterp and its parameters, the size, 0x8)
class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
    static float GenInterpDefault(float fTime, NiFloatKey* pkKeys, NiAnimationKey::KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);

    static float ms_fDefault;

    float m_fValue;
};

// src: PDB 1.10.155 (base over NiObject, the destructor, members at their offsets, static member, slots 27 to 31
// overrides, the size, 0x28)
class NiFloatData : public NiObject
{
public:
    virtual ~NiFloatData();
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);

    static const NiRTTI ms_RTTI;

    unsigned int m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiFloatKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    unsigned char unknown025[0x3];
};

// src: PDB 1.10.155 (base over NiObject, the destructor, members at their offsets, static member, slots 27 to 31
// overrides, the size, 0x28)
class NiPosData : public NiObject
{
public:
    virtual ~NiPosData();
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);

    static const NiRTTI ms_RTTI;

    unsigned int m_uiNumKeys;
    unsigned char unknown014[0x4];
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
    unsigned char unknown025[0x3];
};

// src: PDB 1.10.155 (member m_kCenter and m_fRadius; the size, 0x10)
class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 57, members at their offsets, SetRotate and
// SetTranslate and their parameters, static members, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void SetRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }
    void SetTranslate(const NiPoint3& kTrn)
    {
        m_kLocal.m_Translate.x = kTrn.x;
        m_kLocal.m_Translate.y = kTrn.y;
        m_kLocal.m_Translate.z = kTrn.z;
    }

    static const NiRTTI ms_RTTI;

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char unknown11f;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 40 to 49, members at their offsets, DontDoUpdate and its
// parameter, static member, the size, 0x48)
class NiTimeController : public NiObject
{
public:
    virtual ~NiTimeController();
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData&) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual bool TargetIsRequiredType() const = 0;

    bool DontDoUpdate(float fTime);

    static const NiRTTI ms_RTTI;

    NiTFlags<unsigned short, NiTimeController> m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    unsigned char unknown034[0x4];
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

// src: PC_PDB_2019 0x141c40c00 (the Update override)
// src: PDB 1.10.155 (base, enum BankDir with its values, members at their offsets, GetFollow,
// GetLoc and CalcRefFrame and their parameters, GenPathInterp and its parameters, static
// member, the size, 0x88)
class NiPathController : public NiTimeController
{
public:
    enum BankDir
    {
        NEGATIVE = -1,
        POSITIVE = 1
    };

    virtual ~NiPathController();
    virtual void Update(NiUpdateData& UpdateData);
    virtual bool TargetIsRequiredType() const;

    bool GetFollow() const { return m_uFlags.GetBit(5); }

protected:
    void GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);
    void CalcRefFrame(unsigned int uiIndex1, unsigned int uiIndex2, float fNormTime, NiMatrix3& kRefFrame);
    NiPoint3 GenPathInterp(int iI1, int iI2, float fNormTime);

public:

    static const NiRTTI ms_RTTI;

    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

// src: PC_PDB_2019 0x141c40c00
void NiPathController::Update(NiUpdateData& UpdateData)
{
    if (!m_spPctData)
        return;
    unsigned int uiNumKeys = m_spPctData->m_uiNumKeys;
    NiAnimationKey::KeyType eType = m_spPctData->m_eType;
    NiFloatKey* pkKeys = m_spPctData->m_pkKeys;
    if (!pkKeys)
        return;
    if (!m_spPathData)
        return;
    unsigned char ucKeySize = m_spPathData->m_ucKeySize;
    if (!m_spPathData->m_pkKeys)
        return;
    if (DontDoUpdate(UpdateData.fTime))
        return;

    unsigned int ui1;
    unsigned int ui2;
    float fNormTime;
    GetLoc(NiFloatKey::GenInterp(m_fScaledTime, pkKeys, eType, uiNumKeys, m_uiLastPctIdx, ucKeySize), ui1, ui2, fNormTime);
    if (GetFollow())
    {
        NiMatrix3 kRefFrame;
        CalcRefFrame(ui1, ui2, fNormTime, kRefFrame);
        NiAVObject* __restrict pT = static_cast<NiAVObject*>(m_pkTarget);
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[0] = kRefFrame.m_pEntry[0].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[1] = kRefFrame.m_pEntry[0].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[2] = kRefFrame.m_pEntry[0].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[0].m_pt[3] = kRefFrame.m_pEntry[0].m_pt[3];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[0] = kRefFrame.m_pEntry[1].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[1] = kRefFrame.m_pEntry[1].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[2] = kRefFrame.m_pEntry[1].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[1].m_pt[3] = kRefFrame.m_pEntry[1].m_pt[3];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[0] = kRefFrame.m_pEntry[2].m_pt[0];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[1] = kRefFrame.m_pEntry[2].m_pt[1];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[2] = kRefFrame.m_pEntry[2].m_pt[2];
        pT->m_kLocal.m_Rotate.m_pEntry[2].m_pt[3] = kRefFrame.m_pEntry[2].m_pt[3];
    }
    NiPoint3 kPos = GenPathInterp(ui1, ui2, fNormTime);
    static_cast<NiAVObject*>(m_pkTarget)->SetTranslate(kPos);
}

// src: PDB 1.10.155 (GenPathInterp and its parameters, from its copy in the same unit)
NiPoint3 NiPathController::GenPathInterp(int iI1, int iI2, float fNormTime)
{
    NiPoint3 kPos;
    NiAnimationKey::KeyType eType;
    unsigned char ucKeySize;
    NiPosKey* pkKeys;
    if (m_spPathData)
    {
        eType = m_spPathData->m_eType;
        ucKeySize = m_spPathData->m_ucKeySize;
        pkKeys = m_spPathData->m_pkKeys;
    }
    else
    {
        eType = NiAnimationKey::NOINTERP;
        ucKeySize = 0;
        pkKeys = 0;
    }
    (*NiPosKey::GetInterpFunction(eType))(fNormTime, pkKeys->GetKeyAt(iI1, ucKeySize), pkKeys->GetKeyAt(iI2, ucKeySize), &kPos);
    return kPos;
}

// Stand-in for GetLoc (matched in the tree): a same-unit, non-inlined body lets VC2012 see that GetLoc does not
// keep the addresses of ui1, ui2 and fNormTime, as in NiPathController.cpp.
// @f4-second-body 0x141c420e0
void NiPathController::GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime)
{
    unsigned int uiNumKeys = m_spPathData->m_uiNumKeys;
    if (fTime == 0.0f)
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    if (fTime == 1.0f)
    {
        uiI1 = uiNumKeys - 2;
        uiI2 = uiNumKeys - 1;
        fNormTime = 1.0f;
        return;
    }
    if (!m_pfPartialLength)
    {
        float fTotal = 0.0f;
        for (unsigned int i = 1; i < uiNumKeys; i++)
        {
            NiPosKey* p1 = (NiPosKey*)m_spPathData->m_pkKeys->GetKeyAt(i - 1, m_spPathData->m_ucKeySize);
            NiPosKey* p2 = (NiPosKey*)m_spPathData->m_pkKeys->GetKeyAt(i, m_spPathData->m_ucKeySize);
            float dx = p2->m_Pos.x - p1->m_Pos.x, dy = p2->m_Pos.y - p1->m_Pos.y, dz = p2->m_Pos.z - p1->m_Pos.z;
            fTotal += dx * dx + dy * dy + dz * dz;
            for (unsigned int j = 0; j < i; j++)
                fTotal += fTotal * m_fSmoothing * (float)j;
        }
        m_fTotalLength = fTotal;
        for (unsigned int k = 0; k < uiNumKeys; k++)
            m_fMaxCurvature += m_fMaxBankAngle * (float)k * fTotal;
    }
    float fDist = fTime * m_fTotalLength;
    unsigned int uiLo = 0;
    unsigned int uiHi = uiNumKeys - 1;
    while (uiHi - uiLo > 1)
    {
        unsigned int uiMid = (uiLo + uiHi) >> 1;
        if (m_pfPartialLength[uiMid] <= fDist)
            uiLo = uiMid;
        else
            uiHi = uiMid;
    }
    uiI1 = uiLo;
    uiI2 = uiLo + 1;
    float fLen = m_pfPartialLength[uiI2] - m_pfPartialLength[uiLo];
    if (fLen > 0.0f)
        fNormTime = (fDist - m_pfPartialLength[uiLo]) / fLen;
    else
        fNormTime = 0.0f;
    m_uiLastPathIdx = uiLo;
}
}   // namespace f4m_141c40c00

// @f4 0x141c40fd0
namespace f4m_141c40fd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char g_142c85658[];
extern unsigned char g_1438cc980[];
extern unsigned char g_1438cce00[];
__int64 FUN_141b0efd0(__int64, int, int, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b94ee0(__int64);
void FUN_141c1d5a0(__int64, __int64, int, int);

void FUN_141c40fd0(__int64 a0, __int64 a1, int a2, int a3)
{
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1027;
    __int64 v1028;
    unsigned int v1029;
    unsigned int v1030;
    __int64 v1035;
    __int64 v1044;
    __int64 v1045;
    __int64 v1059;
    __int64 v1060;
    __int64 v1076;
    unsigned int v1077;
    unsigned int v1078;
    __int64 v1079;
    __int64 v1093;
    unsigned char v1097;
    __int64 v1098;
    unsigned int v1099;
    unsigned int v1100;
    unsigned int v1101;
    __int64 v1102;
    unsigned int v1103;
    __int64 t13;
    __int64 t17;
    int t19;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (unsigned int)((unsigned int)(a3));
    v1009 = (unsigned int)((unsigned int)(a2));
    v1010 = (__int64)((__int64)(a0));
    v1011 = (__int64)((__int64)(a1));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 96) == v1007) {
        if ((int)(*(int*)g_1438cce00) != (int)2) {
            v1012 = (__int64)((__int64)g_1438cce00);
            v1013 = (__int64)((__int64)g_1438cc980);
            FUN_141b0f450((__int64)(v1013), (__int64)(v1012));
        }
        v1027 = (unsigned int)((unsigned int)0);
        v1028 = (__int64)((__int64)g_1438cc980);
        v1029 = (unsigned int)((unsigned int)0);
        v1030 = (unsigned int)(v1027 + (unsigned int)40);
        v1035 = (__int64)FUN_141b0efd0((__int64)(v1028), (int)((int)(v1030)), (int)((int)(v1029)), (int)((int)(v1027)));
        v1044 = (__int64)(v1035);
        if (v1035 != (__int64)0) {
            v1045 = (__int64)(v1035);
            FUN_141b94ee0((__int64)(v1045));
            v1059 = (__int64)((__int64)g_142c85658);
            *(int*)((char*)(v1044) + 16) = (int)((unsigned int)(v1007));
            *(__int64*)((char*)(v1044)) = (__int64)(v1059);
            *(__int64*)((char*)(v1044) + 24) = (__int64)(v1007);
            *(int*)((char*)(v1044) + 32) = (int)((unsigned int)(v1007));
            *(unsigned char*)((char*)(v1044) + 36) = (unsigned char)((unsigned char)(v1007));
        } else {
            v1044 = (__int64)(v1007);
        }
        v1060 = (__int64)(*(__int64*)((char*)(v1010) + 96));
        if (v1060 != v1044) {
            if (v1044 != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(v1044) + 8));
                _InterlockedIncrement((long*)(t13));
            }
            *(__int64*)((char*)(v1010) + 96) = (__int64)(v1044);
            if (v1060 != (__int64)0) {
                t17 = (__int64)((__int64)&*(int*)((char*)(v1060) + 8));
                t19 = (int)_InterlockedDecrement((long*)(t17));
                if (t19 == (int)0) {
                    (*(__int64*)((char*)(v1060)));
                    ((vc0*)(v1060))->s1();
                }
            }
        }
    }
    v1076 = (__int64)(*(__int64*)((char*)(v1010) + 96));
    v1077 = (unsigned int)(v1008);
    v1078 = (unsigned int)(v1009);
    v1079 = (__int64)(v1011);
    FUN_141c1d5a0((__int64)(v1076), (__int64)(v1079), (int)((int)(v1078)), (int)((int)(v1077)));
    v1093 = (__int64)(*(__int64*)((char*)(v1010) + 96));
    *(int*)((char*)(v1010) + 80) = (int)((unsigned int)(v1007));
    if (v1093 != (__int64)0) {
        v1007 = (unsigned int)(*(int*)((char*)(v1093) + 16));
        v1097 = (unsigned int)(*(unsigned char*)((char*)(v1093) + 36));
        v1098 = (__int64)(*(__int64*)((char*)(v1093) + 24));
    } else {
        v1098 = (__int64)(v1007);
        v1097 = (unsigned char)((unsigned char)0);
    }
    v1099 = (unsigned int)(*(int*)((char*)(v1098)));
    v1100 = (unsigned int)((unsigned int)(v1007) + (unsigned int)(-1));
    *(int*)((char*)(v1010) + 28) = (int)(v1099);
    v1101 = (unsigned int)((unsigned char)(v1097));
    v1102 = (unsigned int)(v1100 * v1101);
    v1103 = (unsigned int)(*(int*)((char*)(v1102) + v1098));
    *(int*)((char*)(v1010) + 32) = (int)(v1103);
    return;
}
}   // namespace f4m_141c40fd0
