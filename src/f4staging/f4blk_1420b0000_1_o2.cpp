// src/f4staging/f4blk_1420b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdarg.h>

// @f4 0x1420b1340
namespace f4m_1420b1340 {
// src: PC_PDB_2019 0x1420b1340
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; } } } } }
namespace Scaleform { namespace GFx { namespace AS3 { class SlotInfo; } } }
namespace Scaleform { namespace GFx { class ASString; } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object {
public:
    virtual class Scaleform::GFx::AS3::SlotInfo const * InitializeOnDemand(class Scaleform::GFx::AS3::SlotInfo const *, class Scaleform::GFx::ASString const &, class Scaleform::GFx::AS3::Instances::fl::Namespace const &, unsigned __int64 &);
};
}
}
}

class Scaleform::GFx::AS3::SlotInfo const * Scaleform::GFx::AS3::Object::InitializeOnDemand(class Scaleform::GFx::AS3::SlotInfo const * arg0, class Scaleform::GFx::ASString const &, class Scaleform::GFx::AS3::Instances::fl::Namespace const &, unsigned __int64 &)
{
    return arg0;
}
}   // namespace f4m_1420b1340

// @f4 0x1420b1350
namespace f4m_1420b1350 {
void* FUN_142936d6e(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace GFx {
class InteractiveObject
{
public:
    char pad[8];
    int RefCount;
    void AddRef() { ++RefCount; }
};
}

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& o) { if (o.pObject) o.pObject->AddRef(); pObject = o.pObject; }
};

template<class T, class A, class P>
struct ArrayDataBase
{
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class T, class A, class P>
struct ArrayData : public ArrayDataBase<T, A, P> {};

template<class D>
struct ArrayBase
{
    typedef Ptr<GFx::InteractiveObject> T;
    void FUN_1420b1350(uint64_t index, const T& val);
    D Data;
};

template<class D>
void ArrayBase<D>::FUN_1420b1350(uint64_t index, const T& val)
{
    uint64_t oldSize = Data.Size;
    Data.ResizeNoConstruct(this, oldSize + 1);
    uint64_t newSize = oldSize + 1;
    if (newSize > oldSize)
    {
        T* p = Data.Data + oldSize;
        for (uint64_t n = newSize - oldSize; n; --n, ++p)
            ::new (p) T();
    }
    if (index < Data.Size - 1)
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(T));
    ::new (Data.Data + index) T(val);
}

// src: PC_PDB_2019 0x1420b1350
template struct ArrayBase<ArrayData<Ptr<GFx::InteractiveObject>, AllocatorLH<Ptr<GFx::InteractiveObject>, 323>, ArrayDefaultPolicy> >;

}
}   // namespace f4m_1420b1350

// @f4 0x1420b1420
namespace f4m_1420b1420 {
// src: PDB 1.10.155

extern "C" void FUN_1420cb2a0(void* self, const void* heap, size_t newSize);
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);

struct RefObj_1420b1420 {
    uint64_t f00[1];
    uint32_t RefCount;
};

struct Ptr_1420b1420 {
    RefObj_1420b1420* pObject;
    Ptr_1420b1420() : pObject(0) {}
    Ptr_1420b1420(const Ptr_1420b1420& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
};

struct ArrDataDH_1420b1420 {
    Ptr_1420b1420* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    void Resize(size_t newSize) {
        size_t oldSize = Size;
        FUN_1420cb2a0(this, pHeap, newSize);
        if (newSize > oldSize) {
            Ptr_1420b1420* p = Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (size_t i = 0; i < cnt; ++i, ++p) {
                ::new (p) Ptr_1420b1420();
            }
        }
    }
};

struct ArrBase_1420b1420 {
    ArrDataDH_1420b1420 Data;

    void InsertAt_1420b1420(size_t index, const Ptr_1420b1420& val);
};

void ArrBase_1420b1420::InsertAt_1420b1420(size_t index, const Ptr_1420b1420& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1) {
        FUN_142936d6e(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(Ptr_1420b1420));
    }
    ::new (Data.Data + index) Ptr_1420b1420(val);
}
}   // namespace f4m_1420b1420

// @f4 0x1420b14f0
namespace f4m_1420b14f0 {
class Source_1420b14f0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();
};

void FUN_1422046a0(void* context, void* result);
void FUN_1422040a0(void* context);

void FUN_1420b14f0(Source_1420b14f0* source, void* context)
{
    void* result = source->unkc8();

    if (result != 0)
        FUN_1422046a0(context, result);
    else
        FUN_1422040a0(context);
}
}   // namespace f4m_1420b14f0

