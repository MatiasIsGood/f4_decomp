// src/f4staging/f4blk_141bf0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>

// @f4 0x141bf30e0
namespace f4m_141bf30e0 {
// src: FNV sparse NiTArray SetAt reference; concrete template identity unknown.
struct Array{void* vptr;void** data;unsigned short capacity,size,occupied,growth;void FUN_141bf30e0(unsigned,void* const&);};
void Array::FUN_141bf30e0(unsigned index,void* const& element){if(index>=size){size=(unsigned short)(index+1);if(element)++occupied;}else if(element){if(!data[index])++occupied;}else if(data[index])--occupied;data[index]=element;}
}   // namespace f4m_141bf30e0

// @f4 0x141bf3150
namespace f4m_141bf3150 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_141bf31a0(Object* object, uint32_t index);
void FUN_141bf30e0(Object* object, uint32_t index, void* context);

uint32_t FUN_141bf3150(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_141bf31a0(object, object->offset + index);
    }
    FUN_141bf30e0(object, index, context);
    return index;
}
}   // namespace f4m_141bf3150

// @f4 0x141bf31a0
namespace f4m_141bf31a0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_141bf31a0(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_141bf31a0

// @f4 0x141bf3290
namespace f4m_141bf3290 {
class NiUnionBV;

unsigned int FUN_141bf3290(const NiUnionBV*)
{
    return 4u;
}
}   // namespace f4m_141bf3290

// @f4 0x141bf32a0
namespace f4m_141bf32a0 {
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
    int unk20;
};
int FUN_141bf32a0(const UnknownRecord* record)
{
    return record->unk20;
}
}   // namespace f4m_141bf32a0

// @f4 0x141bf32b0
namespace f4m_141bf32b0 {
struct Vec3_141bf32b0
{
    float x;
    float y;
    float z;
};

extern float DAT_145c0a754;
extern float DAT_145c0a748;
extern float DAT_145c0a74c;
extern float DAT_145c0a750;
extern uint8_t DAT_145c0a740;

void* FUN_141bf32b0(float scale, const Vec3_141bf32b0* vec)
{
    DAT_145c0a754 = scale;
    DAT_145c0a748 = vec->x;
    DAT_145c0a74c = vec->y;
    DAT_145c0a750 = vec->z;
    return &DAT_145c0a740;
}
}   // namespace f4m_141bf32b0

// @f4 0x141bf32f0
namespace f4m_141bf32f0 {
struct Point{float x,y,z;};
struct Record {void* table;int x,y,z;float value;Record* FUN_141bf08d0(float scale,const Point* point);};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*,int*);
extern const Point DAT_145c08da0;
Record* FUN_141bf32f0(float value,const int* coordinates)
{
    if(DAT_1438cce00!=2)
        FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);
    void* memory=DAT_1438cc980.Allocate(24,0,false);
    Record* record;
    if(memory)
        record=static_cast<Record*>(memory)->FUN_141bf08d0(1.0f,&DAT_145c08da0);
    else record=0;
    record->value=value;
    record->x=coordinates[0];record->y=coordinates[1];record->z=coordinates[2];
    return record;
}
}   // namespace f4m_141bf32f0

// @f4 0x141bf3500
namespace f4m_141bf3500 {
// The binary input of a stream.
struct StreamInput_141bf3500
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t position; // 0x08
};

class NiObject;

// src: RTTI
class NiStream
{
public:
    NiObject* FUN_141bf3500();

    uint8_t                unk000[0x398];
    StreamInput_141bf3500* input; // 0x398
};

typedef NiObject* (*LoadFunction_141bf3500)(NiStream* stream);

extern LoadFunction_141bf3500 DAT_145c0a790[6]; // one loader per stored kind

// Reads the kind and calls its loader; unknown kinds give NULL.
NiObject* NiStream::FUN_141bf3500()
{
    StreamInput_141bf3500* in = input;
    int32_t kind;
    in->position += in->Read(&kind, 4);
    if (static_cast<uint32_t>(kind) <= 5)
    {
        LoadFunction_141bf3500 load = DAT_145c0a790[kind];
        return load(this);
    }
    return NULL;
}
}   // namespace f4m_141bf3500

