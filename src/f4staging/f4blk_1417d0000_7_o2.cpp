// src/f4staging/f4blk_1417d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1417d7020
namespace f4m_1417d7020 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void FUN_1417d7020(Object* apArg1)
{
    apArg1->vf30();
}
}   // namespace f4m_1417d7020

// @f4 0x1417d7030
namespace f4m_1417d7030 {
class VecArrayImplementation;

void FUN_1417d7030(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7030

// @f4 0x1417d7040
namespace f4m_1417d7040 {
class VecArrayImplementation;

void FUN_1417d7040(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7040

// @f4 0x1417d7050
namespace f4m_1417d7050 {
class VecArrayImplementation;

void FUN_1417d7050(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7050

// @f4 0x1417d7060
namespace f4m_1417d7060 {
class VecArrayImplementation;

void FUN_1417d7060(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7060

// @f4 0x1417d7070
namespace f4m_1417d7070 {
class VecArrayImplementation;

void FUN_1417d7070(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7070

// @f4 0x1417d7080
namespace f4m_1417d7080 {
class VecArrayImplementation;

void FUN_1417d7080(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7080

// @f4 0x1417d7090
namespace f4m_1417d7090 {
class VecArrayImplementation;

void FUN_1417d7090(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7090

// @f4 0x1417d70a0
namespace f4m_1417d70a0 {
namespace hkString
{
    void memCpy(void* dst, const void* src, int nbytes);
}

namespace hkTypeManager
{
    struct Type;
}

// Tuple size of an element type: the type's field at +0x10 when its tag (+0x00) is 9, otherwise -1.
int FUN_141935b60(hkTypeManager::Type* type);

// hkDataWorldDict (Havok/Common/Serialize/Data/Dict/hkDataObjectDict.h): the dictionary that owns the array and
// allocates its storage. Only its start is known; the allocator pointer is what this function reads.
struct hkDataWorldDict
{
    void* vtable;                                   // 0x00
    unsigned short m_externalReferenceCount;        // 0x08  decremented by removeExternalReference
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
    void* unk10;                                    // 0x10
    hkMemoryAllocator* m_allocator;                 // 0x18
};

// hkDataArrayImpl: the array interface of the data dictionaries (hkDataRefCounted with the two reference counts,
// then 38 more virtuals in the game's vtable; setAll(const float*, int) is its slot 28). The reference counts
// are all this function needs of it.
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();

    unsigned short m_externalReferenceCount;        // 0x08
    unsigned short unk0A;                           // 0x0A
    int m_referenceCount;                           // 0x0C
};

// src: PC_PDB_2019 0x1417d70a0
class VecArrayImplementation : public hkDataArrayImpl
{
public:
    hkArrayBase<float> m_data;                      // 0x10
    hkDataWorldDict* m_world;                       // 0x20
    hkTypeManager::Type* m_type;                    // 0x28

    virtual void setAll(const float* data, int size);
};

// Replaces the array's contents with size tuples of floats (tupleSize floats each), copied from data. New elements
// are zero filled first: the inlined _setSize reserves (doubling the capacity) and appends the default value.
// src: PC_PDB_2019 0x1417d70a0
void VecArrayImplementation::setAll(const float* data, int size)
{
    const int tupleSize = FUN_141935b60(m_type);

    // Q14: the element count is spelled out at both uses. With a named count the compiler keeps the capacity in
    // edx and loads the allocator only after the cmovl of the inlined reserve (the original: ecx, loads first).
    m_data._setSize(*m_world->m_allocator, tupleSize * size, 0.0f);
    hkString::memCpy(m_data.begin(), data, tupleSize * size * sizeof(float));
}
}   // namespace f4m_1417d70a0

// @f4 0x1417d7150
namespace f4m_1417d7150 {
class VecArrayImplementation;

void FUN_1417d7150(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7150

// @f4 0x1417d7160
namespace f4m_1417d7160 {
class VecArrayImplementation;

void FUN_1417d7160(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7160

// @f4 0x1417d7170
namespace f4m_1417d7170 {
class VecArrayImplementation;

void FUN_1417d7170(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7170

// @f4 0x1417d7180
namespace f4m_1417d7180 {
class VecArrayImplementation;

void FUN_1417d7180(VecArrayImplementation*)
{
}
}   // namespace f4m_1417d7180

// @f4 0x1417d7190
namespace f4m_1417d7190 {
struct VirtualObject_1417d7190;

struct Vtable_1417d7190 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void (*unk90)(VirtualObject_1417d7190* self, uint32_t value, uint8_t code);
};

struct VirtualObject_1417d7190 {
    Vtable_1417d7190* vtable;
};

struct Inner_1417d7190 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    VirtualObject_1417d7190* unk18;
};

struct Container_1417d7190 {
    uint64_t unk00;
    uint64_t unk08;
    Inner_1417d7190* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

void FUN_1417d7190(Container_1417d7190* container, uint8_t* data, int count)
{
    uint32_t offset = 0;
    int64_t i = 0;
    while (i < count) {
        VirtualObject_1417d7190* vobj = container->unk10->unk18;
        vobj->vtable->unk90(vobj, container->unk18 + offset, data[i]);
        ++i;
        ++offset;
    }
}
}   // namespace f4m_1417d7190

// @f4 0x1417d7210
namespace f4m_1417d7210 {
// src: reasoned (the backing array: Set in slot 18)
class Backing_14148a080
{
public:
    virtual void Unk00();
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
    virtual void Set(int32_t index, int32_t value); // slot 18
};

// src: reasoned
struct Impl_1417d7210
{
    uint8_t            unk00[0x18];
    Backing_14148a080* backing; // 0x18
};

// src: RTTI (ArrayOfTuplesImplementation::View)
struct ArrayOfTuplesView_1417d7210
{
    void FUN_1417d7210(const int32_t* values, int32_t count);

    uint8_t         unk00[0x10];
    Impl_1417d7210* impl;  // 0x10
    int32_t         start; // 0x18
};

// Virtual slot 32: writes the values into the view's range of the backing array.
void ArrayOfTuplesView_1417d7210::FUN_1417d7210(const int32_t* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        impl->backing->Set(start + i, values[i]);
    }
}
}   // namespace f4m_1417d7210

// @f4 0x1417d7290
namespace f4m_1417d7290 {
// The object that receives one value per tuple.  The called entry is vtable
// slot 16 (offset 0x80).  src: reasoned name
class TupleSink {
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
    virtual void SetValue(int32_t index, float value);
};

// The implementation object behind a tuple view; its +0x18 member is the sink.
// src: reasoned name
struct TupleImpl {
    uint8_t m_pad[0x18];
    TupleSink* m_sink;  // +0x18
};

// The tuple view, whose 29th virtual function (slot 28) is below.
// src: RTTI (ArrayOfTuplesImplementation::View)
class View {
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
    virtual void SetValues(const float* values, int32_t count);

    uint8_t m_pad[0x08];
    TupleImpl* m_impl;  // +0x10
    int32_t m_base;     // +0x18
};

// Writes count values through the tuple sink, starting at the view's base index.
// src: reasoned name
void View::SetValues(const float* values, int32_t count)
{
    for (int32_t i = 0; i < count; ++i) {
        TupleSink* sink = m_impl->m_sink;
        sink->SetValue(m_base + i, values[i]);
    }
}
}   // namespace f4m_1417d7290

// @f4 0x1417d7310
namespace f4m_1417d7310 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7310
void hkDataArrayImpl::setAll(unsigned char const* p, int n)
{
}
}   // namespace f4m_1417d7310

// @f4 0x1417d7320
namespace f4m_1417d7320 {
class hkDataArrayImpl
{
public:
    virtual void setAll(char const* p, int n);
};

// src: PC_PDB_2019 0x1417d7320
void hkDataArrayImpl::setAll(char const* p, int n)
{
}
}   // namespace f4m_1417d7320

// @f4 0x1417d7330
namespace f4m_1417d7330 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7330
void hkDataArrayImpl::setAll(unsigned short const* p, int n)
{
}
}   // namespace f4m_1417d7330

// @f4 0x1417d7340
namespace f4m_1417d7340 {
class hkDataArrayImpl
{
public:
    virtual void setAll(short const* p, int n);
};

// src: PC_PDB_2019 0x1417d7340
void hkDataArrayImpl::setAll(short const* p, int n)
{
}
}   // namespace f4m_1417d7340

// @f4 0x1417d7350
namespace f4m_1417d7350 {
class hkDataArrayImpl
{
public:
    virtual void setAll(unsigned int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7350
void hkDataArrayImpl::setAll(unsigned int const* p, int n)
{
}
}   // namespace f4m_1417d7350

// @f4 0x1417d7360
namespace f4m_1417d7360 {
class hkDataArrayImpl
{
public:
    virtual void setAll(int const* p, int n);
};

// src: PC_PDB_2019 0x1417d7360
void hkDataArrayImpl::setAll(int const* p, int n)
{
}
}   // namespace f4m_1417d7360

// @f4 0x1417d7370
namespace f4m_1417d7370 {
// src: PC_PDB_2019 (hkBool), 1 byte
class hkBool {
public:
    uint8_t m_bValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkBool* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7370
void hkDataArrayImpl::setAll(const hkBool* apValues, int n)
{
}
}   // namespace f4m_1417d7370

// @f4 0x1417d7380
namespace f4m_1417d7380 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const float* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7380
void hkDataArrayImpl::setAll(const float* apValues, int n)
{
}
}   // namespace f4m_1417d7380

// @f4 0x1417d7390
namespace f4m_1417d7390 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7390
void hkDataArrayImpl::setAll(const __int64* apValues, int n)
{
}
}   // namespace f4m_1417d7390

// @f4 0x1417d73a0
namespace f4m_1417d73a0 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const hkHalf* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73a0
void hkDataArrayImpl::setAll(const hkHalf* apValues, int n)
{
}
}   // namespace f4m_1417d73a0

// @f4 0x1417d73b0
namespace f4m_1417d73b0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setAll(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73b0
void hkDataArrayImpl::setAll(const unsigned __int64* apValues, int n)
{
}
}   // namespace f4m_1417d73b0

// @f4 0x1417d73c0
namespace f4m_1417d73c0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void FUN_1417d73c0(const unsigned __int64* apValues, int n);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d73c0
void hkDataArrayImpl::FUN_1417d73c0(const unsigned __int64* apValues, int n)
{
}
}   // namespace f4m_1417d73c0

// @f4 0x1417d73d0
namespace f4m_1417d73d0 {
// hkDataRefCounted: base with vtable and reference count  // src: PDB 1.10.155
class hkDataRefCounted {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;  // offset 0xC
};

// hkDataArrayImpl: array of pointers  // src: PDB 1.10.155
class hkDataArrayImpl : public hkDataRefCounted {
public:
    hkDataArrayImpl **m_data;  // offset 0x10
};

// BasicArrayImplementation<hkDataArrayImpl*> base  // src: PDB 1.10.155
class BasicArrayImplementation_hkDataArrayImpl {
public:
    void *__vtable;
    char pad_8[4];
    int32_t m_count;
    hkDataArrayImpl **m_data;  // offset 0x10
};

// ArrayArrayImplementation  // src: PDB 1.10.155
class ArrayArrayImplementation : public BasicArrayImplementation_hkDataArrayImpl {
public:
    void __fastcall FUN_1417d73d0(int index, hkDataArrayImpl *impl);
};

// ArrayArrayImplementation::setArray  // src: PDB 1.10.155
void __fastcall ArrayArrayImplementation::FUN_1417d73d0(int index, hkDataArrayImpl *impl)
{
    if (impl != nullptr)
        ++impl->m_count;
    hkDataArrayImpl *old = this->m_data[index];
    if (old != nullptr)
    {
        if (--old->m_count == 0)
        {
            void (**vtable)(hkDataRefCounted *, int) = (void (**)(hkDataRefCounted *, int))old->__vtable;
            vtable[0](old, 1);
        }
    }
    this->m_data[index] = impl;
}
}   // namespace f4m_1417d73d0

// @f4 0x1417d7430
namespace f4m_1417d7430 {
class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorld;
class hkDataWorldDict;
class hkHalf;
class hkBool;
struct hkResult;
struct hkStridedBasicArray;

// src: PDB 1.10.155 for the type names. The subtype names describe the values copied below.
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_BYTE = 2,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER
    };

    struct Type
    {
        SubType m_subType;
    };
};

// src: RTTI and the reference-counted base layout.
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

private:
    mutable int m_count;
    mutable int m_externalCount;
};

// src: PDB 1.10.155 for the accessors and mutators.
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual const hkTypeManager::Type* getType() const;
    virtual const hkDataClassImpl* getClass() const;
    virtual hkDataWorld* getWorld() const;
    virtual int getSize() const;
    virtual void clear();
    virtual void reserve(int size);
    virtual void setSize(int size);
    virtual const float* asVec(int index) const;
    virtual void setVec(int index, const float* value);
    virtual hkHalf asHalf(int index) const;
    virtual void setHalf(int index, hkHalf value);
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& array);

    virtual const char* asString(int index) const;
    virtual void setString(int index, const char* value);
    virtual float asReal(int index) const;
    virtual void setReal(int index, float value);
    virtual int asInt(int index) const;
    virtual void setInt(int index, int value);
    virtual int64_t asInt64(int index) const;
    virtual void setInt64(int index, int64_t value);
    virtual hkDataObjectImpl* asObject(int index) const;
    virtual void setObject(int index, hkDataObjectImpl* value);
    virtual hkDataArrayImpl* asArray(int index) const;
    virtual void setArray(int index, hkDataArrayImpl* source);

    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;
    virtual void setAll(const signed char* values, int size);
    virtual void setAll(const char* values, int size);
    virtual void setAll(const unsigned char* values, int size);
    virtual void setAll(const short* values, int size);
    virtual void setAll(const unsigned short* values, int size);
    virtual void setAll(const int* values, int size);
    virtual void setAll(const unsigned int* values, int size);
    virtual void setAll(const int64_t* values, int size);
    virtual void setAll(const uint64_t* values, int size);
    virtual void setAll(const float* values, int size);
    virtual void setAll(const hkBool* values, int size);
    virtual void setAll(const hkHalf* values, int size);
    virtual void reservedArraySlot();
    virtual int getUnderlyingIntegerSize() const;
};

// src: PC_PDB_2019 0x1417d7430 for the tuple array layout.
struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
    virtual void setArray(int idx, hkDataArrayImpl* src);

    hkDataWorldDict* m_world;
    hkDataArrayImpl* m_impl;
    int m_tupleCount;
    ArrayOfTuplesImplementation* m_swizzle;
};

// src: PC_PDB_2019 0x1417d7430
void ArrayOfTuplesImplementation::setArray(int idx, hkDataArrayImpl* src)
{
    // Q14: Keep a reference to the tuple width for the start calculation and the loop bounds.
    const int& tupleCount = m_tupleCount;
    // Q14: Use the same local for the incoming tuple index and each element loop.
    int element = idx;
    const int tupleStart = tupleCount * element;
    const int subtype = src->getType()->m_subType;
    switch (subtype)
    {
    case hkTypeManager::SUB_TYPE_BYTE:
        for (element = 0; element < tupleCount; ++element)
        {
            const int value = src->asInt(element);
            m_impl->setInt(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_REAL:
        for (element = 0; element < tupleCount; ++element)
        {
            const float value = src->asReal(element);
            m_impl->setReal(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CLASS:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_CSTRING:
        for (element = 0; element < tupleCount; ++element)
        {
            const char* value = src->asString(element);
            m_impl->setString(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_POINTER:
        for (element = 0; element < tupleCount; ++element)
        {
            hkDataObjectImpl* value = src->asObject(element);
            m_impl->setObject(tupleStart + element, value);
        }
        break;

    case hkTypeManager::SUB_TYPE_INT:
        for (element = 0; element < tupleCount; ++element)
        {
            if (src->getUnderlyingIntegerSize() == 0)
            {
                const int value = src->asInt(element);
                m_impl->setInt(tupleStart + element, value);
            }
            else
            {
                const int64_t value = src->asInt64(element);
                m_impl->setInt64(tupleStart + element, value);
            }
        }
        break;

    default:
        break;
    }
}
}   // namespace f4m_1417d7430

// @f4 0x1417d7650
namespace f4m_1417d7650 {
// src: reasoned; the object the view forwards to
class Target_1417d7650 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot24(int index, void* value);
};

struct Owner_1417d7650 {
    char unk00[0x18];
    Target_1417d7650* target;  // 18
};

struct View_1417d7650 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7650* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 24 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d7650(const View_1417d7650* view, int index, void* value)
{
    view->owner->target->Slot24(index + view->base, value);
}
}   // namespace f4m_1417d7650

// @f4 0x1417d7670
namespace f4m_1417d7670 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setHalf(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7670
void hkDataArrayImpl::setHalf(int index, hkHalf val)
{
}
}   // namespace f4m_1417d7670

// @f4 0x1417d7680
namespace f4m_1417d7680 {
// VariableIntArrayImplementation, virtual function slot 26: writes one element of the array this
// object holds data for, and says nothing back. The index is signed and is not checked, so the
// caller is trusted to stay inside the array; the element count is left alone, which is why this is
// a write into an array that already exists rather than an append.
// src: RTTI (VariableIntArrayImplementation, virtual function slot 26)
// The slot was measured, not taken: this address is the entry 26 slots into the table at
// 0x142dc7fc8, and the complete object locator in the slot before that table names the same class
// (its type descriptor reads ".?AUVariableIntArrayImplementation@@", so the class is a struct). The
// entry holds this address itself rather than a thunk. Nothing in the image words the operation - the
// only symbols for this class are its vtable and its descriptor - so the member keeps its
// placeholder name.

// What the caller hands over to be stored: one value. Only this field is read.
struct ShortValue
{
    uint16_t value;
};

// The array, as far as this write reaches: the data pointer, and nothing else. The bytes before it
// are not touched here, so they stay unnamed.
struct VariableIntArrayImplementation
{
    uint8_t unknown00[0x20];   // +0x00
    int* elements;             // +0x20

    void FUN_1417d7680(int index, ShortValue value);
};

// Puts value into the element at index.
void VariableIntArrayImplementation::FUN_1417d7680(int index, ShortValue value)
{
    elements[index] = value.value;
}
}   // namespace f4m_1417d7680

// @f4 0x1417d7690
namespace f4m_1417d7690 {
// src: PC_PDB_2019 (hkHalf), 2 bytes
class hkHalf {
public:
    uint16_t m_uiValue;
};

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void FUN_1417d7690(int index, hkHalf val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7690
void hkDataArrayImpl::FUN_1417d7690(int index, hkHalf val)
{
}
}   // namespace f4m_1417d7690

// @f4 0x1417d76a0
namespace f4m_1417d76a0 {
struct Cls_1417d76a0;

struct RefCounted_1417d76a0 {
    virtual void Release(int flag);
    uint8_t unk08[4];
    long refCount;
};

struct Cls_1417d76a0 {
    uint8_t unk00[0x18];
    RefCounted_1417d76a0* ptr18;
};

extern "C" void FUN_1417d76a0(Cls_1417d76a0* self, RefCounted_1417d76a0* obj)
{
    if (obj != nullptr) {
        ++obj->refCount;
    }
    RefCounted_1417d76a0* old = self->ptr18;
    if (old != nullptr) {
        if (--old->refCount == 0) {
            old->Release(1);
        }
    }
    self->ptr18 = obj;
}
}   // namespace f4m_1417d76a0

// @f4 0x1417d76f0
namespace f4m_1417d76f0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d76f0 {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i. Name unknown.
void FUN_1417d76f0(Array_1417d76f0* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d76f0

// @f4 0x1417d7700
namespace f4m_1417d7700 {
struct IndexedPointerTable_1417d7700 {
    uint8_t unk00[0x18];
    int32_t state;          
    uint8_t unk1C[0x14];
    void** entries;         
    uint8_t unk38[0x08];
    uint8_t dirty;          
};

void FUN_1417d1060(IndexedPointerTable_1417d7700* table);

void FUN_1417d7700(IndexedPointerTable_1417d7700* table, int index, void* value)
{
    IndexedPointerTable_1417d7700& ref = *table;
    if (ref.state != 1)
        FUN_1417d1060(table);
    ref.dirty = 1;
    void*** slot = &ref.entries;
    size_t offset = static_cast<size_t>(static_cast<int64_t>(index));
    (*slot)[offset] = value;
}
}   // namespace f4m_1417d7700

// @f4 0x1417d7740
namespace f4m_1417d7740 {
// src: reasoned; the object the view forwards to
class Target_1417d7740 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot20(int index, void* value);
};

struct Owner_1417d7740 {
    char unk00[0x18];
    Target_1417d7740* target;  // 18
};

struct View_1417d7740 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7740* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 20 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d7740(const View_1417d7740* view, int index, void* value)
{
    view->owner->target->Slot20(index + view->base, value);
}
}   // namespace f4m_1417d7740

// @f4 0x1417d7760
namespace f4m_1417d7760 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt64(int index, __int64 val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7760
void hkDataArrayImpl::setInt64(int index, __int64 val)
{
}
}   // namespace f4m_1417d7760

// @f4 0x1417d7770
namespace f4m_1417d7770 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d7770 {
    void* unk00;  // 00
    void* unk08;  // 08
    unsigned char* elements;  // 10
};

// src: reasoned; stores byte i (a second accessor). Name unknown.
void FUN_1417d7770(Array_1417d7770* array, int i, unsigned char value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d7770

// @f4 0x1417d7780
namespace f4m_1417d7780 {
class DispatchInterface1417d7780_2a {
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
    virtual uint64_t Invoke(uint64_t, int64_t) = 0;
};

uint64_t FUN_1417d7780(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        *reinterpret_cast<uint32_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 4)) = static_cast<uint32_t>(arg3);
        *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
        return value2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1417d7780_2a*>(arg1)->Invoke(arg2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint8_t*>(arg1 + 0x40) = 1;
    return callResult1;
}
}   // namespace f4m_1417d7780

// @f4 0x1417d77c0
namespace f4m_1417d77c0 {
// src: reasoned; the object the view forwards to
class Target_1417d77c0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18(int index, void* value);
};

struct Owner_1417d77c0 {
    char unk00[0x18];
    Target_1417d77c0* target;  // 18
};

struct View_1417d77c0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d77c0* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 18 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d77c0(const View_1417d77c0* view, int index, void* value)
{
    view->owner->target->Slot18(index + view->base, value);
}
}   // namespace f4m_1417d77c0

// @f4 0x1417d77e0
namespace f4m_1417d77e0 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setInt(int index, int val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d77e0
void hkDataArrayImpl::setInt(int index, int val)
{
}
}   // namespace f4m_1417d77e0

// @f4 0x1417d77f0
namespace f4m_1417d77f0 {
struct hkDataClassDict
{
    uint8_t pad0[0x40];
    void* m40;
    int m48;
};

struct Object2
{
    void* m0;
};

void FUN_1417d77f0(hkDataClassDict* apThis, void* name, void* valuePtr)
{
    int value7;
    int value;
    __int64 value2;
    void* value3;
    int cur;
    __int64 cur2;
    Object2* cur3;
    void* value8;
    value = apThis->m48 - 1;
    value2 = (__int64)value;
    value3 = (uint8_t*)apThis->m40 + (value2 << 5);
    if (value >= 0)
    {
        cur = value;
        cur2 = value2;
        cur3 = (Object2*)value3;
        do
        {
            if ((void*)cur3->m0 == (void*)name)
            {
                value7 = cur;
                goto L_35;
            }
            cur = cur - 1;
            cur2 = cur2 - 1;
            cur3 = (Object2*)((uint8_t*)cur3 - 0x20);
        } while ((cur2) >= 0);
    }
    value7 = -1;
L_35: ;
    value8 = apThis->m40;
    (*(void**)((uint8_t*)value8 + ((__int64)value7 << 5) + 0x18)) = valuePtr;
}
}   // namespace f4m_1417d77f0

// @f4 0x1417d7840
namespace f4m_1417d7840 {
struct Counted1417d7840 {
    virtual ~Counted1417d7840();

    uint32_t unk08;
    uint32_t refCount;
};

struct Array1417d7840 {
    uint8_t unk00[0x10];
    Counted1417d7840** items;
};

// Stores a counted object at the index, taking a reference to it and dropping the old one.
void FUN_1417d7840(Array1417d7840* array, int32_t index, Counted1417d7840* object)
{
    if (object)
        ++object->refCount;
    Counted1417d7840* old = array->items[index];
    if (old && --old->refCount == 0)
        delete old;
    array->items[index] = object;
}
}   // namespace f4m_1417d7840

// @f4 0x1417d78a0
namespace f4m_1417d78a0 {
struct Entry_1417d78a0 {
    void* key;
    void* target;
};

struct Value_1417d78a0 {
    void* a;
    void* b;
    Value_1417d78a0() {}
    Value_1417d78a0(const Value_1417d78a0& o) : a(o.a), b(o.b) {}
};

struct Visitor_1417d78a0 {
    virtual void Delete(uint32_t flags);
    virtual void v1();
    virtual void v2();
    virtual Value_1417d78a0 Get(void* key);

    uint32_t pad08;
    int32_t refCount;
};

void FUN_1419381b0(void* target, uint32_t id, const Value_1417d78a0& value);

class StructArrayImplementation_1417d78a0 {
public:
    char pad00[0x10];
    Entry_1417d78a0* entries;
    int32_t count;

    void FUN_1417d78a0(uint32_t id, Visitor_1417d78a0* visitor);
};

void StructArrayImplementation_1417d78a0::FUN_1417d78a0(uint32_t id, Visitor_1417d78a0* visitor)
{
    ++visitor->refCount;
    for (int i = 0; i < count; ++i) {
        Entry_1417d78a0* e = &entries[i];
        FUN_1419381b0(e->target, id, visitor->Get(e->key));
    }
    if (--visitor->refCount == 0)
        visitor->Delete(1);
}
}   // namespace f4m_1417d78a0

// @f4 0x1417d7950
namespace f4m_1417d7950 {
// src: reasoned; the object the view forwards to
class Target_1417d7950 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot22(int index, void* value);
};

struct Owner_1417d7950 {
    char unk00[0x18];
    Target_1417d7950* target;  // 18
};

struct View_1417d7950 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d7950* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 22 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d7950(const View_1417d7950* view, int index, void* value)
{
    view->owner->target->Slot22(index + view->base, value);
}
}   // namespace f4m_1417d7950

// @f4 0x1417d7970
namespace f4m_1417d7970 {
class hkDataObjectImpl;

// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setObject(int index, hkDataObjectImpl* val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7970
void hkDataArrayImpl::setObject(int index, hkDataObjectImpl* val)
{
}
}   // namespace f4m_1417d7970

// @f4 0x1417d7980
namespace f4m_1417d7980 {
struct Parent
{
    virtual ~Parent();
    int state;
    int references;
};
struct Node
{
    virtual ~Node();
    void* type;
    void* name;
    void* members;
    void* defaults;
    Parent* parent;
    void FUN_1417d7980(Parent* replacement);
};
// src: New Vegas Havok reference-counted parent assignment.
void Node::FUN_1417d7980(Parent* replacement)
{
    if (replacement)
        ++replacement->references;
    Parent* previous = parent;
    if (previous && --previous->references == 0)
        delete previous;
    parent = replacement;
}
}   // namespace f4m_1417d7980

// @f4 0x1417d79d0
namespace f4m_1417d79d0 {
// src: reasoned layout: an element array at +0x10
struct Array_1417d79d0 {
    void* unk00;  // 00
    void* unk08;  // 08
    float* elements;  // 10
};

// src: reasoned; stores float element i. Name unknown.
void FUN_1417d79d0(Array_1417d79d0* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d79d0

// @f4 0x1417d79e0
namespace f4m_1417d79e0 {
// src: reasoned layout: an element array at +0x18
struct Array_1417d79e0 {
    void* unk00;  // 00
    void* unk08;  // 08
    void* unk10;  // 10
    float* elements;  // 18
};

// src: reasoned; stores float element i. Name unknown.
void FUN_1417d79e0(Array_1417d79e0* array, int i, float value)
{
    array->elements[i] = value;
}
}   // namespace f4m_1417d79e0

// @f4 0x1417d79f0
namespace f4m_1417d79f0 {
// src: reasoned; the object the view forwards to
class Target_1417d79f0 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16(int index, float value);
};

struct Owner_1417d79f0 {
    char unk00[0x18];
    Target_1417d79f0* target;  // 18
};

struct View_1417d79f0 {
    void* unk00;          // 00
    void* unk08;          // 08
    Owner_1417d79f0* owner;      // 10
    int base;             // 18
};

// src: reasoned; stores the value through slot 16 of the owner target, with the index offset by this view base. Name unknown.
void FUN_1417d79f0(const View_1417d79f0* view, int index, float value)
{
    view->owner->target->Slot16(index + view->base, value);
}
}   // namespace f4m_1417d79f0

// @f4 0x1417d7a10
namespace f4m_1417d7a10 {
// src: PC_PDB_2019 (hkDataArrayImpl), 16 bytes
class hkDataArrayImpl {
public:
    virtual void setReal(int index, float val);
};

// The base data array stores nothing.
// src: PC_PDB_2019 0x1417d7a10
void hkDataArrayImpl::setReal(int index, float val)
{
}
}   // namespace f4m_1417d7a10

// @f4 0x1417d7a20
namespace f4m_1417d7a20 {
// Resizes the owner's byte array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1417d7a20(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7a20
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7a20<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    Construct1417d7a20(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context1417d7a20
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner1417d7a20
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7a20<uint8_t> values;   // 10
    Context1417d7a20* context;              // 20
};

void Owner1417d7a20::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace f4m_1417d7a20

// @f4 0x1417d7aa0
namespace f4m_1417d7aa0 {
// Resizes the owner's 32-bit array (+0x10) to n, zero-filling new entries, using the allocator its context (+0x20)
// keeps at +0x18. src: Havok (hkArrayBase<T>::_setSize(alloc, n, fill)); the owner's real name is unknown.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult FUN_1414d7140(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::construct with a fill value)
template <class T>
inline void Construct1417d7aa0(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1417d7aa0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase1417d7aa0<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        FUN_1414d7140(alloc, this, newCapacity, sizeof(T));
    }
    Construct1417d7aa0(m_data + m_size, n - m_size, fill);
    m_size = n;
}

struct Context1417d7aa0
{
    char unk00[0x18];
    hkMemoryAllocator* allocator;   // 18
};

struct Owner1417d7aa0
{
    void Resize(int n);

    char unk00[0x10];
    hkArrayBase1417d7aa0<uint32_t> values;  // 10
    Context1417d7aa0* context;              // 20
};

void Owner1417d7aa0::Resize(int n)
{
    values._setSize(*context->allocator, n, 0);
}
}   // namespace f4m_1417d7aa0

// @f4 0x1417d7b20
namespace f4m_1417d7b20 {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void FUN_1417d7b20(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        FUN_1414d7140(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace f4m_1417d7b20

// @f4 0x1417d7ba0
namespace f4m_1417d7ba0 {
struct Array
{
    uint64_t* data;
    int32_t count;
    int32_t capacityAndFlags;
};

struct AllocatorHolder
{
    uint8_t unknown000[0x18];
    void* allocator;
};

struct Object
{
    uint8_t unknown000[0x10];
    Array array;
    AllocatorHolder* holder;
};

extern "C" void FUN_1414d7140(uint32_t* amount, void* allocator, Array* array, int32_t requiredCapacity, int32_t elementSize);

void FUN_1417d7ba0(Object* object, int32_t count)
{
    Array* array = &object->array;
    int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int32_t required = count;
        int32_t doubled = capacity + capacity;
        if (count < doubled) required = doubled;
        uint32_t amount;
        void* allocator = object->holder->allocator;
        FUN_1414d7140(&amount, allocator, array, required, 8);
    }
    int32_t oldCount = array->count;
    int32_t delta = count - oldCount;
    uint64_t* dest = array->data + oldCount;
    for (int32_t i = 0; i < delta; ++i)
        dest[i] = 0;
    array->count = count;
}
}   // namespace f4m_1417d7ba0

// @f4 0x1417d7c20
namespace f4m_1417d7c20 {
// Havok growable array base; the low 30 bits of m_capacityAndFlags hold the
// element capacity. // src: PDB 1.10.155
struct hkArrayBaseImpl {
	void** m_data;             // +0x00
	int m_size;                // +0x08
	int m_capacityAndFlags;    // +0x0c
};

struct hkResult {
	uint32_t code;
};

// hkArrayUtil::_reserve  // src: PDB 1.10.155
void FUN_1414d7140(hkResult* result, void* allocator, void** ppData, uint32_t capacity, uint32_t itemSize);

struct WorldImpl {
	char pad[0x18];
	void* m_allocator;         // +0x18
};

struct BasicArrayImplementationImpl {
	char pad[0x10];
	hkArrayBaseImpl m_data;    // +0x10
	WorldImpl* m_world;        // +0x20
};

// BasicArrayImplementation<hkDataObjectImpl*>::setSize  // src: PDB 1.10.155
void FUN_1417d7c20(BasicArrayImplementationImpl* thisPtr, int size)
{
	hkArrayBaseImpl* p_m_data = &thisPtr->m_data;
	int capacity = p_m_data->m_capacityAndFlags & 0x3FFFFFFF;
	if (capacity < size)
	{
		int doubled = capacity + capacity;
		int newCapacity = size;
		if (size < doubled)
			newCapacity = doubled;
		hkResult result;
		FUN_1414d7140(&result, thisPtr->m_world->m_allocator, (void**)p_m_data, newCapacity, 8);
	}
	int oldSize = p_m_data->m_size;
	int added = size - oldSize;
	void** destination = p_m_data->m_data + oldSize;
	for (int i = 0; i < added; ++i)
		destination[i] = nullptr;
	p_m_data->m_size = size;
}
}   // namespace f4m_1417d7c20

// @f4 0x1417d7ca0
namespace f4m_1417d7ca0 {
// src: PC_PDB_2019 0x1417d7ca0

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    unsigned short m_memSize;
    unsigned short m_flags;
    mutable int m_count;

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
};

class hkDataArrayImpl : public hkDataRefCounted
{
};

struct hkDataWorldDict
{
    char m_pad[0x18];
    hkMemoryAllocator* m_allocator;
};

template <class T>
struct BasicArrayImplementation : public hkDataRefCounted
{
    hkArrayBase<T> m_data;       // +0x10
    hkDataWorldDict* m_world;    // +0x20

    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void setSize(int n) {}
};

struct ArrayArrayImplementation : public BasicArrayImplementation<hkDataArrayImpl*>
{
    void* m_extra;               // +0x28 (size 48)
    virtual void setSize(int n);
};

void ArrayArrayImplementation::setSize(int n)
{
    int sz = m_data.getSize();
    if (n < sz)
    {
        for (int i = n; i < m_data.getSize(); ++i)
        {
            if (m_data[i])
            {
                m_data[i]->removeReference();
            }
        }
    }
    m_data._setSize(*m_world->m_allocator, n, (hkDataArrayImpl*)0);
}
}   // namespace f4m_1417d7ca0

// @f4 0x1417d7d70
namespace f4m_1417d7d70 {
class Target_1417d7d70 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(int offset);
};

struct View_1417d7d70 {
    char unk00[0x18];
    Target_1417d7d70* target;  // 18
    int stride;                // 20
};

// src: reasoned; slot 4 of the target with the index scaled by the stride. Name unknown.
void* FUN_1417d7d70(const View_1417d7d70* view, int index)
{
    return view->target->Slot04(view->stride * index);
}
}   // namespace f4m_1417d7d70

// @f4 0x1417d7d90
namespace f4m_1417d7d90 {
class RealArrayView;

void FUN_1417d7d90(RealArrayView*)
{
}
}   // namespace f4m_1417d7d90

// @f4 0x1417d7da0
namespace f4m_1417d7da0 {
struct ChildEntry_1417d7da0 {
    uint64_t unk00;
    void* node;
};

struct ChildContainer_1417d7da0 {
    uint64_t unk00;
    uint64_t unk08;
    ChildEntry_1417d7da0* entries;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t mode;
    uint32_t unk34;
    uint32_t unk38;
};

struct ChildNodeVtable_1417d7da0 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*apply)(void* self, uint32_t mode);
};

struct ChildNode_1417d7da0 {
    ChildNodeVtable_1417d7da0* vtable;
};

void FUN_1417d7da0(ChildContainer_1417d7da0* container, uint32_t mode)
{
    container->mode = mode;
    for (int i = 0; i < (int)container->unk18; ++i) {
        ChildNode_1417d7da0* node = (ChildNode_1417d7da0*)container->entries[i].node;
        node->vtable->apply(node, mode);
    }
}
}   // namespace f4m_1417d7da0

// @f4 0x1417d7e10
namespace f4m_1417d7e10 {
// A growable array: element block, count and a capacity with flag bits.
struct IntArray
{
    void* data;              // 0x00
    int32_t size;            // 0x08
    uint32_t capacityFlags;  // 0x0c
};

// The variant array: a kind tag and one array per element width.
struct VariableIntArrayImplementation
{
    void* vtable;            // 0x00
    unsigned char pad08[8];
    void* allocatorOwner;    // 0x10
    int32_t kind;            // 0x18
    unsigned char pad1c[4];
    IntArray values32;       // 0x20
    IntArray values64;       // 0x30
    unsigned char empty;     // 0x40
};

// Grows the array to at least minCount elements of itemSize bytes.
extern "C" int32_t* FUN_1414d7140(int32_t* result, void* functor, IntArray* array,
                                  int32_t minCount, uint32_t itemSize);

// Resizes one of the two arrays, zero-filling the new elements.
template <class T>
static __forceinline void ResizeArray(VariableIntArrayImplementation* self, IntArray& arrayRef, int32_t newSize)
{
    IntArray* array = &arrayRef;
    int32_t capacity = (int32_t)(array->capacityFlags & 0x3fffffff);
    if (capacity < newSize)
    {
        int32_t minCount = newSize;
        capacity += capacity;
        if (newSize < capacity)
            minCount = capacity;
        int32_t status;
        FUN_1414d7140(&status, *(void**)((char*)self->allocatorOwner + 0x18), array, minCount, sizeof(T));
    }

    int32_t oldSize = array->size;
    int32_t count = newSize - oldSize;
    T* p = (T*)array->data + oldSize;
    for (int32_t i = 0; i < count; ++i)
        p[i] = 0;
    array->size = newSize;
}

// Sets the element count of the active array, growing it when needed.
extern "C" void FUN_1417d7e10(VariableIntArrayImplementation* self, int32_t newSize)
{
    switch (self->kind)
    {
    case 1:
        ResizeArray<int64_t>(self, self->values64, newSize);
        break;
    case 0:
        ResizeArray<int32_t>(self, self->values32, newSize);
        break;
    }

    if (newSize == 0)
        self->empty = 0;
}
}   // namespace f4m_1417d7e10

// @f4 0x1417d7f10
namespace f4m_1417d7f10 {
// VecArrayImplementation::setSize(int)
// src: PC_PDB_2019 0x1417d7f10 (function name, parameter names)
// src: PDB 1.10.155 (struct, class, member and method names, layouts and virtual slots of the stand-in types below)
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Dict/hkDataObjectDict.cpp (VecArrayImplementation: getAllocator, _getNumReal, setSize)

// src: Havok 2014.1.0 SDK, Common/Serialize/TypeManager/hkTypeManager.h (private stand-in until include/ has it)
class hkTypeManager
{
public:
    class Type;
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155)
int FUN_141935b60(const hkTypeManager::Type* type);

// src: PDB 1.10.155 (class, member m_allocator)
class hkDataWorldDict
{
public:
    unsigned char unknown000[0x18];
    hkMemoryAllocator* m_allocator;
};

// src: Havok 2013.2.0 SDK, Common/Serialize/Data/hkDataObjectImpl.h (hkDataArrayImpl: its virtual slots up to setSize, in the SDK's order)
// src: PDB 1.10.155 (the class's layout; the 8 bytes after the table pointer are hkDataRefCounted's counts)
class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual hkTypeManager::Type* getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int) = 0;
    virtual void setSize(int) = 0;

    unsigned char unknown008[8];
};

// src: PDB 1.10.155 (struct, base, members m_data, m_world and m_type); Havok 2013.2.0 SDK hkDataObjectDict.cpp
struct VecArrayImplementation : public hkDataArrayImpl
{
    virtual hkTypeManager::Type* getType() const;
    virtual void clear();
    virtual void reserve(int);
    virtual void setSize(int n);

    hkMemoryAllocator& getAllocator() const { return *m_world->m_allocator; }
    int _getNumReal() const { return FUN_141935b60(m_type); }

    hkArrayBase<hkReal> m_data;
    hkDataWorldDict* m_world;
    hkTypeManager::Type* m_type;
};

void VecArrayImplementation::setSize(int n)
{
    m_data._setSize(getAllocator(), n * _getNumReal(), 0);
}
}   // namespace f4m_1417d7f10

// @f4 0x1417d7fb0
namespace f4m_1417d7fb0 {
// Does nothing (an empty override or callback).
void FUN_1417d7fb0()
{
}
}   // namespace f4m_1417d7fb0

// @f4 0x1417d7fc0
namespace f4m_1417d7fc0 {
// A string array owned by an implementation object.  src: RTTI (CstringArrayImplementation)
class CstringArrayImplementation
{
public:
    void* m_unknown00;  // +0x00
    void* m_unknown08;  // +0x08
    char** m_pData;     // +0x10

    void SetAt(int aIndex, const char* apValue);  // virtual slot 14
};

extern "C" void FUN_141654f80(void* apOld);
extern "C" char* FUN_141654fb0(const char* apValue);

// Replaces one entry, freeing the old string and duplicating the new one.
// src: reasoned name
void CstringArrayImplementation::SetAt(int aIndex, const char* apValue)
{
    FUN_141654f80(m_pData[aIndex]);
    m_pData[aIndex] = apValue ? FUN_141654fb0(apValue) : 0;
}
}   // namespace f4m_1417d7fc0