// @f4 0x1420b1530
namespace f4m_1420b1530 {
// src: PC_PDB_2019 0x1420b1530
namespace Scaleform { namespace GFx { namespace AS3 {

class MovieRoot
{
public:
    enum ActionLevel { AL_Highest, AL_High, AL_Manual, AL_Frame };
    struct ActionEntry
    {
        ActionEntry* pNextEntry;
        char data[0x60];
    };
    struct ActionQueueEntry
    {
        ActionEntry* pActionRoot;
        ActionEntry* pInsertEntry;
        ActionEntry* pLastEntry;
    };
    struct ActionQueueType
    {
        ActionEntry* GetNewEntry();
        ActionEntry* InsertEmptyAction(ActionLevel lvl)
        {
            ActionEntry* pnewEntry = GetNewEntry();
            ActionQueueEntry& queue = Entries[lvl];
            if (!queue.pInsertEntry)
            {
                pnewEntry->pNextEntry = queue.pActionRoot;
                queue.pActionRoot = pnewEntry;
            }
            else
            {
                pnewEntry->pNextEntry = queue.pInsertEntry->pNextEntry;
                queue.pInsertEntry->pNextEntry = pnewEntry;
            }
            queue.pInsertEntry = pnewEntry;
            if (!pnewEntry->pNextEntry)
                queue.pLastEntry = pnewEntry;
            ++ModId;
            return pnewEntry;
        }
        ActionQueueEntry Entries[1]; // indexed by level
        char pad18[0x90];
        int ModId;                   // 0xa8
    };
    ActionEntry* InsertEmptyAction(ActionLevel lvl);
    char pad[0x88];
    ActionQueueType ActionQueue; // 0x88
};

MovieRoot::ActionEntry* MovieRoot::InsertEmptyAction(ActionLevel lvl)
{
    return ActionQueue.InsertEmptyAction(lvl);
}

} } }
}   // namespace f4m_1420b1530

// @f4 0x1420b15a0
namespace f4m_1420b15a0 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace MovieRoot {

struct ActionEntry {
    ActionEntry* next;
};

enum ActionLevel {
    ActionLevel_Base = 0
};

struct ActionQueueType {
    struct Queue {
        ActionEntry* head;
        ActionEntry* tail;
        ActionEntry* lastWithoutNext;
    };

    Queue queues[7];
    uint32_t count;

    ActionEntry* GetNewEntry();

    ActionEntry* InsertEntry(ActionLevel level);
};

ActionEntry* ActionQueueType::InsertEntry(ActionLevel level)
{
    ActionEntry* entry = GetNewEntry();
    Queue& queue = queues[(int)level];
    if (!queue.tail) {
        entry->next = queue.head;
        queue.head = entry;
    } else {
        entry->next = queue.tail->next;
        queue.tail->next = entry;
    }
    queue.tail = entry;
    if (!entry->next) {
        queue.lastWithoutNext = entry;
    }
    ++count;
    return entry;
}

}}}}
}   // namespace f4m_1420b15a0

// @f4 0x1420b1650
namespace f4m_1420b1650 {
struct Vec8_1420b1650 {
    float x;
    float y;
    float z;
    float w;
    float a;
    float b;
    float c;
    float d;
};

void FUN_1420cfec0(Vec8_1420b1650* out, const Vec8_1420b1650* in);

Vec8_1420b1650* FUN_1420b1650(Vec8_1420b1650* self)
{
    Vec8_1420b1650 copy;
    copy.x = self->x;
    copy.y = self->y;
    copy.z = self->z;
    copy.w = self->w;
    copy.a = self->a;
    copy.b = self->b;
    copy.c = self->c;
    copy.d = self->d;
    FUN_1420cfec0(self, &copy);
    return self;
}
}   // namespace f4m_1420b1650

// @f4 0x1420b18a0
namespace f4m_1420b18a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
namespace GFx
{
class Value;
namespace AS3
{

class MovieRoot
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual bool unknown1d0(char const*, Value*, char const*, va_list);
};

}
}
}

bool FUN_1420b18a0(Scaleform::GFx::AS3::MovieRoot* object, char const* methodName, Scaleform::GFx::Value* thisValue, char const* format, ...)
{
    va_list args;
    va_start(args, format);
    return object->unknown1d0(methodName, thisValue, format, args);
}
}   // namespace f4m_1420b18a0
