// src/f4staging/f4blk_141180000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x141182000
namespace f4m_141182000 {
void FUN_14108bbf0(void* apA, void* apB);

void FUN_141182000(void* apUnused, char* apThis, void* apArg)
{
	FUN_14108bbf0(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace f4m_141182000

// @f4 0x141182020
namespace f4m_141182020 {
struct ValueBlock
{
	char* m_data;          // 00
	void* unk008;
	void* unk010;
	void* unk018;
	void* unk020;
	void* unk028;
	void* unk030;
	void* unk038;
	void* unk040;
	void* unk048;
	void* unk050;
	void* unk058;
	void* unk060;
	void* unk068;
	void* unk070;
	void* unk078;
	void* unk080;
	void* unk088;
	void* unk090;
	void* unk098;
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	unsigned int m_offset; // 120: byte offset of the value inside m_data
};

void* FUN_14108bbf0(void* a_target, void* a_value);

struct ValueHandler
{
	void* FUN_141182020(ValueBlock* a_block, void* a_target);
};

void* ValueHandler::FUN_141182020(ValueBlock* a_block, void* a_target)
{
	return FUN_14108bbf0(a_target, *reinterpret_cast<void**>(a_block->m_data + a_block->m_offset));
}
}   // namespace f4m_141182020

// @f4 0x141182040
namespace f4m_141182040 {
struct SavedObject;
struct SaveBuffer;
struct RecordSerializer;

struct SavedObjectPair {
    SavedObject* first;
    SavedObject* second;
};

struct ObjectRecordBuffer {
    const uint8_t* data;
    uint32_t capacity;
    uint32_t used;
    std::aligned_storage<0x110, 8>::type writerState;
    uint32_t recordOffset;
};

void FUN_14108bbf0(SaveBuffer* buffer, const SavedObject* object);

void FUN_141182040(RecordSerializer*, const ObjectRecordBuffer* records, SaveBuffer* buffer)
{
    const auto* pair = reinterpret_cast<const SavedObjectPair*>(records->data + records->recordOffset);
    FUN_14108bbf0(buffer, pair->first);
    FUN_14108bbf0(buffer, pair->second);
}
}   // namespace f4m_141182040

// @f4 0x141182090
namespace f4m_141182090 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_141182090(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_141182090

// @f4 0x1411820f0
namespace f4m_1411820f0 {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void FUN_140f3fe10(Handler* handler);
void FUN_140f3fe30(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void FUN_1411820f0(Holder* holder)
{
    Handler handler;
    FUN_140f3fe10(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    FUN_140f3fe30(&handler);
}
}   // namespace f4m_1411820f0

// @f4 0x141182150
namespace f4m_141182150 {
// Reference-counted object: vtable at +0x00, reference count at +0x08.
struct RefCounted {
    void** vtable;
    long referenceCount;
};

// Holder of one counted reference, copied in and released at scope end.
struct ReferenceHolder {
    RefCounted* object;
};

// Local scope object built from the key argument.
struct ScopeObject {
    void** vtable;
    uint8_t unk_08[0x8];
};

void FUN_140f3fe10(ScopeObject* scope, void* key);
void FUN_140f3fe30(ScopeObject* scope);
void FUN_1411700f0(void* member, void* key);
int FUN_1411ece80(void* member, void* key);

struct Owner {
    ReferenceHolder holder;      // +0x00
    uint8_t unk_08[0x18];        // +0x08
    uint8_t unk_20[0x10];        // +0x20
};

// Generic per-owner step: copies the held reference, calls the scope object's slot 12, then forwards.
int FUN_141182150(Owner* owner, void* key)
{
    {
        ScopeObject scope;
        FUN_140f3fe10(&scope, key);

        ReferenceHolder copy;
        copy.object = owner->holder.object;
        if (copy.object != 0) {
            _InterlockedIncrement(&copy.object->referenceCount);
        }

        reinterpret_cast<void (*)(ScopeObject*, ReferenceHolder*)>(scope.vtable[12])(&scope, &copy);

        RefCounted* held = copy.object;
        if (held != 0) {
            if (_InterlockedDecrement(&held->referenceCount) == 0) {
                reinterpret_cast<void (*)(RefCounted*, int)>(held->vtable[0])(held, 1);
            }
        }

        FUN_140f3fe30(&scope);
    }
    FUN_1411700f0(&owner->unk_08, key);
    return FUN_1411ece80(&owner->unk_20, key);
}
}   // namespace f4m_141182150

// @f4 0x141182270
namespace f4m_141182270 {
struct HandlerObject;

struct HandlerTable {
    void* slots[13];
    void (*slot_68)(HandlerObject* handler, void* argument);
};

struct HandlerObject {
    HandlerTable* table;
    void* field_08;
};

struct Counted {
    long refCount;
};

struct Object {
    uint8_t field_00[0xb8];
    int field_b8;
    uint8_t field_bc[0x14];
    uint8_t field_d0[8];
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void* DAT_145a5c770;

extern void FUN_14087bfb0(Object* object, void* argument);
extern void FUN_141182150(void* member, void* argument);
extern void FUN_140f3fe10(HandlerObject* handler, void* argument);
extern void FUN_140f3fe30(HandlerObject* handler);
extern void FUN_1411decc0(void* context, Object* object, Counted** result);
extern void FUN_141b0f2e0(void* heap, void* memory, int flags);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_14249c4f0(Counted* counted);

// Runs a handler against the object, then releases the shared result.
void FUN_141182270(Object* object, void* argument)
{
    FUN_14087bfb0(object, argument);
    FUN_141182150(object->field_d0, argument);
    if (object->field_b8 == 8) {
        HandlerObject handler;
        FUN_140f3fe10(&handler, argument);
        Counted* counted = 0;
        FUN_1411decc0(DAT_145a5c770, object, &counted);
        handler.table->slot_68(&handler, &counted);
        Counted* result = counted;
        if (result != 0) {
            if (_InterlockedDecrement(&result->refCount) == 0) {
                FUN_14249c4f0(result);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, result, 0);
            }
        }
        FUN_140f3fe30(&handler);
    }
}
}   // namespace f4m_141182270

// @f4 0x1411826a0
namespace f4m_1411826a0 {
class BGSSaveFormBuffer;
class CombatCoveredPath;
class CombatPathDestinationLocation;
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingSearchPolicyStandard;
class CombatPathManager;
class MemoryManager;

template <class Goal, class Search>
class CombatPathRequestGeneric;

template <class Base, class Request, class Destination>
class CombatPathT {
public:
    void Save(BGSSaveFormBuffer* buffer);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>
    ReturnToCombatAreaRequest;
typedef CombatPathT<CombatCoveredPath, ReturnToCombatAreaRequest, CombatPathDestinationLocation>
    ReturnToCombatAreaPath;

struct SerializedPath {
    volatile long referenceCount;
};

struct PathingStreamSaveGame {
    typedef void (*WritePath)(PathingStreamSaveGame*, SerializedPath**);

    const WritePath* dispatch;
    BGSSaveFormBuffer* buffer;
};

extern CombatPathManager* DAT_145a5c770;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1408abc70(ReturnToCombatAreaPath* path, BGSSaveFormBuffer* buffer);
void FUN_1411821e0(ReturnToCombatAreaRequest* request, BGSSaveFormBuffer* buffer);
void FUN_1411dd550(CombatPathDestinationLocation* destination, BGSSaveFormBuffer* buffer);
void FUN_140f3fe10(PathingStreamSaveGame* stream, BGSSaveFormBuffer* buffer);
void FUN_140f3fe30(PathingStreamSaveGame* stream);
void FUN_1411decc0(CombatPathManager* manager, ReturnToCombatAreaPath* path, SerializedPath** result);
void FUN_14249c4f0(SerializedPath* path);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (owning path specialization) and the PathingStreamSaveGame writer.
template <>
void ReturnToCombatAreaPath::Save(BGSSaveFormBuffer* buffer)
{
    unsigned char* path = reinterpret_cast<unsigned char*>(this);
    FUN_1408abc70(this, buffer);
    FUN_1411821e0(reinterpret_cast<ReturnToCombatAreaRequest*>(path + 0x78), buffer);
    FUN_1411dd550(reinterpret_cast<CombatPathDestinationLocation*>(path + 0xd8), buffer);

    const uint32_t condition = *reinterpret_cast<const uint32_t*>(path + 0x40);
    if (condition == 8) {
        PathingStreamSaveGame stream;
        FUN_140f3fe10(&stream, buffer);

        SerializedPath* serialized = nullptr;
        FUN_1411decc0(DAT_145a5c770, this, &serialized);
        stream.dispatch[13](&stream, &serialized);

        SerializedPath* retained = serialized;
        if (retained && _InterlockedDecrement(&retained->referenceCount) == 0) {
            FUN_14249c4f0(retained);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, retained, false);
        }

        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_1411826a0

// @f4 0x141182770
namespace f4m_141182770 {
// Owner object: the state word at +0x14 selects the lookup path.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    int32_t state;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
};

// Counted object: the count word is the first field.
struct CountedObject {
    uint32_t refCount;
};

// Lookup helper held on the stack. Its table has the resolve method at slot 13.
struct LookupTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    void* slot_60;
    void (*resolve)(struct Lookup* lookup, CountedObject** result);
};

struct Lookup {
    LookupTable* table;
    uint64_t field_08;
};

extern void* DAT_145a5c770;
extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1411dad90(Owner* owner);
void FUN_141182150(void* field, void* argument);
void FUN_140f3fe10(Lookup* lookup, void* argument);
void FUN_140f3fe30(Lookup* lookup);
void FUN_1411decc0(void* manager, Owner* owner, CountedObject** result);
void FUN_14249c4f0(CountedObject* object);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

void FUN_141182770(Owner* owner, void* argument)
{
    FUN_1411dad90(owner);
    FUN_141182150(&owner->field_40, argument);
    if (owner->state == 8) {
        Lookup lookup;
        FUN_140f3fe10(&lookup, argument);
        CountedObject* result = nullptr;
        FUN_1411decc0(DAT_145a5c770, owner, &result);
        lookup.table->resolve(&lookup, &result);
        CountedObject* object = result;
        if (object) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                FUN_14249c4f0(object);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, object, false);
            }
        }
        FUN_140f3fe30(&lookup);
    }
}
}   // namespace f4m_141182770

// @f4 0x141182840
namespace f4m_141182840 {
class BGSSaveGameBuffer;     // src: PDB 1.10.155
class BSPathingSolution;     // src: PDB 1.10.155

// Path state of a combat path; 0x40 bytes.  src: PDB 1.10.155
struct CombatPath {
    void* vtable;                   // NiRefObject header
    unsigned char pad08[0x0C];
    int eState;                     // 0x14
    unsigned char pad18[0x28];
};

// CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard> subobject; 0x60 bytes at offset 0x40.  src: PDB 1.10.155
struct CombatPathRequest {
    unsigned char pad0[0x60];
};

// Subobject at offset 0xA0.  src: PDB 1.10.155
struct CombatPathDestinationLocation {
    unsigned char pad0[0x18];
};

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea,
// CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>.  src: RTTI
class CombatPathT {
public:
    CombatPath base;                            // +0x00, CombatPath base class
    CombatPathRequest request;                  // +0x40
    CombatPathDestinationLocation destination;  // +0xA0
};

// Save stream over a BGSSaveGameBuffer; 0x10 bytes, PathingStream vtable pointer first.  src: PDB 1.10.155
struct PathingStreamSaveGame {
    void* pVtbl;
    unsigned char pad8[0x08];
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr;

// Slot 13 of the PathingStream vtable writes a pathing solution into the stream.  src: reasoned
typedef void (*DoWritePathingSolution_t)(PathingStreamSaveGame* self, BSPathingSolution** appSolution);
struct PathingStreamVTable {
    void* slot[13];
    DoWritePathingSolution_t DoWritePathingSolution;
};

// Intrusive-ref-count smart pointer holding a BSPathingSolution.  src: PDB 1.10.155
struct BSPathingSolutionPtr {
    BSPathingSolution* pPtr;
};

extern void* DAT_145a5c770;                // CombatPathManager singleton instance pointer
extern unsigned char DAT_1438cc980[];      // MemoryManager instance buffer
extern unsigned int DAT_1438cce00;         // MemoryManager initialization state

void FUN_1411dad90(CombatPath* self, BGSSaveGameBuffer* apSaveGameBuffer);                        // CombatPath::SaveGame
void FUN_1411821e0(CombatPathRequest* self, BGSSaveGameBuffer* apSaveGameBuffer);                 // request base SaveGame
void FUN_1411dd550(CombatPathDestinationLocation* self, BGSSaveGameBuffer* apSaveGameBuffer);     // destination SaveGame
void FUN_140f3fe10(PathingStreamSaveGame* pStream, BGSSaveGameBuffer* apSaveGameBuffer);          // PathingStreamSaveGame ctor
void FUN_140f3fe30(PathingStreamSaveGame* pStream);                                               // PathingStreamSaveGame dtor
void FUN_1411decc0(void* apManager, CombatPathT* apPath, BSPathingSolutionPtr* appSolution);      // CombatPathManager::GetPath
void FUN_14249c4f0(BSPathingSolution* apSolution);                                                // BSPathingSolution::~BSPathingSolution
void FUN_141b0f450(unsigned char* apMemoryManager, unsigned int* apInitFence);                    // MemoryManager::UpdateInitState
void FUN_141b0f2e0(unsigned char* apMemoryManager, void* apMemory, bool abFree);                  // MemoryManager::Deallocate

// Saves the path and, when it is still seeking its destination, also writes the live solution.
void FUN_141182840(CombatPathT* self, BGSSaveGameBuffer* apSaveGameBuffer)
{
    FUN_1411dad90(&self->base, apSaveGameBuffer);
    FUN_1411821e0(&self->request, apSaveGameBuffer);
    FUN_1411dd550(&self->destination, apSaveGameBuffer);

    if (self->base.eState == 8)
    {
        PathingStreamSaveGame stream;
        FUN_140f3fe10(&stream, apSaveGameBuffer);

        BSPathingSolutionPtr spSolution;
        spSolution.pPtr = nullptr;
        FUN_1411decc0(DAT_145a5c770, self, &spSolution);

        ((PathingStreamVTable*)stream.pVtbl)->DoWritePathingSolution(&stream, &spSolution.pPtr);

        BSPathingSolution* pPtr = spSolution.pPtr;
        if (pPtr != nullptr && _InterlockedDecrement((long*)pPtr) == 0)
        {
            FUN_14249c4f0(pPtr);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
        }

        FUN_140f3fe30(&stream);
    }
}
}   // namespace f4m_141182840

// @f4 0x141182910
namespace f4m_141182910 {
struct Object_141182910
{
    void* unk00;   
};

void FUN_1411ee360(Object_141182910* self);
void FUN_1411700f0(void* self, void* arg);
void FUN_1411ece80(void* self, void* arg);

void FUN_141182910(Object_141182910* self, void* arg)
{
    FUN_1411ee360(self);
    FUN_1411700f0((char*)self + 0x168, arg);
    FUN_1411ece80((char*)self + 0x180, arg);
}
}   // namespace f4m_141182910

// @f4 0x141182950
namespace f4m_141182950 {
struct Object;

struct Member168_Object
{
	char data[0x40];
};

struct Member1a8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x168];
	Member168_Object k168;
	Member1a8_Object k1a8;
};

void FUN_1411ee360();
void FUN_14116feb0(void*, unsigned __int64);
void FUN_1411ece80(void*, unsigned __int64);

void FUN_141182950(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ee360();
	FUN_14116feb0(&apThis->k168, auiArg1);
	FUN_1411ece80(&apThis->k1a8, auiArg1);
}
}   // namespace f4m_141182950

// @f4 0x141182990
namespace f4m_141182990 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_141171ee0(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_141171ee0(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_141171ee0(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182990
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141182990

// @f4 0x141182c40
namespace f4m_141182c40 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_141171ee0(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_141171ee0(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_141171ee0(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182c40
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141182c40

// @f4 0x141182ef0
namespace f4m_141182ef0 {
extern uint8_t DAT_145a5cfb4;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(DAT_145a5cfb4), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t FUN_141171ee0(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return FUN_141171ee0(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (FUN_141171ee0(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182ef0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    state = STATE_FAILED;
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141182ef0
