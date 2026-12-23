// src/f4staging/f4blk_142820000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x14282c0c0
namespace f4m_14282c0c0 {
typedef uint64_t (*MemberCallback14282c0c0_33)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_52)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_71)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_90)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
typedef uint64_t (*MemberCallback14282c0c0_af)(uint64_t, uint64_t, uint32_t, uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14282c0c0_e9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_146541ff8;
extern uint64_t DAT_146541fb0;

void FUN_14282c0c0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_33*>(value211 + 0x150))(arg2, arg3, 0, arg1 + 0x48, 1);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_52*>(value571 + 0x150))(arg2, arg3 + 0x8, 1, arg1 + 0x50, 0);
    const uint64_t value881 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_71*>(value881 + 0x150))(arg2, arg3 + 0x10, 2, arg1 + 0x58, 0);
    const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_90*>(value1191 + 0x150))(arg2, arg3 + 0x38, 7, arg1 + 0x60, 0);
    const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback14282c0c0_af*>(value1501 + 0x150))(arg2, arg3 + 0x18, 3, arg1 + 0x68, 1);
    const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value1851 = DAT_146541ff8;
    if (!(value1811 != value1851)) {
        const uint64_t value1941 = DAT_146541fb0;
        if (!(value1811 == value1941)) {
            if (!(value1941 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value1941)->value);
            }
            *reinterpret_cast<uint64_t*>(arg1 + 0x60) = value1941;
            if (!(value1811 == 0)) {
                const uint32_t atomicValue2241 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1811)->value));
                if (!(atomicValue2241 != 0)) {
                    const uint64_t value2301 = *reinterpret_cast<const uint64_t*>(value1811);
                    reinterpret_cast<DispatchInterface14282c0c0_e9*>(value1811)->Invoke();
                }
            }
        }
    }
}
}   // namespace f4m_14282c0c0

// @f4 0x14282c1d0
namespace f4m_14282c1d0 {
extern char DAT_1430967d8[];
void* FUN_1427bce40(void* a, void* b, void* table, uint32_t count, uint32_t flags);

// Calls FUN_1427bce40 for the third argument with the 5-entry table at 0x1430967d8.
void* FUN_14282c1d0(void* unused1, void* b, void* a)
{
    return FUN_1427bce40(a, b, DAT_1430967d8, 5, 0);
}
}   // namespace f4m_14282c1d0

// @f4 0x14282c200
namespace f4m_14282c200 {
class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

// src: RTTI
template <class T> class NiTObjectArray {
public:
    NiTObjectArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTObjectArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
template <class T> class NiTPrimitiveArray {
public:
    NiTPrimitiveArray() throw() : capacity(0), length(0), size(0), growth(1) { data = 0; }
    virtual ~NiTPrimitiveArray() throw();

    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    ImageSpaceEffectParam() throw();
    virtual ~ImageSpaceEffectParam() throw();

    uint32_t field08;       // 0x08
    uint8_t field0c;        // 0x0c
    void* field10;          // 0x10
    void* field18;          // 0x18
    uint8_t field20;        // 0x20
    uint32_t field24;       // 0x24
    uint32_t field28;       // 0x28
    float field2c;          // 0x2c
    void* field30;          // 0x30
    uint32_t field38;       // 0x38
    void* field40;          // 0x40
    uint32_t field48;       // 0x48
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    ImageSpaceShaderParam() throw();
    virtual ~ImageSpaceShaderParam() throw();

    NiTObjectArray<NiPointer<NiTexture> > textures;                         // 0x50
    NiTPrimitiveArray<BSGraphics::TextureFilterMode> filters;               // 0x68
    uint32_t field80;
    uint32_t field84;
    uint32_t field88;
};

ImageSpaceEffectParam::ImageSpaceEffectParam() throw()
    : field08(0), field0c(0), field20(0), field24(0), field28(0), field2c(7.0f),
      field30(0), field38(0), field40(0), field48(0)
{
}

ImageSpaceShaderParam::ImageSpaceShaderParam() throw()
    : field80(0), field84(0), field88(0)
{
    field10 = 0;
    field18 = 0;
}
}   // namespace f4m_14282c200

// @f4 0x14282c290
namespace f4m_14282c290 {
uint64_t FUN_14282c2f0();
uint64_t FUN_141b3d920(uint64_t);
uint64_t FUN_14282cb60(uint64_t);

extern unsigned char DAT_1430968c0[];
extern unsigned char DAT_1430968a0[];
extern unsigned char DAT_143096880[];
extern unsigned char DAT_143096870[];

uint64_t FUN_14282c290(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430968c0);
    FUN_14282c2f0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_1430968a0);
    FUN_141b3d920(value3);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = reinterpret_cast<uintptr_t>(DAT_143096880);
    FUN_14282cb60(value6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143096870);
    return reinterpret_cast<uintptr_t>(DAT_143096870);
}
}   // namespace f4m_14282c290

