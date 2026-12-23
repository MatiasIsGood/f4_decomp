// src/f4staging/f4blk_141dd0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9260
namespace f4m_141dd9260 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141dd9260 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141dd9260 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141dd9260 {
    Item141dd9260* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141dd9260();
};

// hkArray::clearAndDeallocate.
void HavokArray141dd9260::FUN_141dd9260()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141dd9260*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141dd9260)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141dd9260

// @f4 0x141dd92e0
namespace f4m_141dd92e0 {
extern "C" {
    extern void FUN_1414d7200(void* allocator, void* array, unsigned int itemSize);
    extern unsigned char DAT_14382a4d0;
}

struct Entry {
    uint64_t first;
    uint64_t second;
};

// src: reasoned name — BSTArray-style append with the packed capacity mask.
class EntryArray {
public:
    void push_back(const Entry* entry);

private:
    Entry* entries;     // +0x00
    int size;           // +0x08
    uint32_t capacity;  // +0x0c
};

void EntryArray::push_back(const Entry* entry) {
    if (size == (capacity & 0x3fffffffu)) {
        FUN_1414d7200(&DAT_14382a4d0, this, sizeof(Entry));
    }
    Entry* dst = entries + size;
    dst->first = entry->first;
    dst->second = entry->second;
    ++size;
}
}   // namespace f4m_141dd92e0

// @f4 0x141dd9340
namespace f4m_141dd9340 {
extern unsigned char DAT_14382a4d0[];

struct hknpBody
{
    unsigned char data[0x90];
};

struct hkContainerHeapAllocator;

void FUN_1414d7200(void*, void*, int);

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& e);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141dd9340
template <>
void hkArray<hknpBody, hkContainerHeapAllocator>::pushBack(const hknpBody& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, this, sizeof(hknpBody));
    }
    hknpBody* dst = m_data + m_size;
    const unsigned char* src = (const unsigned char*)&e;
    unsigned char* out = (unsigned char*)dst;
    for (int i = 9; i > 0; --i)
    {
        __m128 value = _mm_load_ps((const float*)src);
        _mm_store_ps((float*)(out + (src - (const unsigned char*)&e)), value);
        src += 0x10;
    }
    ++m_size;
}
}   // namespace f4m_141dd9340

// @f4 0x141dd9420
namespace f4m_141dd9420 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141dd9420(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x18);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141dd9420

// @f4 0x141dd9480
namespace f4m_141dd9480 {
struct IntegerArray
{
    int32_t* values;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_141dd9480(int32_t newSize);
};

struct ArrayAllocator;
extern ArrayAllocator DAT_14382a4d0;

struct ReserveResult
{
    int32_t status;
};

void FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator, IntegerArray* array,
                   int32_t capacity, int32_t elementSize);

void IntegerArray::FUN_141dd9480(int32_t newSize)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        ReserveResult result;
        const int32_t doubled = capacity * 2;
        const int32_t newCapacity = newSize < doubled ? doubled : newSize;
        FUN_1414d7140(&result, &DAT_14382a4d0, this, newCapacity, sizeof(*values));
    }
    size = newSize;
}
}   // namespace f4m_141dd9480

