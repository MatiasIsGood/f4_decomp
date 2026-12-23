// src/f4staging/f4blk_141e10000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e19050
namespace f4m_141e19050 {
// FUN_141e19050: hands an index and a reference-counted object to the target its holder points at (FUN_141ddc6e0,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void FUN_141ddc6e0(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void FUN_141e19050(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::FUN_141e19050(int index, hkReferencedObject* object)
{
    holder->target->FUN_141ddc6e0(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19050

// @f4 0x141e190b0
namespace f4m_141e190b0 {
// FUN_141e190b0: hands an index and a reference-counted object to the target its holder points at (FUN_141ddc6e0,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void FUN_141ddc6e0(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void FUN_141e190b0(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::FUN_141e190b0(int index, hkReferencedObject* object)
{
    holder->target->FUN_141ddc6e0(index, object);
    object->removeReference();
}
}   // namespace f4m_141e190b0

// @f4 0x141e19110
namespace f4m_141e19110 {
struct hkBaseObject
{
    void* vtable;
};

struct hkReferencedObject : hkBaseObject
{
    unsigned int m_memSizeAndRefCount;
};

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1,
};

struct hkResult
{
    hkResultEnum m_enum;
};

struct hclBufferDefinition;
struct hclSimClothData;

struct hkContainerHeapAllocator
{
};

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int index) const
    {
        return m_data[index];
    }
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T>
{
};

struct hclClothData : hkReferencedObject
{
    hkStringPtr m_name;
    hkArray<const hclSimClothData*, hkContainerHeapAllocator> m_simClothDatas;
    hkArray<const hclBufferDefinition*, hkContainerHeapAllocator> m_bufferDefinitions;
};

struct hclClothInstance : hkReferencedObject
{
    const hclClothData* m_clothData;
};

struct hclBufferDefinition : hkReferencedObject
{
    hkStringPtr m_name;
    int m_type;
};

struct hclInstantiationInput
{
    hclClothInstance* m_clothInstance;
};

struct hclInstantiationOutput
{
    hkResult m_result;
};

struct hkStreamWriter;

struct hkRefPtr
{
    void* m_pntr;
};

struct hkOstream : hkReferencedObject
{
    hkRefPtr m_writer;
};

struct hkErrStream : hkOstream
{
};

struct hclInstantiationUtil : hkReferencedObject
{
    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;

    void FUN_141e19110(unsigned int bufferIndex); // hclInstantiationUtil::handleBufferVerificationError(uint)  // src: PDB 1.10.155
};

extern const char DAT_142e9acc0[]; // "Utilities\\Instantiation\\hclInstantiationUtil.cpp"
extern const char DAT_142e9ad60[]; // "Particle buffer definition ""
extern const char DAT_142e9ad80[]; // "" does not match generated buffer"
extern const char DAT_142e9ada8[]; // "Display buffer definition ""
extern const char DAT_142e9adc8[]; // "Static buffer definition ""
extern const char DAT_142e9ade8[]; // "Scratch buffer definition ""
extern const char DAT_142e9ae08[]; // "Shadow buffer definition ""
extern const char DAT_142e9ae28[]; // "Static shadow buffer definition ""

int FUN_1416ddfb0(int id, const char* description, const char* file, int line); // hkError::messageWarning  // src: PDB 1.10.155
void FUN_1416de070(hkErrStream* stream, void* buffer, int bufferSize);          // hkErrStream::hkErrStream  // src: PDB 1.10.155
void FUN_1416de130(hkErrStream* stream);                                        // hkErrStream::~hkErrStream  // src: PDB 1.10.155
hkOstream* FUN_14174d030(hkOstream* stream, const char* text);                  // hkOstream::operator<<  // src: PDB 1.10.155
hkOstream* FUN_14174d620(hkOstream* stream, const hkStringPtr& text);           // hkOstream::operator<<  // src: PDB 1.10.155

void hclInstantiationUtil::FUN_141e19110(unsigned int bufferIndex)
{
    const hclBufferDefinition* definition = m_input->m_clothInstance->m_clothData->m_bufferDefinitions[bufferIndex];

    switch (definition->m_type)
    {
    case 1:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ad60);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FA, assertBuf, DAT_142e9acc0, 87);
        FUN_1416de130(&ostr);
        break;
    }
    case 2:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ad60);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FB, assertBuf, DAT_142e9acc0, 92);
        FUN_1416de130(&ostr);
        break;
    }
    case 4:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ada8);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FC, assertBuf, DAT_142e9acc0, 97);
        FUN_1416de130(&ostr);
        break;
    }
    case 5:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9adc8);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FD, assertBuf, DAT_142e9acc0, 102);
        FUN_1416de130(&ostr);
        break;
    }
    case 6:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ade8);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FE, assertBuf, DAT_142e9acc0, 107);
        FUN_1416de130(&ostr);
        break;
    }
    case 7:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ae08);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA46FF, assertBuf, DAT_142e9acc0, 112);
        FUN_1416de130(&ostr);
        break;
    }
    case 8:
    {
        char assertBuf[512];
        hkErrStream ostr;
        FUN_1416de070(&ostr, assertBuf, 512);
        hkOstream* stream = FUN_14174d030(&ostr, DAT_142e9ae28);
        stream = FUN_14174d620(stream, definition->m_name);
        FUN_14174d030(stream, DAT_142e9ad80);
        FUN_1416ddfb0(0xABBA4600, assertBuf, DAT_142e9acc0, 117);
        FUN_1416de130(&ostr);
        break;
    }
    default:
        break;
    }

    m_output->m_result.m_enum = HK_FAILURE;
}
}   // namespace f4m_141e19110

