// src/f4staging/f4blk_140f00000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f070d0
namespace f4m_140f070d0 {
void FUN_140f09430();

void FUN_140f070d0(void *object, uint8_t value) {
  *reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0x214) = value;
  if (value) {
    return;
  }
  FUN_140f09430();
}
}   // namespace f4m_140f070d0

// @f4 0x140f070f0
namespace f4m_140f070f0 {
// Reasoned: flips the flag at 0x214; turning it off runs FUN_140f09430.
struct FUN_140f070f0_Object
{
    void FUN_140f09430();
    void FUN_140f070f0();

    uint8_t unk000[0x214];
    bool    flag; // 0x214
};

void FUN_140f070f0_Object::FUN_140f070f0()
{
    flag = !flag;
    if (!flag)
        FUN_140f09430();
}
}   // namespace f4m_140f070f0

// @f4 0x140f07110
namespace f4m_140f07110 {
// Reasoned: flips the flag at 0x215.
struct FUN_140f07110_Object
{
    void FUN_140f07110();

    uint8_t unk000[0x215];
    bool    flag; // 0x215
};

void FUN_140f07110_Object::FUN_140f07110()
{
    flag = !flag;
}
}   // namespace f4m_140f07110

// @f4 0x140f07130
namespace f4m_140f07130 {
// Reasoned: flips the flag at 0x216.
struct FUN_140f07130_Object
{
    void FUN_140f07130();

    uint8_t unk000[0x216];
    bool    flag; // 0x216
};

void FUN_140f07130_Object::FUN_140f07130()
{
    flag = !flag;
}
}   // namespace f4m_140f07130

// @f4 0x140f07150
namespace f4m_140f07150 {
// src: PC_PDB_2019 0x140f07150

class Actor;
class HandleManager;
class AIProcess;

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& o) : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) { m_pObject = o.m_pObject; return *this; }
    operator T*() const { return m_pObject; }
};

typedef struct {
    void** m_vtable;
    volatile long m_refCount;
} ActorRef;

class Actor {
public:
    char m_pad00[0x10];
    unsigned int m_formFlags;
    char m_pad14[0x0c];
    ActorRef m_refObject;
    char m_pad30[0x2a0];
    unsigned int m_actorFlags;
    char m_pad2d4[0x2c];
    AIProcess* m_currentProcess;
};

static inline void releaseRefr(Actor* p) throw() {
    ActorRef* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(ActorRef*))rc->m_vtable[1])(rc);
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

class AIProcess {
public:
    void ResetTarget(Actor* p) throw();
};

typedef struct {
    ActorPtrHandle* m_data;
    char m_pad08[0x8];
    unsigned int m_size;
    ActorPtrHandle* begin() const { if (!m_size) return 0; return m_data; }
    ActorPtrHandle* end() const { if (!m_size) return 0; return m_data + m_size; }
} ActorHandleArray;

typedef struct { ActorPtrHandle* p; } ItBox;

class ProcessLists {
    char m_pad00[0x40];
    ActorHandleArray m_high;
    char m_pad58[0x536 - 0x58];
public:
    void UpdateHighListTargets();
};

// src: PC_PDB_2019 0x140f07150
void ProcessLists::UpdateHighListTargets()
{
    ItBox it = { m_high.begin() };
    ItBox* pit = &it;
    ActorPtrHandle* itEnd = m_high.end();
    for (; pit->p != itEnd; ++pit->p)
    {
        ActorPtrHandle hactor = *pit->p;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hactor, spactor);
        Actor* p = spactor;
        if (p)
        {
            AIProcess* ai = p->m_currentProcess;
            if (ai)
            {
                unsigned int flagsA = p->m_actorFlags;
                unsigned int flagsB = p->m_formFlags;
                if (!((unsigned char)(flagsA >> 9) & 1) &&
                    !((unsigned char)(flagsB >> 21) & 1) &&
                    ((unsigned char)(flagsA >> 1) & 1))
                    ai->ResetTarget(p);
            }
            releaseRefr(p);
        }
    }
}
}   // namespace f4m_140f07150
