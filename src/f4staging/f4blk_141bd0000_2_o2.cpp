// src/f4staging/f4blk_141bd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141bd2030
namespace f4m_141bd2030 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline NiPointer& operator=(T* rhs) {
        T* old = object;
        if (old != rhs) {
            if (rhs) {
                _InterlockedIncrement(&rhs->refCount);
            }
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    T* object;
};

NiRefObject* FUN_141bd21b0(void* memory);
extern NiPointer<NiRefObject> DAT_145c0a500;

// Creates the singleton and stores it.
void FUN_141bd2030() {
    void* memory = GetMemoryManager()->Allocate(0x48, 0, false);
    NiRefObject* object = memory ? FUN_141bd21b0(memory) : 0;
    DAT_145c0a500 = object;
}
}   // namespace f4m_141bd2030

// @f4 0x141bd20b0
namespace f4m_141bd20b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* DAT_145c0a500;

void FUN_141bd20b0()
{
	RefCounted* pObject = DAT_145c0a500;
	if (pObject)
	{
		DAT_145c0a500 = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141bd20b0

// @f4 0x141bd20e0
namespace f4m_141bd20e0 {
void FUN_141bd1fa0();

void FUN_141bd20e0(void)
{
    FUN_141bd1fa0();
    return;
}
}   // namespace f4m_141bd20e0

// @f4 0x141bd20f0
namespace f4m_141bd20f0 {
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

void FUN_141bd20f0(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, static_cast<unsigned __int64>(auiCount) * 2);
}
}   // namespace f4m_141bd20f0

// @f4 0x141bd2110
namespace f4m_141bd2110 {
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
class NiFogProperty;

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
void NiBinaryStreamSave<NiTFlags<uint16_t, NiFogProperty>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiFogProperty>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiFogProperty>);
    stream.Write(values, count * elementSize);
}
}   // namespace f4m_141bd2110

// @f4 0x141bd2130
namespace f4m_141bd2130 {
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

