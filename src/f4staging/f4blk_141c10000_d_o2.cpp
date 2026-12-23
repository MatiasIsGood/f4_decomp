// src/f4staging/f4blk_141c10000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141c1d0e0
namespace f4m_141c1d0e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1c4a0();

void FUN_141c1d0e0(void)
{
    FUN_141c1c4a0();
    return;
}
}   // namespace f4m_141c1d0e0

// @f4 0x141c1d0f0
namespace f4m_141c1d0f0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned short u58;
};
extern void* DAT_142e1c758[];
void FUN_141c1b820(Object* apThis);

Object* FUN_141c1d0f0(Object* apThis)
{
	FUN_141c1b820(apThis);
	apThis->pVtable = DAT_142e1c758;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_141c1d0f0

// @f4 0x141c1d170
namespace f4m_141c1d170 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void*,void*);
void FUN_141b0f2e0(void*,void*,int);
void FUN_141c2a070(void* object);

struct Element_141c1d170
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
};

struct ArrayHeader_141c1d170
{
    int32_t count;      
    int32_t unk04;      
};

static inline void ReleaseBlock_141c1d170(void* block)
{
    if ((*reinterpret_cast<int*>(&DAT_1438cce00)) != 2)
        FUN_141b0f450(reinterpret_cast<uint8_t*>(&DAT_1438cc980), (void*)(reinterpret_cast<int*>(&DAT_1438cce00)));
    FUN_141b0f2e0(reinterpret_cast<uint8_t*>(&DAT_1438cc980), block, false);
}

void* FUN_141c1d170(Element_141c1d170* elements, uint32_t flags)
{
    if (flags & 2)
    {
        ArrayHeader_141c1d170* header = (ArrayHeader_141c1d170*)elements - 1;
        int32_t count = header->count;
        Element_141c1d170* element = elements + count;
        for (count = count - 1; count >= 0; --count)
            FUN_141c2a070(--element);
        if (flags & 1)
            ReleaseBlock_141c1d170(header);
        return header;
    }
    FUN_141c2a070(elements);
    if (flags & 1)
        ReleaseBlock_141c1d170(elements);
    return elements;
}
}   // namespace f4m_141c1d170

// @f4 0x141c1d250
namespace f4m_141c1d250 {
class StreamReader_141c1d250 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual uint64_t Read(void* buffer, uint32_t size);

    uint64_t unk08;
};

class Stream_141c1d250 {
public:
    uint64_t unk000[115];
    StreamReader_141c1d250* reader;
};

typedef void* (*MakeFunc_141c1d250)(Stream_141c1d250*, uint32_t);
typedef void (*FillFunc_141c1d250)(void*, uint32_t, uint8_t);

// Per value type: element size, construct and fill functions.
extern uint8_t DAT_145c0b7e0[];
extern MakeFunc_141c1d250 DAT_145c0aa60[];
extern FillFunc_141c1d250 DAT_145c0b6c0[];

void FUN_141b94a40(void* self, Stream_141c1d250* stream);

struct Value_141c1d250 {
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    uint8_t unk24;
};

// Takes over the data block.
void FUN_141c1d5a0(Value_141c1d250* value, void* data, int count, int type);

static inline void ReadBytes_141c1d250(Stream_141c1d250* stream, void* buffer, uint32_t size)
{
    StreamReader_141c1d250* r = stream->reader;
    r->unk08 += r->Read(buffer, size);
}

void FUN_141c1d250(Value_141c1d250* self, Stream_141c1d250* stream)
{
    int type;
    uint32_t count;

    FUN_141b94a40(self, stream);
    ReadBytes_141c1d250(stream, &count, 4);
    if (count > 0) {
        ReadBytes_141c1d250(stream, &type, 4);
        self->unk24 = DAT_145c0b7e0[type];
        MakeFunc_141c1d250 make = DAT_145c0aa60[type];
        void* data = make(stream, count);
        DAT_145c0b6c0[type](data, count, self->unk24);
        FUN_141c1d5a0(self, data, count, type);
    }
}
}   // namespace f4m_141c1d250