// @f4 0x141e19400
namespace f4m_141e19400 {
// FUN_141e19400: hclInstantiationUtil::handleBufferInstantiationError  // src: PDB 1.10.155

extern "C" {
void FUN_1416de070(void* stream, void* buffer, unsigned int capacity);
void* FUN_14174d030(void* stream, const char* text);
void* FUN_14174d620(void* stream, const wchar_t** value);
void FUN_1416ddfb0(unsigned int code, const char* message, const char* file, int line);
void FUN_1416de130(void* stream);
}

extern const char DAT_142e9ac90[];  // "Particle buffer \""
extern const char DAT_142e9aca8[];  // "\" failed to instantiate"
extern const char DAT_142e9acc0[];  // "Utilities\\Instantiation\\hclInstantiationUtil.cpp"
extern const char DAT_142e9acf8[];  // "Display buffer \""
extern const char DAT_142e9ad10[];  // "Static buffer \""
extern const char DAT_142e9ad20[];  // "Scratch buffer \""
extern const char DAT_142e9ad38[];  // "Shadow buffer \""
extern const char DAT_142e9ad48[];  // "Static shadow buffer \""

struct BufferInfo
{
    char pad0[0x10];
    const wchar_t* name;  // +0x10
    int type;             // +0x18
};

struct InputHead
{
    void* inner;  // +0
};

struct InputMiddle
{
    char pad0[0x10];
    void* next;  // +0x10
};

struct InputTail
{
    char pad0[0x28];
    BufferInfo** buffers;  // +0x28
};

struct InstantiationUtil
{
    char pad0[0x10];
    InputHead* input;   // +0x10
    int* output;        // +0x18
};

void FUN_141e19400(InstantiationUtil* self, int index)
{
    InputHead* head = self->input;
    InputMiddle* middle = (InputMiddle*)head->inner;
    InputTail* tail = (InputTail*)middle->next;
    BufferInfo* info = tail->buffers[index];

    char stream[0x20];
    char message[0x200];

    switch (info->type)
    {
    case 1:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ac90);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16fa, message, DAT_142e9acc0, 36);
        FUN_1416de130(stream);
        break;
    case 2:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ac90);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16fb, message, DAT_142e9acc0, 41);
        FUN_1416de130(stream);
        break;
    case 4:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9acf8);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16fc, message, DAT_142e9acc0, 46);
        FUN_1416de130(stream);
        break;
    case 5:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ad10);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16fd, message, DAT_142e9acc0, 51);
        FUN_1416de130(stream);
        break;
    case 6:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ad20);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16fe, message, DAT_142e9acc0, 56);
        FUN_1416de130(stream);
        break;
    case 7:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ad38);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba16ff, message, DAT_142e9acc0, 61);
        FUN_1416de130(stream);
        break;
    case 8:
        FUN_1416de070(stream, message, 0x200);
        {
            void* out = FUN_14174d030(stream, DAT_142e9ad48);
            out = FUN_14174d620(out, &info->name);
            FUN_14174d030(out, DAT_142e9aca8);
        }
        FUN_1416ddfb0(0xabba1600, message, DAT_142e9acc0, 66);
        FUN_1416de130(stream);
        break;
    default:
        break;
    }

    *self->output = 1;
}
}   // namespace f4m_141e19400

// @f4 0x141e196f0
namespace f4m_141e196f0 {
// Object with a 16-bit reference count packed with a 16-bit owner count; slot 3 destroys it.
class PackedCountObject
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Destroy();