// @f4 0x14282c2f0
namespace f4m_14282c2f0 {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_14282c2f0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u30;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u30 = 0;
	apThis->u38 = 0;
	}
	unsigned __int64 v1 = apThis->u40;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	apThis->u40 = 0;
	apThis->u48 = 0;
	}
}
}   // namespace f4m_14282c2f0

// @f4 0x14282c3e0
namespace f4m_14282c3e0 {
struct FUN_14282c3e0_Object
{
    uint8_t unknown000[0x30];
    float* values;
};

void FUN_14282c3e0(FUN_14282c3e0_Object* object, int index, float first, float second, float third, float fourth)
{
    float* slot = &object->values[index * 4];
    slot[0] = first;
    slot[1] = second;
    slot[2] = third;
    slot[3] = fourth;
}
}   // namespace f4m_14282c3e0

// @f4 0x14282c420
namespace f4m_14282c420 {
struct Record { uint32_t tag; float x; float y; float z; };
struct Container { char header[0x40]; uint32_t* data; };
void FUN_14282c420(Container* container, int index, const Record* source)
{
 uint32_t* base = container->data;
 float fx=source->x; float fy=source->y; float fz=source->z; uint32_t tag=source->tag; index=index*4;
 Record* dst=(Record*)&base[index];
 dst->tag=tag; dst->x=fx; dst->y=fy; dst->z=fz;
}
}   // namespace f4m_14282c420

// @f4 0x14282c460
namespace f4m_14282c460 {
struct FUN_14282c460_Object
{
    uint8_t unknown000[0x40];
    float* values;
};

void FUN_14282c460(FUN_14282c460_Object* object, int index, float first, float second, float third, float fourth)
{
    int64_t offset = index * 4;
    float* values = object->values;
    values[offset] = first;
    values[offset + 1] = second;
    values[offset + 2] = third;
    values[offset + 3] = fourth;
}
}   // namespace f4m_14282c460

// @f4 0x14282c4a0
namespace f4m_14282c4a0 {
struct Object_14282c4a0 {
    char pad00[0x40];
    uint32_t* data;  // 40
};

// Copies size bytes into the data at row index (4 values per row).
void FUN_14282c4a0(Object_14282c4a0* object, int32_t row, const void* source, int32_t size)
{
    memcpy(&object->data[row * 4], source, size);
}
}   // namespace f4m_14282c4a0

// @f4 0x14282c4d0
namespace f4m_14282c4d0 {
extern bool DAT_146721acb;
struct Object_14282c4d0 {
    char pad00[0xc];
    bool enabled;  // 0C
};

// Copies the global flag at 0x146721acb into the object's flag at +0xc.
void FUN_14282c4d0(Object_14282c4d0* object)
{
    object->enabled = DAT_146721acb != 0;
}
}   // namespace f4m_14282c4d0

// @f4 0x14282c4e0
namespace f4m_14282c4e0 {
// The allocator used by NiTArray<T, NiTNewInterface<T> >: returns a pointer to
// an array of 8-byte element slots (a count header followed by the elements).
extern "C" {
extern char DAT_143096880;                  // vftable of NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >
void* FUN_14282cab0(unsigned int count);
}

#pragma pack(push, 2)
typedef struct {
    void* vftable;            // 0x00
    void* items;              // 0x08
    uint16_t size;            // 0x10
    uint32_t allocatedSize;   // 0x12
    uint16_t growBy;          // 0x16
} NiTArrayNiTexture;
#pragma pack(pop)

// src: RTTI (the vftable symbol names NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > >)
NiTArrayNiTexture* ConstructNiTArrayNiTexture(NiTArrayNiTexture* self, uint16_t size, uint16_t growBy) {
    self->size = size;
    self->vftable = &DAT_143096880;
    self->growBy = growBy;
    self->allocatedSize = 0;
    self->items = size ? FUN_14282cab0(size) : nullptr;
    return self;
}
}   // namespace f4m_14282c4e0

