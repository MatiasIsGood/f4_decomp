// src/f4staging/f4blk_140f30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f32110
namespace f4m_140f32110 {
struct BSFixedString { const char* value; };
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
void FUN_141b41e60(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { FUN_141b10d00(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) FUN_141b41d70(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { FUN_141b41e60(item++); } while (--remaining);
            }
            FUN_141b11be0(&storage);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6148;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_140282d10();
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140f3ce80();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_1425028e0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_142543e70();
const BSFixedString* FUN_14254b4c0();
const BSFixedString* FUN_14254d7d0();
const BSFixedString* FUN_14254f8e0();
const BSFixedString* FUN_142550a50();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f32110(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6148 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_140f39710());
    names.Append(FUN_140282d10());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    void* flagData = StoreFlag(registry->fourthValue, true);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), &DAT_146594918, defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, countData);
    FUN_140f35ec0(registry, FUN_1425028e0(), &DAT_146594918, registry->secondValue);
    FUN_140f35dd0(registry, FUN_14254b4c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_14254f8e0(), &DAT_146594918, flagData);
    FUN_140f35dd0(registry, FUN_140282d10(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142543e70(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_14254d7d0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3ce80(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f32110

// @f4 0x140f325f0
namespace f4m_140f325f0 {
struct BSFixedString { const char* value; };
void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);
void FUN_141b41d70(BSFixedString*, const BSFixedString*);
void FUN_141b41e60(BSFixedString*);

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity : 31;
    unsigned inlineStorage : 1;
    union { void* heap; uint64_t local[InlineBytes / 8]; };
    BSTSmallArrayHeapAllocator() : capacity(0), inlineStorage(1) {}
    void* Data() { return inlineStorage ? local : heap; }
};
typedef BSTSmallArrayHeapAllocator<24> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c6ca70, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c6ca70), storage(target) {}
    void Finish() { methods = &DAT_142c496c8; }
};
struct NameArray {
    NameStorage storage;
    BSTArrayBase base;
    NameArray() { FUN_141b10d00(&base); }
    void Append(const BSFixedString* name) {
        unsigned index;
        {
            NameAllocator allocator(&storage);
            index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), storage.capacity, sizeof(BSFixedString));
            allocator.Finish();
        }
        if (index != ~0u) {
            BSFixedString* slot = static_cast<BSFixedString*>(storage.Data()) + index;
            if (slot) FUN_141b41d70(slot, name);
        }
    }
    void Clear() {
        if (storage.Data()) {
            BSFixedString* item = static_cast<BSFixedString*>(storage.Data());
            unsigned count = base.size;
            if (count) {
                size_t remaining = count;
                do { FUN_141b41e60(item++); } while (--remaining);
            }
            FUN_141b11be0(&storage);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};
struct BufferWriter;
struct WriterMethods {
    void (*string)(BufferWriter*, const BSFixedString*);
    void (*otherMethods[3])();
    void (*count)(BufferWriter*, unsigned count);
    void (*moreMethods[5])();
    void (*boolean)(BufferWriter*, bool value);
};
extern const WriterMethods DAT_142d47a48, DAT_142d479b8;
struct BufferWriter {
    const WriterMethods* methods;
    char* start;
    char* cursor;
    unsigned capacity;
    BufferWriter(void* data, unsigned size) : methods(&DAT_142d47a48),
        start(static_cast<char*>(data)), cursor(start), capacity(size) {}
    void WriteCount(unsigned value) { methods->count(this, value); }
    void WriteBool(bool value) { methods->boolean(this, value); }
};
static inline void* StoreFlag(void* data, bool value) {
    BufferWriter writer(data, 8);
    writer.WriteBool(value);
    return data;
}
static inline void* StoreCount(void* data, unsigned value) {
    BufferWriter writer(data, 8);
    writer.WriteCount(value);
    return data;
}
struct RegistryArrays {
    unsigned propertyCapacity;
    uint64_t propertyStorage[32];
    BSTArrayBase properties;
    unsigned propertyPadding;
    unsigned bindingCapacity;
    uint64_t bindingStorage[128];
    BSTArrayBase bindings;
};
struct Registry;
extern Registry* DAT_145ac6150;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_140282d10();
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140f3ce80();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_1424f8360();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_1425028e0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_142543e70();
const BSFixedString* FUN_14254b4c0();
const BSFixedString* FUN_14254d7d0();
const BSFixedString* FUN_142550a50();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f325f0(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6150 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_140f39710());
    names.Append(FUN_140282d10());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(1);
    BufferWriter flagWriter(registry->secondValue, 8);
    flagWriter.WriteCount(1);
    flagWriter.WriteBool(false);
    void* countData = StoreCount(registry->thirdValue, 1);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), &DAT_146594918, defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, countData);
    FUN_140f35ec0(registry, FUN_1425028e0(), &DAT_146594918, registry->secondValue);
    FUN_140f35dd0(registry, FUN_14254b4c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_1424f8360(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140282d10(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142543e70(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_14254d7d0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3ce80(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f325f0
