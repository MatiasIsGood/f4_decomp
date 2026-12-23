// src/f4staging/f4blk_142870000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14287c090
namespace f4m_14287c090 {
void FUN_1427bb7c0();

void FUN_14287c090(void)
{
    FUN_1427bb7c0();
    return;
}
}   // namespace f4m_14287c090

// @f4 0x14287c0a0
namespace f4m_14287c0a0 {
void FUN_1427bb7d0();

void FUN_14287c0a0(void)
{
    FUN_1427bb7d0();
    return;
}
}   // namespace f4m_14287c0a0

// @f4 0x14287c0b0
namespace f4m_14287c0b0 {
struct BinaryStream_14287c0b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;
};

struct SkyPropertyStream_14287c0b0 {
    char unknown[0x3a0];
    BinaryStream_14287c0b0* binary;
};

struct BSSkyShaderProperty {
    char unknown0[0x98];
    const char* name;
    char unknown1[8];
    uint32_t propertyValue;

    void FUN_14287c0b0(SkyPropertyStream_14287c0b0* stream);
};

void FUN_1427bb7e0(BSSkyShaderProperty* property, SkyPropertyStream_14287c0b0* stream);
const char* FUN_141b41fe0(const char* const* name);
void FUN_141bb99c0(SkyPropertyStream_14287c0b0* stream, const char* name);

void BSSkyShaderProperty::FUN_14287c0b0(SkyPropertyStream_14287c0b0* stream)
{
    FUN_1427bb7e0(this, stream);
    FUN_141bb99c0(stream, FUN_141b41fe0(&name));
    BinaryStream_14287c0b0* output = stream->binary;
    output->position += output->Write(&propertyValue, sizeof(propertyValue));
}
}   // namespace f4m_14287c0b0

// @f4 0x14287c110
namespace f4m_14287c110 {
void FUN_1427bb850();

void FUN_14287c110(void)
{
    FUN_1427bb850();
    return;
}
}   // namespace f4m_14287c110

// @f4 0x14287c120
namespace f4m_14287c120 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_14287c260(void* obj);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_14287c120 {
    uint32_t prev;

    AutoTag_14287c120(uint32_t v)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }

    ~AutoTag_14287c120()
    {
        DAT_146a8c9c0 = prev;
    }
};

static inline void* GetMemMgr_14287c120()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xb0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_14287c120()
{
    AutoTag_14287c120 guard(0x3b);
    void* obj = FUN_141b0efd0(GetMemMgr_14287c120(), 0xb0, 0, false);
    if (obj) {
        return FUN_14287c260(obj);
    }
    return 0;
}
}   // namespace f4m_14287c120

// @f4 0x14287c260
namespace f4m_14287c260 {
class NiRefObject_14287c260
{
public:
    virtual ~NiRefObject_14287c260() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

inline void Release_14287c260(NiRefObject_14287c260* p) throw()
{
    if (p)
    {
        unsigned newRefCount = (unsigned)_InterlockedDecrement(&p->refCount);
        if (newRefCount == 0)
            p->DeleteThis();
    }
}

extern "C" unsigned DAT_143848ca0;
extern "C" unsigned DAT_143848ca4;
extern "C" unsigned DAT_143848ca8;
extern "C" unsigned DAT_143848cac;

void FUN_141b41ca0(void* self) throw();

struct FixedString_14287c260
{
    const char* data;
};

class BSShaderProperty_FUN_1427bb950
{
public:
    BSShaderProperty_FUN_1427bb950() throw();
    virtual ~BSShaderProperty_FUN_1427bb950() throw();
    char pad[0x70 - 8];
};

class BSSkyShaderProperty : public BSShaderProperty_FUN_1427bb950
{
public:
    BSSkyShaderProperty();
    virtual ~BSSkyShaderProperty() throw();

