// src/f4staging/f4blk_141c40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c42250
namespace f4m_141c42250 {
// Computes the object's current value.  src: reasoned name
extern "C" float FUN_141c41100(void* aSelf);

// The object.  src: reasoned name
struct Self
{
    char pad000[0x48];
    unsigned short m_uFlags48;  // 0x48
    char pad04A[0x26];
    float m_f70;                // 0x70
};

// Refreshes the value when the object is dirty.
// src: reasoned name
void FUN_141c42250(Self* self)
{
    if (self->m_uFlags48 & 1)
    {
        float* pValue = &self->m_f70;
        *pValue = FUN_141c41100(self);
        self->m_uFlags48 &= 0xFFFE;
    }
}
}   // namespace f4m_141c42250

// @f4 0x141c42410
namespace f4m_141c42410 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c40a60();

void FUN_141c42410(void)
{
    FUN_141c40a60();
    return;
}
}   // namespace f4m_141c42410

// @f4 0x141c42420
namespace f4m_141c42420 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141c42420(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141c42420

// @f4 0x141c42440
namespace f4m_141c42440 {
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

void FUN_141c42440(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_141c42440

// @f4 0x141c42460
namespace f4m_141c42460 {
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

// src: RTTI (class key)
class NiPathController;

// Bit flags stored in a T, owned by class Owner.  src: modding community (Buffout 4 PDB)
template <class T, class Owner>
class NiTFlags {
public:
    T flags;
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

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiPathController>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiPathController>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiPathController>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141c42460

// @f4 0x141c42480
namespace f4m_141c42480 {
struct PositionTrackingStream141c42480 {
    typedef size_t (*Transfer)(PositionTrackingStream141c42480*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord_141c42480(PositionTrackingStream141c42480* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}
}   // namespace f4m_141c42480

// @f4 0x141c424a0
namespace f4m_141c424a0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141c424a0(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 2);
    subObject->total += result;
}
}   // namespace f4m_141c424a0

// @f4 0x141c424d0
namespace f4m_141c424d0 {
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

void FUN_141c424d0(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}
}   // namespace f4m_141c424d0

// @f4 0x141c42500
namespace f4m_141c42500 {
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

void FUN_141c42500(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 2);
    vo->total += value;
}
}   // namespace f4m_141c42500

// @f4 0x141c42530
namespace f4m_141c42530 {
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

void FUN_141c42530(Object* object, void* context)
{
    VirtualObject* vo = object->unknown3a0;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}
}   // namespace f4m_141c42530

// @f4 0x141c42580
namespace f4m_141c42580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c40b60(void*, int);

void* FUN_141c42580(void* apArg1, int apArg2)
{
    FUN_141c40b60(apArg1, apArg2);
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
}   // namespace f4m_141c42580

// @f4 0x141c42670
namespace f4m_141c42670 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bad8;

class NiPathController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPathController::GetRTTI() const
{
    return &DAT_145c0bad8;
}
}   // namespace f4m_141c42670

// @f4 0x141c42680
namespace f4m_141c42680 {
class NiPathController;

bool FUN_141c42680(const NiPathController*)
{
    return true;
}
}   // namespace f4m_141c42680

// @f4 0x141c42690
namespace f4m_141c42690 {
// FUN_141c42690: sets or clears flag 0x4 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct Object_141c42690 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint16_t flags;  // 48

    void FUN_141c42690(bool a_set);
};

void Object_141c42690::FUN_141c42690(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace f4m_141c42690

// @f4 0x141c426b0
namespace f4m_141c426b0 {
// FUN_141c426b0: sets or clears flag 0x8 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct Object_141c426b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint16_t flags;  // 48

    void FUN_141c426b0(bool a_set);
};

void Object_141c426b0::FUN_141c426b0(bool a_set)
{
    if (a_set) {
        flags |= 0x8;
    } else {
        flags &= ~0x8;
    }
}
}   // namespace f4m_141c426b0

// @f4 0x141c426d0
namespace f4m_141c426d0 {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

void FUN_141c426d0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_141c426d0

// @f4 0x141c426e0
namespace f4m_141c426e0 {
// Sets or clears the given bits of a 16-bit flag word.
void FUN_141c426e0(uint16_t* flags, bool set, uint16_t mask)
{
    if (set)
        *flags |= mask;
    else
        *flags &= ~mask;
}
}   // namespace f4m_141c426e0

// @f4 0x141c42700
namespace f4m_141c42700 {
struct Obj {
    char pad[0x48]; unsigned short flags;
    void FUN_141c42700(bool set, unsigned short mask);
};
void Obj::FUN_141c42700(bool set, unsigned short mask) {
    if (set) flags |= mask;
    else flags &= ~mask;
}
}   // namespace f4m_141c42700

// @f4 0x141c42720
namespace f4m_141c42720 {
// FUN_141c42720: sets or clears flag 0x1 of the 16-bit flags at +0x48.
// src: reasoned (name unknown)
struct Object_141c42720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint16_t flags;  // 48

    void FUN_141c42720(bool a_set);
};

void Object_141c42720::FUN_141c42720(bool a_set)
{
    if (a_set) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace f4m_141c42720

// @f4 0x141c42740
namespace f4m_141c42740 {
// Minimal stand-in for the path-controller object; only the fields used here are modelled.
struct PathController {
    uint8_t  pad0[0x48];
    uint16_t flags;            // 0x48
    uint8_t  pad4A[0x70 - 0x4A];
    float    totalPathLength;  // 0x70
};

// 0x141c41100: returns the controller's total path length.
float FUN_141c41100(const PathController* controller);

void FUN_141c42740(PathController* controller, bool enable) {
    if (enable) {
        controller->flags |= 0x10;
        if (controller->flags & 1) {
            float* length = &controller->totalPathLength;
            uint16_t* flags = &controller->flags;
            *length = FUN_141c41100(controller);
            *flags &= 0xfffe;
        }
    } else {
        controller->flags &= 0xffef;
    }
}
}   // namespace f4m_141c42740

// @f4 0x141c42870
namespace f4m_141c42870 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08f38;

bool FUN_141c42870(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08f38)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_141c42870

// @f4 0x141c42a00
namespace f4m_141c42a00 {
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

class NiPoint3Interpolator;
struct NiPosData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPoint3Interpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint8_t unknown024[0x4];
    NiPointer<NiPosData> m_spPoint3Data;
    uint32_t m_uiLastIdx;
};

struct NiPosData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c42a00 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiPoint3Interpolator::CopyMembers(NiPoint3Interpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->m_spPoint3Data = this->m_spPoint3Data;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c42a00

// @f4 0x141c42a70
namespace f4m_141c42a70 {
uint64_t FUN_141c2c980();
uint64_t FUN_141b8f960(uint64_t, uint64_t);
uint64_t FUN_141bba130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c42a70_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c42a70(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c980();
    FUN_141b8f960(arg1 + 0x18, arg2);
    const uint64_t callResult361 = FUN_141bba130(arg2);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value411 == callResult361) {
        return callResult361;
    } else {
        if (!(callResult361 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult361)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult361;
        if (value411 == 0) {
            return callResult361;
        } else {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value411)->value));
            if (atomicValue681 != 0) {
                return callResult361;
            } else {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value411);
                const uint64_t callResult771 = reinterpret_cast<DispatchInterface141c42a70_4d*>(value411)->Invoke();
                return callResult771;
            }
        }
    }
}
}   // namespace f4m_141c42a70

// @f4 0x141c42ae0
namespace f4m_141c42ae0 {
void FUN_141c2c990();

void FUN_141c42ae0(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c42ae0

// @f4 0x141c42af0
namespace f4m_141c42af0 {
struct Object;
class Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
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
	virtual void V29(unsigned __int64);
};

unsigned char FUN_141c2c9a0();

unsigned char FUN_141c42af0(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = FUN_141c2c9a0();
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	v0->V29(auiArg1);
	}
	return 1;
}
}   // namespace f4m_141c42af0

// @f4 0x141c42b40
namespace f4m_141c42b40 {
class BinaryStream {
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
    virtual void WriteInterpolatorData(const void* data);
};

struct NiPoint3Interpolator {
    char unknown0[0x18];
    float value[3];
    char unknown1[4];
    const void* keyframeData;

    void FUN_141c42b40(BinaryStream* stream);
};

void FUN_141c2c9b0(NiPoint3Interpolator* interpolator, BinaryStream* stream);
void FUN_141b8f9f0(float* value, BinaryStream* stream);

void NiPoint3Interpolator::FUN_141c42b40(BinaryStream* stream)
{
    FUN_141c2c9b0(this, stream);
    FUN_141b8f9f0(value, stream);
    stream->WriteInterpolatorData(keyframeData);
}
}   // namespace f4m_141c42b40

// @f4 0x141c42c10
namespace f4m_141c42c10 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;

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
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kPoint3Interpolator = 0x74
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

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}

    float x, y, z;
};