// @f4 0x14282c530
namespace f4m_14282c530 {
// Allocation service used by the array's allocator interface (src: callee at 0x141b3d6c0).
extern "C" void* FUN_141b3d6c0(size_t byteCount);

// Virtual dispatch table of NiTArray<BSGraphics::TextureFilterMode,
// NiTMallocInterface<BSGraphics::TextureFilterMode> > (src: RTTI/vtable name).
extern "C" char DAT_1430968a0;

// Stand-in for the fixed-size portion of the typed array object.
struct TypedArrayHeader {
    void* vtable;      // 0x00
    void* data;        // 0x08
    uint16_t capacity; // 0x10
    uint16_t zero1;    // 0x12
    uint16_t zero2;    // 0x14
    uint16_t growth;   // 0x16
};

// Constructs a typed array with the given initial capacity and growth increment.
TypedArrayHeader* FUN_14282c530(TypedArrayHeader* self, uint16_t capacity, uint16_t growth)
{
    self->capacity = capacity;
    self->vtable = (void*)&DAT_1430968a0;
    self->growth = growth;
    self->zero1 = 0;
    self->zero2 = 0;
    if (capacity != 0) {
        self->data = FUN_141b3d6c0((size_t)capacity * 4);
    } else {
        self->data = 0;
    }
    return self;
}
}   // namespace f4m_14282c530

// @f4 0x14282c580
namespace f4m_14282c580 {
struct NiTArray_NiTexture_14282c580 { const void* const* vtable; void** m_pBase; uint16_t m_usMaxSize; uint16_t m_usSize; uint16_t m_usESize; uint16_t m_usGrowBy; };
extern const void* const DAT_143096880[]; extern const void* const DAT_143096890[];
void* FUN_14282cab0(size_t count);
NiTArray_NiTexture_14282c580* ConstructNiTObjectArray_NiPointer_NiTexture(NiTArray_NiTexture_14282c580* a, uint16_t maxSize, uint16_t growBy) { a->vtable = DAT_143096880; a->m_usMaxSize = maxSize; a->m_usGrowBy = growBy; a->m_usSize = 0; a->m_usESize = 0; if (maxSize) a->m_pBase = (void**)FUN_14282cab0(maxSize); else a->m_pBase = nullptr; a->vtable = DAT_143096890; return a; }
}   // namespace f4m_14282c580

// @f4 0x14282c5e0
namespace f4m_14282c5e0 {
namespace BSGraphics {
// A texture filtering mode.  src: RTTI (template argument)
enum TextureFilterMode {
    TEXTURE_FILTER_MODE_NEAREST
};
}

void* FUN_141b3d6c0(size_t size);

// Allocates NiTArray storage with NiMalloc.  src: RTTI
template <class T>
class NiTMallocInterface {
public:
    static T* Allocate(uint32_t count) { return static_cast<T*>(FUN_141b3d6c0(count * sizeof(T))); }
};

// The engine's growable array.  src: RTTI
template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(uint16_t maxSize, uint16_t growBy) : maxSize(maxSize), size(0), effectiveSize(0), growBy(growBy) {
        if (maxSize) {
            data = Allocator::Allocate(maxSize);
        } else {
            data = 0;
        }
    }
    virtual ~NiTArray();

    T* data;
    uint16_t maxSize;
    uint16_t size;
    uint16_t effectiveSize;
    uint16_t growBy;
};

// An NiTArray of plain values.  src: RTTI
template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy) : NiTArray<T, NiTMallocInterface<T> >(maxSize, growBy) {}
    virtual ~NiTPrimitiveArray();
};

template NiTPrimitiveArray<BSGraphics::TextureFilterMode>::NiTPrimitiveArray(uint16_t maxSize, uint16_t growBy);
}   // namespace f4m_14282c5e0

