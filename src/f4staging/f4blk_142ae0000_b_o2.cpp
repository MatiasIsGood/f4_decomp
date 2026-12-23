// src/f4staging/f4blk_142ae0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aeb010
namespace f4m_142aeb010 {
extern uint64_t DAT_1438414a8;
extern uint64_t DAT_143841738;
extern uint64_t DAT_1438414a0;
extern uint64_t DAT_143841788;

// src: REASONED; Copies two static values in order.
void FUN_142aeb010() {
    DAT_143841738 = DAT_1438414a8;
    DAT_143841788 = DAT_1438414a0;
}
}   // namespace f4m_142aeb010

// @f4 0x142aeb030
namespace f4m_142aeb030 {
extern unsigned char DAT_142e07da0[];
extern unsigned char DAT_1438414c0[];
extern unsigned char DAT_145b0cf30[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142aeb030()
{
    FUN_1414ff350(DAT_145b0cf30, "hkMeshSection", 0, 64, 0, 0, DAT_142e07da0, 2, DAT_1438414c0, 11, 0, 0, 0, 2);
}
}   // namespace f4m_142aeb030

// @f4 0x142aeb0a0
namespace f4m_142aeb0a0 {
extern uint64_t DAT_1438414a8;
extern uint64_t DAT_1438414d0;
extern uint64_t DAT_1438414a0;
extern uint64_t DAT_143841598;

// src: REASONED; Copies two static values in order.
void FUN_142aeb0a0() {
    DAT_1438414d0 = DAT_1438414a8;
    DAT_143841598 = DAT_1438414a0;
}
}   // namespace f4m_142aeb0a0

// @f4 0x142aeb0c0
namespace f4m_142aeb0c0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0cfd0;
extern const hkClass DAT_145b06e30;
extern hkClassEnum const DAT_142e07e10[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshShape"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshShape()
{
    FUN_1414ff350(&DAT_145b0cfd0, "hkMeshShape", &DAT_145b06e30, 0x10, 0, 0, DAT_142e07e10, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb0c0

// @f4 0x142aeb120
namespace f4m_142aeb120 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass DAT_145b0d020;
extern const hkClass DAT_145b06e30;
extern hkClassEnum const DAT_142e080c0[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void FUN_1414ff350(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkMeshVertexBuffer"); named like the bound hkClassInit_ siblings
void hkClassInit_hkMeshVertexBuffer()
{
    FUN_1414ff350(&DAT_145b0d020, "hkMeshVertexBuffer", &DAT_145b06e30, 0x10, 0, 0,
                  DAT_142e080c0, 2, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb120

// @f4 0x142aeb180
namespace f4m_142aeb180 {
extern unsigned char DAT_142e08320[];
extern unsigned char DAT_142e083c0[];
extern unsigned char DAT_145b0d0c0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aeb180()
{
    FUN_1414ff350(DAT_145b0d0c0, "hkVertexFormat", 0, 260, 0, 0, DAT_142e08320, 4, DAT_142e083c0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb180

// @f4 0x142aeb1f0
namespace f4m_142aeb1f0 {
extern unsigned char DAT_143841880[];
extern unsigned char DAT_145b0d070[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142aeb1f0()
{
    FUN_1414ff350(DAT_145b0d070, "hkVertexFormatElement", 0, 8, 0, 0, 0, 0, DAT_143841880, 6, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb1f0

// @f4 0x142aeb250
namespace f4m_142aeb250 {
extern void* DAT_143841850;
extern void* DAT_143841858;
extern void* DAT_143841860;
extern void* DAT_143841890;
extern void* DAT_1438418e0;
extern void* DAT_143841930;

void FUN_142aeb250()
{
    DAT_143841890 = DAT_143841850;
    DAT_1438418e0 = DAT_143841858;
    DAT_143841930 = DAT_143841860;
}
}   // namespace f4m_142aeb250

// @f4 0x142aeb280
namespace f4m_142aeb280 {
extern unsigned char DAT_145b06e30[];
extern unsigned char DAT_145b0d140[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void FUN_142aeb280()
{
    FUN_1414ff350(DAT_145b0d140, "hkDefaultMemoryTracker", DAT_145b06e30, 248, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142aeb280

// @f4 0x142aeb2e0
namespace f4m_142aeb2e0 {
extern uint32_t DAT_145b0d384;

void FUN_142aeb2e0()
{
    DAT_145b0d384 = 0;
}
}   // namespace f4m_142aeb2e0

// @f4 0x142aeb2f0
namespace f4m_142aeb2f0 {
void FUN_142bfcb50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb2f0()
{
    FUN_142936bcc(FUN_142bfcb50);
}
}   // namespace f4m_142aeb2f0

// @f4 0x142aeb300
namespace f4m_142aeb300 {
void FUN_142bfcb60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb300()
{
    FUN_142936bcc(FUN_142bfcb60);
}
}   // namespace f4m_142aeb300

// @f4 0x142aeb310
namespace f4m_142aeb310 {
void FUN_142bfcb90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb310()
{
    FUN_142936bcc(FUN_142bfcb90);
}
}   // namespace f4m_142aeb310

// @f4 0x142aeb320
namespace f4m_142aeb320 {
void FUN_142bfcbc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb320()
{
    FUN_142936bcc(FUN_142bfcbc0);
}
}   // namespace f4m_142aeb320

// @f4 0x142aeb330
namespace f4m_142aeb330 {
extern void *volatile DAT_145b0d390;
extern volatile uint32_t DAT_145b0d394;
extern char DAT_145b0d398;
extern char DAT_145b0d3a8;
extern char DAT_145b0d3b0;
extern char DAT_145b0d3c0;
extern char DAT_145b0d3c8;
extern char DAT_145b0d3d8;
extern bool DAT_145b0d3e0;
extern char DAT_142bfcbd0;

void FUN_141b10fd0(void *object);
void FUN_141b10d00(void *object);
void FUN_142936bcc(void *object);

// src: reasoned name: initializes a group of global engine objects.
void FUN_142aeb330() {
  DAT_145b0d394 = 0;
  (void)DAT_145b0d390;
  FUN_141b10fd0(&DAT_145b0d398);
  FUN_141b10d00(&DAT_145b0d3a8);
  FUN_141b10fd0(&DAT_145b0d3b0);
  FUN_141b10d00(&DAT_145b0d3c0);
  FUN_141b10fd0(&DAT_145b0d3c8);
  FUN_141b10d00(&DAT_145b0d3d8);
  DAT_145b0d3e0 = false;
  FUN_142936bcc(&DAT_142bfcbd0);
}
}   // namespace f4m_142aeb330

// @f4 0x142aeb3b0
namespace f4m_142aeb3b0 {
extern uint32_t DAT_145b0d304;

void FUN_142aeb3b0()
{
    DAT_145b0d304 = 0;
}
}   // namespace f4m_142aeb3b0

// @f4 0x142aeb3c0
namespace f4m_142aeb3c0 {
extern unsigned char DAT_145b0d480[];
void FUN_141b10910(void*);

void FUN_142aeb3c0()
{
    FUN_141b10910(DAT_145b0d480);
}
}   // namespace f4m_142aeb3c0

// @f4 0x142aeb3d0
namespace f4m_142aeb3d0 {
extern unsigned char DAT_142e09128[];
extern void* DAT_145b0d220;
void FUN_141aee4b0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfcbe0();

void FUN_142aeb3d0()
{
    FUN_141aee4b0(&DAT_145b0d220);
    DAT_145b0d220 = DAT_142e09128;
    FUN_142936bcc(FUN_142bfcbe0);
}
}   // namespace f4m_142aeb3d0

// @f4 0x142aeb400
namespace f4m_142aeb400 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145b0d2a0;
extern float DAT_145c08da8;
extern float DAT_145b0d2a4;
extern float DAT_145b0d2a8;
void FUN_142bfcbf0();
void FUN_142936bcc(void*);

void FUN_142aeb400()
{
	float v0 = DAT_145c08da4;
	DAT_145b0d2a0 = DAT_145c08da0;
	float v1 = DAT_145c08da8;
	DAT_145b0d2a4 = v0;
	DAT_145b0d2a8 = v1;
	FUN_142936bcc(FUN_142bfcbf0);
}
}   // namespace f4m_142aeb400

// @f4 0x142aeb440
namespace f4m_142aeb440 {
extern uint32_t DAT_145b0d404;

void FUN_142aeb440()
{
    DAT_145b0d404 = 0;
}
}   // namespace f4m_142aeb440

// @f4 0x142aeb450
namespace f4m_142aeb450 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145b0d288[];
extern unsigned char DAT_145b0d298[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfcc80();

void FUN_142aeb450()
{
    FUN_141b10fd0(DAT_145b0d288);
    FUN_141b10d00(DAT_145b0d298);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145b0d288;
        FUN_141b10d50(DAT_145b0d298, &tmp, 0x40 - 0x30, 0x40);
    }
    FUN_142936bcc(FUN_142bfcc80);
}
}   // namespace f4m_142aeb450

// @f4 0x142aeb4b0
namespace f4m_142aeb4b0 {
extern unsigned char DAT_145b0d280[];
void FUN_141b10910(void*);

void FUN_142aeb4b0()
{
    FUN_141b10910(DAT_145b0d280);
}
}   // namespace f4m_142aeb4b0

// @f4 0x142aeb4c0
namespace f4m_142aeb4c0 {
void FUN_142bfcc90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb4c0()
{
    FUN_142936bcc(FUN_142bfcc90);
}
}   // namespace f4m_142aeb4c0

// @f4 0x142aeb4d0
namespace f4m_142aeb4d0 {
void FUN_142bfccc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aeb4d0()
{
    FUN_142936bcc(FUN_142bfccc0);
}
}   // namespace f4m_142aeb4d0

// @f4 0x142aeb4e0
namespace f4m_142aeb4e0 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb4e0;

struct Entry_142aeb4e0 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0 : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10
};

void FUN_141b10470(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t DAT_145b0d5e8[];
extern Entry_142aeb4e0 DAT_145b0d5f8;
extern uint32_t DAT_145b0d618;
extern uint32_t DAT_145b0d61c;

void FUN_142aeb4e0()
{
    if (!(DAT_145b0d61c & 1)) {
        DAT_145b0d61c |= 1;
        uint32_t identifier;
        FUN_141b10470(&identifier, "BSDelayEffect", 0, 0);
        DAT_145b0d618 = identifier;
    }
    DAT_145b0d5f8.unk00 = DAT_145b0d5e8;
    DAT_145b0d5f8.unk08 = DAT_145b0d618;
    HeapAllocatorFunctor_142aeb4e0 allocator(&DAT_145b0d590);
    uint32_t capacity = DAT_145b0d590.capacity;
    uint32_t index = DAT_145b0d590.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb4e0** slot = (Entry_142aeb4e0**)DAT_145b0d590.data + index;
        if (slot)
            *slot = &DAT_145b0d5f8;
    }
}
}   // namespace f4m_142aeb4e0

// @f4 0x142aeb590
namespace f4m_142aeb590 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb590;

struct Entry_142aeb590 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0;

struct EntryArrayView_142aeb590 : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void FUN_141b10470(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t DAT_145b0d5a8[];
extern Entry_142aeb590 DAT_145b0d5b8;
extern uint32_t DAT_145b0d608;
extern uint32_t DAT_145b0d60c;

void FUN_142aeb590()
{
    if (!(DAT_145b0d60c & 1)) {
        DAT_145b0d60c |= 1;
        uint32_t identifier;
        FUN_141b10470(&identifier, "BSOverdrive", 0, 0);
        DAT_145b0d608 = identifier;
    }
    EntryArrayView_142aeb590& entries = (EntryArrayView_142aeb590&)DAT_145b0d590;
    DAT_145b0d5b8.unk00 = DAT_145b0d5a8;
    DAT_145b0d5b8.unk08 = DAT_145b0d608;
    HeapAllocatorFunctor_142aeb590 allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb590** slot = (Entry_142aeb590**)entries.data + index;
        if (slot)
            *slot = &DAT_145b0d5b8;
    }
}
}   // namespace f4m_142aeb590

// @f4 0x142aeb640
namespace f4m_142aeb640 {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor_142aeb640;

struct Entry_142aeb640 {
    void* unk00;
    uint32_t unk08;
};

class EntryArray_142aeb4e0;

struct EntryArrayView_142aeb640 : BSTArrayHeapAllocator {
    BSTArrayBase base;    // 0x10
};

void FUN_141b10470(uint32_t* result, const char* name, uint32_t seed, uint32_t hash);

extern EntryArray_142aeb4e0 DAT_145b0d590;
extern uint8_t DAT_145b0d5c8[];
extern Entry_142aeb640 DAT_145b0d5d8;
extern uint32_t DAT_145b0d610;
extern uint32_t DAT_145b0d614;

void FUN_142aeb640()
{
    if (!(DAT_145b0d614 & 1)) {
        DAT_145b0d614 |= 1;
        uint32_t identifier;
        FUN_141b10470(&identifier, "BSStateVariableFilter", 0, 0);
        DAT_145b0d610 = identifier;
    }
    EntryArrayView_142aeb640& entries = (EntryArrayView_142aeb640&)DAT_145b0d590;
    DAT_145b0d5d8.unk00 = DAT_145b0d5c8;
    DAT_145b0d5d8.unk08 = DAT_145b0d610;
    HeapAllocatorFunctor_142aeb640 allocator(&entries);
    uint32_t capacity = entries.capacity;
    uint32_t index = entries.base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX) {
        Entry_142aeb640** slot = (Entry_142aeb640**)entries.data + index;
        if (slot)
            *slot = &DAT_145b0d5d8;
    }
}
}   // namespace f4m_142aeb640

// @f4 0x142aeb6f0
namespace f4m_142aeb6f0 {
extern unsigned char DAT_145b0d590[];
extern unsigned char DAT_145b0d5a0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bfcd00();

void FUN_142aeb6f0()
{
    FUN_141b10fd0(DAT_145b0d590);
    FUN_141b10d00(DAT_145b0d5a0);
    FUN_142936bcc(FUN_142bfcd00);
}
}   // namespace f4m_142aeb6f0

// @f4 0x142aeb720
namespace f4m_142aeb720 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSDelayEffectParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* FUN_1402cb120();
bool FUN_141aecc90(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void FUN_141aedb80(AudioEffectFactoryTable* table);
void FUN_141b10470(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = FUN_1402cb120()->factories;
        uint32_t keyHash;
        FUN_141b107a0(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!FUN_141aecc90(&factories, factories.entries, hash, key, &factory, result)) {
            FUN_141aedb80(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSDelayEffectParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration DAT_145b0d5f0;
extern uint32_t DAT_145b0d618;
extern uint32_t DAT_145b0d61c;

void DAT_142bfcd60();
void FUN_142936bcc(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d61c & 1) == 0) {
        DAT_145b0d61c |= 1;
        FUN_141b10470(&result, "BSDelayEffect", 0, 0);
        return DAT_145b0d618 = result;
    }
    return DAT_145b0d618;
}

// src: reasoned from registration of the BSDelayEffect creator
void InitializeDelayEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&DAT_145b0d5f0) DelayEffectRegistration(key, result);
    }
    return FUN_142936bcc(DAT_142bfcd60);
}
}   // namespace f4m_142aeb720

// @f4 0x142aeb830
namespace f4m_142aeb830 {
class BSFixedString;

extern BSFixedString DAT_145b0d5e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfcd70();

// src: The initializer's string literal supplies the name.
void InitializeBSDelayEffectFixedString()
{
    FUN_141b41d40(&DAT_145b0d5e8, "BSDelayEffect");
    FUN_142936bcc(FUN_142bfcd70);
}
}   // namespace f4m_142aeb830

// @f4 0x142aeb860
namespace f4m_142aeb860 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSOverdriveParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* FUN_1402cb120();
bool FUN_141aecc90(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void FUN_141aedb80(AudioEffectFactoryTable* table);
void FUN_141b10470(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = FUN_1402cb120()->factories;
        uint32_t keyHash;
        FUN_141b107a0(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!FUN_141aecc90(&factories, factories.entries, hash, key, &factory, result)) {
            FUN_141aedb80(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSOverdriveParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration DAT_145b0d5b0;
extern uint32_t DAT_145b0d608;
extern uint32_t DAT_145b0d60c;

void DAT_142bfcd80();
void FUN_142936bcc(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d60c & 1) == 0) {
        DAT_145b0d60c |= 1;
        FUN_141b10470(&result, "BSOverdrive", 0, 0);
        return DAT_145b0d608 = result;
    }
    return DAT_145b0d608;
}

// src: reasoned from registration of the BSOverdrive creator
void InitializeOverdriveEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&DAT_145b0d5b0) DelayEffectRegistration(key, result);
    }
    return FUN_142936bcc(DAT_142bfcd80);
}
}   // namespace f4m_142aeb860

// @f4 0x142aeb970
namespace f4m_142aeb970 {
class BSFixedString;

extern BSFixedString DAT_145b0d5a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfcd90();

// src: The initializer's string literal supplies the name.
void InitializeBSOverdriveFixedString()
{
    FUN_141b41d40(&DAT_145b0d5a8, "BSOverdrive");
    FUN_142936bcc(FUN_142bfcd90);
}
}   // namespace f4m_142aeb970

// @f4 0x142aeb9a0
namespace f4m_142aeb9a0 {
class BSIAudioEffectParameters;
namespace BSAudioEffects {
class BSStateVariableFilterParams;
}

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

template <class Creator, class Manager>
class AutoRegisterFactory;

// src: RTTI
template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager;

typedef BSTCreateFactoryManager<uint32_t, BSIAudioEffectParameters, 3> AudioEffectFactoryManager;

// src: reasoned from the key, factory pointer and linked entries
struct AudioEffectFactoryEntry {
    uint32_t key;
    void* factory;
    AudioEffectFactoryEntry* next;
};

struct AudioEffectFactoryTable {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const AudioEffectFactoryEntry* sentinel;
    AudioEffectFactoryEntry initialEntries[8];
    AudioEffectFactoryEntry* entries;
};

template <class Key, class Effect, unsigned int InitialSizeBits>
class BSTCreateFactoryManager {
public:
    BSSpinLock lock;
    AudioEffectFactoryTable factories;
};

AudioEffectFactoryManager* FUN_1402cb120();
bool FUN_141aecc90(AudioEffectFactoryTable* table, AudioEffectFactoryEntry* entries, uint32_t hash,
                   const uint32_t& key, const void* factory, uint32_t& result);
void FUN_141aedb80(AudioEffectFactoryTable* table);
void FUN_141b10470(uint32_t* hash, const char* name, uint32_t length, uint32_t seed);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

template <class Creator, class Manager>
class AutoRegisterFactory {
public:
    AutoRegisterFactory(const uint32_t& key, uint32_t& result) throw()
    {
        AutoRegisterFactory* factory = this;
        AudioEffectFactoryTable& factories = FUN_1402cb120()->factories;
        uint32_t keyHash;
        FUN_141b107a0(&keyHash, key, 0);
        const uint32_t hash = keyHash;

        while (!FUN_141aecc90(&factories, factories.entries, hash, key, &factory, result)) {
            FUN_141aedb80(&factories);
        }
    }

    virtual ~AutoRegisterFactory();
    virtual BSIAudioEffectParameters* Create();
    virtual void Destroy(BSIAudioEffectParameters* effect);
};

// src: RTTI
template <class Effect, class Manager>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager> {
    AutoRegisterCreator(const uint32_t& key, uint32_t& result) throw()
        : AutoRegisterFactory<BSTDerivedCreator<Effect, BSIAudioEffectParameters>, Manager>(key, result)
    {
    }

    virtual ~AutoRegisterCreator();
};

typedef AutoRegisterCreator<BSAudioEffects::BSStateVariableFilterParams, AudioEffectFactoryManager> DelayEffectRegistration;

extern DelayEffectRegistration DAT_145b0d5d0;
extern uint32_t DAT_145b0d610;
extern uint32_t DAT_145b0d614;

void DAT_142bfcda0();
void FUN_142936bcc(void (*cleanup)());

inline uint32_t GetDelayEffectKey(uint32_t& result)
{
    if ((DAT_145b0d614 & 1) == 0) {
        DAT_145b0d614 |= 1;
        FUN_141b10470(&result, "BSStateVariableFilter", 0, 0);
        return DAT_145b0d610 = result;
    }
    return DAT_145b0d610;
}

// src: reasoned from registration of the BSStateVariableFilter creator
void InitializeStateVariableFilterEffectFactory()
{
    {
        uint32_t result;
        const uint32_t key = GetDelayEffectKey(result);
        new (&DAT_145b0d5d0) DelayEffectRegistration(key, result);
    }
    return FUN_142936bcc(DAT_142bfcda0);
}
}   // namespace f4m_142aeb9a0

// @f4 0x142aebab0
namespace f4m_142aebab0 {
class BSFixedString;

extern BSFixedString DAT_145b0d5c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfcdb0();

// src: The initializer's string literal supplies the name.
void InitializeBSStateVariableFilterFixedString()
{
    FUN_141b41d40(&DAT_145b0d5c8, "BSStateVariableFilter");
    FUN_142936bcc(FUN_142bfcdb0);
}
}   // namespace f4m_142aebab0

// @f4 0x142aebae0
namespace f4m_142aebae0 {
extern float DAT_142c52e94;
extern float DAT_142c48d60;
extern float DAT_145b0d620;

// Stores 1 / ln of the constant at 0x142c52e94.
void FUN_142aebae0()
{
    DAT_145b0d620 = DAT_142c48d60 / logf(DAT_142c52e94);
}
}   // namespace f4m_142aebae0

// @f4 0x142aebb60
namespace f4m_142aebb60 {
extern float DAT_145b0d694;
extern float DAT_145b0d658;

// Derives one global setting from another at startup.
void FUN_142aebb60()
{
    DAT_145b0d658 = DAT_145b0d694 * 10.0f;
}
}   // namespace f4m_142aebb60

// @f4 0x142aebb80
namespace f4m_142aebb80 {
extern float DAT_145b0d694;
extern float DAT_145b0d63c;

// Derives one global setting from another at startup.
void FUN_142aebb80()
{
    DAT_145b0d63c = DAT_145b0d694 * 120.0f;
}
}   // namespace f4m_142aebb80

// @f4 0x142aebba0
namespace f4m_142aebba0 {
extern float DAT_145b0d694;
extern float DAT_145b0d670;

// Derives one global setting from another at startup.
void FUN_142aebba0()
{
    DAT_145b0d670 = DAT_145b0d694 * 135.0f;
}
}   // namespace f4m_142aebba0

// @f4 0x142aebbc0
namespace f4m_142aebbc0 {
extern float DAT_145b0d694;
extern float DAT_145b0d674;

// Derives one global setting from another at startup.
void FUN_142aebbc0()
{
    DAT_145b0d674 = DAT_145b0d694 * 150.0f;
}
}   // namespace f4m_142aebbc0

// @f4 0x142aebbe0
namespace f4m_142aebbe0 {
extern float DAT_145b0d694;
extern float DAT_145b0d64c;

// Derives one global setting from another at startup.
void FUN_142aebbe0()
{
    DAT_145b0d64c = DAT_145b0d694 * 15.0f;
}
}   // namespace f4m_142aebbe0

// @f4 0x142aebc00
namespace f4m_142aebc00 {
extern float DAT_145b0d694;
extern float DAT_145b0d650;

// Derives one global setting from another at startup.
void FUN_142aebc00()
{
    DAT_145b0d650 = DAT_145b0d694 * 180.0f;
}
}   // namespace f4m_142aebc00

// @f4 0x142aebc20
namespace f4m_142aebc20 {
extern float DAT_1438423f8;
extern float DAT_145b0d694;

void FUN_142aebc20()
{
    DAT_145b0d694 = DAT_1438423f8;
}
}   // namespace f4m_142aebc20

// @f4 0x142aebc40
namespace f4m_142aebc40 {
extern float DAT_145b0d694;
extern float DAT_145b0d654;

// Derives one global setting from another at startup.
void FUN_142aebc40()
{
    DAT_145b0d654 = DAT_145b0d694 * 270.0f;
}
}   // namespace f4m_142aebc40

// @f4 0x142aebc60
namespace f4m_142aebc60 {
extern float DAT_145b0d694;
extern float DAT_145b0d634;

// Derives one global setting from another at startup.
void FUN_142aebc60()
{
    DAT_145b0d634 = DAT_145b0d694 * 30.0f;
}
}   // namespace f4m_142aebc60

// @f4 0x142aebc80
namespace f4m_142aebc80 {
extern float DAT_145b0d694;
extern float DAT_145b0d668;

// Derives one global setting from another at startup.
void FUN_142aebc80()
{
    DAT_145b0d668 = DAT_145b0d694 * 360.0f;
}
}   // namespace f4m_142aebc80

// @f4 0x142aebca0
namespace f4m_142aebca0 {
extern float DAT_145b0d694;
extern float DAT_145b0d640;

// Derives one global setting from another at startup.
void FUN_142aebca0()
{
    DAT_145b0d640 = DAT_145b0d694 * 45.0f;
}
}   // namespace f4m_142aebca0

// @f4 0x142aebcc0
namespace f4m_142aebcc0 {
extern float DAT_145b0d694;
extern float DAT_145b0d638;

// Derives one global setting from another at startup.
void FUN_142aebcc0()
{
    DAT_145b0d638 = DAT_145b0d694 * 5.0f;
}
}   // namespace f4m_142aebcc0

// @f4 0x142aebce0
namespace f4m_142aebce0 {
extern float DAT_145b0d694;
extern float DAT_145b0d648;

// Derives one global setting from another at startup.
void FUN_142aebce0()
{
    DAT_145b0d648 = DAT_145b0d694 * 60.0f;
}
}   // namespace f4m_142aebce0

// @f4 0x142aebd00
namespace f4m_142aebd00 {
extern float DAT_145b0d694;
extern float DAT_145b0d66c;

// Derives one global setting from another at startup.
void FUN_142aebd00()
{
    DAT_145b0d66c = DAT_145b0d694 * 75.0f;
}
}   // namespace f4m_142aebd00

// @f4 0x142aebd20
namespace f4m_142aebd20 {
extern float DAT_145b0d694;
extern float DAT_145b0d65c;

void FUN_142aebd20() {
    DAT_145b0d65c = DAT_145b0d694 * 90.0f;
}
}   // namespace f4m_142aebd20

// @f4 0x142aebd90
namespace f4m_142aebd90 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_145b0d698;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bfcdf0();

// Dynamic initializer: interns "NullAudio" into the global string and registers its release at exit.
void FUN_142aebd90()
{
    FUN_141b41d40(&DAT_145b0d698, "NullAudio");
    FUN_142936bcc(DAT_142bfcdf0);
}
}   // namespace f4m_142aebd90

// @f4 0x142aebdc0
namespace f4m_142aebdc0 {
struct GlobalObject;
extern GlobalObject DAT_1438428f8;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bfce00();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aebdc0()
{
    FUN_141b10d00(&DAT_1438428f8);
    return FUN_142936bcc(FUN_142bfce00);
}
}   // namespace f4m_142aebdc0

// @f4 0x142aebde0
namespace f4m_142aebde0 {
struct GlobalObject;
extern GlobalObject DAT_143842988;
void FUN_141b10d00(GlobalObject* object);
void FUN_142bfce60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aebde0()
{
    FUN_141b10d00(&DAT_143842988);
    return FUN_142936bcc(FUN_142bfce60);
}
}   // namespace f4m_142aebde0

// @f4 0x142aebe00
namespace f4m_142aebe00 {
extern uint32_t DAT_145b0d6bc;

void FUN_142aebe00()
{
    DAT_145b0d6bc = 0;
}
}   // namespace f4m_142aebe00

// @f4 0x142aebe10
namespace f4m_142aebe10 {
extern char DAT_143842460[0x1f0];
extern __declspec(align(16)) char DAT_143842650[0x5e];
extern const __declspec(align(16)) char DAT_142e099e0[0x5e];
extern char DAT_1438426ae[0x1a2];
extern uint64_t DAT_143842850;
extern uint32_t DAT_143842858;
extern uint32_t DAT_14384285c;
extern uint32_t DAT_143842860;
extern uint32_t DAT_143842864;
extern uint32_t DAT_143842868;

void FUN_142aebe10()
{
    memset(DAT_143842460, 0, sizeof(DAT_143842460));
    memcpy(DAT_143842650, DAT_142e099e0, sizeof(DAT_143842650));
    memset(DAT_1438426ae, 0, sizeof(DAT_1438426ae));
    DAT_143842850 = 1;
    DAT_143842858 = 0x3f;
    DAT_14384285c = 1;
    DAT_143842860 = 1;
    DAT_143842864 = 1;
    DAT_143842868 = 1;
}
}   // namespace f4m_142aebe10

// @f4 0x142aebef0
namespace f4m_142aebef0 {
class BSFixedString;

extern BSFixedString DAT_145b0d6b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfcec0();

// src: The initializer's string literal supplies the name.
void InitializeXAudio2FixedString()
{
    FUN_141b41d40(&DAT_145b0d6b0, "XAudio2");
    FUN_142936bcc(FUN_142bfcec0);
}
}   // namespace f4m_142aebef0

// @f4 0x142aebf20
namespace f4m_142aebf20 {
void FUN_142bfced0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aebf20()
{
    FUN_142936bcc(FUN_142bfced0);
}
}   // namespace f4m_142aebf20

// @f4 0x142aebf30
namespace f4m_142aebf30 {
void FUN_142bfcef0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aebf30()
{
    FUN_142936bcc(FUN_142bfcef0);
}
}   // namespace f4m_142aebf30

// @f4 0x142aebf40
namespace f4m_142aebf40 {
namespace BSResource { struct ID { unsigned file; unsigned ext; unsigned dir; ID(const char* name) throw(); }; }
template <unsigned N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned capacity;
    union { void* pData; char local[N]; } data;
};
extern BSResource::ID DAT_145b0d6f0;
extern BSTSmallArrayHeapAllocator<36> DAT_143842d08;
extern BSTArrayBase DAT_143842d38;
// src: PC_PDB_2019 0x142aebf40
void FUN_142aebf40()
{
    new (&DAT_145b0d6f0) BSResource::ID(".fuz");
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<36> > f(&DAT_143842d08);
    unsigned idx = DAT_143842d38.AddUninitialized(f, DAT_143842d08.capacity & 0x7fffffff, 12);
    if (idx != 0xffffffff)
    {
        char* base = DAT_143842d08.data.local;
        if (!(DAT_143842d08.capacity & 0x80000000))
            base = (char*)DAT_143842d08.data.pData;
        BSResource::ID* e = (BSResource::ID*)(base + (unsigned __int64)idx * 12);
        if (e)
            *e = DAT_145b0d6f0;
    }
}
}   // namespace f4m_142aebf40

// @f4 0x142aebff0
namespace f4m_142aebff0 {
extern const char DAT_142d064d8[];
extern uint32_t DAT_143842d08;
extern uint64_t DAT_143842d10;
extern uint8_t DAT_143842d38[];
extern uint32_t DAT_145b0d700;
extern uint32_t DAT_145b0d704;
extern uint32_t DAT_145b0d708;
extern const void* const DAT_142e09e08;

extern "C" void* FUN_141b6f0e0(void* id, const char* name);
extern "C" uint32_t FUN_141b10d80(void* array, void* functor, uint32_t capacity, uint32_t itemSize);

struct MusExtAllocatorFunctor
{
    const void* vtable;
    void* allocator;
};

// src: PC_PDB_2019 0x142aebff0
void FUN_142aebff0()
{
    FUN_141b6f0e0(&DAT_145b0d700, DAT_142d064d8);

    uint32_t capacity = DAT_143842d08;
    MusExtAllocatorFunctor allocator;
    allocator.vtable = &DAT_142e09e08;
    allocator.allocator = &DAT_143842d08;

    uint32_t index = FUN_141b10d80(DAT_143842d38, &allocator, capacity & 0x7FFFFFFFu, 0xCu);
    if (index == 0xFFFFFFFFu)
        return;

    uint64_t* bufferPtr = &DAT_143842d10;
    uint64_t buffer = (uint64_t)bufferPtr;
    if ((DAT_143842d08 & 0x80000000u) == 0)
        buffer = DAT_143842d10;

    uint8_t* slot = (uint8_t*)buffer + (uint64_t)index * 12u;
    if (slot == nullptr)
        return;

    *(uint32_t*)slot = DAT_145b0d700;
    *(uint32_t*)(slot + 4) = DAT_145b0d704;
    *(uint32_t*)(slot + 8) = DAT_145b0d708;
}
}   // namespace f4m_142aebff0
