// src/f4staging/f4blk_1408a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"

// @f4 0x1408ab000
namespace f4m_1408ab000 {
void FUN_140d06e20(void*, void*, int, int);

void FUN_1408ab000(void* apArg1, void* apArg2)
{
    FUN_140d06e20(apArg2, apArg1, 2, 2);
}
}   // namespace f4m_1408ab000

// @f4 0x1408ab020
namespace f4m_1408ab020 {
class DataStream;

// Reads size bytes with the given alignment from the stream into the buffer.
void FUN_140d06e20(DataStream* stream, void* buffer, uint32_t size, uint32_t alignment);

// src: reasoned name (one instance of a typed read). Reads a 4-byte value from the stream.
void FUN_1408ab020(uint32_t* value, DataStream* stream)
{
    FUN_140d06e20(stream, value, 4, 4);
}
}   // namespace f4m_1408ab020

// @f4 0x1408ab040
namespace f4m_1408ab040 {
// src: reasoned name. An object with a uint16_t field at +0x0.
struct FieldHolder_u16_0 {
    uint16_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t FUN_1408ab040(const FieldHolder_u16_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408ab040

// @f4 0x1408ab050
namespace f4m_1408ab050 {
// src: reasoned name. An object with a uint32_t field at +0x0.
struct FieldHolder_u32_0 {
    uint32_t field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1408ab050(const FieldHolder_u32_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1408ab050

// @f4 0x1408ab060
namespace f4m_1408ab060 {
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Buffer_1408ab060 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void FUN_1408ab060(uint8_t* value, Buffer_1408ab060* self)
{
    uint32_t index = self->unk14;
    uint8_t byte = *value;
    ++index;
    if (index > self->capacity) {
        FUN_140d0a110(self, index);
    }
    self->data[self->unk14] = byte;
    self->unk14 = index;
}
}   // namespace f4m_1408ab060

// @f4 0x1408ab0b0
namespace f4m_1408ab0b0 {
extern "C" void FUN_140d0a110(void* self, uint32_t size);

struct Buffer_1408ab0b0 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void FUN_1408ab0b0(uint16_t* value, Buffer_1408ab0b0* self)
{
    uint32_t newSize = self->unk14 + 2;
    uint16_t v = *value;
    if (newSize > self->unk10) {
        FUN_140d0a110(self, newSize);
    }
    uint32_t pos = self->unk14;
    uint8_t* data = self->data;
    *reinterpret_cast<uint16_t*>(data + pos) = v;
    self->unk14 = newSize;
}
}   // namespace f4m_1408ab0b0

// @f4 0x1408ab100
namespace f4m_1408ab100 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1408ab100(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1408ab100

// @f4 0x1408ab200
namespace f4m_1408ab200 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408ab200(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408ab200

// @f4 0x1408ab250
namespace f4m_1408ab250 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408ab250 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408ab250 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408ab250* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408ab250* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408ab250(void* context, Entry1408ab250** item)
{
    EntryManager1408ab250* manager = DAT_1458cd0a0;
    Entry1408ab250* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408ab250

// @f4 0x1408ab2e0
namespace f4m_1408ab2e0 {
struct Node_1408ab2e0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408ab2e0* a_node, Node_1408ab2e0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408ab2e0
{
    Node_1408ab2e0* node;
};

uint32_t FUN_1408ab2e0(NodeRef_1408ab2e0* a_this, Node_1408ab2e0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408ab2e0

// @f4 0x1408ab350
namespace f4m_1408ab350 {
struct Node_1408ab350
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_1408ab350* a_node, Node_1408ab350* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_1408ab350
{
    Node_1408ab350* node;
};

uint32_t FUN_1408ab350(NodeRef_1408ab350* a_this, Node_1408ab350* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1408ab350

// @f4 0x1408ab3c0
namespace f4m_1408ab3c0 {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** DAT_145a5cf50;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle_145a5cf50(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        DAT_145a5cf50[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t FUN_1408ab3c0(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle_145a5cf50(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1408ab3c0

// @f4 0x1408ab420
namespace f4m_1408ab420 {
extern long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual void* DeleteThis(uint32_t flags);

    long refCount;
};

class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class CombatObjectSaveLoadManager;

template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

class CombatObject;

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    CombatObject() {}
};

class CombatPath : public CombatObject
{
public:
    CombatPath() : unk10(0), unk30(0)
    {
        unk20[0] = -3.402823466e+38F;
        unk20[1] = -3.402823466e+38F;
        unk20[2] = -3.402823466e+38F;
        unk20[3] = -3.402823466e+38F;
        unk38 = 0;
    }

    uint32_t unk10;
    void* unk18;
    float unk20[4];
    void* unk30;
    uint32_t unk38;
};

struct PathLinks
{
    PathLinks() : unk00(0), unk08(0), unk10(0), unk18(0) {}
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};
struct PathPointer
{
    PathPointer() : object(0) {}
    void* object;
};
struct FloatPair
{
    FloatPair() : unk00(-3.402823466e+38F), unk04(-3.402823466e+38F) {}
    float unk00;
    float unk04;
};
// src: RTTI
class CombatCoveredPath : public CombatPath
{
public:
    CombatCoveredPath();
    void* unk40;
    PathLinks unk48;
    PathPointer unk68;
    FloatPair unk70;
};
CombatCoveredPath::CombatCoveredPath()
{
}
}   // namespace f4m_1408ab420

// @f4 0x1408ab4a0
namespace f4m_1408ab4a0 {
struct Actor;

struct AITimer
{
    uint32_t mTime;
    uint32_t mLastUpdateTime;
};

struct CombatCoveredPath
{
    void* vftable;
    __declspec(align(64)) uint32_t eInternalState;
    void* spCoveredPath;
    void* spCoverLocation;
    void* spCoverSearchResult;
    void* spAimController;
    void* spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

extern unsigned char DAT_142d0e938[];
void FUN_1411d8e50(void*, Actor*, uint64_t);

void* FUN_1408ab4a0(CombatCoveredPath* apThis, Actor* apActor, uint64_t aParameters)
{
    FUN_1411d8e50(apThis, apActor, aParameters);
    apThis->vftable = DAT_142d0e938;
    apThis->eInternalState = 0;
    apThis->spCoveredPath = 0;
    apThis->spCoverLocation = 0;
    apThis->spCoverSearchResult = 0;
    (&apThis->spAimController)[0] = 0;
    apThis->spSuppressiveFireBehavior = 0;
    void* result = apThis;
    apThis->CoverTimer.mTime = 0xff7fffff;
    apThis->CoverTimer.mLastUpdateTime = 0xff7fffff;
    return result;
}
}   // namespace f4m_1408ab4a0

// @f4 0x1408ab4f0
namespace f4m_1408ab4f0 {
struct RefCountedObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;

    void Release()
    {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
    }
};

void FUN_1408acfe0(void* self);
void FUN_1411d8ee0(void* self);

struct CombatCoveredPath {
    virtual ~CombatCoveredPath();
    unsigned char baseData[0x40];
    RefCountedObject* member48;
    RefCountedObject* member50;
    RefCountedObject* member58;
    RefCountedObject* member60;
    RefCountedObject* member68;
};

// src: RTTI (vtable ??_7CombatCoveredPath@@6B@; dtor symbol ??1CombatCoveredPath@@UEAA@XZ)
CombatCoveredPath::~CombatCoveredPath()
{
    FUN_1408acfe0(this);
    if (member68) member68->Release();
    if (member60) member60->Release();
    if (member58) member58->Release();
    if (member50) member50->Release();
    if (member48) member48->Release();
    FUN_1411d8ee0(this);
}
}   // namespace f4m_1408ab4f0

// @f4 0x1408ab590
namespace f4m_1408ab590 {
void FUN_1408abed0(__int64);
void FUN_1408ac010(__int64);
void FUN_1408ac420(__int64);
void FUN_1411d8f80(__int64);
void FUN_1411dc630(__int64, int);

void FUN_1408ab590(__int64 obj)
{
    unsigned int value;
    value = *(int*)((char*)obj + 0x14);
    if (value + -4 > 2) {
        FUN_1411dc630(obj, value);
        if ((((unsigned int)*(int*)((char*)obj + 0x40) - 7) & -3) != 0) {
            if (*(__int64*)((char*)obj + 0x48) != 0) {
                FUN_1408ac010(obj);
                return;
            }
            if (*(__int64*)((char*)obj + 0x50) == 0) goto done;
            if (((unsigned char)((unsigned int)*(int*)((char*)obj + 0x38) >> 13) & 1) == 0) goto done;
            FUN_1408abed0(obj);
            return;
        }
        FUN_1408ac420(obj);
        return;
    }
    if (value != 4) goto done2;
    done:
    FUN_1411d8f80(obj);
    return;
    done2:
    return;
}
}   // namespace f4m_1408ab590

// @f4 0x1408ab620
namespace f4m_1408ab620 {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x40; virtual slot 26 cancels it.
class StatedRequest_40 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x28];
    uint32_t outerState;    // 40
};

void FUN_1411dc520(StatedRequest_40* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void FUN_1408ab620(StatedRequest_40* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    FUN_1411dc520(request, 7);
    request->outerState = 7;
}
}   // namespace f4m_1408ab620

// @f4 0x1408ab660
namespace f4m_1408ab660 {
struct CombatCoveredPath;
struct Object2;

struct CombatCoveredPath
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual Object2* vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void* vf26();
    uint8_t pad8[0xc];
    int m14; // +0x14
    uint8_t pad18[0x28];
    int m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x144];
    unsigned int m144; // +0x144
};

void FUN_1408ace20(CombatCoveredPath*);
void* FUN_1411dc520(CombatCoveredPath*, int);

void FUN_1408ab660(CombatCoveredPath* apThis)
{
    int value3;
    void* result;
    Object2* result2;
    void* result3;
    if (apThis->m40 != 8)
    {
        if (((unsigned int)(apThis->m14 - 5)) > 1)
        {
            result = apThis->vf26();
        }
        if (apThis->m14 == 2)
        {
            result2 = (Object2*)apThis->vf17();
            if (!((((uint8_t)(result2->m144 >> 1) & 1)) == 0 || ((*(unsigned char*)&result2->m144) & 1) == 0))
            {
                value3 = 2;
                goto L_55;
            }
        }
        value3 = 1;
        L_55: ;
        result3 = FUN_1411dc520(apThis, value3);
        apThis->m40 = 7;
        return;
    }
    FUN_1408ace20(apThis);
}
}   // namespace f4m_1408ab660

// @f4 0x1408ab6e0
namespace f4m_1408ab6e0 {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class ChangeListener {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct ListenedObject {
    char unk00[0x48];
    ChangeListener* listener;  // 48
};

void FUN_1411da8c0(ListenedObject* object, uint32_t state);  // sets the state

// src: reasoned name. Sets the state and tells the listener, when there is one.
void FUN_1408ab6e0(ListenedObject* object, uint32_t state)
{
    FUN_1411da8c0(object, state);
    if (object->listener) {
        object->listener->SetState(state);
    }
}
}   // namespace f4m_1408ab6e0

// @f4 0x1408ab720
namespace f4m_1408ab720 {
// src: reasoned name. The listener told about changes (virtual slots 13 and 14).
class ChangeListener {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void SetValue(float value);    // 0D (reasoned name)
    virtual void SetState(uint32_t state);  // 0E (reasoned name)
};

// src: reasoned name. An object with a listener at +0x48.
struct ListenedObject {
    char unk00[0x48];
    ChangeListener* listener;  // 48
};

void FUN_1411da8f0(ListenedObject* object, float value);  // sets the value

// src: reasoned name. Sets the value and tells the listener, when there is one.
void FUN_1408ab720(ListenedObject* object, float value)
{
    FUN_1411da8f0(object, value);
    if (object->listener) {
        object->listener->SetValue(value);
    }
}
}   // namespace f4m_1408ab720

// @f4 0x1408ab760
namespace f4m_1408ab760 {
struct CombatPath;

struct PathFollower
{
    struct Dispatch
    {
        void (*operations[15])();
        void (*update)(PathFollower* follower, float elapsed, float movement);
    };

    const Dispatch* dispatch;
};

struct CombatPath
{
    uint8_t pathState[0x48];
    PathFollower* follower;
};

void FUN_1411da9d0(CombatPath* path, float elapsed, float movement);

void FUN_1408ab760(CombatPath* path, float elapsed, float movement)
{
    FUN_1411da9d0(path, elapsed, movement);
    PathFollower* follower = path->follower;
    if (follower)
        follower->dispatch->update(follower, elapsed, movement);
}
}   // namespace f4m_1408ab760

// @f4 0x1408ab7b0
namespace f4m_1408ab7b0 {
class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 (pointer types and intrusive policy)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: PC_PDB_2019 (template name); storage and count use the shared array bases.
template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

// src: PC_PDB_2019 (class layout)
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 (class name); location and stride inferred from indexing.
class BSPathingNode
{
public:
    BSPathingLocation Location;

private:
    uint64_t unresolved030, unresolved038, unresolved040;
};

// src: PC_PDB_2019 (class and method names); array layout inferred from its allocator and count.
class BSPathingSolution
{
public:
    BSPathingNode* GetLastNode()
    {
        if (nodes.GetSize() == 0)
            return nullptr;
        return &nodes[nodes.GetSize() - 1];
    }

private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;
};

// src: PC_PDB_2019 (class name); solution field inferred from its node array.
class CombatPathingRequest
{
private:
    uint64_t unresolved000, unresolved008, unresolved010, unresolved018;
    uint64_t unresolved020, unresolved028, unresolved030, unresolved038;
    uint64_t unresolved040, unresolved048, unresolved050, unresolved058;
    uint64_t unresolved060, unresolved068, unresolved070, unresolved078;
    uint64_t unresolved080, unresolved088, unresolved090, unresolved098;
    uint64_t unresolved0A0, unresolved0A8, unresolved0B0, unresolved0B8;
    uint64_t unresolved0C0, unresolved0C8, unresolved0D0, unresolved0D8;
    uint64_t unresolved0E0, unresolved0E8, unresolved0F0, unresolved0F8;
    uint64_t unresolved100, unresolved108, unresolved110, unresolved118;
    uint64_t unresolved120, unresolved128, unresolved130, unresolved138;
    uint64_t unresolved140, unresolved148, unresolved150, unresolved158;
    uint64_t unresolved160, unresolved168;

public:
    BSTSmartPointer<BSPathingSolution> spSolution;
};

// src: PC_PDB_2019 (class and destination member); request accessor inferred from use.
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual const CombatPathingRequest* GetPathingRequest() const;

private:
    uint64_t unresolved008, unresolved010, unresolved018, unresolved020;
    uint64_t unresolved028, unresolved030, unresolved038;
};

// src: PC_PDB_2019 (class layout)
class CombatCoveredPath : public CombatPath
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

private:
    uint32_t eInternalState;
    NiPointer<CombatPath> spCoveredPath;
};

// src: PC_PDB_2019 0x1408ab7b0
bool CombatCoveredPath::GetPathDestination(BSPathingLocation& arDestination) const
{
    const CombatPath& basePath = *this;
    const CombatPath* coveredPath = spCoveredPath;
    bool foundDestination = true;
    if (coveredPath)
    {
        const CombatPathingRequest& request = *coveredPath->GetPathingRequest();
        arDestination = request.spSolution->GetLastNode()->Location;
    }
    else
    {
        foundDestination = basePath.CombatPath::GetPathDestination(arDestination);
    }

    return foundDestination;
}
}   // namespace f4m_1408ab7b0

// @f4 0x1408ab970
namespace f4m_1408ab970 {
// src: reasoned name. An object tested before the general check: flags at +0x38, a kind at +0x40 and two links.
struct GatedObject {
    char unk00[0x38];
    uint32_t flags;  // 38
    char unk3C[4];
    int32_t kind;    // 40
    char unk44[4];
    void* first;     // 48
    void* second;    // 50

    bool IsHeld() const { return (flags >> 13) & 1; }
};

bool FUN_1411da100(GatedObject* object);  // the general check

// src: reasoned name. False while the object is linked (or held through its second link) or of kind 7; else the
// general check.
bool FUN_1408ab970(GatedObject* object)
{
    if (object->first || (object->second && object->IsHeld())) {
        return false;
    }
    if (object->kind != 7) {
        return FUN_1411da100(object);
    }
    return false;
}
}   // namespace f4m_1408ab970

// @f4 0x1408abc70
namespace f4m_1408abc70 {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	Member70_Object k70;
};

void FUN_1411dad90();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);
void FUN_14108bd10(unsigned __int64, unsigned __int64);
unsigned __int64 FUN_140e8f060(void*, unsigned __int64);
void FUN_140d09eb0(unsigned __int64, void*, unsigned int, unsigned int, unsigned int);

void FUN_1408abc70(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411dad90();
	FUN_14108bbf0(auiArg1, apThis->u48);
	FUN_14108bbf0(auiArg1, apThis->u50);
	FUN_14108bbf0(auiArg1, apThis->u58);
	FUN_14108bbf0(auiArg1, apThis->u60);
	FUN_14108bd10(auiArg1, apThis->u68);
	unsigned __int64 r6 = FUN_140e8f060(&apThis->k70, auiArg1);
	unsigned __int64 v0 = r6;
	FUN_140d09eb0(auiArg1, &apThis->k40, 4, 4, 0);
}
}   // namespace f4m_1408abc70

// @f4 0x1408abd00
namespace f4m_1408abd00 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};
struct vc2 {
    virtual void s0();
    virtual void s1();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
};
struct vc4 {
    virtual void s0();
    virtual void s1();
};
struct vc5 {
    virtual void s0();
    virtual __int64 s1();
};

extern unsigned char DAT_1408b16a0[];
extern unsigned char DAT_145a5c970[];
__int64 FUN_140023740(__int64, __int64);
__int64 FUN_14087a350(__int64, int, __int64);
void FUN_1409b3be0(__int64, __int64);
void FUN_140d06e20(__int64, __int64, int, int);
void FUN_140e8f110(__int64, __int64);
__int64 FUN_14108b190(__int64);
__int64 FUN_14108b310(__int64);
void FUN_1411dae90();

void FUN_1408abd00(__int64 a0, __int64 a1)
{
    struct { __int64 q[5]; } lframe;
    
    
    
    __int64 v1024;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;
    
    __int64 v1054;
    __int64 v1063;
    __int64 v1064;
    
    __int64 v1083;
    __int64 v1092;
    __int64 v1093;
    
    __int64 v1112;
    __int64 v1121;
    __int64 v1122;
    
    __int64 v1141;
    __int64 v1150;
    __int64 v1151;
    __int64 v1165;
    
    unsigned int v1180;
    __int64 v1181;
    
    
    unsigned int v1197;
    __int64 v1198;
    __int64 v1199;
    int v_lh0;
    __int64 v1204;
    __int64 v1213;
    unsigned int v1214;
    __int64 v1215;
    
    unsigned int v1230;
    __int64 v1231;
    __int64 v1232;
    __int64 v1233;
    __int64 v1246;
    unsigned int v1248;
    __int64 v1249;
    __int64 t4;
    int t6;
    __int64 t8;
    int t10;
    __int64 t16;
    int t18;
    __int64 t20;
    int t22;
    __int64 t28;
    int t30;
    __int64 t32;
    int t34;
    __int64 t40;
    int t42;
    __int64 t44;
    int t46;
    __int64 t52;
    int t54;
    __int64 t56;
    int t58;
    unsigned char t72;
    __int64 t79;
    unsigned int t81;
    
    
    FUN_1411dae90();
    
    v1024 = (__int64)FUN_14108b190((__int64)(a1));
    v1033 = (__int64)(*(__int64*)((char*)(a0) + 72));
    v1034 = (unsigned int)((int)(-1));
    if (v1033 != v1024) {
        if (v1024 != (__int64)0) {
            t4 = (__int64)((__int64)&*(int*)((char*)(v1024) + 8));
            t6 = (int)_InterlockedIncrement((long*)(t4));
        }
        *(__int64*)((char*)(a0) + 72) = (__int64)(v1024);
        if (v1033 != (__int64)0) {
            t8 = (__int64)((__int64)&*(int*)((char*)(v1033) + 8));
            t10 = (int)_InterlockedDecrement((long*)(t8));
            if (t10 == (int)0) {
                v1035 = (__int64)(*(__int64*)((char*)(v1033)));
                ((vc0*)(v1033))->s1();
            }
        }
    }
    
    v1054 = (__int64)FUN_14108b190((__int64)(a1));
    v1063 = (__int64)(*(__int64*)((char*)(a0) + 80));
    if (v1063 != v1054) {
        if (v1054 != (__int64)0) {
            t16 = (__int64)((__int64)&*(int*)((char*)(v1054) + 8));
            t18 = (int)_InterlockedIncrement((long*)(t16));
        }
        *(__int64*)((char*)(a0) + 80) = (__int64)(v1054);
        if (v1063 != (__int64)0) {
            t20 = (__int64)((__int64)&*(int*)((char*)(v1063) + 8));
            t22 = (int)_InterlockedDecrement((long*)(t20));
            if (t22 == (int)0) {
                v1064 = (__int64)(*(__int64*)((char*)(v1063)));
                ((vc1*)(v1063))->s1();
            }
        }
    }
    
    v1083 = (__int64)FUN_14108b190((__int64)(a1));
    v1092 = (__int64)(*(__int64*)((char*)(a0) + 88));
    if (v1092 != v1083) {
        if (v1083 != (__int64)0) {
            t28 = (__int64)((__int64)&*(int*)((char*)(v1083) + 8));
            t30 = (int)_InterlockedIncrement((long*)(t28));
        }
        *(__int64*)((char*)(a0) + 88) = (__int64)(v1083);
        if (v1092 != (__int64)0) {
            t32 = (__int64)((__int64)&*(int*)((char*)(v1092) + 8));
            t34 = (int)_InterlockedDecrement((long*)(t32));
            if (t34 == (int)0) {
                v1093 = (__int64)(*(__int64*)((char*)(v1092)));
                ((vc2*)(v1092))->s1();
            }
        }
    }
    
    v1112 = (__int64)FUN_14108b190((__int64)(a1));
    v1121 = (__int64)(*(__int64*)((char*)(a0) + 96));
    if (v1121 != v1112) {
        if (v1112 != (__int64)0) {
            t40 = (__int64)((__int64)&*(int*)((char*)(v1112) + 8));
            t42 = (int)_InterlockedIncrement((long*)(t40));
        }
        *(__int64*)((char*)(a0) + 96) = (__int64)(v1112);
        if (v1121 != (__int64)0) {
            t44 = (__int64)((__int64)&*(int*)((char*)(v1121) + 8));
            t46 = (int)_InterlockedDecrement((long*)(t44));
            if (t46 == (int)0) {
                v1122 = (__int64)(*(__int64*)((char*)(v1121)));
                ((vc3*)(v1121))->s1();
            }
        }
    }
    
    v1141 = (__int64)FUN_14108b310((__int64)(a1));
    v1150 = (__int64)(*(__int64*)((char*)(a0) + 104));
    if (v1150 != v1141) {
        if (v1141 != (__int64)0) {
            t52 = (__int64)((__int64)&*(int*)((char*)(v1141) + 8));
            t54 = (int)_InterlockedIncrement((long*)(t52));
        }
        *(__int64*)((char*)(a0) + 104) = (__int64)(v1141);
        if (v1150 != (__int64)0) {
            t56 = (__int64)((__int64)&*(int*)((char*)(v1150) + 8));
            t58 = (int)_InterlockedDecrement((long*)(t56));
            if (t58 == (int)0) {
                v1151 = (__int64)(*(__int64*)((char*)(v1150)));
                ((vc4*)(v1150))->s1();
            }
        }
    }
    v1165 = (__int64)(a0 + (__int64)112);
    
    FUN_140e8f110((__int64)(v1165), (__int64)(a1));
    v1180 = (unsigned int)((int)4);
    v1181 = (__int64)(a0 + (__int64)64);
    
    
    FUN_140d06e20((__int64)(a1), (__int64)(v1181), (int)((int)(v1180)), (int)((int)(v1180)));
    v1197 = (unsigned int)(*(unsigned int*)((char*)(a0) + 16));
    v1198 = (__int64)((__int64)&lframe);
    v1199 = (__int64)((__int64)&v_lh0);
    v_lh0 = (int)(v1197);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)((__int64)0);
    v1204 = (__int64)FUN_140023740((__int64)(v1199), (__int64)(v1198));
    v1213 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1213 != (__int64)0) {
        if ((__int64)*(__int64*)((char*)(v1213) + 808) != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(a0) + 80) != (__int64)0) {
                v1214 = (unsigned int)(*(unsigned int*)((char*)(a0) + 56));
                unsigned int v1214b = v1214 >> 13;
                t72 = (unsigned char)((unsigned char)(v1214b) & (unsigned char)1);
                if (t72 != (unsigned char)0) {
                    v1215 = (__int64)((__int64)&lframe + (__int64)16);
                    
                    FUN_1409b3be0((__int64)(v1215), (__int64)(a0));
                    v1230 = (unsigned int)((int)(*(int*)DAT_145a5c970));
                    v1231 = (__int64)((__int64)DAT_1408b16a0);
                    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1231);
                    v1232 = (__int64)(*(__int64*)((char*)(v1213) + 808));
                    v1233 = (__int64)((__int64)&lframe + (__int64)16);
                    v1204 = (__int64)FUN_14087a350((__int64)(v1232), (int)((int)(v1230)), (__int64)(v1233));
                }
            }
        }
        v1246 = (__int64)(v1213 + (__int64)32);
        t79 = (__int64)((__int64)&*(int*)((char*)(v1246) + 8));
        v1248 = (int)_InterlockedDecrement((long*)(t79));
        t81 = (unsigned int)(v1248 & (unsigned int)1023);
        if (t81 == (unsigned int)0) {
            v1249 = (__int64)(*(__int64*)((char*)(v1246)));
            v1204 = (__int64)((vc5*)(v1246))->s1();
        }
    }
}
}   // namespace f4m_1408abd00

// @f4 0x1408abed0
namespace f4m_1408abed0 {
class HandleManager;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <>
class NiPointer<Actor>
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
    }
    NiPointer& operator=(Actor* apObject)
    {
        if (m_pObject != apObject)
        {
            Actor* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator Actor*() const { return m_pObject; }
    Actor* operator->() const { return m_pObject; }
    Actor& operator*() const { return *m_pObject; }

    Actor* m_pObject;
    Actor* unk08;
};

struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

extern float DAT_145ac7a08;
extern float DAT_143721878;
extern float DAT_143721860;

extern "C" bool FUN_141011920(Actor* actor);

struct CoverTimerType
{
    float fStartTime;
    float fTargetTime;

    void Reset(float fT, float fI) { fStartTime = fT; fTargetTime = fI; }
    void ExtendTo(float fT) { fTargetTime = fT + DAT_145ac7a08 - fStartTime; }
};

class CombatAimController : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    unsigned int uiFlags;

    bool IsBitSet(unsigned int uiBit) const { return (uiFlags & (1u << uiBit)) != 0; }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
public:
    int unk10;
    int unk14;
    int unk18;
    unsigned int uiShotsLeft;
    unsigned int uiShotsTotal;
};

class CombatPath
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle() const { return hActor; }

    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

class CombatCoveredPath : public CombatPath
{
protected:
    void Repath();
    void UpdateCover();

    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    CoverTimerType CoverTimer;
};

// src: PC_PDB_2019 0x1408abed0
void CombatCoveredPath::UpdateCover()
{
    float fCurrentTime = CoverTimer.fStartTime;
    float fMaxTime = DAT_145ac7a08;
    float fRemaining = fMaxTime - fCurrentTime;
    if (!(fRemaining >= CoverTimer.fTargetTime))
        return;
    CoverTimer.ExtendTo(DAT_143721878);

    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(GetActorHandle(), spactor);

    Actor* pActor = spactor;

    if (pActor != 0)
    {
        CombatAimController* pAim = spAimController;
        if (pAim != 0)
        {
            if (!pAim->IsBitSet(0))
            {
                goto doAttack;
            }
            if (pAim->IsBitSet(14))
            {
            doAttack:
                if (FUN_141011920(pActor))
                {
                    spAimController->uiFlags &= 0xffffbfffu;
                    CoverTimer.Reset(DAT_145ac7a08, DAT_143721860);
                    goto releaseActor;
                }
            }
        }
    }

    {
        CombatSuppressiveFireBehavior* pBehavior = spSuppressiveFireBehavior;
        if (pBehavior != 0)
        {
            if (!pBehavior->uiShotsLeft ||
                pBehavior->m_uiRefCount < (pBehavior->uiShotsLeft != pBehavior->uiShotsTotal ? 2u : 1u))
            {
                spSuppressiveFireBehavior = 0;
            }
            else
            {
                goto releaseActor;
            }
        }
    }
    Repath();

releaseActor:
    if (spactor.m_pObject)
        spactor.m_pObject->DecRefCount();
}
}   // namespace f4m_1408abed0