// @f4 0x14282c700
namespace f4m_14282c700 {
// src: PC_PDB_2019 0x14282c700

extern "C" char DAT_1438cc980[];        // cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* FUN_14282c700(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace f4m_14282c700

// @f4 0x14282c7f0
namespace f4m_14282c7f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143096880;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_14282cb60(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_14282c7f0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143096880;
    FUN_14282cb60(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c7f0

// @f4 0x14282c860
namespace f4m_14282c860 {
struct MemoryManager;
enum TextureFilterMode : uint32_t;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_1430968a0[];

void FUN_141b3d920(TextureFilterMode* entries);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* buffer, bool aligned);

struct TextureFilterArray
{
    const void* dispatch;
    TextureFilterMode* entries;

    TextureFilterArray* FUN_14282c860(uint32_t flags);
};

TextureFilterArray* TextureFilterArray::FUN_14282c860(uint32_t flags)
{
    dispatch = DAT_1430968a0;
    FUN_141b3d920(entries);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14282c860

// @f4 0x14282c8d0
namespace f4m_14282c8d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_143096880;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_14282cb60(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_14282c8d0(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_143096880;
    FUN_14282cb60(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c8d0

// @f4 0x14282c940
namespace f4m_14282c940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_1430968a0;

struct ArrayObject {
    void* vtable;
    void* items;
};

void FUN_141b3d920(void* memory);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Resets the vtable, frees the item block, then frees the object itself when the low flag bit is set.
void* FUN_14282c940(ArrayObject* self, uint32_t flags)
{
    self->vtable = &DAT_1430968a0;
    FUN_141b3d920(self->items);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }

    return self;
}
}   // namespace f4m_14282c940

// @f4 0x14282c9b0
namespace f4m_14282c9b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ImageSpaceEffectParam, vtable slot 0 is its scalar deleting destructor)
class ImageSpaceEffectParam
{
public:
	virtual ~ImageSpaceEffectParam() {}

	void* FUN_14282c9b0(unsigned int flags);
};

void* ImageSpaceEffectParam::FUN_14282c9b0(unsigned int flags)
{
	this->ImageSpaceEffectParam::~ImageSpaceEffectParam();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14282c9b0

// @f4 0x14282ca00
namespace f4m_14282ca00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void NiFree(void* memory) throw();

class NiTexture;
template <class T> class NiPointer {
    T* pointer;
};

namespace BSGraphics {
enum TextureFilterMode { UnknownTextureFilterMode };
}

void FUN_14282cb60(NiPointer<NiTexture>* textures) throw();

template <class T> class NiTMallocInterface {
public:
    static void Destroy(T* values) throw() {
        NiFree(values);
    }
};

template <class T> class NiTNewInterface {
public:
    static void Destroy(T* values) throw() {
        FUN_14282cb60(values);
    }
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray() throw() {
        Allocator::Destroy(data);
    }

private:
    T* data;
    unsigned short capacity;
    unsigned short length;
    unsigned short size;
    unsigned short growth;
};

// src: RTTI
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam() throw() {}

private:
    char reserved[0x48];
};

// src: RTTI
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
    static void operator delete(void* memory) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(memory, false);
    }

    virtual ~ImageSpaceShaderParam() throw() {
        FUN_14282c2f0();
    }

    void* FUN_14282ca00(unsigned int flags);

private:
    void FUN_14282c2f0() throw();

    NiTArray<NiPointer<NiTexture>, NiTNewInterface<NiPointer<NiTexture> > > textures;
    NiTArray<BSGraphics::TextureFilterMode, NiTMallocInterface<BSGraphics::TextureFilterMode> > filters;
};

void* ImageSpaceShaderParam::FUN_14282ca00(unsigned int flags) {
    this->ImageSpaceShaderParam::~ImageSpaceShaderParam();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace f4m_14282ca00

// @f4 0x14282cb60
namespace f4m_14282cb60 {
struct RefCounted {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t field_08;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void FUN_14282cb60(RefCounted** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        RefCounted** cursor = items + count;
        while (--count >= 0) {
            RefCounted* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->field_08));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, header, false);
    }
}
}   // namespace f4m_14282cb60

// @f4 0x14282cdd0
namespace f4m_14282cdd0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1461e0900[];                         // BSGraphics::Renderer instance

struct ScopedMemoryContext_14282cdd0
{
    explicit ScopedMemoryContext_14282cdd0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14282cdd0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

void FUN_141d11c50(void* renderer, void* query) throw();   // BSGraphics::Renderer::DestroyOcclusionQuery

class NiAlphaAccumulator_FUN_141bcfa00
{
public:
    virtual ~NiAlphaAccumulator_FUN_141bcfa00() throw();
    char pad08[0x58 - 0x8];
};

class BSBatchRenderer_FUN_14287e860
{
public:
    virtual ~BSBatchRenderer_FUN_14287e860() throw();
    char pad08[0x480 - 0x8];
};

class BSLight
{
public:
    virtual ~BSLight();
    virtual void DeleteThis() throw();
    volatile long refCount;           // 0x08
};

struct SunOcclusionTest
{
    void* query;                       // 0x00
    char pad08[0x18 - 0x8];
};

struct NiPointer_BSLight
{
    BSLight* ptr;
    NiPointer_BSLight& operator=(int) { BSLight* old = ptr; if (old) { ptr = 0; if (AtomicDecrement(&old->refCount) == 0) old->DeleteThis(); } return *this; }
    ~NiPointer_BSLight() { BSLight* p = ptr; if (p && AtomicDecrement(&p->refCount) == 0) p->DeleteThis(); }
};

class BSShaderAccumulator : public NiAlphaAccumulator_FUN_141bcfa00
{
public:
    virtual ~BSShaderAccumulator() throw();

