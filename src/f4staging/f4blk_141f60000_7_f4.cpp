// src/f4staging/f4blk_141f60000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f67130
namespace f4m_141f67130 {
// BSEventOnDeactivateModifier copy constructor (src: RTTI vtable names stored). Copies the
// event to send (id and payload).

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

static inline void AddReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old + 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
    }
}

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct hkRefPtr {
    hkReferencedObject* pntr;
    void operator=(const hkRefPtr& o)
    {
        hkReferencedObject* e = o.pntr;
        if (e)
            AddReference(e);
        if (pntr)
            RemoveReference(pntr);
        pntr = e;
    }
};

struct hkbEventProperty {
    int32_t id;          // +0x00
    hkRefPtr payload;    // +0x08
};

class hkbNode_FUN_1418bb5a0 {
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& o);
    virtual ~hkbNode_FUN_1418bb5a0();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0 {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_FUN_1418bb5a0(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSEventOnDeactivateModifier : public hkbModifier {
public:
    BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier& o);
    virtual ~BSEventOnDeactivateModifier();

    hkbEventProperty event;          // +0x58
};

BSEventOnDeactivateModifier::BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier& o)
    : hkbModifier(o)
{
    event.id = o.event.id;
    event.payload.pntr = 0;
    {
        hkReferencedObject* e = o.event.payload.pntr;
        if (e)
            AddReference(e);
        if (event.payload.pntr)
            RemoveReference(event.payload.pntr);
        event.payload.pntr = e;
    }
    flags.Or(3);
}
}   // namespace f4m_141f67130

// @f4 0x141f676b0
namespace f4m_141f676b0 {
// BSEventOnFalseToTrueModifier copy constructor (src: RTTI vtable names stored). Copies the
// three event slots (enable flag, test flag, event id and payload) and clears the
// per-slot "active last frame" flags.

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject();
    union {
        uint32_t memSizeAndRefCount;  // +0x08
        struct {
            uint16_t refCount;        // +0x08
            uint16_t memSize;         // +0x0a
        };
    };
};

static inline void AddReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old + 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
    }
}

static inline void RemoveReference(hkReferencedObject* obj)
{
    if (obj->memSize != 0) {
        uint32_t old;
        uint32_t next;
        do {
            old = obj->memSizeAndRefCount;
            next = ((old - 1) ^ old) & 0xffff ^ old;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->memSizeAndRefCount, next, old) != old);
        if ((uint16_t)next == 0)
            obj->DeleteThisReferencedObject();
    }
}

struct hkRefPtr {
    hkReferencedObject* pntr;
    void operator=(const hkRefPtr& o)
    {
        hkReferencedObject* e = o.pntr;
        if (e)
            AddReference(e);
        if (pntr)
            RemoveReference(pntr);
        pntr = e;
    }
};

struct hkbEventProperty {
    int32_t id;          // +0x00
    hkRefPtr payload;    // +0x08
};

class hkbNode_FUN_1418bb5a0 {
public:
    hkbNode_FUN_1418bb5a0(const hkbNode_FUN_1418bb5a0& o);
    virtual ~hkbNode_FUN_1418bb5a0();
    uint8_t unk08[0x28];
    struct Flags { uint64_t bits; void Or(uint64_t m) { bits |= m; } } flags; // +0x30
    uint8_t unk38[0x18];
};

class hkbModifier : public hkbNode_FUN_1418bb5a0 {
public:
    hkbModifier(const hkbModifier& o) : hkbNode_FUN_1418bb5a0(o) { enable = o.enable; }
    virtual ~hkbModifier();
    bool enable;         // +0x50
};

class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& o);
    virtual ~BSEventOnFalseToTrueModifier();

    bool enableEvent1;               // +0x58
    bool variableToTest1;            // +0x59
    hkbEventProperty eventToSend1;   // +0x60
    bool enableEvent2;               // +0x70
    bool variableToTest2;            // +0x71
    hkbEventProperty eventToSend2;   // +0x78
    bool enableEvent3;               // +0x88
    bool variableToTest3;            // +0x89
    hkbEventProperty eventToSend3;   // +0x90
    bool slot1ActivatedLastFrame;    // +0xa0
    bool slot2ActivatedLastFrame;    // +0xa1
    bool slot3ActivatedLastFrame;    // +0xa2
};