// @f4 0x141dd9500
namespace f4m_141dd9500 {
struct ClothBuffer { char bufferData[0x100]; int activeIndex; };
struct TransformSet;
struct ClothSimulation;
struct ClothInstance {
    char instanceData[0x20];
    ClothSimulation** simulations;
    char simulationCapacity[8];
    ClothBuffer** buffers;
    char bufferCapacity[8];
    TransformSet** transforms;
    ClothBuffer* Active(int index) const { return buffers[buffers[index]->activeIndex]; }
};
struct StepInput { float timeStep; void* scratch; ClothInstance* instance; };
struct OperatorResult { OperatorResult(); int status; };
struct Operator {
    const void* dispatch;
    char objectData[0x10];
    int type;
    OperatorResult FUN_141ebda30(ClothInstance*, float timeStep);
    OperatorResult FUN_141e27370(ClothBuffer* source, ClothBuffer* destination);
};
struct BufferPair { int first, second; };
struct BasicOperator : Operator { BufferPair buffers; };
struct IndexedOperator : Operator { char parameters[0x10]; BufferPair buffers; int third; };
struct BlendOperator : Operator { char parameters[0x30]; BufferPair buffers; };
struct DeformOperator : Operator { char parameters[0x20]; BufferPair buffers; };
struct SkinOperator : Operator {
    char skinData[0x44];
    int source, destination, transformSet;
    char mappingData[5];
    bool useNormals;
};
struct GatherOperator : Operator { char selection[0x60]; int buffer; };
struct ScatterOperator : Operator { char selection[0x90]; int buffer; };
struct ErrorStream { char streamData[0x20]; };
void FUN_1416de070(ErrorStream*, char* buffer, int size);
void FUN_14174d030(ErrorStream*, const char* message);
int FUN_1416de030(unsigned id, const char* message, const char* file, int line);
void FUN_1416de130(ErrorStream*);

void FUN_141e26920(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141e25ec0(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb2270(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb4490(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb4e20(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb5b20(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb6b80(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb7ee0(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb8990(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eb97b0(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141eba930(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141e374c0(Operator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void FUN_141e36df0(Operator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void FUN_141e601d0(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e635c0(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e69e30(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e74a60(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e848e0(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e895c0(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e91870(Operator*, TransformSet*, ClothBuffer*);
void FUN_141e9e550(Operator*, TransformSet*, ClothBuffer*);
void FUN_141eb01a0(Operator*, ClothBuffer*, ClothBuffer*, ClothBuffer*);
void FUN_141eb1c10(Operator*, ClothSimulation*, ClothBuffer*);
void FUN_141ec08d0(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141ec10a0(Operator*, ClothBuffer*, ClothBuffer*);
void FUN_141e28070(Operator*, ClothBuffer*);
void FUN_141e2fbd0(Operator*, ClothBuffer*);
void FUN_141ebbde0(Operator*, ClothBuffer*, TransformSet*);
void FUN_141ebc830(Operator*, ClothBuffer*, TransformSet*);

void FUN_141dd9500(Operator* op, const StepInput* input)
{
    ClothInstance* instance = input->instance;
    switch (op->type) {
    case 1: {
        op->FUN_141ebda30(instance, input->timeStep);
        return;
    }
    case 3: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        FUN_141e26920(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 2: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        FUN_141e25ec0(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 4: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        op->FUN_141e27370(instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 5: {
        const BufferPair& indices = static_cast<BlendOperator*>(op)->buffers;
        FUN_141eb2270(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 26:
    case 27:
    case 28:
    case 29: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->type) {
        case 26:
            FUN_141eb4490(op, first, second);
            break;
        case 27:
            FUN_141eb4e20(op, first, second);
            break;
        case 28:
            FUN_141eb5b20(op, first, second);
            break;
        case 29:
            FUN_141eb6b80(op, first, second);
            break;
        }
        return;
    }
    case 30:
    case 31:
    case 32:
    case 33: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->type) {
        case 30:
            FUN_141eb7ee0(op, first, second);
            break;
        case 31:
            FUN_141eb8990(op, first, second);
            break;
        case 32:
            FUN_141eb97b0(op, first, second);
            break;
        case 33:
            FUN_141eba930(op, first, second);
            break;
        }
        return;
    }
    case 8: {
        SkinOperator* skin = static_cast<SkinOperator*>(op);
        ClothBuffer* first = instance->Active(skin->source);
        ClothBuffer* second = instance->Active(skin->destination);
        TransformSet* transforms = instance->transforms[skin->transformSet];
        if (skin->useNormals)
            FUN_141e374c0(op, first, transforms, second, input->scratch);
        else
            FUN_141e36df0(op, first, transforms, second, input->scratch);
        return;
    }
    case 18:
    case 19:
    case 20:
    case 21: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->type) {
        case 18:
            FUN_141e601d0(op, transforms, second);
            break;
        case 19:
            FUN_141e635c0(op, transforms, second);
            break;
        case 20:
            FUN_141e69e30(op, transforms, second);
            break;
        case 21:
            FUN_141e74a60(op, transforms, second);
            break;
        }
        return;
    }
    case 22:
    case 23:
    case 24:
    case 25: {
        const BufferPair& indices = static_cast<DeformOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->type) {
        case 22:
            FUN_141e848e0(op, transforms, second);
            break;
        case 23:
            FUN_141e895c0(op, transforms, second);
            break;
        case 24:
            FUN_141e91870(op, transforms, second);
            break;
        case 25:
            FUN_141e9e550(op, transforms, second);
            break;
        }
        return;
    }
    case 10: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        FUN_141eb01a0(op, instance->Active(indices.first), instance->Active(indices.second), instance->Active(static_cast<IndexedOperator*>(op)->third));
        return;
    }
    case 11: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        FUN_141eb1c10(op, instance->simulations[indices.first], instance->Active(indices.second));
        return;
    }
    case 14: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        FUN_141ec08d0(op, instance->buffers[indices.first], instance->buffers[indices.second]);
        return;
    }
    case 15: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        FUN_141ec10a0(op, instance->buffers[indices.second], instance->buffers[indices.first]);
        return;
    }
    case 12: {
        FUN_141e28070(op, instance->Active(static_cast<GatherOperator*>(op)->buffer));
        return;
    }
    case 13: {
        FUN_141e2fbd0(op, instance->Active(static_cast<ScatterOperator*>(op)->buffer));
        return;
    }
    case 16: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        FUN_141ebbde0(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    case 17: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        FUN_141ebc830(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    default: {
        char message[512];
        ErrorStream stream;
        FUN_1416de070(&stream, message, sizeof(message));
        FUN_14174d030(&stream, "Unknown operator");
        if (FUN_1416de030(0x20238843, message, "Operator\\hclOperatorDispatcherCpu.cpp", 346))
            __debugbreak();
        FUN_1416de130(&stream);
    }
    }
}
}   // namespace f4m_141dd9500

// @f4 0x141dd9c90
namespace f4m_141dd9c90 {
struct EffectParams_141dd9c90 {
    uint8_t unk000[0x1cc];
    int mode;              
    float valueA;          
    float valueB;          
};

void FUN_141dd9c90(EffectParams_141dd9c90* params, int mode, float valueA, float valueB)
{
    params->mode = mode;
    if (mode == 1) {
        params->valueA = 1.0f;
        params->valueB = 1.0f;
    } else {
        params->valueA = valueA;
        params->valueB = valueB;
    }
}
}   // namespace f4m_141dd9c90

// @f4 0x141dd9cd0
namespace f4m_141dd9cd0 {
struct EffectParams_141dd9c90;

void FUN_141dd9c90(EffectParams_141dd9c90* params, int a, float b, float c);

struct Group_141dd9cd0
{
    char pad00[0x20];
    EffectParams_141dd9c90** items;     // 0x20
    int count;                          // 0x28

    void FUN_141dd9cd0(int a, float b, float c);
};

void Group_141dd9cd0::FUN_141dd9cd0(int a, float b, float c)
{
    for (int i = 0; i < count; ++i)
        FUN_141dd9c90(items[i], a, b, c);
}
}   // namespace f4m_141dd9cd0
