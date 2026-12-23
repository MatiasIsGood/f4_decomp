// src/f4staging/f4blk_141bb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bbb0e0
namespace f4m_141bbb0e0 {
struct Object_141bbb0e0;

struct Record_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0(Object_141bbb0e0* stream);

    long refCount;                                  
};

struct BinaryStream_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual uint64_t unk18();
};

struct ObjectSizes_141bbb0e0 {
    uint64_t unk00;                                 
    uint32_t* sizes;                                
    uint32_t unk10;                                 
    uint32_t count;                                 
    uint32_t changedCount;                          
};

struct Object_141bbb0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual uint64_t unka0();
    virtual void unka8(uint64_t value);

    uint8_t unk08Data[0x318];                       
    Record_141bbb0e0** objects;                   
    uint32_t unk328;                                
    uint32_t objectCount;                           
    uint32_t unk330;                                
    uint32_t unk334;                                
    ObjectSizes_141bbb0e0 objectSizes;              
    uint8_t unk354[0x44];                           
    BinaryStream_141bbb0e0* outputStream;           
    void* inputStream;                              
    void* resourceBuckets;                          
};

void FUN_141bbf600(ObjectSizes_141bbb0e0* sizes, uint32_t count);
void FUN_141bbbd20(Object_141bbb0e0* stream);
void FUN_141bbc2f0(Object_141bbb0e0* stream);
void FUN_141bbc820(Object_141bbb0e0* stream);
void FUN_141bbc760(Object_141bbb0e0* stream);
void FUN_141bbec70(void* chains);

// src: PC_PDB_2019 0x141bbb0e0
bool FUN_141bbb0e0(Object_141bbb0e0* stream)
{
    stream->unk80();

    ObjectSizes_141bbb0e0* sizes = &stream->objectSizes;
    FUN_141bbf600(sizes, stream->objectCount);

    stream->unk68();
    FUN_141bbbd20(stream);

    uint64_t link = stream->unka0();
    FUN_141bbc2f0(stream);
    FUN_141bbc820(stream);
    FUN_141bbc760(stream);

    uint32_t i = 0;
    while (i < stream->objectCount)
    {
        Record_141bbb0e0* object = stream->objects[i];
        uint64_t before = stream->outputStream->unk18();
        object->unkf0(stream);
        uint64_t after = stream->outputStream->unk18();
        uint32_t delta = (uint32_t)(after - before);

        if (i >= sizes->count)
        {
            sizes->count = i + 1;
            if (delta != 0)
                ++sizes->changedCount;
        }
        else
        {
            uint32_t* values = sizes->sizes;
            if (delta != 0)
            {
                if (values[i] == 0)
                    ++sizes->changedCount;
            }
            else
            {
                if (values[i] != 0)
                    --sizes->changedCount;
            }
        }
        sizes->sizes[i] = delta;
        ++i;
    }

    stream->unk90();
    stream->unka8(link);

    uint32_t j = 0;
    while (j < stream->objectCount)
    {
        Record_141bbb0e0* object = stream->objects[j];
        if (object)
        {
            stream->objects[j] = 0;
            long count0 = _InterlockedDecrement(&object->refCount);
            if (count0 == 0)
                object->unk08();
        }
        ++j;
    }

    stream->objectCount = 0;
    stream->unk330 = 0;
    FUN_141bbec70(&stream->resourceBuckets);
    return true;
}
}   // namespace f4m_141bbb0e0

// @f4 0x141bbb2a0
namespace f4m_141bbb2a0 {
// Registers each top-level object of the stream.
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

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }
    T* operator->() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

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

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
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

    void FUN_141bbb2a0();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::FUN_141bbb2a0()
{
    for (uint32_t i = 0; i < topObjects._freeIdx; ++i)
        topObjects._data[i]->RegisterStreamables(*this);
}
}   // namespace f4m_141bbb2a0

// @f4 0x141bbb430
namespace f4m_141bbb430 {
// Writes the number of top-level objects, then a link to each of them.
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

// Layouts after CommonLibF4 NiSmartPointer.h and NiTLargeArray.h.
template <class T>
class NiPointer
{
public:
    operator T*() const { return _ptr; }

    T* _ptr;
};

template <class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();

    T* _data;
    uint32_t _capacity;
    uint32_t _freeIdx;
    uint32_t _size;
    uint32_t _growBy;
};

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

// src: RTTI (NiStream). Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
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

    void FUN_141bbb430();

    unsigned char unknown008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > topObjects;   // src: CommonLibF4 NiStream.h
    unsigned char unknown378[0x28];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

void NiStream::FUN_141bbb430()
{
    uint32_t count = topObjects._freeIdx;
    ostr->Write(&count, sizeof(count));
    for (uint32_t i = 0; i < count; ++i)
        SaveLinkID(topObjects._data[i]);
}
}   // namespace f4m_141bbb430

// @f4 0x141bbb670
namespace f4m_141bbb670 {
// Binary stream the object stream reads from and writes to.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetPosition();
    virtual void GetBufferInfo(void* info);
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t absolutePosition;  // 08
};

// Object stream; only the fields used here.
struct NiStream {
    uint8_t unk000[0x32c];
    uint32_t objectCount;  // 32C
    uint8_t unk330[0x70];
    NiBinaryStream* stream;  // 3A0

    uint64_t FUN_141bbb670();
};

// Writes a zero size for every object and returns where the table starts.
uint64_t NiStream::FUN_141bbb670()
{
    uint64_t start = stream->GetPosition();
    uint32_t size = 0;
    for (uint32_t i = 0; i < objectCount; ++i) {
        NiBinaryStream* output = stream;
        output->absolutePosition += output->DoWrite(&size, 4);
    }
    return start;
}
}   // namespace f4m_141bbb670

