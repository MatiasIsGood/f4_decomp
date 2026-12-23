// src/f4staging/f4blk_141310000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14131f100
namespace f4m_14131f100 {
void FUN_1426e4710(char*, char*);
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14131f100(char* arg0, char* arg1, char* arg2)
{
    uint64_t out1;
    uint32_t value1 = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x16;
    char* value2 = *reinterpret_cast<char**>(arg0);
    (*reinterpret_cast<void (***)(char*, uint32_t, uint64_t*)>(arg0))[4](arg0, 1, &out1);
    FUN_1426e4710(arg0, arg1);
    FUN_1426e4710(arg0, arg2);
    DAT_146a8c9c0 = value1;
}
}   // namespace f4m_14131f100

// @f4 0x14131f190
namespace f4m_14131f190 {
struct FUN_14131f190_Source
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

struct FUN_14131f190_Target
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t, FUN_14131f190_Source*, uint64_t*, bool);
};

struct FUN_14131f190_Object
{
    uint64_t unknown000;
    FUN_14131f190_Target* unknown008;
};

int FUN_14131f190(FUN_14131f190_Object* object, FUN_14131f190_Source* source)
{
    if (source->unknown000 != 0)
    {
        uint64_t* second = &source->unknown008;
        if (source->unknown008 != 0 || second[1] != 0)
        {
            FUN_14131f190_Target* target = object->unknown008;
            uint64_t firstArg = object->unknown000;
            target->unknown060(firstArg, source, second, false);
        }
    }
    return 1;
}
}   // namespace f4m_14131f190

// @f4 0x14131f1e0
namespace f4m_14131f1e0 {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{
    struct MergedBoundScript
    {
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
        bool IsValid() const { return spChildScript.pObject || spParentScript.pObject; }
    };
}

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
        typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> ScriptPtr;

        struct QueuedObject
        {
            ObjectPtr spObject;         // 0x00
            BSScript::MergedBoundScript kScript;   // 0x08
        };

        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Slot10();
        virtual void Slot11();
        virtual void Slot12(unsigned __int64 akHandle, const ObjectPtr& aspObject, const BSScript::MergedBoundScript& akScript, bool abFlag);

        class ResolveObjectListFunctor;
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    T* GetData() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

class GameScript::ObjectBindPolicy::ResolveObjectListFunctor
{
public:
    BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList);

    ObjectBindPolicy& rObjBindPolicy;
};

// src: PC_PDB_2019 0x14131f1e0
BSContainer::ForEachResult GameScript::ObjectBindPolicy::ResolveObjectListFunctor::operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList)
{
    ObjectBindPolicy& policy = rObjBindPolicy;
    QueuedObject* data = const_cast<BSTSmallSharedArray<QueuedObject>&>(akList).GetData();
    for (uint32_t i = 0; i < akList.uiSize; ++i)
    {
        const QueuedObject& obj = data[i];
        if (obj.spObject.pObject && obj.kScript.IsValid())
            policy.Slot12(akHandle, obj.spObject, obj.kScript, false);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_14131f1e0

// @f4 0x14131f280
namespace f4m_14131f280 {
struct Target;
void FUN_14131bee0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14131f280(Target** slot)
{
    FUN_14131bee0(*slot);
    return 1;
}
}   // namespace f4m_14131f280

// @f4 0x14131f2a0
namespace f4m_14131f2a0 {
struct VariantValue_14131f2a0 {
    uint32_t type;        
    uint32_t unk04;       
    union {
        uint64_t raw;     
        void* pointer;    
    } payload;            
    uint64_t unk30;       
    uint64_t unk38;       
};

extern "C" void FUN_141323740(void* dest, void* source);
extern "C" void FUN_141324da0(VariantValue_14131f2a0* value);
extern "C" void FUN_141323e90(void* dest);

void FUN_14131f2a0(void* unused1, void* unused2, VariantValue_14131f2a0* source)
{
    VariantValue_14131f2a0 value;
    value.type = source->type;
    if (source->type == 1)
        FUN_141323740(&value.payload, &source->payload);
    else
        value.payload.raw = source->payload.raw;
    FUN_141324da0(&value);
    if (value.type == 1)
        FUN_141323e90(&value.payload);
}
}   // namespace f4m_14131f2a0
