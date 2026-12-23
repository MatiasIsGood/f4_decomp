// src/f4staging/f4blk_1408b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1408bc010
namespace f4m_1408bc010 {
extern int DAT_145a5ce5c;
extern int DAT_145a5ce58;
extern "C" void FUN_141b10470(int* out, const char* name, int a, int b);

// FUN_1408bc010: virtual function slot 9.
// Lazily resolves the runtime type id for CombatPathingSearchPolicyStandard and
// returns the embedded policy subobject when the requested id matches.
void* FUN_1408bc010(void* self, int typeId)
{
    int flags = DAT_145a5ce5c;
    int id;
    if ((flags & 1) == 0)
    {
        DAT_145a5ce5c = flags | 1;
        int local = 0;
        FUN_141b10470(&local, "CombatPathingSearchPolicyStandard", 0, 0);
        id = local;
        DAT_145a5ce58 = id;
    }
    else
    {
        id = DAT_145a5ce58;
    }
    if (id == typeId && self)
    {
        return (char*)self + 0x1f8;
    }
    return nullptr;
}
}   // namespace f4m_1408bc010

// @f4 0x1408bc090
namespace f4m_1408bc090 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ebb0[];
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
}

void* FUN_1408bc090(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ebb0, 0, 0);
        val = tmp;
        DAT_145a5ce58 = val;
    } else {
        val = DAT_145a5ce58;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}
}   // namespace f4m_1408bc090