BSEventOnFalseToTrueModifier::BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier& o)
    : hkbModifier(o)
{
    enableEvent1 = o.enableEvent1;
    variableToTest1 = o.variableToTest1;
    eventToSend1.id = o.eventToSend1.id;
    eventToSend1.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend1.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend1.payload.pntr)
            RemoveReference(eventToSend1.payload.pntr);
        eventToSend1.payload.pntr = e;
    }    enableEvent2 = o.enableEvent2;
    variableToTest2 = o.variableToTest2;
    eventToSend2.id = o.eventToSend2.id;
    eventToSend2.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend2.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend2.payload.pntr)
            RemoveReference(eventToSend2.payload.pntr);
        eventToSend2.payload.pntr = e;
    }    enableEvent3 = o.enableEvent3;
    variableToTest3 = o.variableToTest3;
    eventToSend3.id = o.eventToSend3.id;
    eventToSend3.payload.pntr = 0;
    {
        hkReferencedObject* e = o.eventToSend3.payload.pntr;
        if (e)
            AddReference(e);
        if (eventToSend3.payload.pntr)
            RemoveReference(eventToSend3.payload.pntr);
        eventToSend3.payload.pntr = e;
    }    flags.Or(2);
    slot1ActivatedLastFrame = false;
    slot2ActivatedLastFrame = false;
    slot3ActivatedLastFrame = false;
}
}   // namespace f4m_141f676b0

// @f4 0x141f67dc0
namespace f4m_141f67dc0 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator DAT_14382a4d0;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&DAT_14382a4d0;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

struct hkVector4 {
    float x;
    float y;
    float z;
    float w;
};

class hkbModifier_FUN_14171ccb0 {
public:
    virtual ~hkbModifier_FUN_14171ccb0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
};

class BSIStateManagerModifier : public hkbModifier_FUN_14171ccb0 {
public:
    virtual ~BSIStateManagerModifier();
    hkArray<hkVector4> states;
    hkBaseObject tracker;
};

// src: RTTI (vtable name stored first)
BSIStateManagerModifier::~BSIStateManagerModifier()
{
}
}   // namespace f4m_141f67dc0

// @f4 0x141f67e80
namespace f4m_141f67e80 {
// Havok behavior: a state manager modifier is valid when it lists at least two states, each naming a set state
// machine node and a state that machine has.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4c8;

// src: Havok (class name)
struct hkContainerTempAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

// src: Havok (class name)
template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray() { clearAndDeallocate(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class T, unsigned N, class Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray()
    {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArray<T, Allocator>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

// src: Havok (class name)
class hkStringBuf {
public:
    hkStringBuf()
    {
        m_string.m_size = 1;
        m_string.m_data[0] = 0;
    }

    const char* cString() const { return m_string.m_data; }  // src: Havok

    // src: PC_PDB_2019 0x14175c1a0
    void printf(const char* format, ...);

    hkInplaceArray<char, 128, hkContainerTempAllocator> m_string;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b01e0
    hkStringPtr& operator=(const char* string);

    const char* m_stringAndFlag;  // src: Havok
};

// src: PC_PDB_2019 (class name)
class hkbCharacter;

// src: PC_PDB_2019 (class name)
class hkbStateMachine {
public:
    // src: PC_PDB_2019 0x14189bb90
    int getStateIndex(int stateId) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t m_type;  // src: Havok (the node type; 8 is a state machine)
};

extern const char DAT_142ea4fa0[];
extern const char DAT_142ea5030[];
extern const char DAT_142ea5070[];

// src: PC_PDB_2019 (class name)
class BSIStateManagerModifier {
public:
    // One managed state.  src: reasoned name
    struct StateData {
        hkbStateMachine* pStateMachine;  // src: reasoned name
        int stateID;                     // src: reasoned name
        int unk0C;
    };

    // src: PC_PDB_2019 0x141f67e80
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    StateData* stateData;  // src: reasoned name
    int numStates;         // src: reasoned name
};

// src: PC_PDB_2019 0x141f67e80
bool BSIStateManagerModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (numStates < 2) {
        errorString = DAT_142ea4fa0;
        return false;
    }

    bool valid = true;
    for (int i = 0; valid && i < numStates; i++) {
        valid = false;
        const hkbStateMachine* stateMachine = stateData[i].pStateMachine;
        if (!stateMachine) {
            hkStringBuf error;
            error.printf("State machine at array index %d is not set", i);
            errorString = error.cString();
        } else if (stateMachine->m_type != 8) {
            hkStringBuf error;
            error.printf(DAT_142ea5030, i);
            errorString = error.cString();
        } else if (stateMachine->getStateIndex(stateData[i].stateID) == -1) {
            hkStringBuf error;
            error.printf(DAT_142ea5070, i);
            errorString = error.cString();
        } else {
            valid = true;
        }
    }
    return valid;
}
}   // namespace f4m_141f67e80