// @f4 0x141bf3570
namespace f4m_141bf3570 {
class NiBoundingVolume;

void FUN_141bf3570(NiBoundingVolume*)
{
}
}   // namespace f4m_141bf3570

// @f4 0x141bf3580
namespace f4m_141bf3580 {
// Saves the base data: the volume type, written as four bytes.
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
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBoundingVolume); slots no allowed source names by their offset.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual uint32_t unknownVirtual018() const;   // the volume's type

    void FUN_141bf3580(NiStream& stream);
};

void NiBoundingVolume::FUN_141bf3580(NiStream& stream)
{
    uint32_t type = unknownVirtual018();
    stream.ostr->Write(&type, sizeof(type));
}
}   // namespace f4m_141bf3580

// @f4 0x141bf35c0
namespace f4m_141bf35c0 {
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void vf01();
    virtual void vf02();
    virtual int Type() const; // slot 3
    static bool TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
};

typedef bool (*TestIntersectFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiBoundingVolume&, const NiPoint3&);
extern TestIntersectFunction* DAT_145c0a758; // test-intersect dispatch table [6][6]

bool NiBoundingVolume::TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1)
{
    TestIntersectFunction pfnTest = DAT_145c0a758[kBV0.Type() * 6 + kBV1.Type()];
    if (pfnTest)
        return pfnTest(fTime, kBV0, kVel0, kBV1, kVel1);
    pfnTest = DAT_145c0a758[kBV1.Type() * 6 + kBV0.Type()];
    return pfnTest(fTime, kBV1, kVel1, kBV0, kVel0);
}
}   // namespace f4m_141bf35c0

// @f4 0x141bf3690
namespace f4m_141bf3690 {
struct Operand_141bf3690
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

typedef void (*Handler_141bf3690)(float value, Operand_141bf3690* first, void* mid, Operand_141bf3690* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5);

extern Handler_141bf3690* DAT_145c0a760;

void FUN_141bf3690(float value, Operand_141bf3690* first, void* mid, Operand_141bf3690* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5)
{
    intptr_t firstRow = (intptr_t)first->unk18() * 6;
    Handler_141bf3690 handler = DAT_145c0a760[firstRow + second->unk18()];

    if (handler != 0)
    {
        handler(value, first, mid, second, data1, data2, data3, flags, data4, data5);
    }
    else
    {
        intptr_t secondRow = (intptr_t)second->unk18() * 6;
        handler = DAT_145c0a760[secondRow + first->unk18()];
        handler(value, second, data1, first, mid, data2, data3, flags, data5, data4);
    }
}
}   // namespace f4m_141bf3690

// @f4 0x141bf37f0
namespace f4m_141bf37f0 {
class NiPoint3;

class NiBoundingVolume
{
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int Type() const;

    static bool TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1);
};

typedef bool (*TriTestFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);
extern TriTestFunction* DAT_145c0a768;

// src: PC_PDB_2019 0x141bf37f0
bool NiBoundingVolume::TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1)
{
    TriTestFunction pfnTest = DAT_145c0a768[kBV0.Type()];
    return pfnTest(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1);
}
}   // namespace f4m_141bf37f0

