// src/f4staging/f4blk_140f30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f33300
namespace f4m_140f33300 {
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
typedef BSTSmallArrayHeapAllocator<32> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c62ea8, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c62ea8), storage(target) {}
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
extern Registry* DAT_145ac6170;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140f3a950();
const BSFixedString* FUN_140f3bf60();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_142550a50();
const BSFixedString* FUN_142551470();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f33300(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6170 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_140f3a950());
    names.Append(FUN_140f39710());
    names.Append(FUN_142551470());
    {
        BufferWriter writer(defaults->names, sizeof(defaults->names));
        unsigned count = names.base.size;
        writer.WriteCount(count);
        for (unsigned i = 0; i < count; ++i)
            writer.methods->string(&writer, static_cast<BSFixedString*>(names.storage.Data()) + i);
    }
    BufferWriter(registry->firstValue, 8).WriteCount(0);
    void* flagData = StoreFlag(registry->secondValue, true);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), &DAT_146594918, defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3bf60(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_140f3a950(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142551470(), &DAT_146594918, flagData);
    names.Clear();
    return registry;
}
}   // namespace f4m_140f33300

// @f4 0x140f33d90
namespace f4m_140f33d90 {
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
typedef BSTSmallArrayHeapAllocator<40> NameStorage;
void FUN_141b11be0(NameStorage*);
struct AllocatorMethods;
extern const AllocatorMethods DAT_142c54408, DAT_142c496c8;
struct NameAllocator {
    const AllocatorMethods* methods;
    NameStorage* storage;
    explicit NameAllocator(NameStorage* target) : methods(&DAT_142c54408), storage(target) {}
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
extern Registry* DAT_145ac6188;
struct RegistryDefaults {
    char names[256];
    char firstValue[8], secondValue[8], thirdValue[8], fourthValue[8], flagValue[8];
};
struct Registry : RegistryArrays, RegistryDefaults {};
extern const BSFixedString DAT_146594918;
extern const char DAT_142d479ac[];
const BSFixedString* FUN_142550a50();
const BSFixedString* FUN_1425049a0();
const BSFixedString* FUN_140f39710();
const BSFixedString* FUN_140282d10();
const BSFixedString* FUN_142551470();
const BSFixedString* FUN_1424ff1f0();
const BSFixedString* FUN_14254e800();
const BSFixedString* FUN_14253b1c0();
const BSFixedString* FUN_1424e7e90();
const BSFixedString* FUN_1424f66f0();
const BSFixedString* FUN_142539410();
const BSFixedString* FUN_1425028e0();
const BSFixedString* FUN_142543e70();
const BSFixedString* FUN_14253f280();
const BSFixedString* FUN_14254b4c0();
const BSFixedString* FUN_14254d7d0();
const BSFixedString* FUN_140f3ce80();
void FUN_140f35dd0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35ec0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f35fb0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
void FUN_140f360a0(Registry*, const BSFixedString* name, const BSFixedString* type, const void* initialValue);
Registry* FUN_140f33d90(Registry* registry)
{
    registry->propertyCapacity = 0x80000000u;
    FUN_141b10d00(&registry->properties);
    registry->bindingCapacity = 0x80000000u;
    FUN_141b10d00(&registry->bindings);
    RegistryDefaults* defaults = static_cast<RegistryDefaults*>(registry);
    DAT_145ac6188 = static_cast<Registry*>(defaults);

    NameArray names;
    names.Append(FUN_142550a50());
    names.Append(FUN_1425049a0());
    names.Append(FUN_140f39710());
    names.Append(FUN_140282d10());
    names.Append(FUN_142551470());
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
    flagWriter.WriteBool(true);
    BufferWriter(registry->thirdValue, 8).WriteCount(1);
    BufferWriter(registry->fourthValue, 8).WriteCount(1);
    void* flagData = StoreFlag(registry->flagValue, false);
    FUN_140f35fb0(registry, FUN_1424ff1f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_14253b1c0(), FUN_14254e800(), DAT_142d479ac);
    FUN_140f360a0(registry, FUN_1424e7e90(), FUN_14254e800(), defaults->names);
    FUN_140f35fb0(registry, FUN_1424f66f0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35fb0(registry, FUN_142539410(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_140f39710(), &DAT_146594918, registry->fourthValue);
    FUN_140f35ec0(registry, FUN_1425049a0(), FUN_14254e800(), registry->thirdValue);
    FUN_140f35ec0(registry, FUN_1425028e0(), FUN_14254e800(), registry->secondValue);
    FUN_140f35ec0(registry, FUN_142543e70(), &DAT_146594918, registry->firstValue);
    FUN_140f35dd0(registry, FUN_14253f280(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_14254b4c0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_14254e800(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_14254d7d0(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140282d10(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_140f3ce80(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35dd0(registry, FUN_142550a50(), &DAT_146594918, DAT_142d479ac);
    FUN_140f35ec0(registry, FUN_142551470(), &DAT_146594918, flagData);
    flagWriter.methods = &DAT_142d479b8;
    names.Clear();
    return registry;
}
}   // namespace f4m_140f33d90
