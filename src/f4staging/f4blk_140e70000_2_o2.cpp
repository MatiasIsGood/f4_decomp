// src/f4staging/f4blk_140e70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x140e724a0
namespace f4m_140e724a0 {
struct RefCounted_140e724a0 {
    virtual void unk00(uint32_t freeMemory);
    uint32_t refCount;
};

struct Holder_140e724a0 {
    uint8_t unk000[0x350];
    RefCounted_140e724a0* attached;
};

struct Owner_140e724a0 {
    uint8_t unk00[8];
    Holder_140e724a0* holder;
};

bool FUN_1416ab5d0(RefCounted_140e724a0** source, RefCounted_140e724a0** out);
void FUN_140e725c0(Owner_140e724a0* owner, void* arg);

void FUN_140e724a0(Owner_140e724a0* owner, void* arg, RefCounted_140e724a0** source)
{
    Holder_140e724a0* holder = owner->holder;
    if (holder == 0)
        return;

    RefCounted_140e724a0* saved = 0;
    RefCounted_140e724a0* original = holder->attached;
    if (original != 0)
        _InterlockedIncrement(reinterpret_cast<long*>(&original->refCount));

    if (*source != 0 && FUN_1416ab5d0(source, &saved))
    {
        Holder_140e724a0* current = owner->holder;
        RefCounted_140e724a0* previous = current->attached;
        RefCounted_140e724a0* incoming = saved;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
            current->attached = incoming;
            if (previous != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
                previous->unk00(1);
        }
    }
    else
    {
        Holder_140e724a0* current = owner->holder;
        RefCounted_140e724a0* previous = current->attached;
        if (previous != 0)
        {
            current->attached = 0;
            if (_InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
                previous->unk00(1);
        }
    }

    if (original != owner->holder->attached)
        FUN_140e725c0(owner, arg);

    if (original != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&original->refCount)) == 0)
        original->unk00(1);

    RefCounted_140e724a0* local = saved;
    if (local != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&local->refCount)) == 0)
        local->unk00(1);
}
}   // namespace f4m_140e724a0

// @f4 0x140e72820
namespace f4m_140e72820 {
// src: RTTI
class IAnimationStanceData
{
public:
    virtual ~IAnimationStanceData() throw();

    long refCount;  // src: Intrusive reference count used by stance data owners.
};

// src: PC_PDB_2019 0x140e72820
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* ptr) throw()
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    template <class T>
    static void Release(T* ptr) throw()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
};

// src: PC_PDB_2019 0x140e72820
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(nullptr) {}

    BSTSmartPointer(const BSTSmartPointer& other) throw()
    {
        T* ptr = other.pPtr;
        pPtr = ptr;
        RefCount::Acquire(ptr);
    }

    ~BSTSmartPointer() throw()
    {
        RefCount::Release(pPtr);
    }

    BSTSmartPointer& operator=(BSTSmartPointer&& other) throw()
    {
        if (pPtr != other.pPtr)
        {
            T* previous = pPtr;
            pPtr = other.pPtr;
            other.pPtr = previous;
        }
        return *this;
    }

    operator bool() const throw() { return pPtr != nullptr; }

private:
    T* pPtr;
};

class MiddleLowProcessData;

// src: PC_PDB_2019 0x140e72820
struct MiddleHighProcessData
{
    std::aligned_storage<0x350, 8>::type precedingProcessData;  // src: Opaque layout before the stance data member.
    BSTSmartPointer<IAnimationStanceData> spStanceData;  // src: Stance data retrieved by AIProcess.
};

// src: PC_PDB_2019 0x140e72820
class AIProcess
{
public:
    bool GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw();

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e72820
bool AIProcess::GetStanceData(BSTSmartPointer<IAnimationStanceData>& arspStanceData) const throw()
{
    arspStanceData = pMiddleHigh
        ? BSTSmartPointer<IAnimationStanceData>(pMiddleHigh->spStanceData)
        : BSTSmartPointer<IAnimationStanceData>();
    return static_cast<bool>(arspStanceData);
}
}   // namespace f4m_140e72820

// @f4 0x140e728f0
namespace f4m_140e728f0 {
struct Entry_140e728f0
{
    uint32_t key;
    uint32_t field04;
    uint64_t field08;
    int64_t field10;
    uint64_t field18;
    uint64_t field20;
};

struct Inner_140e728f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk50;
    uint64_t unk48;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    Entry_140e728f0* elements;
    uint64_t unk360;
    uint32_t count;
};

