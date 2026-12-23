// src/f4staging/f4blk_1411d0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411de0d0
namespace f4m_1411de0d0 {
// src: reasoned name, an identifier and its serialized floating-point value.
struct ValueEntry {
    uint32_t identifier;
    float value;
};

// src: reasoned name, serialization state preceding the value array.
struct RecordState {
    void* type;
    void* owner;
    void* context;
    void* binding;
    void* properties;
    void* parent;
    uint64_t flags;
};

struct OutputBuffer;

// src: reasoned name, record containing identifier/value pairs.
struct ValueRecord {
    void FUN_1411de0d0(OutputBuffer* output);
    RecordState state;
    BSTArrayHeapAllocator values;
    BSTArrayBase valueCount;
};

// src: reasoned name, reference-counted ownership interface.
struct ReferenceState {
    virtual void Reserved();
    virtual void Release();
    long references;
};

// src: reasoned name, resolved identifier object with shared ownership.
struct ResolvedValue {
    uint64_t identity;
    void* owner;
    void* context;
    void* metadata;
    ReferenceState reference;
};

struct OutputBuffer;
extern void FUN_140d0a110(OutputBuffer* output, uint32_t size);

// src: reasoned name, scoped ownership of a resolved value.
struct ValueOwner {
    explicit ValueOwner(ResolvedValue* value) : value(value) {}
    ~ValueOwner()
    {
        if (value) {
            ReferenceState* reference = &value->reference;
            if (((_InterlockedExchangeAdd(&reference->references, -1) - 1) & 0x3ff) == 0)
                reference->Release();
        }
    }
    ResolvedValue* value;
};

// src: reasoned name, growable serialization buffer.
struct OutputBuffer {
    void* type;
    unsigned char* data;
    uint32_t capacity;
    uint32_t size;

    // src: reasoned name, appends a floating-point value.
    void WriteFloat(float value)
    {
        uint32_t newSize = size + sizeof(value);
        if (newSize > capacity)
            FUN_140d0a110(this, newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }
};

extern void FUN_1411ddaf0(ValueRecord* record, OutputBuffer* output);
extern void FUN_140d09c70(OutputBuffer* output, uint32_t count);
extern void FUN_14000ab60(uint32_t* identifier, ResolvedValue** result);
extern void FUN_140d09aa0(OutputBuffer* output, ResolvedValue* value, uint32_t flags);
extern void FUN_140d0a110(OutputBuffer* output, uint32_t size);

// src: reasoned name, writes the record's resolved values and weights.
void ValueRecord::FUN_1411de0d0(OutputBuffer* output)
{
    ValueRecord* record = this;
    FUN_1411ddaf0(record, output);
    BSTArrayHeapAllocator* values = &record->values;
    uint32_t count = values ? record->valueCount.size : 0;
    FUN_140d09c70(output, count);
    for (uint32_t index = 0; index < count; ++index) {
        ValueEntry* entries = static_cast<ValueEntry*>(values->data);
        uint32_t identifier = entries[index].identifier;
        ResolvedValue* resolved = 0;
        FUN_14000ab60(&identifier, &resolved);
        {
            ValueOwner owned(resolved);
            FUN_140d09aa0(output, owned.value, 0);
        }
        output->WriteFloat(entries[index].value);
    }
}
}   // namespace f4m_1411de0d0
