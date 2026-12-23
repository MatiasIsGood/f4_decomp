// src/f4staging/f4blk_141ba0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141bab040
namespace f4m_141bab040 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned short u28;
	unsigned char u2a;
};

struct Arg1
{
	char pad00[0x28];
	unsigned short u28;
	unsigned char u2a;
};

void FUN_141baaee0();

void FUN_141bab040(Object* apThis, Arg1* apArg1)
{
	FUN_141baaee0();
	apArg1->u28 = (unsigned short)apThis->u28;
	unsigned char v0 = apThis->u2a;
	apArg1->u2a = (unsigned char)v0;
}
}   // namespace f4m_141bab040

// @f4 0x141bab080
namespace f4m_141bab080 {
// src: RTTI (.?AVNiAlphaProperty@@); fields from this function, flag layout from the modding community (Gamebryo)
class NiAlphaProperty {
public:
    virtual ~NiAlphaProperty();

    bool GetAlphaBlending() const { return (flags & 0x0001) != 0; }
    uint16_t GetSrcBlendMode() const { return (flags & 0x001e) >> 1; }
    uint16_t GetDestBlendMode() const { return (flags & 0x01e0) >> 5; }
    bool GetAlphaTesting() const { return (flags & 0x0200) != 0; }
    uint16_t GetTestMode() const { return (flags & 0x1c00) >> 10; }
    bool GetNoSorter() const { return (flags & 0x2000) != 0; }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t flags;       // 28
    uint8_t testRef;      // 2A
};

// src: modding community (NiBinaryStream: Read is slot 5 and returns the bytes read; the count read so far at +8)
class AlphaInputStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);  // slot 5

    uint64_t bytesRead;  // 08
};

// src: modding community (NiStream: its input stream at +0x398)
struct AlphaStream {
    uint8_t unk000[0x398];
    AlphaInputStream* input;  // 398
};

// src: modding community (NiStreamLoadBinary, inlined)
template <class T>
inline void LoadBinaryValue(AlphaStream& stream, T& value)
{
    AlphaInputStream* input = stream.input;
    input->bytesRead += input->Read(&value, sizeof(T));
}

void FUN_141baaef0(NiAlphaProperty* property, AlphaStream& stream);  // NiProperty::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiAlphaProperty) and RTTI. Loads the base
// property, then the flags and the alpha test reference.
void LoadBinary(NiAlphaProperty* property, AlphaStream& stream)
{
    FUN_141baaef0(property, stream);
    LoadBinaryValue(stream, property->flags);
    LoadBinaryValue(stream, property->testRef);
}
}   // namespace f4m_141bab080

// @f4 0x141bab0f0
namespace f4m_141bab0f0 {
void FUN_141baaf00();

void FUN_141bab0f0(void)
{
    FUN_141baaf00();
    return;
}
}   // namespace f4m_141bab0f0

// @f4 0x141bab100
namespace f4m_141bab100 {
void FUN_141baaf10();

void FUN_141bab100(void)
{
    FUN_141baaf10();
    return;
}
}   // namespace f4m_141bab100

// @f4 0x141bab110
namespace f4m_141bab110 {
class SaveStream
{
public:
    virtual void Open();
    virtual void Close();
    virtual void Flush();
    virtual void Seek();
    virtual void GetPosition();
    virtual void Read();
    virtual size_t Write(const void* source, size_t size);

    size_t bytesWritten;

    void WriteField(const void* source, size_t size)
    {
        bytesWritten += Write(source, size);
    }
};

struct SaveContext
{
    uint8_t serializationState[0x3a0];
    SaveStream* stream;
};

struct Record
{
    uint8_t baseRecord[0x28];
    uint16_t flags;
    uint8_t category;
};

void FUN_141baaf20(Record* record, SaveContext* context);

void FUN_141bab110(Record* record, SaveContext* context)
{
    FUN_141baaf20(record, context);
    context->stream->WriteField(&record->flags, sizeof(record->flags));
    context->stream->WriteField(&record->category, sizeof(record->category));
}
}   // namespace f4m_141bab110

// @f4 0x141bab180
namespace f4m_141bab180 {
// src: RTTI (.?AVNiAlphaProperty@@); fields from this function, flag layout from the modding community (Gamebryo)
class NiAlphaProperty {
public:
    virtual ~NiAlphaProperty();