    uint32_t color[4];                         // 0x70
    NiRefObject_14287c260* textures[3];     // 0x80
    FixedString_14287c260 name;             // 0x98
    uint32_t field_a0;
    uint16_t field_a4;
    uint16_t pad_a6;
    uint32_t field_a8;
};

BSSkyShaderProperty::BSSkyShaderProperty()  // src: PC_PDB_2019 0x14287c260
{
    color[0] = 0; color[1] = 0; color[2] = 0; color[3] = 0;
    NiRefObject_14287c260** tex = textures;
    tex[0] = 0;
    tex[1] = 0;
    tex[2] = 0;
    FUN_141b41ca0(&name);
    field_a0 = 0;
    field_a8 = 8;
    field_a4 = 0;
    color[0] = DAT_143848ca0;
    color[1] = DAT_143848ca4;
    color[2] = DAT_143848ca8;
    color[3] = DAT_143848cac;
    for (int i = 0; i < 3; ++i)
    {
        NiRefObject_14287c260* p = textures[i];
        if (p)
        {
            textures[i] = 0;
            Release_14287c260(p);
        }
    }
}
}   // namespace f4m_14287c260

// @f4 0x14287c330
namespace f4m_14287c330 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x78];
    unsigned char m80;
    uint8_t pad81[0x17];
    unsigned char m98;
    uint8_t pad99[0x7];
    int ma0;
    unsigned short ma4;
    uint8_t pada6[0x2];
    int ma8;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern unsigned char DAT_1430991e8[];
void FUN_141b41e60(void*);
void FUN_1427bb9d0(Object*);

void FUN_14287c330(Object* apArg1)
{
    int zero = 0;
    apArg1->ma8 = 8;
    apArg1->m0 = DAT_1430991e8;
    apArg1->ma0 = zero;
    apArg1->ma4 = (unsigned short)zero;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x80);
    uintptr_t count = (uintptr_t)zero + 3;
    do
    {
        if (cur->m0 != 0)
        {
            Object3* value = cur->m0;
            cur->m0 = 0;
            long refCount = _InterlockedDecrement((long*)&value->m8);
            if (refCount == 0)
            {
                value->vf1();
            }
        }
        cur = (Object2*)((uint8_t*)cur + 0x8);
        count = count - 1;
    } while (count != 0);
    Object4* cur2 = (Object4*)((uint8_t*)apArg1 + 0x98);
    FUN_141b41e60(cur2);
    int count2 = 2;
    do
    {
        Object4* value2 = (Object4*)((uint8_t*)cur2 - 0x8);
        if (value2->m0 != 0)
        {
            Object5* ptr = value2->m0;
            long refCount2 = _InterlockedDecrement((long*)&ptr->m8);
            if (refCount2 == 0)
            {
                ptr->vf1();
            }
        }
        cur2 = value2;
        count2 = count2 - 1;
    } while (count2 >= 0);
    FUN_1427bb9d0(apArg1);
}
}   // namespace f4m_14287c330

// @f4 0x14287c3f0
namespace f4m_14287c3f0 {
class BSSkyShaderProperty;

unsigned int FUN_14287c3f0(const BSSkyShaderProperty*)
{
    return 7u;
}
}   // namespace f4m_14287c3f0

// @f4 0x14287c620
namespace f4m_14287c620 {
struct SkyTexture;
class SkyTextureVisitor {
public:
    virtual void Slot0();
    virtual int Visit(SkyTexture* texture);
};

struct SkyShaderProperty {
    char base[0x80];
    SkyTexture* textures[3];
};

int FUN_14287c620(SkyShaderProperty* property, SkyTextureVisitor* visitor)
{
    int status;
    for (int i = 0; i < 3; ++i) {
        status = visitor->Visit(property->textures[i]);
        if (status <= 0)
            break;
    }
    return status;
}
}   // namespace f4m_14287c620

// @f4 0x14287c680
namespace f4m_14287c680 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_14287c120();

void FUN_14287c680(void)
{
    FUN_14287c120();
    return;
}
}   // namespace f4m_14287c680