    union
    {
        long counts;  // 0x08
        struct
        {
            uint16_t refCount;    // 0x08
            uint16_t ownerCount;  // 0x0a
        };
    };
};

struct Context
{
    void* data;
};

struct Handler
{
    uint8_t pad00[0x10];
    Context* context;  // 0x10

    void FUN_141e196f0(void* unused, PackedCountObject* object);
};

void FUN_141ddc6e0(void* data);

// Notifies the context, then drops one reference from an owned object, destroying it on the last one.
void Handler::FUN_141e196f0(void* unused, PackedCountObject* object)
{
    FUN_141ddc6e0(context->data);
    if (object->ownerCount != 0)
    {
        long oldCounts;
        long newCounts;
        do
        {
            oldCounts = object->counts;
            newCounts = (oldCounts & 0xffff0000) | ((oldCounts - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->counts, newCounts, oldCounts) != oldCounts);
        if ((uint16_t)newCounts == 0)
        {
            object->Destroy();
        }
    }
}
}   // namespace f4m_141e196f0

// @f4 0x141e19750
namespace f4m_141e19750 {
extern const __m128 DAT_143828620;
extern const __m128 DAT_143828630;
extern const __m128 DAT_143828640;
extern const __m128 DAT_143828650;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkMatrix4f
{
    hkVector4f m_col0, m_col1, m_col2, m_col3;
    void setIdentity()
    {
        m_col0.m_quad = DAT_143828620;
        m_col1.m_quad = DAT_143828630;
        m_col2.m_quad = DAT_143828640;
        m_col3.m_quad = DAT_143828650;
    }
};

class hclBuffer : public hkReferencedObject
{
public:
    char pad[0x70];
    hkMatrix4f m_worldFromMesh;   // 0x80
    hkMatrix4f m_meshFromWorld;   // 0xc0
    uint32_t m_currentShadowIndex;
};

struct hclClothInstance
{
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};

struct hclInstantiationInput
{
    hclClothInstance* m_instance;
};

struct hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
protected:
    void addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer);

    hclInstantiationInput* m_input;
    hclInstantiationOutput* m_output;
};

// src: PC_PDB_2019 0x141e19750
void hclInstantiationUtil::addCurrentPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* instance = m_input->m_instance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    instance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}
}   // namespace f4m_141e19750

// @f4 0x141e19830
namespace f4m_141e19830 {
// hclInstantiationUtil::addPreviousPositionsBuffer
// src: PC_PDB_2019 0x141e19830 (Havok/Cloth/Cloth/Utilities/Instantiation/hclInstantiationUtil.cpp)

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001])
extern const hkVector4f DAT_143828620;
extern const hkVector4f DAT_143828630;
extern const hkVector4f DAT_143828640;
extern const hkVector4f DAT_143828650;

// src: Havok (hkMatrix4f, column major)
class hkMatrix4f
{
public:
    void setIdentity()
    {
        m_col0 = DAT_143828620;
        m_col1 = DAT_143828630;
        m_col2 = DAT_143828640;
        m_col3 = DAT_143828650;
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

class hclBuffer : public hkReferencedObject
{
public:
    char m_vectorBuffers[0x70];   // 10 m_positions, m_triangles, m_normals, m_tangents, m_biTangents (not used here)
    hkMatrix4f m_worldFromMesh;   // 80
    hkMatrix4f m_meshFromWorld;   // c0
};

class hclClothInstance
{
public:
    void setBuffer(unsigned int bufferIndex, hclBuffer* buffer);
};

// src: reasoned (the cloth instance being built is the input's first member)
class hclInstantiationInput
{
public:
    hclClothInstance* m_clothInstance;   // 00
};

class hclInstantiationOutput;

class hclInstantiationUtil : public hkReferencedObject
{
public:
    void addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer);

    hclInstantiationInput* m_input;     // 10
    hclInstantiationOutput* m_output;   // 18
};

void hclInstantiationUtil::addPreviousPositionsBuffer(unsigned int bufferIndex, hclBuffer* positionsBuffer)
{
    hclClothInstance* clothInstance = m_input->m_clothInstance;
    positionsBuffer->m_worldFromMesh.setIdentity();
    positionsBuffer->m_meshFromWorld.setIdentity();
    clothInstance->setBuffer(bufferIndex, positionsBuffer);
    positionsBuffer->removeReference();
}
}   // namespace f4m_141e19830