// @f4 0x141bf3850
namespace f4m_141bf3850 {
class NiPoint3;
// src: PC_PDB_2019 0x141bf3850
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int GetType() const = 0;
    static bool FindTriIntersect(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
};

typedef bool (*TriIntersection)(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
extern TriIntersection* DAT_145c0a770;

bool NiBoundingVolume::FindTriIntersect(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal) {
    TriIntersection intersect = DAT_145c0a770[volume.GetType()];
    return intersect(time, volume, velocity, first, second, third, triangleVelocity, hitTime, point, calcNormals, normal, triangleNormal);
}
}   // namespace f4m_141bf3850

// @f4 0x141bf38d0
namespace f4m_141bf38d0 {
struct Event_141bf38d0 {
    char unk00[0xc];
    float value;  // 0c
};

extern void (*DAT_145c0a778)(float value, Event_141bf38d0* event);

// src: reasoned; passes the event value and the event to the global hook when one is installed. Name unknown.
void FUN_141bf38d0(Event_141bf38d0* event)
{
    void (*hook)(float value, Event_141bf38d0* event) = DAT_145c0a778;
    if (hook) {
        hook(event->value, event);
    }
}
}   // namespace f4m_141bf38d0

// @f4 0x141bf38f0
namespace f4m_141bf38f0 {
struct Event_141bf38f0 {
    char unk00[0xc];
    float value;  // 0c
};

extern void (*DAT_145c0a780)(float value, Event_141bf38f0* event);

// src: reasoned; passes the event value and the event to the second global hook when one is installed. Name unknown.
void FUN_141bf38f0(Event_141bf38f0* event)
{
    void (*hook)(float value, Event_141bf38f0* event) = DAT_145c0a780;
    if (hook) {
        hook(event->value, event);
    }
}
}   // namespace f4m_141bf38f0

// @f4 0x141bf3910
namespace f4m_141bf3910 {
extern "C" {
    extern void* DAT_145c0a788;
}

extern "C" void FUN_141bf3910()
{
    void* func_ptr = DAT_145c0a788;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}
}   // namespace f4m_141bf3910

// @f4 0x141bf3930
namespace f4m_141bf3930 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_141bf3930(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141bf3930

// @f4 0x141bf3950
namespace f4m_141bf3950 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void FUN_141bf3950(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::FUN_141bf3950(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
}   // namespace f4m_141bf3950

// @f4 0x141bf3980
namespace f4m_141bf3980 {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apInitState) throw();
    friend struct MemoryAccess;
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

struct MemoryAccess : MemoryManager {
    static void Init() throw() { UpdateInitState(DAT_1438cc980, &DAT_1438cce00); }
};

static inline MemoryManager& GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2)
        MemoryAccess::Init();
    return *(MemoryManager*)DAT_1438cc980;
}

extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

class __declspec(align(16)) NiTransform {
public:
    NiTransform() throw() { m_fScale = 1.0f; }
    void MakeIdentity() throw();
    char m_rotateAndTranslate[0x3c];
    float m_fScale;
};

class NiOBBRoot;
class NiOBBTree { public: char base[0xa0]; };
class NiOBBNode : public NiOBBTree {
public:
    NiOBBNode(NiOBBRoot* pRoot, unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize);
};
class NiOBBLeaf : public NiOBBTree {
public:
    NiOBBLeaf(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, unsigned short usTriangles) throw();
    char pad[0x18];
};

class NiOBBRoot {
public:
    NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw();
    virtual ~NiOBBRoot() throw();

    unsigned int m_fDeltaTime;
    NiOBBTree* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3980
NiOBBRoot::NiOBBRoot(unsigned short usTriangles, const unsigned short* pTriList, const NiPoint3* pVertex, const NiPoint3* pWVertex, int iBinSize) throw()
{
    if (usTriangles > 1) {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBNode), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBNode(this, usTriangles, pTriList, pVertex, pWVertex, iBinSize) : 0;
    } else {
        void* pMem = GetMemoryManager().Allocate(sizeof(NiOBBLeaf), 0, false);
        m_pTree = pMem ? new (pMem) NiOBBLeaf(this, pTriList, pVertex, pWVertex, 0) : 0;
    }
    m_fDeltaTime = 0;
    m_velocity.x = DAT_145c08da0;
    m_velocity.y = DAT_145c08da4;
    m_velocity.z = DAT_145c08da8;
    m_xform.MakeIdentity();
    m_uiChangeStamp = 0;
    m_bTransformChanged = false;
}
}   // namespace f4m_141bf3980

// @f4 0x141bf3b20
namespace f4m_141bf3b20 {
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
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

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    bool operator!=(const NiTransform& xform) const;

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiOBBNode;

class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();