// @f4 0x14287c690
namespace f4m_14287c690 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14287c330(void*, int);

void* FUN_14287c690(void* apArg1, int apArg2)
{
    FUN_14287c330(apArg1, apArg2);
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
}   // namespace f4m_14287c690

// @f4 0x14287c6f0
namespace f4m_14287c6f0 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_14287c6f0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14287c6f0

// @f4 0x14287c700
namespace f4m_14287c700 {
class NiRTTI;
class BSSkyShaderProperty;
extern const NiRTTI DAT_146732b18;

// src: RTTI identifies the receiver of FUN_14287c700. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSSkyShaderProperty_GetRTTI(const BSSkyShaderProperty*)
{
    return &DAT_146732b18;
}
}   // namespace f4m_14287c700

// @f4 0x14287c710
namespace f4m_14287c710 {
struct Object_14287c710 {
    char pad00[0xa8];
    uint32_t state;  // A8
};

// True when the state at +0xa8 is 2 or 4.
bool FUN_14287c710(Object_14287c710* object)
{
    return ((object->state - 2) & ~2u) == 0;
}
}   // namespace f4m_14287c710

// @f4 0x14287c900
namespace f4m_14287c900 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned*);

struct ImageSpaceEffectParam {};
struct ImageSpaceShaderParam : ImageSpaceEffectParam {};
ImageSpaceShaderParam* FUN_14282c200(void*);
void FUN_1401e0c80(ImageSpaceShaderParam*, int, int);

inline ImageSpaceShaderParam* CreateShaderParam() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(0x90, 0, false);
    return memory ? FUN_14282c200(memory) : 0;
}

template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    unsigned short capacity, size, used, growBy;

    void SetAt(unsigned short index, T value) {
        if (index >= size) {
            size = index + 1;
            if (value)
                ++used;
        } else if (value) {
            if (!data[index])
                ++used;
        } else if (data[index]) {
            --used;
        }
        data[index] = value;
    }
};

struct ImageSpaceManager;
class ImageSpaceEffect {
public:
    void SetEffectCount(unsigned);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    bool bIsActive, bParamsChanged;
    EffectArray<ImageSpaceEffect*> pEffectList;
    EffectArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[112];
};
struct ImageSpaceEffectOption : ImageSpaceEffect {
    EffectArray<bool> pEffectOn;
};
struct ShaderBase { virtual void Bind(); char shaderState[0x110]; };
struct RainShader : ShaderBase, ImageSpaceEffect {
    char constantGroupState[0x1f0 - 0x118 - 176];
    int vertexConstants;
    char pixelGroupState[0x14];
    int pixelConstants;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    EffectArray<ImageSpaceEffect*> pEffectList;
};

bool FUN_141b10ff0(BSTArrayHeapAllocator*, unsigned, unsigned);
bool FUN_141b11070(BSTArrayHeapAllocator*, unsigned, unsigned, unsigned, unsigned, unsigned);
struct SplashArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetSize(unsigned count) {
        if (!count) {
            if (data)
                size = 0;
        } else if (count != size && count > capacity) {
            bool resized;
            if (!capacity)
                resized = FUN_141b10ff0(this, count, 8);
            else
                resized = FUN_141b11070(this, count, size, 0, 0, 8);
            if (!resized)
                return;
        }
        size = count;
    }
};
struct SplashArrayList : BSTArrayHeapAllocator, BSTArrayBase {};
void FUN_14287d1a0(SplashArrayList*, unsigned);
extern unsigned DAT_1438c9f98, DAT_1438c9f80;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);
    SplashArrayList SplashSizes;
    __m128 RainDir;
    unsigned NextSlot;
};
void FUN_1428ce830(ImageSpaceEffect*, unsigned, ImageSpaceEffect*, ImageSpaceShaderParam*, unsigned);