struct Container_140e728f0
{
    uint64_t pad0;
    Inner_140e728f0* inner;
    uint64_t unk00;
    uint32_t* FUN_140e728f0(uint32_t key);
};

uint32_t* Container_140e728f0::FUN_140e728f0(uint32_t key)
{
    uint32_t* result = 0;
    Inner_140e728f0* inner = this->inner;
    if (inner != 0)
    {
        uint32_t count = inner->count;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < count && found == UINT32_MAX; ++i)
        {
            if (key == inner->elements[i].key)
                found = i;
        }
        if (found < count)
            result = &inner->elements[found].field04;
    }
    return result;
}
}   // namespace f4m_140e728f0

// @f4 0x140e72960
namespace f4m_140e72960 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x358.  src: reasoned name
struct Part {
    char unknown000[0x358];
    Member member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    Member* FUN_140e72960() const;
};

// The part's member, or the default when there is no part.
Member* Owner::FUN_140e72960() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_140e72960

// @f4 0x140e72980
namespace f4m_140e72980 {
// src: reasoned name — reads a paired response value from a per-form response table.
struct ResponseKey {
    uint8_t category;
    uint8_t subCategory;
};

struct ResponseRecord {
    uint32_t key;
    uint32_t weight;
};

struct ResponseBlock {
    ResponseRecord records[110]; // paired response records, 0x370 bytes
    float values[2];
};

struct ResponseTableHolder {
    void* unk00;
    ResponseBlock* block;
};

float GetCombatResponseValue(ResponseTableHolder* self, const ResponseKey* key)
{
    ResponseBlock* block = self->block;
    if (block) {
        const size_t index = (size_t)key->category * 2 + (size_t)key->subCategory;
        return block->values[index];
    }
    return 0.0f;
}
}   // namespace f4m_140e72980

// @f4 0x140e729b0
namespace f4m_140e729b0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt8Offset3A0(const float* const* pointers) {
    const float* values = pointers[1];
    if (values) {
        return values[232];
    }
    return 0.0f;
}
}   // namespace f4m_140e729b0

// @f4 0x140e729d0
namespace f4m_140e729d0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B9(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1209]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e729d0

// @f4 0x140e729f0
namespace f4m_140e729f0 {
// The part's setting at +0x4b9.  src: reasoned name
struct Part {
    char unknown000[0x4b9];
    uint8_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e729f0();
};

// Sets the part's setting to 0, if there is a part.
void Owner::FUN_140e729f0()
{
    if (part)
        part->setting = 0;
}
}   // namespace f4m_140e729f0

// @f4 0x140e72a10
namespace f4m_140e72a10 {
struct TargetStruct
{
    uint8_t unk00[0x8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x4ba];
    uint8_t flag;
};

extern "C" bool FUN_140e72a10(TargetStruct* self)
{
    DataStruct* data = (DataStruct*)self->unk08;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return false;
        }
    }

    return true;
}
}   // namespace f4m_140e72a10

// @f4 0x140e72a30
namespace f4m_140e72a30 {
// The part's byte setting at +0x4ba.  src: reasoned name
struct Part {
    char unknown000[0x4ba];
    bool setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e72a30(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e72a30(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e72a30

// @f4 0x140e72a50
namespace f4m_140e72a50 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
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
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void* vf145();
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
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
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(unsigned char);
};

extern unsigned char DAT_1458d4fa0[];
extern unsigned char DAT_1458d4fa8[];
void* FUN_1401c2e20(void*, void*, unsigned int);
void* FUN_1401e6c30(void*, int);
void* FUN_140e70530(Object*, int);
int FUN_140e70580(Object*, int);
Object5* FUN_141c93980(void*, void*, unsigned char, bool);

void FUN_140e72a50(Object* apArg1, Object3* apArg2, Object2* apArg3)
{
    int weaponEquipIndex;
    void* weaponBoneName;
    Object5* weaponNode;
    Object4* rootNode;
    Object5* result2;
    bool value;

    if (apArg1->m8 != 0)
    {
        FUN_1401c2e20(&weaponEquipIndex, apArg3, 0);
        weaponBoneName = FUN_1401e6c30(apArg3->vf145(), weaponEquipIndex);
        if (apArg2->m0 != 0)
        {
            weaponNode = FUN_141c93980(apArg2->m0->m8, weaponBoneName, 1, true);
        }
        else
        {
            weaponNode = 0;
        }
        rootNode = apArg2->m0;
        if (rootNode == 0)
        {
            rootNode = (Object4*)apArg3->vf140();
        }
        else
        {
            rootNode = (Object4*)rootNode->m8;
            if (rootNode == 0)
            {
                rootNode = (Object4*)apArg3->vf140();
            }
        }
        if (weaponNode != 0 && rootNode != 0)
        {
            result2 = FUN_141c93980(rootNode, DAT_1458d4fa8, 1, true);
            if (result2 != 0)
            {
                if (FUN_140e70530(apArg1, weaponEquipIndex) == 0 || FUN_140e70580(apArg1, weaponEquipIndex) == 0)
                {
                    value = true;
                }
                else
                {
                    value = false;
                }
                result2->vf45(value);
            }
            result2 = FUN_141c93980(rootNode, DAT_1458d4fa0, 1, true);
            if (result2 != 0)
            {
                result2->vf45(1);
            }
        }
    }
}
}   // namespace f4m_140e72a50

// @f4 0x140e72b90
namespace f4m_140e72b90 {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* FUN_140e72b90(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk68;
    }