    void Transform(const NiTransform& xform);

    float m_fDeltaTime;
    NiOBBNode* m_pTree;
    bool m_bTransformChanged;
    NiPoint3 m_velocity;
    NiTransform m_xform;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141bf3b20
void NiOBBRoot::Transform(const NiTransform& xform)
{
    if (m_xform != xform)
    {
        m_xform = xform;
        m_uiChangeStamp++;
        m_bTransformChanged = true;
    }
}
}   // namespace f4m_141bf3b20

// @f4 0x141bf3bf0
namespace f4m_141bf3bf0 {
// src: RTTI (NiOBBRoot, virtual slot 1) and Gamebryo's shape (an OBB root forwards collision tests to its root OBB
// node, passing both roots' time stamps): false for a missing root or a test against itself. Real name unknown.

class NiOBBNode
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual bool TestCollision(NiOBBNode* other, void* a, void* b, uint32_t c, uint32_t d, uint32_t time0,
                               uint32_t time1);
};

// src: RTTI (NiOBBRoot)
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot* other, void* a, void* b, uint32_t c, uint32_t d);

    void* unk08;          // 08
    NiOBBNode* root;      // 10
    char unk18[0x70 - 0x18];
    uint32_t timeStamp;   // 70
};

bool NiOBBRoot::TestCollision(NiOBBRoot* other, void* a, void* b, uint32_t c, uint32_t d)
{
    if (this == other || !other)
        return false;
    return root->TestCollision(other->root, a, b, c, d, timeStamp, other->timeStamp);
}
}   // namespace f4m_141bf3bf0

// @f4 0x141bf3c50
namespace f4m_141bf3c50 {
class NiAVObject;
class NiPoint3;
class NiPick;

// NiOBBNode // src: PDB 1.10.155
class NiOBBNode
{
public:
    virtual ~NiOBBNode();
    virtual bool IsLeaf();
    virtual bool TestCollision(NiOBBNode* pTestNode, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1);
    virtual int FindCollisions(NiOBBNode* pTestNode, NiAVObject* pkObj0, NiAVObject* pkObj1, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, unsigned int uiChangeStamp0, unsigned int uiChangeStamp1, bool* bCollision);
    virtual int FindIntersections(const NiPoint3* pOrigin, const NiPoint3* pDir, NiPick* pPick, bool* bIntersects, NiAVObject* pObj, unsigned int uiChangeStamp);
};

// NiOBBRoot // src: PDB 1.10.155
class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot* pTestRoot, NiAVObject* pkObj0, NiAVObject* pkObj1, int iMaxDepth, int iTestMaxDepth);
    virtual int FUN_141bf3c50(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, bool* bCollision);
    virtual int FindIntersections(const NiPoint3* pOrigin, const NiPoint3* pDir, NiPick* pPick, bool* bIntersects, NiAVObject* pObj, unsigned int uiChangeStamp);

    float m_fDeltaTime;             // 0x08
    NiOBBNode* m_pTree;             // 0x10
    bool m_bTransformChanged;       // 0x18
    unsigned char _pad19[0x57];     // 0x19
    unsigned int m_uiChangeStamp;   // 0x70
};

// NiOBBRoot::FindCollisions // src: PDB 1.10.155
int NiOBBRoot::FUN_141bf3c50(NiOBBRoot* pTestRoot, NiAVObject* pThisRoot, NiAVObject* pOtherRoot, NiAVObject* pThisObj, NiAVObject* pOtherObj, int iMaxDepth, int iTestMaxDepth, bool* bCollision)
{
    if (this == pTestRoot || pTestRoot == nullptr)
        return 0;

    unsigned int uiTestStamp = pTestRoot->m_uiChangeStamp;

    return m_pTree->FindCollisions(pTestRoot->m_pTree, pThisRoot, pOtherRoot, pThisObj, pOtherObj, iMaxDepth, iTestMaxDepth, m_uiChangeStamp, uiTestStamp, bCollision);
}
}   // namespace f4m_141bf3c50