// src: PC_PDB_2019 0x14287c900
void ImageSpaceEffectRainSplash::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*) {
    SetEffectCount(3);
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[200]);
        FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(0, param);
        FUN_1428ce830(this, 0, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[201]);
        FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(1, param);
        FUN_1428ce830(this, 1, shader, param, 0);
    }
    {
        ImageSpaceShaderParam* param = CreateShaderParam();
        RainShader* shader = static_cast<RainShader*>(apManager->pEffectList.data[202]);
        FUN_1401e0c80(param, shader->vertexConstants - 1, shader->pixelConstants);
        pEffectParamList.SetAt(2, param);
        FUN_1428ce830(this, 2, shader, param, 0);
    }
    NextSlot = 0;
    unsigned slots = DAT_1438c9f98;
    unsigned count = DAT_1438c9f80;
    FUN_14287d1a0(&SplashSizes, slots);
    for (unsigned i = 0; i < slots; ++i)
        static_cast<SplashArray*>(SplashSizes.data)[i].SetSize(count);
}
}   // namespace f4m_14287c900

// @f4 0x14287cc70
namespace f4m_14287cc70 {
class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectRainSplash {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters);
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectRainSplash::Render(BSTriShape* geometry, ImageSpaceEffectParam* parameters)
{
}
}   // namespace f4m_14287cc70

// @f4 0x14287cc80
namespace f4m_14287cc80 {
// A 32-bit handle value.
struct Handle32
{
    uint32_t value;

    Handle32& FUN_14287cc80(const Handle32& other);
};

// Copy assignment.
Handle32& Handle32::FUN_14287cc80(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14287cc80

// @f4 0x14287cc90
namespace f4m_14287cc90 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14287cc90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14287cc90

// @f4 0x14287cd20
namespace f4m_14287cd20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14287cd20(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14287cd20

// @f4 0x14287cd40
namespace f4m_14287cd40 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14287cd40(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14287cd40

// @f4 0x14287cd70
namespace f4m_14287cd70 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_14287cd70(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_14287cd70

// @f4 0x14287cd90
namespace f4m_14287cd90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14287cd90: construct the array allocator and base, then return it.
void* FUN_14287cd90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14287cd90

// @f4 0x14287cdb0
namespace f4m_14287cdb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14287cdb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14287cdb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14287cdb0

// @f4 0x14287cdf0
namespace f4m_14287cdf0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// BSTArray of BSTArrays.
struct NestedArray : BSTArrayHeapAllocator, BSTArrayBase
{
    HeapArray* items() const { return static_cast<HeapArray*>(data); }

    void FUN_14287cdf0();
};

// Destroys every inner array, then frees the outer block and destroys the outer array.
void NestedArray::FUN_14287cdf0()
{
    HeapArray* inner = items();
    if (inner)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            inner[i].Destroy();
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14287cdf0

// @f4 0x14287ce90
namespace f4m_14287ce90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14287ce90(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14287ce90

// @f4 0x14287cf10
namespace f4m_14287cf10 {
struct FUN_14287cf10_Object;

void FUN_14287c7d0(FUN_14287cf10_Object* object);
void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Scalar deleting destructor: runs the destructor body and releases the object on request.
FUN_14287cf10_Object* FUN_14287cf10(FUN_14287cf10_Object* object, uint32_t flags)
{
    FUN_14287c7d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14287cf10

// @f4 0x14287cf70
namespace f4m_14287cf70 {
struct ImageSpaceEffectRainSplash_SplashSize;  // ImageSpaceEffectRainSplash::SplashSize

// BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>
struct ImageSpaceEffectRainSplash_SplashSizeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceEffectRainSplash_SplashSizeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14287cf70

// @f4 0x14287cfa0
namespace f4m_14287cfa0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct InnerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct InnerArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_14287cfa0(bool freeMemory);
};

// Destroys every inner array, optionally frees the block, and empties the array.
void InnerArrayArray::FUN_14287cfa0(bool freeMemory)
{
    InnerArray* items = static_cast<InnerArray*>(data);
    if (items)
    {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i)
            items[i].Destroy();
        if (freeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_14287cfa0
