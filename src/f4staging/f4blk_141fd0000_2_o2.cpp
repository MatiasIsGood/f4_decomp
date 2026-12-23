// src/f4staging/f4blk_141fd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141fd2710
namespace f4m_141fd2710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(DAT_145b02960));
    return threadMemory->m_allocator->allocate(numBytes);
}

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    hkReferencedObject()
    {
        m_memSizeAndRefCount = 0xffff0001;
    }

    void* operator new(size_t size) throw()
    {
        return hkMalloc(static_cast<int>(size));
    }

    unsigned int m_memSizeAndRefCount;
    unsigned char m_padding0C_10[0x10 - 0x0c];
};

struct hkManualSelectorGenerator_InternalState;

struct hkInternalStates
{
    hkManualSelectorGenerator_InternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject
{
public:
    hkbManualSelectorGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkInternalStates m_internalStates;
};

class hkbManualSelectorGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fd2710
hkReferencedObject* hkbManualSelectorGenerator::createInternalState()
{
    hkbManualSelectorGeneratorInternalState* state = new hkbManualSelectorGeneratorInternalState();
    return state;
}
}   // namespace f4m_141fd2710

// @f4 0x141fd2770
namespace f4m_141fd2770 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void getInternalState(hkbManualSelectorGeneratorInternalState &state) const;
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2770
void hkbManualSelectorGenerator::getInternalState(hkbManualSelectorGeneratorInternalState &state) const {
  state.m_currentGeneratorIndex = m_currentGeneratorIndex;
  state.m_generatorIndexAtActivate = m_generatorIndexAtActivate;
  state.m_activeTransitions = m_activeTransitions;
}
}   // namespace f4m_141fd2770

// @f4 0x141fd2900
namespace f4m_141fd2900 {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void setInternalState(const hkbManualSelectorGeneratorInternalState &state);
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2900
void hkbManualSelectorGenerator::setInternalState(
    const hkbManualSelectorGeneratorInternalState &state) {
  m_currentGeneratorIndex = state.m_currentGeneratorIndex;
  m_generatorIndexAtActivate = state.m_generatorIndexAtActivate;
  m_activeTransitions = state.m_activeTransitions;
}
}   // namespace f4m_141fd2900

// @f4 0x141fd2ab0
namespace f4m_141fd2ab0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fd2ab0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd2ab0

// @f4 0x141fd2ae0
namespace f4m_141fd2ae0 {
// src: PC_PDB_2019 0x141fd2ae0 hkbManualSelectorTransitionEffectInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
class hkMemoryAllocator {
public:
  virtual void v0();
  virtual void* blockAlloc(int numBytes);
};
class hkbManualSelectorTransitionEffectInternalState {
public:
  virtual ~hkbManualSelectorTransitionEffectInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbManualSelectorTransitionEffectInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbManualSelectorTransitionEffectInternalState* FUN_141fd2ae0()
{
  char* tls = (char*)TlsGetValue(DAT_145b02960);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbManualSelectorTransitionEffectInternalState* r = 0;
  if (p) r = new (p) hkbManualSelectorTransitionEffectInternalState();
  return r;
}
}   // namespace f4m_141fd2ae0

// @f4 0x141fd2b30
namespace f4m_141fd2b30 {
// src: REASONED 0x141fd2b30
//
// Copies one byte of the source object's state out into the caller's record.
// Neither layout is modelled here, so the two bytes are reached by their offsets.

void FUN_141fd2b30(void* apSource, void* apDest)
{
	unsigned char uValue = *(unsigned char*)((char*)apSource + 0xc8);
	*(unsigned char*)((char*)apDest + 0x10) = uValue;
}
}   // namespace f4m_141fd2b30

// @f4 0x141fd2b50
namespace f4m_141fd2b50 {
struct Source_141fd2b50
{
    uint8_t unk00[0x10];
    uint8_t value;      
};

struct Dest_141fd2b50
{
    uint8_t unk00[0xc8];
    uint8_t value;      
};

void FUN_141fd2b50(Dest_141fd2b50* dest, Source_141fd2b50* source)
{
    dest->value = source->value;
}
}   // namespace f4m_141fd2b50

// @f4 0x141fd2b60
namespace f4m_141fd2b60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char DAT_142e58f10[];

Object* FUN_141fd2b60(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e58f10;
    return apArg1;
}
}   // namespace f4m_141fd2b60

// @f4 0x141fd2b80
namespace f4m_141fd2b80 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141fd2b80(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141fd2b80
