// src/f4staging/f4blk_141160000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411675c0
namespace f4m_1411675c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_140d09b30(void*, void*, int);
void FUN_140e8f060(void*, void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41fe0(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_1411675c0(Object* apArg1, void* apArg2)
{
    void* value3;
    if (apArg1->m8 != 0)
    {
        value3 = &apArg1->m8->m0->m10;
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 = DAT_1458d4178 | 1;
            FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
        value3 = DAT_1458d4170;
    }
    void* result3 = FUN_141b41fe0(value3);
    FUN_140d09b30(apArg2, result3, 0);
    FUN_140e8f060(&apArg1->m10, apArg2);
}
}   // namespace f4m_1411675c0

// @f4 0x141167cb0
namespace f4m_141167cb0 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool FUN_140023740(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    FUN_140023740(handle, actor.m_pointer);
    return actor;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();
    virtual void vf01();
    virtual void vf02();
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiRefCount;        // 08
};

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;

// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::QString)
    const char* FUN_141b41fe0() const;

    const char* m_data;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: PC_PDB_2019 (CombatMeleeDebugData)
class CombatMeleeDebugData : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 (CombatMeleeDebugData::AttackData)
    struct AttackData
    {
        // src: reasoned name (the attack's angle and distance limits, saved as one block of floats)
        struct AttackLimits
        {
            float values[6];
        };

        enum RESULT
        {
        };

        BSFixedString sAttack;      // 00 src: reasoned name
        AttackLimits Limits;        // 08 src: reasoned name
        NiPoint3 Location;          // 20 src: reasoned name
        float fScore;               // 2c src: reasoned name
        RESULT eResult;             // 30 src: reasoned name
    };

    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    NiPoint3 AttackerLocation;          // 10
    NiPoint3 AttackerRotation;          // 1c
    NiPoint3 TargetLocation;            // 28
    ActorHandle hTarget;                // 34
    BSTArray<AttackData> ResultArray;   // 38
};

// src: PC_PDB_2019 0x141167cb0
void CombatMeleeDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(AttackerLocation);
    apSaveGameBuffer->Write(AttackerRotation);
    apSaveGameBuffer->Write(TargetLocation);
    SaveActor(apSaveGameBuffer, hTarget);
    const BSTArray<AttackData>* results = &ResultArray;
    const uint32_t count = results ? ResultArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        const AttackData& data = (*results)[i];
        apSaveGameBuffer->SaveString(data.sAttack.FUN_141b41fe0(), 0);
        apSaveGameBuffer->SaveDataEndian(&data.Limits, sizeof(data.Limits), sizeof(float), 0);
        apSaveGameBuffer->Write(data.Location);
        apSaveGameBuffer->Write(data.fScore);
        apSaveGameBuffer->SaveDataEndian(&data.eResult, 4, 4, 0);
    }
}
}   // namespace f4m_141167cb0

// @f4 0x141167f60
namespace f4m_141167f60 {
// src: checked FO4 Buffer serialization reference; nested 56-byte record stride and all read widths independently reconstructed.
struct Point{float x,y,z;};struct Bounds{Point minimum,maximum;};struct String{const char* value;};struct Handle{unsigned value;};struct Buffer{void FUN_140d06e20(void*,unsigned,unsigned);void FUN_14001de60(Handle*);unsigned FUN_140d06dc0();void FUN_140d06d40(String*);};struct Record{String name;Bounds bounds;Point field20;unsigned field2c,field30,field34;};struct Array{Record* data;unsigned count,capacity;void FUN_14116ca90(unsigned);};
struct Object{void* unk0;void* unk8;Point field10,field1c,field28;Handle field34;Array records;void FUN_14108b4c0(Buffer*);void FUN_141167f60(Buffer*);};
void Object::FUN_141167f60(Buffer* b){FUN_14108b4c0(b);b->FUN_140d06e20(&field10,12,4);b->FUN_140d06e20(&field1c,12,4);b->FUN_140d06e20(&field28,12,4);b->FUN_14001de60(&field34);unsigned count=b->FUN_140d06dc0();records.FUN_14116ca90(count);for(unsigned i=0;i<count;++i){Record& r=records.data[i];b->FUN_140d06d40(&r.name);b->FUN_140d06e20(&r.bounds,24,4);b->FUN_140d06e20(&r.field20,12,4);b->FUN_140d06e20(&r.field2c,4,4);b->FUN_140d06e20(&r.field30,4,4);}}
}   // namespace f4m_141167f60