    bool GetAlphaBlending() const { return (flags & 0x0001) != 0; }
    uint16_t GetSrcBlendMode() const { return (flags & 0x001e) >> 1; }
    uint16_t GetDestBlendMode() const { return (flags & 0x01e0) >> 5; }
    bool GetAlphaTesting() const { return (flags & 0x0200) != 0; }
    uint16_t GetTestMode() const { return (flags & 0x1c00) >> 10; }
    bool GetNoSorter() const { return (flags & 0x2000) != 0; }

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t flags;       // 28
    uint8_t testRef;      // 2A
};

bool FUN_141baaf30(NiAlphaProperty* property, NiAlphaProperty* other);  // NiProperty::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiAlphaProperty) and RTTI. Equal when the property
// base is equal and every alpha setting matches.
bool IsEqual(NiAlphaProperty* property, NiAlphaProperty* other)
{
    if (!FUN_141baaf30(property, other)) {
        return false;
    }
    if (property->GetAlphaBlending() != other->GetAlphaBlending() ||
        property->GetSrcBlendMode() != other->GetSrcBlendMode() ||
        property->GetDestBlendMode() != other->GetDestBlendMode() ||
        property->GetAlphaTesting() != other->GetAlphaTesting() ||
        property->GetTestMode() != other->GetTestMode() ||
        property->testRef != other->testRef ||
        property->GetNoSorter() != other->GetNoSorter()) {
        return false;
    }
    return true;
}
}   // namespace f4m_141bab180

// @f4 0x141bab230
namespace f4m_141bab230 {
// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// Memory-manager state and the block it hands out.  src: reasoned name
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

extern "C" void FUN_141b0f450(void* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool flags);
extern "C" void FUN_141b97f10(void* object);

// The vtable of the object that is created.  src: RTTI (NiAlphaProperty)
extern "C" char DAT_142c5e0f8[];

// A NiObjectNET-derived render property.  src: RTTI (NiAlphaProperty)
struct NiAlphaProperty
{
    void* m_pVtable;        // +0x00
    uint8_t m_unknown08[0x20];
    uint16_t m_usField28;   // +0x28
    uint8_t m_ucField2a;    // +0x2a
};

// Saves the thread flag for the duration of the call.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_saved;
};

// Creates an alpha-blending property with the thread marked busy.  src: reasoned name
NiAlphaProperty* FUN_141bab230()
{
    ThreadFlagGuard guard;
    guard.m_saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x3b;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    NiAlphaProperty* property = (NiAlphaProperty*)FUN_141b0efd0(DAT_1438cc980, 0x30, 0, 0);
    if (property)
    {
        FUN_141b97f10(property);
        property->m_pVtable = DAT_142c5e0f8;
        uint8_t* fields = (uint8_t*)property + 0x28;
        *(uint16_t*)fields = 0xec;
        fields[2] = 0;

        DAT_146a8c9c0 = guard.m_saved;
        return property;
    }

    DAT_146a8c9c0 = guard.m_saved;
    return NULL;
}
}   // namespace f4m_141bab230