// @f4 0x141c1d320
namespace f4m_141c1d320 {
void FUN_141b94a50();

void FUN_141c1d320(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141c1d320

// @f4 0x141c1d330
namespace f4m_141c1d330 {
void FUN_141b94a60();

void FUN_141c1d330(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141c1d330

// @f4 0x141c1d340
namespace f4m_141c1d340 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: modding community (Gamebryo NiAnimationKey: keys of one type saved through a per-type function)
struct NiFloatDataSaveKey;
typedef void (*NiFloatDataKeySave)(PairStream& stream, NiFloatDataSaveKey* keys, unsigned int count);

extern NiFloatDataKeySave DAT_145c0b5a0[];  // the save function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataSaveView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;         // 10
    uint32_t unk14;
    NiFloatDataSaveKey* keys;     // 18
    int keyType;              // 20
};

void FUN_141b94a80(NiFloatDataSaveView* data, PairStream& stream);  // NiObject::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiFloatData) and RTTI. Saves the key count and,
// when there are keys, the key type and the keys themselves.
void SaveBinary(NiFloatDataSaveView* data, PairStream& stream)
{
    FUN_141b94a80(data, stream);
    PairSaveBinary(stream, data->numKeys);
    if (data->numKeys > 0) {
        PairSaveBinary(stream, data->keyType);
        DAT_145c0b5a0[data->keyType](stream, data->keys, data->numKeys);
    }
}
}   // namespace f4m_141c1d340

// @f4 0x141c1d3f0
namespace f4m_141c1d3f0 {
// src: modding community (Gamebryo NiAnimationKey: keys of one type compared through a per-type function)
struct NiFloatDataKey;
typedef bool (*NiFloatDataKeyEqual)(const NiFloatDataKey& key, const NiFloatDataKey& other);

extern NiFloatDataKeyEqual DAT_145c0b000[];  // NiFloatKey's equality function for each key type

// src: RTTI (.?AVNiFloatData@@, a NiObject); fields from this function, names from the modding community (Gamebryo)
struct NiFloatDataView {
    void* vtable;
    void* unk08;
    uint32_t numKeys;    // 10
    uint32_t unk14;
    char* keys;          // 18 numKeys keys of keySize bytes
    int keyType;         // 20
    uint8_t keySize;     // 24
};

bool FUN_141b94a90(NiFloatDataView* data, NiFloatDataView* other);  // NiObject::IsEqual

// src: modding community (Gamebryo NiAnimationKey::GetKeyAt, inlined)
inline NiFloatDataKey* GetKeyAt(char* keys, unsigned int index, uint8_t keySize)
{
    return reinterpret_cast<NiFloatDataKey*>(keys + index * keySize);
}

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiFloatData) and RTTI. Equal when the base part,
// the key count, key type and key size agree and every key compares equal with the type's function.
bool IsEqual(NiFloatDataView* data, NiFloatDataView* other)
{
    if (!FUN_141b94a90(data, other)) {
        return false;
    }
    if (data->numKeys != other->numKeys || data->keyType != other->keyType || data->keySize != other->keySize) {
        return false;
    }
    NiFloatDataKeyEqual equal = DAT_145c0b000[data->keyType];
    for (unsigned int i = 0; i < data->numKeys; ++i) {
        if (!equal(*GetKeyAt(data->keys, i, data->keySize), *GetKeyAt(other->keys, i, data->keySize))) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c1d3f0

// @f4 0x141c1d5a0
namespace f4m_141c1d5a0 {
class NiFloatData;
class NiFloatKey;
namespace NiAnimationKey {
enum KeyType {};
}
class NiFloatData {
public:
    void ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
};

extern uint8_t DAT_145c0b360;
extern uint8_t DAT_145c0b7e0;

// src: PC_PDB_2019 0x141c1d5a0
void NiFloatData::ReplaceAnim(NiFloatKey * pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)pkKeys;
    uint32_t a3 = (uint32_t)eType;
    struct { uint8_t v; } w_NVar1;

    if (*(int64_t *)(self + 0x18) != 0) {
        (*(void (**)(int64_t))(&DAT_145c0b360 + (int64_t)*(int *)(self + 0x20) * 8))(*(int64_t *)(self + 0x18));
    }
    if (!(((a1 == (uint8_t *)0x0) || (uiNumKeys == 0)) || (a3 == 0))) {
        w_NVar1.v = *(uint8_t *)(&DAT_145c0b7e0 + (int)a3);
        *(uint32_t *)(self + 0x10) = uiNumKeys;
        *(uint8_t **)(self + 0x18) = a1;
        *(uint32_t *)(self + 0x20) = a3;
    }
    else {
        w_NVar1.v = (uint8_t)0x0;
        *(uint32_t *)(self + 0x10) = 0;
        *(uint64_t *)(self + 0x18) = 0;
        *(uint32_t *)(self + 0x20) = 0;
    }
    self[0x24] = w_NVar1.v;
    return;
}
}   // namespace f4m_141c1d5a0

// @f4 0x141c1d640
namespace f4m_141c1d640 {
// FUN_141c1d640: conditionally initializes fields at +0x10, +0x18, +0x20, +0x24.
// If any of rdx, r8d, r9d is zero, zero all four fields; otherwise set them from the args.
// field24 is looked up from a byte table at DAT_145c0b7e0 using r9d as index.
// src: reasoned from the conditional field stores (test/je pattern) and the table lookup.

struct LumRecord {
    uint8_t pad[0x10];
    uint32_t field10;
    uint8_t pad2[4];
    uint64_t field18;
    uint32_t field20;
    uint8_t field24;
};

extern uint8_t DAT_145c0b7e0[];

void FUN_141c1d640(LumRecord* record, uint64_t value, uint32_t index, uint32_t count)
{
    if (value != 0 && index != 0 && count != 0) {
        uint8_t lookup = DAT_145c0b7e0[(int32_t)count];
        record->field24 = lookup;
        record->field10 = index;
        record->field18 = value;
        record->field20 = count;
    } else {
        record->field10 = 0;
        record->field18 = 0;
        record->field20 = 0;
        record->field24 = 0;
    }
}
}   // namespace f4m_141c1d640

// @f4 0x141c1d690
namespace f4m_141c1d690 {
// A released-entry queue: a count, a slot word and a flags word.
struct ReleaseQueue
{
    uint32_t unk00;   // 0x00
    uint32_t unk04;   // 0x04
    uint32_t unk08;   // 0x08
    uint32_t unk0c;   // 0x0c
    uint32_t count;   // 0x10
    uint32_t unk14;   // 0x14
    uint64_t slot;    // 0x18
    uint32_t flags;   // 0x20
};

// Rebuilds the queue payload; the two floats are passed on the stack.
void FUN_141c2c4b0(uint32_t a1, uint32_t a2, uint64_t* slot, uint32_t* count, float f1, float f2);

// Rewrites the queue slot when the queue still holds entries.
void FUN_141c1d690(ReleaseQueue* queue, float first, float second)
{
    if (queue->count > 0)
    {
        uint64_t slot = queue->slot;
        FUN_141c2c4b0(0, queue->flags, &slot, &queue->count, first, second);
        queue->slot = slot;
    }
}
}   // namespace f4m_141c1d690

// @f4 0x141c1d6e0
namespace f4m_141c1d6e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    int m20;
};

struct Object3
{
    Object5* m0;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void* FUN_141b94d80(void*, void*, float, void*);
void* FUN_141c1d5a0(void*, void*, int, int);
void* FUN_141c2c070(int, int, void*, int, float, float, void*, void*);

void FUN_141c1d6e0(Object2* apArg1, float apArg2, float apArg3, Object3* apArg4)
{
    Object* tmp;
    int tmp2;
    void* tmp3;
    tmp = 0;
    FUN_141b94d80(apArg1, &tmp, apArg3, apArg4);
    Object4* value8 = (Object4*)tmp;
    if (tmp != 0)
    {
        _InterlockedIncrement((long*)&tmp->m8);
    }
    if (apArg1->m10 != 0)
    {
        int value2 = apArg1->m10;
        void* value3 = apArg1->m18;
        int value4 = apArg1->m20;
        tmp3 = 0;
        tmp2 = 0;
        FUN_141c2c070(0, value4, value3, value2, apArg2, apArg3, &tmp3, &tmp2);
        FUN_141c1d5a0(value8, tmp3, tmp2, apArg1->m20);
    }
    if ((void*)apArg4->m0 != (void*)value8)
    {
        Object5* value10 = apArg4->m0;
        if (value8 != 0)
        {
            void* value9 = apArg4->m0;
            _InterlockedIncrement((long*)&value8->m8);
            value10 = (Object5*)value9;
        }
        apArg4->m0 = (Object5*)value8;
        if (value10 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value10->m8);
            if (count0 == 0)
            {
                value10->vf1();
            }
        }
    }
    if (value8 != 0)
    {
        if (_InterlockedDecrement((long*)&value8->m8) == 0)
        {
            value8->vf1();
        }
    }
    Object* value12 = tmp;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            value12->vf1();
        }
    }
}
}   // namespace f4m_141c1d6e0