    char pad58[0x68 - 0x58];
    SunOcclusionTest pSunTests[3];                 // 0x68
    char padB0[0xc8 - 0xb0];
    BSBatchRenderer_FUN_14287e860 BatchRenderer;   // 0xc8
    char pad548[0x568 - 0x548];
    NiPointer_BSLight spShadowLight;               // 0x568
};

// src: PC_PDB_2019 0x14282cdd0
BSShaderAccumulator::~BSShaderAccumulator() throw()
{
    ScopedMemoryContext_14282cdd0 context(0x1e);
    for (int i = 0; i < 3; ++i)
    {
        if (pSunTests[i].query)
        {
            FUN_141d11c50(DAT_1461e0900, pSunTests[i].query);
            pSunTests[i].query = 0;
        }
    }
    spShadowLight = 0;
}
}   // namespace f4m_14282cdd0

// @f4 0x14282cec0
namespace f4m_14282cec0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void FUN_14282cec0(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_14282cec0

// @f4 0x14282ced0
namespace f4m_14282ced0 {
// src: PC_PDB_2019 0x14282ced0

class NiProperty {
public:
    uint8_t pad[0x60];
    uint32_t uiField60;
};

class NiAVObject {
public:
    virtual void* VFunc0();
    virtual void* VFunc1();
    virtual const void* GetRTTI();
    virtual void* VFunc3();
    virtual void* VFunc4();
    virtual void* VFunc5();
    virtual void* VFunc6();
    virtual void* VFunc7();
    virtual void* VFunc8();
    virtual void* VFunc9();
    virtual void* VFunc10();
    virtual void* VFunc11();
    virtual void* VFunc12();
    virtual void* VFunc13();
    virtual void* VFunc14();
    virtual void* VFunc15();
    virtual void* VFunc16();
    virtual void* VFunc17();

    uint8_t pad[0x100];
    uint64_t uiFlags;
    uint8_t pad2[0x10];

    bool HasFlag35() const { return (uiFlags >> 35) & 1; }
};

class BSGeometry : public NiAVObject {
public:
    uint8_t pad3[0x10];
    NiProperty* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    bool Registered;
};

class NiAlphaAccumulator {
public:
    virtual ~NiAlphaAccumulator();
    uint8_t pad[0x558];
};

class BSShaderAccumulator : public NiAlphaAccumulator {
public:
    int32_t eRenderMode;
    uint8_t pad2[0x2c];

    virtual bool RegisterObject(BSGeometry* apGeometry);
};

namespace BSMTAManager {
    bool QEnabled();
    void RegisterObject(BSGeometry* apGeometry);
}

extern "C" bool FUN_142860590();
extern "C" const uint8_t DAT_146733118;
extern "C" const uint8_t DAT_1467230f8;
extern "C" uint32_t DAT_146721bb0;
typedef bool (*RegisterFunc)(BSShaderAccumulator*, BSGeometry*, NiProperty*);
extern "C" RegisterFunc DAT_146722db0[];

bool BSShaderAccumulator::RegisterObject(BSGeometry* apGeometry) {
    if (BSMTAManager::QEnabled() && FUN_142860590()) {
        BSMTAManager::RegisterObject(apGeometry);
        return true;
    }

    NiProperty* prop = apGeometry->spProperties[1];
    if (prop) {
        if (apGeometry->pRendererData != nullptr ||
            apGeometry->spSkinInstance != nullptr ||
            apGeometry->VFunc17() != nullptr ||
            apGeometry->GetRTTI() == &DAT_146733118 ||
            apGeometry->GetRTTI() == &DAT_1467230f8)
        {
            if (apGeometry->HasFlag35()) {
                apGeometry->spProperties[1]->uiField60 = DAT_146721bb0;
            } else {
                return DAT_146722db0[eRenderMode](this, apGeometry, prop);
            }
        }
    }

    return true;
}
}   // namespace f4m_14282ced0

// @f4 0x14282cfd0
namespace f4m_14282cfd0 {
class Object_14282cfd0 {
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
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void First();   // slot 46
    virtual void Second();  // slot 47
};

// Calls slots 46 and 47.
void FUN_14282cfd0(Object_14282cfd0* object)
{
    object->First();
    object->Second();
}
}   // namespace f4m_14282cfd0