// @f4 0x141bab2f0
namespace f4m_141bab2f0 {
// src: PC_PDB_2019 0x141bab2f0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145c0a0b0;
extern uint8_t DAT_142c5e0f8[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b0f450(uint8_t*, uint8_t*);
void FUN_141b97f10(uint8_t*);

void FUN_141bab2f0()
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_141b97f10(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142c5e0f8;
        *(uint16_t*)(r0 + 0x28) = (uint16_t)0xec;
        ((uint8_t*)(r0 + 0x2a))[0] = (uint8_t)0x0;
        v0 = r0;
        v1 = (uint8_t*)0xec;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t1 = DAT_145c0a0b0;
    if ((t1 != (uint64_t)v0)) {
        if (((uint64_t)v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(v0 + 0x8));
            v2 = v0;
        } else {
            v2 = 0;
        }
        DAT_145c0a0b0 = (uint64_t)v2;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_141bab2f0

// @f4 0x141bab3a0
namespace f4m_141bab3a0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145c0a0b0;

void FUN_141bab3a0()
{
	RefCounted* pObject = DAT_145c0a0b0;
	if (pObject)
	{
		DAT_145c0a0b0 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141bab3a0

// @f4 0x141bab3d0
namespace f4m_141bab3d0 {
void FUN_141bab230();

void FUN_141bab3d0(void)
{
    FUN_141bab230();
    return;
}
}   // namespace f4m_141bab3d0

// @f4 0x141bab3e0
namespace f4m_141bab3e0 {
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

void FUN_141bab3e0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141bab3e0

// @f4 0x141bab400
namespace f4m_141bab400 {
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
class NiProperty;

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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiProperty>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiProperty>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiProperty>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141bab400

// @f4 0x141bab420
namespace f4m_141bab420 {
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

    void FUN_141bab420(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141bab420(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141bab420

// @f4 0x141bab450
namespace f4m_141bab450 {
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

    void FUN_141bab450(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141bab450(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141bab450

// @f4 0x141bab480
namespace f4m_141bab480 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141bab480(void* buffer);
};

// Reads 1 bytes and moves the stream on by what was read.
void Reader::FUN_141bab480(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 1);
}
}   // namespace f4m_141bab480

// @f4 0x141bab4b0
namespace f4m_141bab4b0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    Stream* stream;

    void FUN_141bab4b0(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141bab4b0(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141bab4b0

// @f4 0x141bab550
namespace f4m_141bab550 {
void* FUN_141bab570(void* a, void* first, void* second);

struct Object_141bab550 {
    char unk000[0x70];
    char second[0xf0];  // 70
    char first[8];      // 160
};

// src: reasoned; FUN_141bab570 with the object +0x160 and +0x70 parts. Name unknown.
void* FUN_141bab550(void* a, Object_141bab550* object)
{
    return FUN_141bab570(a, object->first, object->second);
}
}   // namespace f4m_141bab550

// @f4 0x141babc40
namespace f4m_141babc40 {
// NiCamera::CopyMembers  // src: PDB 1.10.155

struct NiCloningProcess;  // src: PDB 1.10.155

struct NiMatrix3  // src: PDB 1.10.155
{
    float m_afEntry[3][4];
};

struct NiTransform  // src: PDB 1.10.155
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiRectF  // src: PDB 1.10.155
{
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

struct NiFrustum  // src: PDB 1.10.155
{
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

struct NiCamera  // src: PDB 1.10.155
{
    void* vftable;
    char m_basePad0[0x20];
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    char m_basePad1[0x70];
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRectF m_kPort;
    float m_fLODAdjust;
};

void FUN_141ba3730(NiCamera* this_, NiCamera* pkDest, NiCloningProcess* kCloning);

void FUN_141babc40(NiCamera* this_, NiCamera* pkDest, NiCloningProcess* kCloning)
{
    FUN_141ba3730(this_, pkDest, kCloning);
    memcpy_s(pkDest->m_aafWorldToCam, 0x40, this_->m_aafWorldToCam, 0x40);
    pkDest->m_kWorld.m_Translate = this_->m_kWorld.m_Translate;
    pkDest->m_kViewFrustum = this_->m_kViewFrustum;
    pkDest->m_kPort = this_->m_kPort;
    pkDest->m_fLODAdjust = this_->m_fLODAdjust;
    pkDest->m_fMinNearPlaneDist = this_->m_fMinNearPlaneDist;
    pkDest->m_fMaxFarNearRatio = this_->m_fMaxFarNearRatio;
}
}   // namespace f4m_141babc40

// @f4 0x141babd50
namespace f4m_141babd50 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback7)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback8)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback9)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback10)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback11)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback12)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback13)(uint64_t, uint64_t, uint64_t);
void FUN_141ba3860();
void FUN_141bb9fe0(uint64_t);
void FUN_141bba070(uint64_t);

void FUN_141babd50(int64_t argument1,int64_t argument2)



{

  int64_t *value1;

  int64_t value2;

  char acStackX_8 [8];

  uint8_t auStackX_10 [8];

  

  FUN_141ba3860();

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(auStackX_10), (uint64_t)(2));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x160), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x164), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x168), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x16c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x170), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback7*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x174), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback8*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(acStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  *(bool *)(argument1 + 0x178) = acStackX_8[0] != '\0';

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback9*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x184), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback10*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x188), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback11*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x18c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback12*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 400), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(argument2 + 0x398);

  value2 = (*reinterpret_cast<const StoredCallback13*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument1 + 0x194), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  FUN_141bb9fe0((uint64_t)(argument2));

  FUN_141bba070((uint64_t)(argument2));

  FUN_141bba070((uint64_t)(argument2));

  return;

}
}   // namespace f4m_141babd50

// @f4 0x141babf50
namespace f4m_141babf50 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141ba3950(void*, void*);
Object* FUN_141bba1a0(void*);
int FUN_141bba200(void*);

void FUN_141babf50(void* apArg1, void* apArg2)
{
    FUN_141ba3950(apArg1, apArg2);
    Object* result2 = (Object*)FUN_141bba1a0(apArg2);
    if (result2 != 0)
    {
        _InterlockedIncrement((long*)&result2->m8);
    }
    int result3 = FUN_141bba200(apArg2);
    if (result3 != 0)
    {
        unsigned __int64 cur = (unsigned int)result3;
        do
        {
            Object* result4 = (Object*)FUN_141bba1a0(apArg2);
            if (result4 != 0)
            {
                _InterlockedIncrement((long*)&result4->m8);
                long count0 = _InterlockedDecrement((long*)&result4->m8);
                if (count0 == 0)
                {
                    result4->vf1();
                }
            }
            cur = cur - 1;
        } while ((cur) != 0);
    }
    int result6 = FUN_141bba200(apArg2);
    if (result6 != 0)
    {
        unsigned __int64 cur2 = (unsigned int)result6;
        do
        {
            Object* result7 = (Object*)FUN_141bba1a0(apArg2);
            if (result7 != 0)
            {
                _InterlockedIncrement((long*)&result7->m8);
                if (_InterlockedDecrement((long*)&result7->m8) == 0)
                {
                    result7->vf1();
                }
            }
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    if (result2 != 0)
    {
        if (_InterlockedDecrement((long*)&result2->m8) == 0)
        {
            result2->vf1();
        }
    }
}
}   // namespace f4m_141babf50