// @f4 0x141bf3ce0
namespace f4m_141bf3ce0 {
class FUN_141bf3ce0_Target
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void* Handle(void* a, void* b, void* c, void* d); // 0x20
};

// Reasoned: forwards to the target at 0x10.
struct FUN_141bf3ce0_Forwarder
{
    void* FUN_141bf3ce0(void* a, void* b, void* c, void* d);

    uint8_t                unk00[0x10];
    FUN_141bf3ce0_Target* target; // 0x10
};

void* FUN_141bf3ce0_Forwarder::FUN_141bf3ce0(void* a, void* b, void* c, void* d)
{
    return target->Handle(a, b, c, d);
}
}   // namespace f4m_141bf3ce0

// @f4 0x141bf3cf0
namespace f4m_141bf3cf0 {
// src: FNV NiOBBRoot ownership reference; target vtable and child offset.
extern const unsigned char DAT_142e1c188[];
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);struct Child{virtual void Delete(unsigned);};
struct Owner{const void* vptr;void* field8;Child* child;Owner* FUN_141bf3cf0(unsigned);};Owner* Owner::FUN_141bf3cf0(unsigned flags){vptr=DAT_142e1c188;if(child)child->Delete(1);if(flags&1){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);DAT_1438cc980.Deallocate(this,false);}return this;}
}   // namespace f4m_141bf3cf0

