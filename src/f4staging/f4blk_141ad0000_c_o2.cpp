// src/f4staging/f4blk_141ad0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141adc130
namespace f4m_141adc130 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_141adc130(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_141adc130

// @f4 0x141adcae0
namespace f4m_141adcae0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_141adcae0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adcae0

// @f4 0x141adcb40
namespace f4m_141adcb40 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries_141adcb40(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    FUN_141b10d50(entries, callback, count, 0x4);
    return fields;
}
}   // namespace f4m_141adcb40

// @f4 0x141adcba0
namespace f4m_141adcba0 {
void FUN_141adb6f0(void* apThis);

void* FUN_141adcba0(void* apThis)
{
	FUN_141adb6f0(apThis);
	return apThis;
}
}   // namespace f4m_141adcba0

// @f4 0x141adcbc0
namespace f4m_141adcbc0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c62ea8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries_141adcbc0(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c62ea8, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_141adcbc0

// @f4 0x141adcde0
namespace f4m_141adcde0 {
extern "C" void FUN_141ca7bd0(void* self, uint32_t a, uint32_t b, uint8_t c);
extern "C" void* DAT_142e09198;
extern "C" void* DAT_142e09228;
extern "C" volatile long DAT_145b0d21c;

struct AudioLoadForPlaybackTask_141adcde0 {
    void* vtable;
    uint8_t unk08[0x58];
    void* field60;
};

extern "C" AudioLoadForPlaybackTask_141adcde0* FUN_141adcde0(AudioLoadForPlaybackTask_141adcde0* self, void* arg)
{
    uint32_t edx = 0;
    uint32_t eax = 4;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(arg) + 0xbe) > 0x80) {
        edx = eax;
    }
    FUN_141ca7bd0(self, edx, 0, 1);
    self->field60 = arg;
    self->vtable = &DAT_142e09198;
    _InterlockedIncrement(&DAT_145b0d21c);
    self->vtable = &DAT_142e09228;
    return self;
}
}   // namespace f4m_141adcde0

// @f4 0x141adce40
namespace f4m_141adce40 {
extern const unsigned char DAT_142e09198[];
extern const unsigned char DAT_142e09298[];
extern unsigned DAT_145b0d21c;

extern "C" void FUN_141ca7bd0(void* queuedFile, int priority, void* source, bool blocking);

// src: PDB 1.10.155
struct BSGameSound
{
    char pad[0xbe];
    unsigned char ucPriority;
};

// src: PDB 1.10.155
struct AudioLoadToCacheTask
{
    void* vftable;
    char pad[0x58];
    BSGameSound* pSound;
};

// AudioLoadToCacheTask::AudioLoadToCacheTask  // src: PDB 1.10.155
AudioLoadToCacheTask* FUN_141adce40(AudioLoadToCacheTask* thisTask, BSGameSound* apSound)
{
    int priority = 0;
    if (apSound->ucPriority > 0x80)
        priority = 4;
    FUN_141ca7bd0(thisTask, priority, nullptr, true);
    thisTask->pSound = apSound;
    thisTask->vftable = (void*)DAT_142e09198;
    _InterlockedIncrement((long*)&DAT_145b0d21c);
    thisTask->vftable = (void*)DAT_142e09298;
    return thisTask;
}
}   // namespace f4m_141adce40

// @f4 0x141adcea0
namespace f4m_141adcea0 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, long initialCount, long maximumCount,
                                                                  const char* name);

// The engine's thread wrapper.  src: RTTI
class BSThread {
public:
    // BSThread::BSThread  // src: PC_PDB_2019 0x141b15980
    BSThread();
    virtual ~BSThread();
    uint8_t pad008[0x48];  // src: reasoned (the base's fields)
};

// A Windows semaphore, created empty with a count of one.  src: PC_PDB_2019 (class name); body src: reasoned
class BSSemaphore {
public:
    BSSemaphore() : semaphore(CreateSemaphoreA(0, 0, 1, 0)) {}
    void* semaphore;
};

// The thread that runs the audio manager.  src: RTTI; fields src: PC_PDB_2019
class BSAudioManagerThread : public BSThread {
public:
    // src: PC_PDB_2019 0x141adcea0
    BSAudioManagerThread();

    BSSemaphore SuspendSema;
    BSSemaphore SuspendedSema;
    bool bExit;
    bool bSuspended;
    unsigned int iSleepTime;
};

BSAudioManagerThread::BSAudioManagerThread() : bExit(false), bSuspended(true), iSleepTime(1)
{
}
}   // namespace f4m_141adcea0

// @f4 0x141adcf00
namespace f4m_141adcf00 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_141aee4b0(ConstructedObject* object);

extern const char DAT_142e09128;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_141adcf00(ConstructedObject* object)
{
    FUN_141aee4b0(object);
    object->vtable = &DAT_142e09128;
    return object;
}
}   // namespace f4m_141adcf00