class NiPosData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = DAT_14384aa60;
        m_kPoint3Value.y = DAT_14384aa64;
        m_kPoint3Value.z = DAT_14384aa68;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c42c10
NiObject* NiPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kPoint3Interpolator);
    return new NiPoint3Interpolator;
}
}   // namespace f4m_141c42c10

// @f4 0x141c42cf0
namespace f4m_141c42cf0 {
uint64_t FUN_141c2cc50();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char DAT_142e232b8[];
extern float DAT_14384aa60;
extern float DAT_14384aa64;
extern float DAT_14384aa68;

uint64_t FUN_141c42cf0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2cc50();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142e232b8);
    const float value3 = DAT_14384aa60;
    *reinterpret_cast<float*>(arg1 + 0x18) = value3;
    const float value5 = DAT_14384aa64;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value5;
    const float value7 = DAT_14384aa68;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x20) = value7;
    if (arg2 == 0) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace f4m_141c42cf0

// @f4 0x141c42d60
namespace f4m_141c42d60 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* DAT_142e232b8[];
void FUN_141c2cc50();

Object* FUN_141c42d60(Object* apThis, Arg1* apArg1)
{
	FUN_141c2cc50();
	apThis->pVtable = DAT_142e232b8;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u20 = v0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_141c42d60

// @f4 0x141c42ed0
namespace f4m_141c42ed0 {
class NiPoint3Interpolator;

bool FUN_141c42ed0(const NiPoint3Interpolator*)
{
    return true;
}
}   // namespace f4m_141c42ed0

// @f4 0x141c42ee0
namespace f4m_141c42ee0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c42ee0_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141c42ee0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c42ee0_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value561;
    return value561;
}
}   // namespace f4m_141c42ee0