// @f4 0x141bf3d70
namespace f4m_141bf3d70 {
struct Point3 {
    float x, y, z;
    Point3& operator=(const Point3& from) { x = from.x; y = from.y; z = from.z; return *this; }
    Point3 Difference(const Point3& origin) const {
        Point3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

extern const Point3 DAT_145c08da0;
struct TriangleMotion {
    const Point3* vertices[3];
    const Point3* velocity;
};
struct TriangleAxes {
    Point3 directions[6];
    float projections[7][3];
};
struct TriangleIntersection {
    TriangleMotion first, second;
    Point3 relativeOrigin, relativeVelocity, contactNormal;
    float contactTime;
    Point3 separatingAxes[4];
    float projections[6][3];
    TriangleAxes firstAxes, secondAxes;
    int contactSide;
    float firstProjection[3], secondProjection[3];
    unsigned firstOrder[3], secondOrder[3];
    float maxTime, firstContactTime;
    Point3 contactPosition;
};

template<class T, size_t N>
inline void ClearTriangle(T (&field)[N]) {
    std::fill_n(reinterpret_cast<unsigned char*>(field), sizeof(field), static_cast<unsigned char>(0));
}
TriangleIntersection* FUN_141bf3d70(TriangleIntersection* intersection, const Point3* const* firstVertices,
    const Point3* firstVelocity, const Point3* const* secondVertices, const Point3* secondVelocity)
{
    intersection->first.velocity = firstVelocity;
    intersection->second.velocity = secondVelocity;
    memcpy_s(intersection->first.vertices, sizeof(intersection->first.vertices), firstVertices, sizeof(intersection->first.vertices));
    memcpy_s(intersection->second.vertices, sizeof(intersection->second.vertices), secondVertices, sizeof(intersection->second.vertices));
    intersection->relativeVelocity = secondVelocity->Difference(*firstVelocity);
    intersection->firstAxes.directions[0] = intersection->first.vertices[1]->Difference(*intersection->first.vertices[0]);
    intersection->firstAxes.directions[1] = intersection->first.vertices[2]->Difference(*intersection->first.vertices[0]);
    intersection->secondAxes.directions[0] = intersection->second.vertices[1]->Difference(*intersection->second.vertices[0]);
    intersection->secondAxes.directions[1] = intersection->second.vertices[2]->Difference(*intersection->second.vertices[0]);
    intersection->relativeOrigin = intersection->second.vertices[0]->Difference(*intersection->first.vertices[0]);
    intersection->contactSide = 0;
    intersection->contactNormal = DAT_145c08da0;
    intersection->contactTime = 0.0f;
    intersection->separatingAxes[3] = DAT_145c08da0;
    intersection->separatingAxes[0] = intersection->separatingAxes[1] = intersection->separatingAxes[2] = intersection->separatingAxes[3];
    intersection->projections[0][0] = intersection->projections[0][1] = intersection->projections[0][2] = 0.0f;
    intersection->projections[1][0] = intersection->projections[1][1] = intersection->projections[1][2] = 0.0f;
    intersection->projections[2][0] = intersection->projections[2][1] = intersection->projections[2][2] = 0.0f;
    intersection->projections[3][0] = intersection->projections[3][1] = intersection->projections[3][2] = 0.0f;
    intersection->projections[4][0] = intersection->projections[4][1] = intersection->projections[4][2] = 0.0f;
    intersection->projections[5][0] = intersection->projections[5][1] = intersection->projections[5][2] = 0.0f;
    intersection->firstAxes.directions[5] = DAT_145c08da0;
    intersection->firstAxes.directions[0] = intersection->firstAxes.directions[1] = intersection->firstAxes.directions[2] = intersection->firstAxes.directions[3] = intersection->firstAxes.directions[4] = intersection->firstAxes.directions[5];
    intersection->firstAxes.projections[0][0] = intersection->firstAxes.projections[0][1] = intersection->firstAxes.projections[0][2] =
        intersection->firstAxes.projections[1][0] = intersection->firstAxes.projections[1][1] = intersection->firstAxes.projections[1][2] = 0.0f;
    intersection->firstAxes.projections[2][0] = intersection->firstAxes.projections[2][1] = intersection->firstAxes.projections[2][2] = 0.0f;
    intersection->firstAxes.projections[3][0] = intersection->firstAxes.projections[3][1] = intersection->firstAxes.projections[3][2] = 0.0f;
    intersection->firstAxes.projections[4][0] = intersection->firstAxes.projections[4][1] = intersection->firstAxes.projections[4][2] = 0.0f;
    intersection->firstAxes.projections[5][0] = intersection->firstAxes.projections[5][1] = intersection->firstAxes.projections[5][2] = 0.0f;
    intersection->firstAxes.projections[6][0] = intersection->firstAxes.projections[6][1] = intersection->firstAxes.projections[6][2] = 0.0f;
    intersection->secondAxes.directions[5] = DAT_145c08da0;
    intersection->secondAxes.directions[0] = intersection->secondAxes.directions[1] = intersection->secondAxes.directions[2] = intersection->secondAxes.directions[3] = intersection->secondAxes.directions[4] = intersection->secondAxes.directions[5];
    intersection->secondAxes.projections[0][0] = intersection->secondAxes.projections[0][1] = intersection->secondAxes.projections[0][2] =
        intersection->secondAxes.projections[1][0] = intersection->secondAxes.projections[1][1] = intersection->secondAxes.projections[1][2] = 0.0f;
    intersection->secondAxes.projections[2][0] = intersection->secondAxes.projections[2][1] = intersection->secondAxes.projections[2][2] = 0.0f;
    intersection->secondAxes.projections[3][0] = intersection->secondAxes.projections[3][1] = intersection->secondAxes.projections[3][2] = 0.0f;
    intersection->secondAxes.projections[4][0] = intersection->secondAxes.projections[4][1] = intersection->secondAxes.projections[4][2] = 0.0f;
    intersection->secondAxes.projections[5][0] = intersection->secondAxes.projections[5][1] = intersection->secondAxes.projections[5][2] = 0.0f;
    intersection->secondAxes.projections[6][0] = intersection->secondAxes.projections[6][1] = intersection->secondAxes.projections[6][2] = 0.0f;
    
    ClearTriangle(intersection->firstProjection);
    ClearTriangle(intersection->secondProjection);
    ClearTriangle(intersection->firstOrder);
    ClearTriangle(intersection->secondOrder);
    intersection->maxTime=0;
    intersection->firstContactTime=0;
    intersection->contactPosition = DAT_145c08da0;
    return intersection;
}
}   // namespace f4m_141bf3d70