    return nullptr;
}
}   // namespace f4m_140e72b90

// @f4 0x140e72bb0
namespace f4m_140e72bb0 {
struct ContainerStruct
{
    uint8_t unk00[8];
    void* unk08;
};

struct DataStruct
{
    uint8_t unk00[0x68];
    void* unk68;
};

extern "C" void* FUN_140e72bb0(ContainerStruct* self)
{
    void* data_ptr = self->unk08;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk68;
    }

    return nullptr;
}
}   // namespace f4m_140e72bb0

// @f4 0x140e72bd0
namespace f4m_140e72bd0 {
uint64_t FUN_14071a0a0(uint64_t, uint64_t);
uint64_t FUN_140e219a0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140e3cc70(uint64_t);
uint64_t FUN_140e72c50(uint64_t, uint64_t);
uint64_t FUN_140e2a310(uint64_t);

void FUN_140e72bd0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 == 0)) {
        if (!(arg2 != 0)) {
            const uint64_t callResult1 = FUN_140e72c50(arg1, arg3);
            const uint64_t callResult2 = FUN_140e2a310(arg1);
            const uint64_t callResult3 = FUN_140e3cc70(arg1);
            return;
        }
        const uint64_t callResult1 = FUN_14071a0a0(arg2, arg3);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t callResult2 = FUN_140e219a0((value3 + 0x60), arg2, callResult1, arg3);
        const uint64_t callResult3 = FUN_140e3cc70(arg1);
        return;
    }
    return;
}
}   // namespace f4m_140e72bd0

// @f4 0x140e72c50
namespace f4m_140e72c50 {
struct AIProcess;
struct Entry;

struct AIProcess
{
    void ClearRunOncePackage(void*);

    uint8_t unknown000[0x8];
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x60];
    uint8_t unknown060[0x8];
    int64_t unknown068;
};

void FUN_140e217d0(uint8_t*, void*);  // ActorPackage::Clear (src: PDB 1.10.155)
void FUN_140e39fd0(AIProcess*);  // AIProcess::SetupNewPackage (src: PDB 1.10.155)
void FUN_140e3bf50(AIProcess*, float);  // AIProcess::SetEvalTimer (src: PDB 1.10.155)
void FUN_140e3bfe0(AIProcess*, float);  // AIProcess::SetProcedureEvalTimer (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearRunOncePackage(void* actor)
{
    Entry* entry;
    int64_t value;

    entry = this->unknown008;
    if (entry != 0)
    {
        value = entry->unknown068;
        FUN_140e217d0(entry->unknown060, actor);
        FUN_140e3bf50(this, 0.0);
        FUN_140e3bfe0(this, 0.0);
        if (value != 0)
        {
            FUN_140e39fd0(this);
            return;
        }
    }
}
}   // namespace f4m_140e72c50