// @f4 0x141e19910
namespace f4m_141e19910 {
// FUN_141e19910: hands an index and a reference-counted object to the target its holder points at (FUN_141ddc6e0,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void FUN_141ddc6e0(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void FUN_141e19910(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::FUN_141e19910(int index, hkReferencedObject* object)
{
    holder->target->FUN_141ddc6e0(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19910

// @f4 0x141e19970
namespace f4m_141e19970 {
// FUN_141e19970: hands an index and a reference-counted object to the target its holder points at (FUN_141ddc6e0,
// which keeps its own reference), then lets go of the caller's reference.
// Written after the Havok 2014.1.0 SDK headers (hkReferencedObject, hkBaseObject); private stand-ins of those classes
// until include/ has them. The listener, its holder and the target are private stand-ins in own words.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

struct ObjectTarget
{
    void FUN_141ddc6e0(int index, hkReferencedObject* object);   // takes its own reference
};

struct TargetHolder
{
    ObjectTarget* target;
};

struct ObjectListener
{
    void FUN_141e19970(int index, hkReferencedObject* object);

    uint8_t unknown000[0x10];
    TargetHolder* holder;
};

void ObjectListener::FUN_141e19970(int index, hkReferencedObject* object)
{
    holder->target->FUN_141ddc6e0(index, object);
    object->removeReference();
}
}   // namespace f4m_141e19970

// @f4 0x141e199c0
namespace f4m_141e199c0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141e199c0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e199c0

// @f4 0x141e199f0
namespace f4m_141e199f0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141e199f0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e199f0

// @f4 0x141e19a20
namespace f4m_141e19a20 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_141e19a20(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141e19a20

// @f4 0x141e19a50
namespace f4m_141e19a50 {
// Base of the Havok memory-allocator hierarchy; only its address is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// Result of a Havok operation. It is returned in memory, so _reserve takes the result buffer as a
// hidden first argument.
struct hkResult
{
    hkResult() : m_result(0) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
    int m_result;
};

// Memory services shared by the array types.
struct hkArrayUtil
{
    // Grows the storage of an array to at least newCapacity elements of elemSize bytes.
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int newCapacity, int elemSize);
};

// The heap allocator the transform arrays reserve through.
extern hkMemoryAllocator DAT_14382a4d0;

// A packed four-float SIMD vector.
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;
};

// The row an affine matrix ends with: 0, 0, 0, 1.
extern __m128 DAT_143828650;

// A 4x4 matrix: four packed columns.
struct hkMatrix4f
{
    hkVector4f m_col[4];

    void transpose();
};

// A rotation followed by a translation; laid out exactly like the 4x4 matrix above.
class hkTransformf : public hkMatrix4f
{
public:
    void setInverse(const hkTransformf& other);
};

// Growable array: storage pointer, element count and capacity (low 30 bits) plus flags.
template <typename T>
class hkArray
{
public:
    // Sets the element count, growing the storage if the count does not fit.
    void setSize(int n)
    {
        const int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int newCapacity = n;
            const int doubled = capacity * 2;
            if (newCapacity < doubled)
                newCapacity = doubled;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, (int)sizeof(T));
        }
        m_size = n;
    }

    T*      m_data;             // +0
    int     m_size;             // +8
    int     m_capacityAndFlags; // +12
};

// Object with a 16-byte reference-count header; it precedes the transform arrays.
class hkReferencedObject
{
public:
    char m_pad[16];
};

// The transforms a cloth deforms, plus their cached inverse transposes.
class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_transforms;         // +16
    hkArray<hkMatrix4f> m_inverseTransposes;  // +32

    void updateInverseTransposesOrthonormal();
};

// src: PC_PDB_2019 0x141e19a50
void hclTransformSet::updateInverseTransposesOrthonormal()
{
    const int numTransforms = m_transforms.m_size;
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; ++i)
    {
        ((hkTransformf*)m_inverseTransposes.m_data)[i].setInverse(((const hkTransformf*)m_transforms.m_data)[i]);
        m_inverseTransposes.m_data[i].transpose();
        m_inverseTransposes.m_data[i].m_col[3].m_quad = DAT_143828650;
    }
}
}   // namespace f4m_141e19a50

// @f4 0x141e19b20
namespace f4m_141e19b20 {
namespace __hkMatrix4UtilAlgo
{
    hkResult setInverse(const hkMatrix4f& m, hkMatrix4f& out, const hkSimdFloat32& epsilon);
}

class hclTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;

    void updateInverseTransposesGeneric();
};

