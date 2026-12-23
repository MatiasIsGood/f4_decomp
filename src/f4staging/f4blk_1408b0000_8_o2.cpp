// src/f4staging/f4blk_1408b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1408b8b10
namespace f4m_1408b8b10 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1408b8a30(void*);

void FUN_1408b8b10(Object* apArg1)
{
    FUN_1408b8a30(&apArg1->md0);
}
}   // namespace f4m_1408b8b10

// @f4 0x1408b8b20
namespace f4m_1408b8b20 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1408b8a30(void*);

void FUN_1408b8b20(Object* apArg1)
{
    FUN_1408b8a30(&apArg1->m98);
}
}   // namespace f4m_1408b8b20

// @f4 0x1408b8b30
namespace f4m_1408b8b30 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1408b8a30(void*);

void FUN_1408b8b30(Object* apArg1)
{
    FUN_1408b8a30(&apArg1->m78);
}
}   // namespace f4m_1408b8b30

// @f4 0x1408b8b40
namespace f4m_1408b8b40 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1408b8a30(void*);

void FUN_1408b8b40(Object* apArg1)
{
    FUN_1408b8a30(&apArg1->m40);
}
}   // namespace f4m_1408b8b40

// @f4 0x1408b8b50
namespace f4m_1408b8b50 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_1408b8b50(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_1408b8b50

// @f4 0x1408b8b60
namespace f4m_1408b8b60 {
void FUN_141b11be0();

void FUN_1408b8b60(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_1408b8b60

// @f4 0x1408b8b70
namespace f4m_1408b8b70 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1408b8b70(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1408b8b70(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8b70

// @f4 0x1408b8b90
namespace f4m_1408b8b90 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1408b8b90(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1408b8b90(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8b90

// @f4 0x1408b8bb0
namespace f4m_1408b8bb0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1408b8bb0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1408b8bb0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1408b8bb0

// @f4 0x1408b8bd0
namespace f4m_1408b8bd0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatCoverSearchDebugData : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1408b8bd0
void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_1408b8bd0

// @f4 0x1408b8ca0
namespace f4m_1408b8ca0 {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void FUN_1408b8ca0(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace f4m_1408b8ca0

// @f4 0x1408b8cd0
namespace f4m_1408b8cd0 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_1408b8cd0(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8cd0

// @f4 0x1408b8d00
namespace f4m_1408b8d00 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_1408b8d00(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d00

// @f4 0x1408b8d30
namespace f4m_1408b8d30 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_1408b8d30(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d30

// @f4 0x1408b8d60
namespace f4m_1408b8d60 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void FUN_1408b8d60(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace f4m_1408b8d60

// @f4 0x1408b8db0
namespace f4m_1408b8db0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce38;
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce78;
extern uint32_t DAT_145a5ce7c;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1408b8db0()
{
    if ((DAT_145a5ce7c & 1) == 0) {
        DAT_145a5ce7c |= 1;
        if ((DAT_145a5ce3c & 1) == 0) {
            DAT_145a5ce3c |= 1;
            DAT_145a5ce38 = FUN_14108a550("CoveredPath");
        }
        uint32_t value = DAT_145a5ce38;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145a5ce78 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145a5ce78;
}
}   // namespace f4m_1408b8db0

// @f4 0x1408b8e60
namespace f4m_1408b8e60 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce38;
extern uint32_t DAT_145a5ce3c;
extern uint32_t DAT_145a5ce88;
extern uint32_t DAT_145a5ce8c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1408b8e60()
{
    if ((DAT_145a5ce8c & 1) == 0) {
        DAT_145a5ce8c |= 1;
        if ((DAT_145a5ce3c & 1) == 0) {
            DAT_145a5ce3c |= 1;
            DAT_145a5ce38 = FUN_14108a550("CoveredPath");
        }
        uint32_t value = DAT_145a5ce38;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145a5ce88 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145a5ce88;
}
}   // namespace f4m_1408b8e60

// @f4 0x1408b8f10
namespace f4m_1408b8f10 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145a5ce3c;
extern unsigned int DAT_145a5ce38;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145a5ce84;
extern unsigned int DAT_145a5ce80;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550("CoveredPath");
    }
    return DAT_145a5ce38;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_1408b8f10()
{
    if ((DAT_145a5ce84 & 1) == 0) {
        DAT_145a5ce84 |= 1;
        DAT_145a5ce80 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145a5ce80;
}
}   // namespace f4m_1408b8f10

// @f4 0x1408b8ff0
namespace f4m_1408b8ff0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145a5ce3c;
extern unsigned int DAT_145a5ce38;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145a5ce74;
extern unsigned int DAT_145a5ce70;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}

inline unsigned int SecondKey()
{
    if ((DAT_145a5ce3c & 1) == 0) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550("CoveredPath");
    }
    return DAT_145a5ce38;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_1408b8ff0()
{
    if ((DAT_145a5ce74 & 1) == 0) {
        DAT_145a5ce74 |= 1;
        DAT_145a5ce70 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145a5ce70;
}
}   // namespace f4m_1408b8ff0