// @f4 0x141c1d810
namespace f4m_141c1d810 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c1d490();

void FUN_141c1d810(void)
{
    FUN_141c1d490();
    return;
}
}   // namespace f4m_141c1d810

// @f4 0x141c1d820
namespace f4m_141c1d820 {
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

void FUN_141c1d820(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c1d820

// @f4 0x141c1d840
namespace f4m_141c1d840 {
struct PositionTrackingStream141c1d840 {
    typedef size_t (*Transfer)(PositionTrackingStream141c1d840*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c1d840(PositionTrackingStream141c1d840* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c1d840

// @f4 0x141c1d860
namespace f4m_141c1d860 {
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

void FUN_141c1d860(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c1d860

// @f4 0x141c1d890
namespace f4m_141c1d890 {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual uint64_t unknown030(void* context, int count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x3a0];
    VirtualObject* unknown3a0;
};

void FUN_141c1d890(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c1d890

// @f4 0x141c1d900
namespace f4m_141c1d900 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c1d900(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c1d900

// @f4 0x141c1dbf0
namespace f4m_141c1dbf0 {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiFloatInterpolator;
struct NiFloatData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiFloatInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint8_t unknown01c[0x4];
    NiPointer<NiFloatData> m_spFloatData;
    uint32_t m_uiLastIdx;
};

struct NiFloatData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c1dbf0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiFloatInterpolator::CopyMembers(NiFloatInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->m_spFloatData = this->m_spFloatData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c1dbf0

// @f4 0x141c1dc50
namespace f4m_141c1dc50 {
uint64_t FUN_141c2c980();
class DispatchInterface141c1dc50_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t FUN_141bba130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1dc50_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c1dc50(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c980();
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult491 = reinterpret_cast<DispatchInterface141c1dc50_31*>(value261)->Invoke(arg1 + 0x18, 4);
    *reinterpret_cast<uint64_t*>(value261 + 0x8) = (*reinterpret_cast<const uint64_t*>(value261 + 0x8) + callResult491);
    const uint64_t callResult591 = FUN_141bba130(arg2);
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value641 == callResult591) {
        return callResult591;
    } else {
        if (!(callResult591 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult591)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult591;
        if (value641 == 0) {
            return callResult591;
        } else {
            const uint32_t atomicValue911 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (atomicValue911 != 0) {
                return callResult591;
            } else {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value641);
                const uint64_t callResult1001 = reinterpret_cast<DispatchInterface141c1dc50_64*>(value641)->Invoke();
                return callResult1001;
            }
        }
    }
}
}   // namespace f4m_141c1dc50

// @f4 0x141c1dcd0
namespace f4m_141c1dcd0 {
void FUN_141c2c990();

void FUN_141c1dcd0(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c1dcd0

// @f4 0x141c1dce0
namespace f4m_141c1dce0 {
// Registers a float interpolator with the stream: its base class's objects, then its float data.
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

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool FUN_141c2c9a0(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiFloatData)
class NiFloatData : public NiObject
{
};

// src: RTTI (NiFloatInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiFloatInterpolator : public NiKeyBasedInterpolator
{
public:
    bool FUN_141c1dce0(NiStream& stream);

    unsigned char unknown010[0x10];
    NiFloatData* data;
};

bool NiFloatInterpolator::FUN_141c1dce0(NiStream& stream)
{
    if (!NiKeyBasedInterpolator::FUN_141c2c9a0(stream))
        return false;
    if (data)
        data->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c1dce0

// @f4 0x141c1dd30
namespace f4m_141c1dd30 {
struct BinaryStream_141c1dd30 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;
};

struct InterpolatorStream_141c1dd30 {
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
    virtual void WriteInterpolatorData(const void* data);

    char unknown[0x398];
    BinaryStream_141c1dd30* binary;
};

struct NiFloatInterpolator {
    char unknown0[0x18];
    float value;
    char unknown1[4];
    const void* keyframeData;

    void FUN_141c1dd30(InterpolatorStream_141c1dd30* stream);
};

void FUN_141c2c9b0(NiFloatInterpolator* interpolator, InterpolatorStream_141c1dd30* stream);

void NiFloatInterpolator::FUN_141c1dd30(InterpolatorStream_141c1dd30* stream)
{
    FUN_141c2c9b0(this, stream);
    BinaryStream_141c1dd30* output = stream->binary;
    output->position += output->Write(&value, sizeof(value));
    stream->WriteInterpolatorData(keyframeData);
}
}   // namespace f4m_141c1dd30

// @f4 0x141c1de10
namespace f4m_141c1de10 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern float DAT_142e1f30c;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

class NiInterpolator_FUN_141c2cc50 {
public:
    NiInterpolator_FUN_141c2cc50() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
};

struct Tail {
    void* data;
    uint32_t index;
    Tail() : data(0), index(0) {}
};

class NiFloatInterpolator : public NiInterpolator_FUN_141c2cc50 {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiFloatInterpolator() : value(DAT_142e1f30c) {}
    virtual ~NiFloatInterpolator() {}
    float value;   // +0x18
    uint32_t pad1c;
    Tail tail;     // +0x20
};

NiFloatInterpolator* FUN_141c1de10()
{
    ContextSave context(0x74);
    NiFloatInterpolator* obj = new NiFloatInterpolator();
    context.Restore();
    return obj;
}
}   // namespace f4m_141c1de10

// @f4 0x141c1ded0
namespace f4m_141c1ded0 {
// Interpolator's "no value yet" marker (-FLT_MAX).
extern float DAT_142e1f30c;

// src: RTTI vtable ??_7NiFloatInterpolator@@6B@
extern const void* DAT_142e1ced8[];

class NiFloatData
{
public:
    virtual ~NiFloatData();

    long refCount;  // 08
};

struct NiFloatDataPtr
{
    NiFloatData* object;
    void Set(NiFloatData* p)
    {
        object = p;
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
};

class NiFloatInterpolator
{
public:
    NiFloatInterpolator* FUN_141c1ded0(NiFloatData* data);

    // Base NiKeyBasedInterpolator constructor.
    void FUN_141c2cc50();

    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    float value;                // 18
    NiFloatDataPtr floatData;   // 20
    uint32_t lastIndex;         // 28
};

// Constructs the interpolator over a float key set, holding a reference to it.
NiFloatInterpolator* NiFloatInterpolator::FUN_141c1ded0(NiFloatData* data)
{
    FUN_141c2cc50();
    vtable = DAT_142e1ced8;
    value = DAT_142e1f30c;
    floatData.Set(data);
    lastIndex = 0;
    return this;
}
}   // namespace f4m_141c1ded0

// @f4 0x141c1df30
namespace f4m_141c1df30 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
};

extern void* DAT_142e1ced8[];
void FUN_141c2cc50();

Object* FUN_141c1df30(Object* apThis, float afArg1)
{
	FUN_141c2cc50();
	apThis->pVtable = DAT_142e1ced8;
	apThis->f18 = afArg1;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_141c1df30