    void FUN_141bd2130(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141bd2130(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141bd2130

// @f4 0x141bd2160
namespace f4m_141bd2160 {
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

    void FUN_141bd2160(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::FUN_141bd2160(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 2);
}
}   // namespace f4m_141bd2160

// @f4 0x141bd21b0
namespace f4m_141bd21b0 {
extern uint32_t DAT_145c0a048;
extern uint32_t DAT_145c0a04c;
extern uint32_t DAT_145c0a050;

// Stand-in for the NiProperty base; its constructor is FUN_141b97f10.
class NiProperty_FUN_141b97f10
{
public:
    NiProperty_FUN_141b97f10() throw();
    virtual void Dummy0();

    char pad08[0x20];
};

union Colors_141bd21b0
{
    uint64_t q[3];
    struct { uint32_t c1[3]; uint32_t c2[3]; };
};

// src: RTTI (class name)
class NiFogProperty : public NiProperty_FUN_141b97f10
{
public:
    NiFogProperty() throw();
    virtual void Dummy1();

    uint16_t flags;             // 0x28
    float depth;                // 0x2c
    Colors_141bd21b0 colors;    // 0x30
};

NiFogProperty::NiFogProperty() throw()
{
    colors.q[0] = 0;
    colors.q[1] = 0;
    colors.q[2] = 0;
    flags = 0;
    depth = 1.0f;
    uint16_t* w = &flags;
    *w &= 0xfff9;
    colors.c1[0] = DAT_145c0a048;
    colors.c1[1] = DAT_145c0a04c;
    colors.c1[2] = DAT_145c0a050;
    colors.c2[0] = DAT_145c0a048;
    colors.c2[1] = DAT_145c0a04c;
    colors.c2[2] = DAT_145c0a050;
}
}   // namespace f4m_141bd21b0

// @f4 0x141bd2260
namespace f4m_141bd2260 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bd2260(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bd2260

// @f4 0x141bd22b0
namespace f4m_141bd22b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiFogProperty;

void FUN_141b977b0(NiFogProperty* object);  // NiFogProperty's destructor

// src: RTTI (slot 0 of NiFogProperty's vtable, .?AVNiFogProperty@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiFogProperty* object, unsigned int flags)
{
    FUN_141b977b0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bd22b0

// @f4 0x141bd2380
namespace f4m_141bd2380 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a4f0;

class NiFogProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFogProperty::GetRTTI() const
{
    return &DAT_145c0a4f0;
}
}   // namespace f4m_141bd2380

// @f4 0x141bd2390
namespace f4m_141bd2390 {
// FUN_141bd2390: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141bd2390 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141bd2390 {
    uint64_t unk00;  // 00

    void FUN_141bd2390(Inner_141bd2390* a_object);
};

void Object_141bd2390::FUN_141bd2390(Inner_141bd2390* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141bd2390

// @f4 0x141bd23b0
namespace f4m_141bd23b0 {
// Merges bits into the 16-bit field at the start of the object: the masked-out
// bits of the third argument keep their old value, the second argument is shifted
// in by the fourth.
// src: reasoned name

class BitFieldMerge_141bd23b0
{
public:
    BitFieldMerge_141bd23b0* Merge(unsigned short value, unsigned short clear, unsigned char shift);

    unsigned short m_field;   // +0x00
};

BitFieldMerge_141bd23b0* BitFieldMerge_141bd23b0::Merge(unsigned short value, unsigned short clear, unsigned char shift)
{
    m_field = (unsigned short)((m_field & ~clear) | (value << shift));
    return this;
}
}   // namespace f4m_141bd23b0

// @f4 0x141bd23d0
namespace f4m_141bd23d0 {
struct Object_141bd23d0 {
    char unk00[0x28];
    unsigned short flags;  // 28
};

// src: reasoned; replaces the masked bits of the +0x28 flags with value << shift, returning the object. Name unknown.
Object_141bd23d0* FUN_141bd23d0(Object_141bd23d0* object, unsigned short value, unsigned short mask, unsigned char shift)
{
    object->flags = (value << shift) | (object->flags & ~mask);
    return object;
}
}   // namespace f4m_141bd23d0

// @f4 0x141bd23f0
namespace f4m_141bd23f0 {
// src: reasoned layout: 16-bit flags at +0x28
struct Object_141bd23f0 {
    char unk00[0x28];
    unsigned short flags;  // 28
};

// src: reasoned; stores the two-bit value in bits 1-2 of the flags. Name unknown.
void FUN_141bd23f0(Object_141bd23f0* object, unsigned short value)
{
    object->flags &= 0xfff9;
    object->flags |= value << 1;
}
}   // namespace f4m_141bd23f0

// @f4 0x141bd2410
namespace f4m_141bd2410 {
class NiFogProperty;

unsigned int FUN_141bd2410(const NiFogProperty*)
{
    return 0x4u;
}
}   // namespace f4m_141bd2410

// @f4 0x141bd2b30
namespace f4m_141bd2b30 {
extern void FUN_141bba1a0(void* value);

void FUN_141bd2b30(void*, void* value)
{
    FUN_141bba1a0(value);
}
}   // namespace f4m_141bd2b30

// @f4 0x141bd2b40
namespace f4m_141bd2b40 {
void FUN_141b94a60();

void FUN_141bd2b40(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141bd2b40

// @f4 0x141bd2b50
namespace f4m_141bd2b50 {
struct NiBinaryStream {
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(ptrdiff_t offset) = 0;
    virtual size_t GetPosition() const;
    struct BufferInfo;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* data, size_t size) = 0;
    virtual size_t DoWrite(const void* data, size_t size) = 0;
    size_t position;

    bool WriteBytes(const void* data, unsigned int size) {
        size_t written = DoWrite(data, size);
        position += written;
        return written == size;
    }

    template<class T>
    void Write(const T& value) {
        WriteBytes(&value, sizeof(value));
    }
};

class NiObject;
struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    NiBinaryStream* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};

class NiObject {
public:
    uint8_t objectData[0x10];
};
struct NiPoint4 { float x, y, z, w; };
struct NiBound { NiPoint3 center; float radius; };
struct NiColorA { float r, g, b, a; };

void FUN_141b94a80(NiObject*, NiStream&);
void FUN_141bb2570(const NiBound*, NiStream&);
void FUN_141ba9c70(const NiPoint4*, NiStream&);

class NiParticlesData : public NiObject {
public:
    uint8_t state10[2];
    uint16_t maxParticles, activeParticles;
    uint8_t state16[10];
    NiBound bound;
    struct NiQuaternion;
    NiQuaternion* rotations;
    uint8_t state38[8];
    NiColorA* colors;
    float* radii;
    float* sizes;
    float* rotationAngles;
    NiPoint3* rotationAxes;
    NiPoint4* subtextureOffsets;
    uint8_t* textureIndices;
    uint32_t numSubtextureOffsets;
    float aspectRatio, speedToAspect2, speed1, speed2;
    uint16_t aspectFlags;

    void SaveBinary(NiStream& stream);
};

// src: NiParticlesData RTTI, serializer slot and the NIF particle-data field order.
void NiParticlesData::SaveBinary(NiStream& stream)
{
    FUN_141b94a80(this, stream);
    uint32_t groupID = 0;
    stream.output->Write(groupID);
    stream.output->Write(maxParticles);
    uint8_t geometryFlags = 0;
    stream.output->Write(geometryFlags);
    stream.output->Write(geometryFlags);
    bool hasVertices = true;
    stream.output->Write(hasVertices);
    uint16_t dataFlags = 0;
    stream.output->Write(dataFlags);
    uint32_t materialCRC = 0;
    stream.output->Write(materialCRC);
    bool hasNormals = false;
    stream.output->Write(hasNormals);
    FUN_141bb2570(&bound, stream);
    bool hasColors = colors != 0;
    stream.output->Write(hasColors);
    stream.output->Write(dataFlags);
    stream.SaveLink(0);

    bool hasRadii = radii != 0;
    stream.output->Write(hasRadii);
    stream.output->Write(activeParticles);
    bool hasSizes = sizes != 0;
    stream.output->Write(hasSizes);
    bool hasRotations = rotations != 0;
    stream.output->Write(hasRotations);
    bool hasRotationAngles = rotationAngles != 0;
    stream.output->Write(hasRotationAngles);
    bool hasRotationAxes = rotationAxes != 0;
    stream.output->Write(hasRotationAxes);
    bool hasTextureIndices = textureIndices != 0;
    stream.output->Write(hasTextureIndices);
    stream.output->Write(numSubtextureOffsets);
    for (uint32_t i = 0; i < numSubtextureOffsets; ++i)
        FUN_141ba9c70(&subtextureOffsets[i], stream);
    stream.output->Write(aspectRatio);
    stream.output->Write(aspectFlags);
    stream.output->Write(speedToAspect2);
    stream.output->Write(speed1);
    stream.output->Write(speed2);
}
}   // namespace f4m_141bd2b50

// @f4 0x141bd2ea0
namespace f4m_141bd2ea0 {
class NiParticlesData;

bool FUN_141bd2ea0(const NiParticlesData*)
{
    return false;
}
}   // namespace f4m_141bd2ea0

// @f4 0x141bd2eb0
namespace f4m_141bd2eb0 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141b0f450(HeapManager* manager, int* state);
void* FUN_141b0efd0(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);

// The thread's memory context, saved for restoring.
struct SavedContext {
    int context;
};

class NiParticlesData {
public:
    NiParticlesData* FUN_141bd3000();
    virtual ~NiParticlesData();
};

// Allocates and constructs a NiParticlesData under memory context 0x3b.
NiParticlesData* FUN_141bd2eb0()
{
    SavedContext saved = {DAT_146a8c9c0};
    DAT_146a8c9c0 = 0x3b;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x90, 0, false);
    if (memory) {
        NiParticlesData* object = static_cast<NiParticlesData*>(memory)->FUN_141bd3000();
        DAT_146a8c9c0 = saved.context;
        return object;
    }
    DAT_146a8c9c0 = saved.context;
    return 0;
}
}   // namespace f4m_141bd2eb0

// @f4 0x141bd2f40
namespace f4m_141bd2f40 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3(const NiPoint3& other)
        : x(other.x)
        , y(other.y)
        , z(other.z)
    {
    }
};

extern "C" void* DAT_142e1a2f8;
extern "C" NiPoint3 DAT_145c08da0;
extern "C" void FUN_141b94ee0(void*);

struct NiObject {
    void* vftable;
    uint64_t refCount;

    NiObject()
    {
        FUN_141b94ee0(this);
    }
};

struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;

    NiBound()
        : m_kCenter(DAT_145c08da0)
        , m_fRadius(0.0f)
    {
    }
};

struct NiParticlesData : NiObject {
    bool m_bIsOldRotatingParticlesObject;
    uint16_t m_usVertices;
    uint16_t m_usActive;
    uint8_t pad16[10];
    NiBound m_kBound;
    void* m_pkRotations;
    void* pPositions;
    void* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    void* m_pkRotationAxes;
    void* m_pkSubTextureOffsets;
    uint8_t* m_pucTextureIndices;
    uint32_t m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    uint16_t usFlags;

    NiParticlesData(uint16_t usVertices);
};

NiParticlesData::NiParticlesData(uint16_t usVertices)
    : NiObject()
    , m_usVertices(usVertices)
    , m_usActive((vftable = &DAT_142e1a2f8, 0))
    , m_kBound()
    , m_pkRotations(0)
    , pPositions(0)
    , pColors(0)
    , m_pfRadii(0)
    , m_pfSizes(0)
    , m_pfRotationAngles(0)
    , m_pkRotationAxes(0)
    , m_pkSubTextureOffsets(0)
    , m_pucTextureIndices(0)
    , m_uiSubTextureOffsetCount(0)
    , fAspectRatio(1.0f)
    , fSpeedToAspectAspect2(1.0f)
    , fSpeedToAspectSpeed1(1.0f)
    , fSpeedToAspectSpeed2(1.0f)
    , usFlags(0)
{
    m_bIsOldRotatingParticlesObject = false;
}
}   // namespace f4m_141bd2f40