// @f4 0x140e72cb0
namespace f4m_140e72cb0 {
// The part's setting at +0x7c.  src: reasoned name
struct Part {
    char unknown000[0x7c];
    uint32_t setting;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void FUN_140e72cb0(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e72cb0(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e72cb0

// @f4 0x140e72cd0
namespace f4m_140e72cd0 {
struct Obj {
    char m_pad_0x0[0x8];
    char* m_value;
};

int FUN_140e72cd0(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x7c) : 0; }
}   // namespace f4m_140e72cd0

// @f4 0x140e72cf0
namespace f4m_140e72cf0 {
struct FUN_140e72cf0_Data
{
    uint8_t unk00[0x7c];
    int32_t total; // 0x7c
};

// Reasoned: adds to the total of the optional data at 0x08.
struct FUN_140e72cf0_Owner
{
    void FUN_140e72cf0(int32_t amount);

    uint64_t            unk00;
    FUN_140e72cf0_Data* data; // 0x08
};

void FUN_140e72cf0_Owner::FUN_140e72cf0(int32_t amount)
{
    if (data)
        data->total += amount;
}
}   // namespace f4m_140e72cf0

// @f4 0x140e72d10
namespace f4m_140e72d10 {
// The part's value at +0x70.  src: reasoned name
struct Part {
    char unknown000[0x70];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e72d10() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e72d10() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e72d10

// @f4 0x140e72d30
namespace f4m_140e72d30 {
struct TargetObject
{
    uint8_t unk00[0x8];
    void* unk08;
    uint8_t unk10[0x8];
    void* unk18;
};

struct SubObject
{
    uint8_t unk00[0x68];
    uint64_t unk68;
};

extern "C" void* FUN_140e72d30(TargetObject* self)
{
    void* ptr = self->unk08;

    if (ptr != nullptr)
    {
        SubObject* sub = (SubObject*)ptr;
        if (sub->unk68 != 0)
        {
            return (void*)((uintptr_t)ptr + 0x60);
        }
    }

    return (void*)((uintptr_t)self + 0x18);
}
}   // namespace f4m_140e72d30

// @f4 0x140e72d50
namespace f4m_140e72d50 {
// The part's value at +0x3e0.  src: reasoned name
struct Part {
    char unknown000[0x3e0];
    void* value;
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* FUN_140e72d50() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e72d50() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e72d50

// @f4 0x140e72d70
namespace f4m_140e72d70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x3e0];
    Object5* m3e0; // +0x3e0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1(Object3*, void*);
    int m8; // +0x8
};



void FUN_140e72d70(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m8 != 0 && (void*)apArg1->m8->m3e0 != (void*)apArg2->m0)
    {
        void* value4 = apArg2->m0;
        Object2* value5 = apArg1->m8;
        Object5* value6 = apArg1->m8->m3e0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg1->m8;
            void* value2 = apArg1->m8->m3e0;
            void* value3 = apArg2->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m8);
            value4 = value3;
            value5 = (Object2*)value;
            value6 = (Object5*)value2;
        }
        value5->m3e0 = (Object5*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(apArg2, value5);
            }
        }
    }
    if (apArg2->m0 != 0)
    {
        Object4* value8 = apArg2->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m8) == 0)
        {
            value8->vf1();
        }
    }
}
}   // namespace f4m_140e72d70

// @f4 0x140e72de0
namespace f4m_140e72de0 {
struct RefCounted_140e72de0
{
    virtual void unk00(int flags) = 0;

    long refCount;              
};

struct Owner
{
    uint64_t unk00;
    void* unk08;
};

struct Container_140e72de0
{
    char unk000[0x3e8];
    RefCounted_140e72de0* item;           
};

void FUN_140e72de0(Owner* owner, RefCounted_140e72de0** source)
{
    Container_140e72de0* container = (Container_140e72de0*)owner->unk08;
    if (container == 0)
        return;

    RefCounted_140e72de0* incoming = *source;
    RefCounted_140e72de0* previous = container->item;
    if (incoming == previous)
        return;

    if (incoming != 0)
        _InterlockedIncrement(&incoming->refCount);

    container->item = incoming;

    if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        previous->unk00(1);
}
}   // namespace f4m_140e72de0

// @f4 0x140e72ea0
namespace f4m_140e72ea0 {
struct FUN_140e72ea0_Target;
void FUN_140e0eaa0(FUN_140e72ea0_Target* target, bool a, bool b, bool c);

// Reasoned: refreshes the target fully when there is data (0x08).
struct FUN_140e72ea0_Object
{
    void FUN_140e72ea0(FUN_140e72ea0_Target* target);

    uint64_t unk00;
    void*    data; // 0x08
};

void FUN_140e72ea0_Object::FUN_140e72ea0(FUN_140e72ea0_Target* target)
{
    if (data)
    {
        bool all = true;
        FUN_140e0eaa0(target, all, all, all);
    }
}
}   // namespace f4m_140e72ea0