// @f4 0x1408bc120
namespace f4m_1408bc120 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1408bc120(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1408bc120(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_1408bc120

// @f4 0x1408bc160
namespace f4m_1408bc160 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_1408bc160(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_1408bc160(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_1408bc160

// @f4 0x1408bc400
namespace f4m_1408bc400 {
namespace ig_1408bc400 {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace ig_1408bc400

extern "C" void FUN_1411e6ac0(ig_1408bc400::Search* self, ig_1408bc400::Node* node);
extern "C" void FUN_14086baf0(ig_1408bc400::Search* self);

extern "C" bool FUN_1408bc400(ig_1408bc400::Search* self, ig_1408bc400::Node* node) {
    uint32_t res = static_cast<uint8_t>((node->navmesh == self->goalNavmesh && node->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        FUN_1411e6ac0(self, node);
        FUN_14086baf0(self);
    } else if (res == 2) {
        self->bestGoal = node;
    }
    return res == 1;
}
}   // namespace f4m_1408bc400

// @f4 0x1408bc470
namespace f4m_1408bc470 {
namespace ig_1408bc470 {

struct Node {
    uint64_t f00;
    uint64_t navmesh;
    uint16_t triIndex;
};

struct Search {
    uint64_t f00[0x38];
    Node* bestGoal;
    uint64_t f1c8[2];
    uint64_t goalNavmesh;
    uint16_t goalTriIndex;
};

} // namespace ig_1408bc470

extern "C" void FUN_1411e6ac0(ig_1408bc470::Search* self, ig_1408bc470::Node* node);
extern "C" void FUN_14086baf0(ig_1408bc470::Search* self);

extern "C" bool FUN_1408bc470(ig_1408bc470::Search* self, ig_1408bc470::Node* node) {
    uint32_t res = static_cast<uint8_t>((node->navmesh == self->goalNavmesh && node->triIndex == self->goalTriIndex) ? 1 : 0);
    if (res == 5) {
        FUN_1411e6ac0(self, node);
        FUN_14086baf0(self);
    } else if (res == 2) {
        self->bestGoal = node;
    }
    return res == 1;
}
}   // namespace f4m_1408bc470

// @f4 0x1408bc580
namespace f4m_1408bc580 {
class BGSLoadGameBuffer;

// Reference-counted node object (count at +8, deleted through its virtual destructor).
class NiRefObject {
public:
    virtual ~NiRefObject();
    long refCount;
};

// Pathing request shared through an intrusive count at +0.
struct BSPathingRequest {
    long refCount;
    void FUN_14249c4f0();
};

class HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// Read stream over a load-game buffer.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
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
    virtual void ReadRequest(BSPathingRequest*& request);
};

struct PathingStreamLoadGame {
    const void* const* vtable;
    BGSLoadGameBuffer* buffer;
};
void FUN_140f3fa20(PathingStreamLoadGame* stream, BGSLoadGameBuffer* buffer);
void FUN_140f3fa40(PathingStreamLoadGame* stream);

struct CombatPathRef {
    NiRefObject* object;
    void Set(NiRefObject* incoming)
    {
        object = incoming;
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    void Release()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct CombatSharedPath {
    void FUN_1408ad870(BGSLoadGameBuffer* buffer);
};

class CombatPathManager {
public:
    void FUN_1411debe0(class CombatCoveredPathT* path, const CombatPathRef& owner, BSPathingRequest*& request);
    void FUN_1411de9e0(class CombatCoveredPathT* path, const CombatPathRef& owner);
};
extern CombatPathManager* DAT_145a5c770;

class CombatCoveredPathT {
public:
    virtual ~CombatCoveredPathT();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void FUN_1408bc580(BGSLoadGameBuffer* buffer);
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
    virtual NiRefObject* GetOwner();

    void FUN_140878840(BGSLoadGameBuffer* buffer);

    uint8_t unk08[0xb0];
    int32_t state;
    uint8_t unkBC[0x14];
    CombatSharedPath sharedPath;
};

void CombatCoveredPathT::FUN_1408bc580(BGSLoadGameBuffer* buffer)
{
    FUN_140878840(buffer);
    sharedPath.FUN_1408ad870(buffer);
    if (state == 8) {
        PathingStreamLoadGame stream;
        FUN_140f3fa20(&stream, buffer);
        BSPathingRequest* request = 0;
        reinterpret_cast<BSPathingStreamRead*>(&stream)->ReadRequest(request);
        CombatPathRef owner;
        owner.Set(GetOwner());
        DAT_145a5c770->FUN_1411debe0(this, owner, request);
        owner.Release();
        BSPathingRequest* current = request;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->FUN_14249c4f0();
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, current, false);
        }
        FUN_140f3fa40(&stream);
    } else if (state == 7) {
        CombatPathRef owner;
        owner.Set(GetOwner());
        DAT_145a5c770->FUN_1411de9e0(this, owner);
        owner.Release();
    }
}
}   // namespace f4m_1408bc580

// @f4 0x1408bc6e0
namespace f4m_1408bc6e0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1408bc6e0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
};

extern "C" {
void FUN_140878a10(CombatPathT* self, void* arg);
void FUN_1408ad870(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1408bc6e0(void* arg) {
    FUN_140878a10(this, arg);
    FUN_1408ad870(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc6e0

// @f4 0x1408bc840
namespace f4m_1408bc840 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1408bc840(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
};

extern "C" {
void FUN_1408abd00(CombatPathT* self, void* arg);
void FUN_1408ad870(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1408bc840(void* arg) {
    FUN_1408abd00(this, arg);
    FUN_1408ad870(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc840

// @f4 0x1408bc9a0
namespace f4m_1408bc9a0 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void FUN_1408bc9a0(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
};

extern "C" {
void FUN_1411dae90(CombatPathT* self, void* arg);
void FUN_1408ad870(void* sub, void* arg);
void FUN_140f3fa20(TempObj* obj, void* arg);
void FUN_140f3fa40(TempObj* obj);
void FUN_1411debe0(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void FUN_1411de9e0(void* mgr, CombatPathT* self, RefCounted** sp);
void FUN_14249c4f0(long* ptr);
void FUN_141b0f450(void* mm, uint32_t* state);
void FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
extern void* DAT_145a5c770;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

void CombatPathT::FUN_1408bc9a0(void* arg) {
    FUN_1411dae90(this, arg);
    FUN_1408ad870(&sub1, arg);
    if (mode == 8) {
        TempObj obj;
        FUN_140f3fa20(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411debe0(DAT_145a5c770, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            FUN_14249c4f0(p);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
        FUN_140f3fa40(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        FUN_1411de9e0(DAT_145a5c770, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace f4m_1408bc9a0

// @f4 0x1408bcb10
namespace f4m_1408bcb10 {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items from
// srcIndex to destIndex inside the block.
void FUN_1408bcb10(HeapArray18* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x18);
}
}   // namespace f4m_1408bcb10

// @f4 0x1408bcb40
namespace f4m_1408bcb40 {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::MoveItems, one instance of the template). Moves count 0x28-byte items from
// srcIndex to destIndex inside the block.
void FUN_1408bcb40(HeapArray28* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, 0x28);
}
}   // namespace f4m_1408bcb40

// @f4 0x1408bcdc0
namespace f4m_1408bcdc0 {
extern "C" void* FUN_1408bcdc0(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_1408bcdc0

// @f4 0x1408bcdd0
namespace f4m_1408bcdd0 {
extern "C" void* FUN_1408bcdd0(void* self)
{
    if (self != nullptr)
    {
        return (void*)((uint8_t*)self + 0x1e0);
    }
    return nullptr;
}
}   // namespace f4m_1408bcdd0

// @f4 0x1408bcde0
namespace f4m_1408bcde0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1408bcde0(Obj* self) { return self ? (Obj*)((char*)self + 0x1f8) : 0; }
}   // namespace f4m_1408bcde0

// @f4 0x1408bcdf0
namespace f4m_1408bcdf0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_1408bcdf0(Obj* self) { return self ? (Obj*)((char*)self + 0x1f8) : 0; }
}   // namespace f4m_1408bcdf0

// @f4 0x1408bce00
namespace f4m_1408bce00 {
// An object with two 32-bit values at +0x1C and +0x20.
struct Counter_1408bce00
{
	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	int unk18;             // 18
	unsigned int m_used;   // 1C
	unsigned int m_total;  // 20

	bool FUN_1408bce00() const;
};

// True when the two values are equal.
bool Counter_1408bce00::FUN_1408bce00() const
{
	return m_used == m_total;
}
}   // namespace f4m_1408bce00

// @f4 0x1408bce10
namespace f4m_1408bce10 {
// src: reasoned name. An object with a float field at +0x4.
struct FieldHolder_f32_4 {
    char unk00[0x4];
    float field;  // 4
};

// src: reasoned name (one instance of a field getter). Returns the field.
float FUN_1408bce10(const FieldHolder_f32_4* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bce10

// @f4 0x1408bce20
namespace f4m_1408bce20 {
// src: reasoned name. The fields this function touches.
struct Record_1408bce20 {
    char unk0[0x21];
    bool enabled;  // 21
    char unk22[0x1];
    bool blocked;  // 23
};

// src: reasoned name. Whether the record is enabled and not blocked.
bool FUN_1408bce20(const Record_1408bce20* record)
{
    if (record->enabled && !record->blocked) {
        return true;
    }
    return false;
}
}   // namespace f4m_1408bce20

// @f4 0x1408bce40
namespace f4m_1408bce40 {
// src: reasoned name. An owner with an embedded member at +0x98.
struct MemberOwner98 {
    char unk00[0x98];
    char member[1];  // 98
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408bce40(MemberOwner98* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce40

// @f4 0x1408bce50
namespace f4m_1408bce50 {
// src: reasoned name. An owner with an embedded member at +0x3c.
struct MemberOwner3c {
    char unk00[0x3c];
    char member[1];  // 3c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408bce50(MemberOwner3c* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce50

// @f4 0x1408bce60
namespace f4m_1408bce60 {
// src: reasoned name. An owner with an embedded member at +0x10.
struct MemberOwner10 {
    char unk00[0x10];
    char member[1];  // 10
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408bce60(MemberOwner10* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce60

// @f4 0x1408bce70
namespace f4m_1408bce70 {
// src: reasoned name. An owner with an embedded member at +0x2c.
struct MemberOwner2c {
    char unk00[0x2c];
    char member[1];  // 2c
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1408bce70(MemberOwner2c* owner)
{
    return owner->member;
}
}   // namespace f4m_1408bce70

// @f4 0x1408bce80
namespace f4m_1408bce80 {
// src: reasoned name. An object with a uint8_t field at +0x1c.
struct FieldHolder_u8_1c {
    char unk00[0x1c];
    uint8_t field;  // 1c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_1408bce80(const FieldHolder_u8_1c* holder)
{
    return holder->field;
}
}   // namespace f4m_1408bce80

// @f4 0x1408bce90
namespace f4m_1408bce90 {
// src: reasoned name. A buffer: its room at +8 and two counts at +0x1c and +0x20.
struct CountedBuffer {
    char unk00[8];
    uint32_t room;    // 08
    char unk0C[0x10];
    uint32_t first;   // 1C
    uint32_t second;  // 20
};

// src: reasoned name. Whether there is something and room for one item (two when the counts differ).
bool FUN_1408bce90(CountedBuffer* buffer)
{
    if (buffer->first) {
        uint32_t needed = (buffer->first != buffer->second) + 1;
        if (buffer->room >= needed) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1408bce90

// @f4 0x1408bceb0
namespace f4m_1408bceb0 {
struct Ref {
    virtual void Destroy(int);
    volatile long refCount;
};
struct SmartPtr {
    Ref* ptr;
    SmartPtr(Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~SmartPtr() {
        Ref* r = ptr;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Destroy(1);
        }
    }
};
extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void*, void*, const SmartPtr& p);
bool FUN_1408bceb0(Ref** self, void* arg2) {
    return FUN_1411de900(DAT_145a5c770, arg2, SmartPtr(*self));
}
}   // namespace f4m_1408bceb0

// @f4 0x1408bcf00
namespace f4m_1408bcf00 {
// A reference-counted handle: the count lives at +8 and the first vtable slot
// destroys the handle (with a dispose flag) when the count reaches zero.
// src: reasoned name (count at +8, first vtable slot call).
class OwnedHandle {
public:
    virtual void Destroy(int dispose);
    volatile long refCount;      // +0x08
};

// The combat path keeps the held handle at +0xd0.  src: reasoned name.
struct CombatPath {
    unsigned char pad[0xd0];
    OwnedHandle* handle;         // +0xd0
};

extern "C" void* DAT_145a5c770;
extern "C" bool FUN_1411de900(void* manager, CombatPath* path, OwnedHandle** handle);
extern "C" long _InterlockedIncrement(long volatile* value);
extern "C" long _InterlockedDecrement(long volatile* value);

// Keeps the held handle alive across the helper call, then balances the
// reference taken above.  FUN_1408bcf00 is virtual slot 26 of CombatPathT
// (src: RTTI owner); the slot's own name is unknown.
bool FUN_1408bcf00(CombatPath* path)
{
    OwnedHandle* handle = path->handle;
    if (handle)
        _InterlockedIncrement(&handle->refCount);

    bool result = FUN_1411de900(DAT_145a5c770, path, &handle);

    OwnedHandle* held = handle;
    if (held)
    {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->Destroy(1);
    }
    return result;
}
}   // namespace f4m_1408bcf00

// @f4 0x1408bcf60
namespace f4m_1408bcf60 {
class RefObj_1408bcf60
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct PathHolder_1408bcf60
{
    RefObj_1408bcf60* object;
};

class Manager_1408bcf60;
extern Manager_1408bcf60* DAT_145a5c770;

bool FUN_1411de900(Manager_1408bcf60* mgr, void* path, PathHolder_1408bcf60* holder);

class Path_1408bcf60
{
public:
    virtual void v0();
    bool FUN_1408bcf60();

    char pad08[0x98 - 0x8];
    RefObj_1408bcf60* request;      // 0x98
};

bool Path_1408bcf60::FUN_1408bcf60()
{
    PathHolder_1408bcf60 holder;
    holder.object = request;
    if (holder.object)
        _InterlockedIncrement(&holder.object->refCount);
    bool result = FUN_1411de900(DAT_145a5c770, this, &holder);
    RefObj_1408bcf60* p = holder.object;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1408bcf60

// @f4 0x1408bcfc0
namespace f4m_1408bcfc0 {
extern "C" {
uint8_t FUN_1411de900(void* mgr, void* self, void** out);
extern void* DAT_145a5c770;
}

uint8_t FUN_1408bcfc0(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = FUN_1411de900(DAT_145a5c770, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace f4m_1408bcfc0