// src: PC_PDB_2019 0x141e19b20
void hclTransformSet::updateInverseTransposesGeneric()
{
    const int numTransforms = m_transforms.getSize();
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; i++)
    {
        hkSimdFloat32 epsilon;
        epsilon.setFromFloat(1e-6f);
        __hkMatrix4UtilAlgo::setInverse(m_transforms[i], m_inverseTransposes[i], epsilon);
        m_inverseTransposes[i].transpose();
    }
}
}   // namespace f4m_141e19b20

// @f4 0x141e19c00
namespace f4m_141e19c00 {
// src: PC_PDB_2019 0x141e19c00
// void hclTransformSet::updateInverseTransposesOrthonormal(hkBitField& transformsUsed)
// (Havok/Cloth/Cloth/TransformSet/hclTransformSet.cpp): sizes the inverse-transpose array like the transform array and,
// for every used transform, stores the transpose of its (orthonormal) inverse with (0,0,0,1) as the last column.

class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkVector4f)
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

// src: Havok (g_vectorfConstants[HK_QUADREAL_0001])
extern const hkVector4f DAT_143828650;

class hkTransformf;

// src: Havok (hkMatrix4f, column major)
class hkMatrix4f
{
public:
    void transpose();
    void setColumn3(const hkVector4f& v) { m_col3 = v; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: Havok (hkTransformf)
class hkTransformf
{
public:
    void setInverse(const hkTransformf& t);

    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField
{
public:
    int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkArray<unsigned int> m_words;   // 00
    int m_numBits;                   // 10
};

// src: Havok (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: PC_PDB_2019 (hclTransformSet)
class hclTransformSet : public hkReferencedObject
{
public:
    void updateInverseTransposesOrthonormal(hkBitField& transformsUsed);

    hkArray<hkMatrix4f> m_transforms;          // 10
    hkArray<hkMatrix4f> m_inverseTransposes;   // 20
};

void hclTransformSet::updateInverseTransposesOrthonormal(hkBitField& transformsUsed)
{
    int numTransforms = m_transforms.getSize();
    m_inverseTransposes.setSize(numTransforms);
    for (int i = 0; i < numTransforms; ++i) {
        if (transformsUsed.get(i)) {
            reinterpret_cast<hkTransformf&>(m_inverseTransposes[i]).setInverse(reinterpret_cast<const hkTransformf&>(m_transforms[i]));
            m_inverseTransposes[i].transpose();
            m_inverseTransposes[i].setColumn3(DAT_143828650);
        }
    }
}
}   // namespace f4m_141e19c00

// @f4 0x141e19cf0
namespace f4m_141e19cf0 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

namespace __hkMatrix4UtilAlgo {
hkResult setInverse(const hkMatrix4f& matrix, hkMatrix4f& inverseOut, hkSimdFloat32Parameter epsilon);
}

class hkBitField
{
public:
    bool get(int index) const
    {
        return ((m_words[static_cast<hkLong>(index) >> 5] >> (index & 31)) & 1) != 0;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class hclTransformSet : public hkReferencedObject
{
public:
    void updateInverseTransposesGeneric(hkBitField& transformsToUpdate);

private:
    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

// src: PC_PDB_2019 0x141e19cf0
void hclTransformSet::updateInverseTransposesGeneric(hkBitField& transformsToUpdate)
{
    const int count = m_transforms.getSize();
    m_inverseTransposes._setSize(DAT_14382a4d0, count);
    for (int i = 0; i < count; ++i) {
        if (transformsToUpdate.get(i)) {
            __hkMatrix4UtilAlgo::setInverse(m_transforms[i], m_inverseTransposes[i], hkSimdFloat32::fromFloat(1e-6f));
            m_inverseTransposes[i].transpose();
        }
    }
}
}   // namespace f4m_141e19cf0

// @f4 0x141e19df0
namespace f4m_141e19df0 {
// A four-byte result returned through memory.
struct Result_141e19df0
{
    Result_141e19df0(uint32_t value) : value(value) {}

    uint32_t value;
};

struct Object_141e19df0
{
    Result_141e19df0 FUN_141e19df0();
};

// Always returns 0.
Result_141e19df0 Object_141e19df0::FUN_141e19df0()
{
    return Result_141e19df0(0);
}
}   // namespace f4m_141e19df0

// @f4 0x141e19e00
namespace f4m_141e19e00 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_141e19e00(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_141e19e00

// @f4 0x141e19e20
namespace f4m_141e19e20 {
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* FUN_141e19e20(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}
}   // namespace f4m_141e19e20

// @f4 0x141e19e40
namespace f4m_141e19e40 {
// Does nothing (an empty override or callback).
void FUN_141e19e40()
{
}
}   // namespace f4m_141e19e40