// @f4 0x141c42f30
namespace f4m_141c42f30 {
class NiPoint3Interpolator;

unsigned int FUN_141c42f30(const NiPoint3Interpolator*)
{
    return 1u;
}
}   // namespace f4m_141c42f30

// @f4 0x141c42f40
namespace f4m_141c42f40 {
struct Inner28 { uint64_t pad[2]; uint32_t v; };
struct Outer28 { uint64_t pad[5]; Inner28* inner; };
uint32_t NiPoint3Interpolator_GetKeyCount(const Outer28* o) { Inner28* p = o->inner; if (!p) return 0; return p->v; }
}   // namespace f4m_141c42f40

// @f4 0x141c42f60
namespace f4m_141c42f60 {
struct LinkedData
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned int m_value;
};

struct DataOwner
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	LinkedData* m_data;

	unsigned int FUN_141c42f60();
};

unsigned int DataOwner::FUN_141c42f60()
{
	if (!m_data)
		return 0;
	return m_data->m_value;
}
}   // namespace f4m_141c42f60

// @f4 0x141c42f80
namespace f4m_141c42f80 {
class NiPoint3Interpolator;

unsigned int FUN_141c42f80(const NiPoint3Interpolator*)
{
    return 1u;
}
}   // namespace f4m_141c42f80

// @f4 0x141c42f90
namespace f4m_141c42f90 {
struct Inner28b { uint64_t pad[3]; void* v; };
struct Outer28b { uint64_t pad[5]; Inner28b* inner; };
void* NiPoint3Interpolator_GetKeyArray(const Outer28b* o) { Inner28b* p = o->inner; if (!p) return 0; return p->v; }
}   // namespace f4m_141c42f90

// @f4 0x141c42fb0
namespace f4m_141c42fb0 {
// Flag record owned by the interpolator; the flag of interest sits at 0x24.
struct NiInterpFlagRecord {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    bool value; // 0x24
};

// NiPoint3Interpolator -- src: RTTI, virtual function slot 65.
struct NiPoint3Interpolator {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    NiInterpFlagRecord* flags; // 0x28

    bool GetPoint3Valid() const;
};

bool NiPoint3Interpolator::GetPoint3Valid() const {
    if (flags == nullptr)
        return false;
    return flags->value;
}
}   // namespace f4m_141c42fb0
