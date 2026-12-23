// src/f4staging/f4blk_140d40000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140d41170
namespace f4m_140d41170 {
namespace {

struct CellList;
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b114b0(CellList* list);

struct RefObject {
    virtual void Release(uint32_t flags);

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            Release(1);
        }
    }

    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    long refCount;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder()
    {
        if (object) {
            object->DecRef();
        }
    }

    RefObject* object;
};

struct CellList {
    CellList() : field_00(0)
    {
        allocator.data = 0;
        allocator.capacity = 0;
        FUN_141b10d00(&base);
    }
    ~CellList()
    {
        if (allocator.data) {
            FUN_141b114b0(this);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    void* field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Combo {
    RefObject* file;
    CellList cells;
};

struct CellKey {
    uint32_t cellX;
    uint32_t cellY;
};

struct RegionEntry {
    float x;
    float y;
    char field_08[0x40];
};

struct RegionSet {
    char field_00[0x90];
    RegionEntry* entries;
    uint32_t field_98;
    uint32_t field_9c;
    uint32_t entryCount;
};

class Shape {
public:
    virtual void vfunc00();
    virtual uint32_t GetKind();

    char field_08[0x98];
    float firstPoint;
    char field_a4[0xbc];
    float secondPoint;
    float thirdPoint;
};

class Walker {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual uint32_t GetStartIndex();
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    uint32_t id;
};

} // namespace

extern uint32_t DAT_14378f020;

uint32_t FUN_140795bd0();
uint32_t FUN_140793e60();
uint32_t FUN_140795140();
void FUN_140d40eb0(const float* point, CellList* list);
void FUN_14035d830(uint32_t id, uint32_t cellX, uint32_t cellY, Context* context, RefObject** result, uint32_t flags);

// src: PC_PDB_2019 0x140d41170
void FUN_140d41170(Walker* walker, RegionSet** regionsRef, Shape** shapeRef, Context* context)
{
    if (!walker) {
        return;
    }
    if (!*regionsRef || !*shapeRef) {
        return;
    }
    uint32_t limit = DAT_14378f020;
    Combo combo;
    for (uint32_t index = walker->GetStartIndex(); index < (*regionsRef)->entryCount && combo.cells.base.size < limit; ++index) {
        FUN_140d40eb0(&(*regionsRef)->entries[index].x, &combo.cells);
    }
    if ((*shapeRef)->GetKind() == FUN_140795bd0()) {
        FUN_140d40eb0(&(*shapeRef)->firstPoint, &combo.cells);
    } else if ((*shapeRef)->GetKind() == FUN_140793e60()) {
        FUN_140d40eb0(&(*shapeRef)->secondPoint, &combo.cells);
    } else if ((*shapeRef)->GetKind() == FUN_140795140()) {
        FUN_140d40eb0(&(*shapeRef)->thirdPoint, &combo.cells);
    }
    for (uint32_t index = 0; index < combo.cells.base.size; ++index) {
        combo.file = 0;
        const CellKey* keys = static_cast<const CellKey*>(combo.cells.allocator.data);
        FUN_14035d830(context->id, keys[index].cellX, keys[index].cellY, context, &combo.file, 5);
        if (combo.file) {
            combo.file->DecRef();
        }
    }
}
}   // namespace f4m_140d41170

// @f4 0x140d41330
namespace f4m_140d41330 {
namespace {

struct Vec3_140d41330
{
    float x; 
    float y; 
    float z; 
};

struct Target_140d41330
{
    virtual void Release(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual float unk10() = 0;
    virtual float unk18() = 0;
    virtual float unk20() = 0;
    virtual void unk28(Vec3_140d41330* out) = 0;

    long refCount; 
    uint32_t unk0c; 
    float positionX; 
    float positionY; 
    float positionZ; 
    float blend; 
    float value20; 
    float value24; 
    float value28; 
};

struct TargetRef_140d41330
{
    TargetRef_140d41330(Target_140d41330* object) : target(object)
    {
        if (target)
            _InterlockedIncrement(&target->refCount);
    }
    ~TargetRef_140d41330()
    {
        if (_InterlockedDecrement(&target->refCount) == 0)
            target->Release(1);
    }
    Target_140d41330* target; 
};

struct Source_140d41330
{
    void* provider; 
};

struct Link_140d41330
{
    uint8_t unk00[0x100]; 
    Target_140d41330* target; 
};

struct Holder_140d41330
{
    Link_140d41330* link; 
};

struct CountRef_140d41330
{
    uint32_t* count; 
};

} // namespace

extern "C" {
extern uint8_t DAT_14378f038;
extern float DAT_14378f068;
extern float DAT_142c48d60;
extern int32_t DAT_14378f050;
extern void* DAT_145aa4288;
float FUN_140d872f0(void* provider, uint32_t first, uint32_t second);
void FUN_140d43890(void* manager, CountRef_140d41330* out);
}

// src: PC_PDB_2019 0x140d41330
void FUN_140d41330(Source_140d41330* source, Holder_140d41330* holder)
{
    if (DAT_14378f038 != 1)
        return;
    if (holder->link == 0)
        return;

    float value = FUN_140d872f0(source->provider, 0, 0);
    if (!(value > DAT_14378f068))
        return;

    uint32_t count = 0;
    CountRef_140d41330 countRef;
    countRef.count = &count;
    FUN_140d43890(DAT_145aa4288, &countRef);

    int32_t maxCount = DAT_14378f050;
    count = count < static_cast<uint32_t>(maxCount) ? count : static_cast<uint32_t>(maxCount);

    float factor = DAT_142c48d60;
    float delta = value - DAT_14378f068;
    float ratio = static_cast<float>(count) / static_cast<float>(maxCount);
    float blend = (factor - ratio) * delta + DAT_14378f068;

    Target_140d41330* target = holder->link->target;
    TargetRef_140d41330 targetRef(target);
    Vec3_140d41330 position;
    target->unk28(&position);
    float a = target->unk20();
    float b = target->unk18();
    float c = target->unk10();
    target->blend = blend;
    target->value24 = b;
    target->value20 = c;
    Vec3_140d41330* pp = target ? (Vec3_140d41330*)&target->positionX : 0;
    pp->x = position.x;
    pp->y = position.y;
    pp->z = position.z;
    float* end = &target->value28;
    *end = a;
}
}   // namespace f4m_140d41330

// @f4 0x140d41c00
namespace f4m_140d41c00 {
template <unsigned Bits, unsigned Age>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public U {
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESNPC {
public:
    char pad[0x108];
    unsigned long long flags;
    bool IsFlagSet() const { return ((flags >> 39) & 1) != 0; }
};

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
    virtual TESNPC* GetNPC();
    char pad8[0x18];
    BSHandleRefObject handleRef;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* m_pObject;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct FUN_140d41c00_lambda {
    bool* pbResult;
    BSContainer::ForEachResult FUN_140d41c00(BSPointerHandle<Actor>& aActor) const;
};

BSContainer::ForEachResult FUN_140d41c00_lambda::FUN_140d41c00(BSPointerHandle<Actor>& aActor) const
{
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aActor, spactor);
    *pbResult = spactor.m_pObject && spactor.m_pObject->GetNPC() && !spactor.m_pObject->GetNPC()->IsFlagSet();
    return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140d41c00

// @f4 0x140d41f30
namespace f4m_140d41f30 {
// src: PC_PDB_2019 0x141b41fe0 (QString)
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// The out-of-line constructors and destructors of the array bases (see BSTArray.h).
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::InitialReserve
bool FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserve)
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        FUN_141b10d50(this, functor, reserve, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }

    class iterator {
    public:
        explicit iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        iterator& operator++() { ++item; return *this; }
        bool operator!=(const iterator& other) const { return item != other.item; }

    private:
        T* item;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }};

// src: PC_PDB_2019 0x140046610
namespace PluginsFile {
    void CollectFiles(BSTArray<BSFixedString, BSTArrayHeapAllocator>& files, bool activeOnly);
}

// src: PC_PDB_2019 0x14011d180
class TESDataHandler {
public:
    static void RegisterBaseArchivesForFile(const char* fileName);
};

// Registers the base archives of every plugin file.
void FUN_140d41f30()
{
    BSTArray<BSFixedString, BSTArrayHeapAllocator> files(32);
    PluginsFile::CollectFiles(files, true);
    for (BSFixedString& file : files) {
        TESDataHandler::RegisterBaseArchivesForFile(file.QString());
    }
}
}   // namespace f4m_140d41f30