// @f4 0x141bbb700
namespace f4m_141bbb700 {
struct OutStream3 {
    virtual void v0(); virtual void v1();
    virtual void v10(uint64_t delta);
    virtual uint64_t v18();
    virtual void v4(); virtual void v5();
    virtual uint64_t v30(const uint32_t* val, uint32_t sz);
    uint64_t pos08;
};

struct WriterObj {
    uint8_t unk00[0x340];
    uint32_t* arr340;
    uint32_t unk348;
    uint32_t count34c;
    uint8_t unk350[0x3a0 - 0x350];
    OutStream3* stream3a0;
};

bool write_u32_arr(WriterObj* self, uint64_t a2) {
    int64_t diff = (int64_t)(self->stream3a0->v18() - a2);
    self->stream3a0->v10((uint64_t)(-diff));
    for (uint32_t i = 0; i < self->count34c; ++i) {
        uint32_t val = self->arr340[i];
        OutStream3* s = self->stream3a0;
        s->pos08 += s->v30(&val, 4);
    }
    return true;
}
}   // namespace f4m_141bbb700

// @f4 0x141bbb7a0
namespace f4m_141bbb7a0 {
// BSStream slot 22: reads one 32-bit value per entry into a counted array.

struct NiBinaryStream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual size_t DoRead(void* buffer, size_t bytes);
    size_t absolutePos;
};

struct CountedArray
{
    void* first;
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
    uint32_t nonZero;
    inline void SetAt(uint32_t index, uint32_t value)
    {
        if (index >= size)
        {
            size = index + 1;
            if (value != 0)
                ++nonZero;
        }
        else if (value != 0)
        {
            if (data[index] == 0)
                ++nonZero;
        }
        else if (data[index] != 0)
            --nonZero;
        data[index] = value;
    }
};

struct BSStream
{
    uint32_t header[0xcb];
    uint32_t count;
    uint32_t word330;
    uint32_t word334;
    CountedArray values;
    uint32_t tailWords[0x10];
    NiBinaryStream* istr;
};

void FUN_141bbf600(CountedArray* array, uint32_t count);

bool FUN_141bbb7a0(BSStream* self)
{
    CountedArray* values = &self->values;
    FUN_141bbf600(values, self->count);
    uint32_t i = 0;
    for (; i < self->count; ++i)
    {
        NiBinaryStream* s = self->istr;
        uint32_t v = 0;
        s->absolutePos += s->DoRead(&v, 4);
        values->SetAt(i, v);
    }
    return true;
}
}   // namespace f4m_141bbb7a0

// @f4 0x141bbb870
namespace f4m_141bbb870 {
// The global lock.  src: reasoned name
extern "C" char DAT_145c0a238[];

// Resets the sub-object.  src: reasoned name
extern "C" void FUN_141bbea20(void* aSub);

// The Windows lock functions.  src: CRT
extern "C" __declspec(dllimport) void EnterCriticalSection(void* aLock);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* aLock);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x318];
    char m_sub318[0x90];  // 0x318
    void* m_p3a8;         // 0x3a8
};

// Resets the sub-object under the global lock.
// src: reasoned name
void FUN_141bbb870(Self* self)
{
    EnterCriticalSection(DAT_145c0a238);
    FUN_141bbea20((char*)self + 0x318);
    memset(&self->m_p3a8, 0, sizeof(self->m_p3a8));
    LeaveCriticalSection(DAT_145c0a238);
}
}   // namespace f4m_141bbb870

// @f4 0x141bbb8c0
namespace f4m_141bbb8c0 {
// Does nothing (an empty override or callback).
void FUN_141bbb8c0()
{
}
}   // namespace f4m_141bbb8c0

// @f4 0x141bbb8d0
namespace f4m_141bbb8d0 {
// src: PC_PDB_2019 0x141bbb8d0
// NiStream::SetSelectiveUpdateFlagsTTTFRecursive — clear 0x10, set 0xe, walk child array.

struct NiNode;
struct NiAVObject;

// src: PC_PDB_2019 0x141bbb8d0: recursive entry thunk
extern "C" void DAT_189bbb929(void* stream, NiAVObject* object);
struct NiAVObject
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* v04();
    char pad[0x108 - 8];
    volatile unsigned __int64 flags;
};

struct NiNode
{
    char pad[0x128];
    NiAVObject** children;
    char pad2[2];
    unsigned short count;
};

class NiStream
{
public:
    void SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject);
};

void NiStream::SetSelectiveUpdateFlagsTTTFRecursive(NiAVObject* pkAVObject)
{
    unsigned __int64 flags = pkAVObject->flags;
    flags &= ~0x10ull;
    flags |= 0xeull;
    pkAVObject->flags = flags;
    NiNode* node = pkAVObject->v04();
    if (!node)
        return;
    for (unsigned int i = 0; i < node->count; ++i)
    {
        NiAVObject* child = node->children[i];
        if (child)
            SetSelectiveUpdateFlagsTTTFRecursive(child);
    }
}
}   // namespace f4m_141bbb8d0

// @f4 0x141bbb960
namespace f4m_141bbb960 {
class DispatchInterface141bbb960_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141bbb960_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint32_t FUN_141bbb960(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141bbb960_2d*>(value1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1), 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x398);
    const uint32_t value6 = outputValue1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141bbb960_49*>(value5)->Invoke(arg2, value6);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint32_t value10 = outputValue1;
    *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(value10) + arg2) = 0;
    return value10;
}
}   // namespace f4m_141bbb960
