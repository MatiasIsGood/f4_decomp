// src/f4staging/f4blk_141c60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141c6f2f0
namespace f4m_141c6f2f0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class NiPSysDragModifier : public NiObject {
public:
    // NiPSysDragModifier::NiPSysDragModifier  // src: modding community (Buffout 4 PDB)
    NiPSysDragModifier* FUN_141c6f9c0();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysDragModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().FUN_141b0efd0(0x50, 0, false);  // sizeof(NiPSysDragModifier)
    if (memory) {
        return static_cast<NiPSysDragModifier*>(memory)->FUN_141c6f9c0();
    }
    return 0;
}
}   // namespace f4m_141c6f2f0

// @f4 0x141c6fe70
namespace f4m_141c6fe70 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiPSysEmitterCtlrData : public NiObject {
public:
    NiPSysEmitterCtlrData() : field010(0), field018(0), field020(0), field024(0), field028(0), field030(0), field038(0), field03c(0) {}
    static NiObject* CreateObject();

    uint32_t field010;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    void* field018;  // src: reasoned (+0x18)
    uint32_t field020;  // src: reasoned (+0x20)
    uint8_t field024;  // src: reasoned (+0x24)
    uint8_t unk025;  // src: reasoned (not set by the constructor)
    uint8_t unk026;  // src: reasoned (not set by the constructor)
    uint8_t unk027;  // src: reasoned (not set by the constructor)
    uint32_t field028;  // src: reasoned (+0x28)
    uint32_t unk02c;  // src: reasoned (not set by the constructor)
    void* field030;  // src: reasoned (+0x30)
    uint32_t field038;  // src: reasoned (+0x38)
    uint8_t field03c;  // src: reasoned (+0x3c)
    uint8_t unk03d;  // src: reasoned (not set by the constructor)
    uint8_t unk03e;  // src: reasoned (not set by the constructor)
    uint8_t unk03f;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6fe70
NiObject* NiPSysEmitterCtlrData::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(NiPSysEmitterCtlrData), 0, false);
    if (memory) {
        return new (memory) NiPSysEmitterCtlrData;
    }
    return 0;
}
}   // namespace f4m_141c6fe70

// @f4 0x141c6ff40
namespace f4m_141c6ff40 {
// src: reasoned NiPSysEmitterCtlrData dtor
extern long DAT_145c08e70;
typedef void (*DeleteKeysFn)(void*);
extern DeleteKeysFn DAT_145c0b360[];
class NiRefObject {
public:
  virtual ~NiRefObject() { _InterlockedDecrement(&DAT_145c08e70); }
  unsigned int m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
  virtual ~NiObject() {}
};
class NiPSysEmitterCtlrData : public NiObject {
public:
  virtual ~NiPSysEmitterCtlrData();
  unsigned int m_uiNumBirthRateKeys;
  void* m_pkBirthRateKeys;
  int m_eBirthRateKeyType;
  unsigned char m_ucBirthRateSize;
  unsigned int m_uiNumEmitterActiveKeys;
  void* m_pkEmitterActiveKeys;
  int m_eEmitterActiveKeyType;
  unsigned char m_ucEmitterActiveSize;
};
NiPSysEmitterCtlrData::~NiPSysEmitterCtlrData()
{
  if (m_pkBirthRateKeys)
    DAT_145c0b360[m_eBirthRateKeyType](m_pkBirthRateKeys);
  if (m_pkEmitterActiveKeys)
    DAT_145c0b360[30 + m_eEmitterActiveKeyType](m_pkEmitterActiveKeys);
}
}   // namespace f4m_141c6ff40
