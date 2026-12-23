// src/f4staging/f4blk_140050000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x1400583d0
namespace f4m_1400583d0 {
// src: PC_PDB_2019 0x1400583d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class InitActionI
{
public:
    InitActionI() : unk08(0) {}
    virtual ~InitActionI();

    uint64_t unk08;   // 08
};

struct hkRefPtr_hknpLinearSurfaceVelocity
{
    hkRefPtr_hknpLinearSurfaceVelocity() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

namespace BGSConveyorBelt {
class ConveyorBelt : public InitActionI
{
public:
    ConveyorBelt(BSFixedString const&, hkVector4f const&, bool, bool);

    hkRefPtr_hknpLinearSurfaceVelocity spSurfVel;   // 10 hkRefPtr<hknpLinearSurfaceVelocity>
    BSFixedString Target;   // 18
    hkVector4f LinVelLS;   // 20 hkVector4f
    bool On;   // 30
    bool Reverse;   // 31
};
}


BGSConveyorBelt::ConveyorBelt::ConveyorBelt(BSFixedString const& arTarget, hkVector4f const& arLinVelLS, bool aOn, bool aReverse)
    : spSurfVel(), Target(arTarget), LinVelLS(*(const __m128*)((const uint8_t*)&arLinVelLS + 0x0)), On(aOn), Reverse(aReverse)
{
}
}   // namespace f4m_1400583d0

// @f4 0x140058b30
namespace f4m_140058b30 {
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
void FUN_141b41ca0(void* string);

// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSFixedString {
    BSFixedString() { FUN_141b41ca0(this); }

    const char* data;
};

// An action run when an object is set up.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InitActionI {
public:
    InitActionI() : owner(0) {}
    virtual ~InitActionI();

    void* owner;
};

// The default belt direction and speed.  src: reasoned (.rdata)
extern const __m128 DAT_142c4c7e0;

namespace BGSConveyorBelt {
// Moves objects along a conveyor belt.  src: RTTI (vtable name); layout src: reasoned
class ConveyorBelt : public InitActionI {
public:
    ConveyorBelt() : node(0), direction(DAT_142c4c7e0), running(false), reverse(false)
    {
    }
    ~ConveyorBelt();

    void* node;
    BSFixedString nodeName;
    __m128 direction;
    bool running;
    bool reverse;
};
}

// Allocates and constructs a new BGSConveyorBelt::ConveyorBelt.  src: modding community (Buffout 4 PDB)
template <>
InitActionI* BSTDerivedCreator<BGSConveyorBelt::ConveyorBelt, InitActionI>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x40, 16, true);  // sizeof(BGSConveyorBelt::ConveyorBelt)
    return memory ? new (memory) BGSConveyorBelt::ConveyorBelt : 0;
}
}   // namespace f4m_140058b30

// @f4 0x140058f30
namespace f4m_140058f30 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

template <class T>
struct NiPointer {
    NiPointer() : object(0) {}
    NiPointer(T* p) : object(p) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    NiPointer(const NiPointer& other) : object(other.object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~NiPointer() {
        T* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            current->DeleteThis();
        }
    }
    T* get() const { return object; }

    T* object;
};

struct Process;
struct ItemHandle {
    NiPointer<NiRefObject> item;
    int32_t index;
};

bool FUN_141ba1420(Process* process, void* key, ItemHandle* handle);

class Actor {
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
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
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
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void Unk3d();
    virtual void Unk3e();
    virtual void Unk3f();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4a();
    virtual void Unk4b();
    virtual void Unk4c();
    virtual void Unk4d();
    virtual void Unk4e();
    virtual void Unk4f();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5a();
    virtual void Unk5b();
    virtual void Unk5c();
    virtual void Unk5d();
    virtual void Unk5e();
    virtual void Unk5f();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6a();
    virtual void Unk6b();
    virtual void Unk6c();
    virtual void Unk6d();
    virtual void Unk6e();
    virtual void Unk6f();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7a();
    virtual void Unk7b();
    virtual void Unk7c();
    virtual void Unk7d();
    virtual void Unk7e();
    virtual void Unk7f();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8a();
    virtual void Unk8b();
    virtual Process* GetProcess();
};

struct ItemQuery;
struct QueryContext {
    ItemQuery* query;
    uint32_t* result;
};

void FUN_140058110(NiRefObject* item, QueryContext* context);

struct ItemQuery {
    uint32_t FUN_140058f30(Actor* actor);

    uint8_t unk00[0x18];
    uint8_t key[8];
};

// Runs the query against the actor's item (1 = continue, 2 = done).
uint32_t ItemQuery::FUN_140058f30(Actor* actor) {
    uint32_t result = 1;
    Process* process = actor->GetProcess();
    if (process) {
        ItemHandle handle;
        handle.index = -1;
        if (FUN_141ba1420(process, key, &handle)) {
            QueryContext context;
            context.query = this;
            context.result = &result;
            FUN_140058110(handle.item.get(), &context);
            if (result == 1) {
                result = 2;
            }
        } else {
            result = 2;
        }
    }
    return result;
}
}   // namespace f4m_140058f30
