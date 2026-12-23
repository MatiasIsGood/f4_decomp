// src/f4staging/f4blk_142220000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142224050
namespace f4m_142224050 {
void* FUN_142080150(void* object);
void* FUN_1422175f0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142224050(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1422175f0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142224050

// @f4 0x142224090
namespace f4m_142224090 {
void* FUN_142080150(void* object);
void* FUN_1422178b0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142224090(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1422178b0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142224090

// @f4 0x1422240d0
namespace f4m_1422240d0 {
void* FUN_142080150(void* object);
void* FUN_1422179d0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1422240d0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1422179d0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1422240d0

// @f4 0x142224110
namespace f4m_142224110 {
extern uint8_t DAT_142ed2500;

void* FUN_142080150(void* arg);
void* FUN_142217200(void*,void*);
void FUN_1420be0d0(void* target, void* object);

void FUN_142224110(void* target, void* arg1, void* arg2)
{
    void* object = FUN_142080150(arg2);
    if (object != 0)
    {
        FUN_142217200(object, arg2);
        *(void**)object = &DAT_142ed2500;
        *(void**)((char*)object + 0x98) = 0;
        *(void**)((char*)object + 0x90) = 0;
        *(void**)((char*)object + 0xa8) = 0;
        *(void**)((char*)object + 0xa0) = 0;
        *(uint16_t*)((char*)object + 0xb0) = 0;
    }
    else
    {
        object = 0;
    }
    FUN_1420be0d0(arg1, object);
}
}   // namespace f4m_142224110

// @f4 0x142224190
namespace f4m_142224190 {
void* FUN_142080150(void* object);
void* FUN_142217c10(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142224190(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142217c10(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142224190

// @f4 0x1422241d0
namespace f4m_1422241d0 {
void* FUN_142080150(void* object);
void* FUN_142217e10(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1422241d0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142217e10(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1422241d0

// @f4 0x142224210
namespace f4m_142224210 {
void* FUN_142080150(void* object);
void* FUN_142217fa0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142224210(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142217fa0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142224210

// @f4 0x142224250
namespace f4m_142224250 {
void* FUN_142080150(void* object);
void* FUN_142218150(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_142224250(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_142218150(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_142224250

// @f4 0x142224290
namespace f4m_142224290 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char DAT_142ed0780[];
extern unsigned char DAT_142ed4400[];
Object* FUN_142080150(void*, void*, void*);
void FUN_1420be0d0(void*, Object*);
void FUN_142166f40(Object*, void*);

void FUN_142224290(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(FUN_142080150(apArg3, apArg2, apArg3));
    Object* value3;
    if (result != 0)
    {
        FUN_142166f40(result, apArg3);
        result->m0 = DAT_142ed0780;
        Object2* object2 = result->m28;
        Object3* object3 = object2->m80;
        Object4* object4 = object3->m10;
        Object5* object5 = object4->m208;
        Object5* object5b = (Object5*)((uint8_t*)object5 + 0x40);
        result->m40 = object5b;
        object5b->m18++;
        result->m48 = 0;
        (&result->m50)[0] = 0;
        result->m58 = 2;
        result->m5c &= 0xc0;
        result->m0 = DAT_142ed4400;
        value3 = result;
    }
    else
    {
        value3 = 0;
    }
    FUN_1420be0d0(apArg2, value3);
}
}   // namespace f4m_142224290

// @f4 0x1422243b0
namespace f4m_1422243b0 {
struct Owner_1422243b0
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
    void* unk48;
};

struct Target_1422243b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool FUN_1422243b0(Owner_1422243b0* owner)
{
    Target_1422243b0* target = (Target_1422243b0*)owner->unk48;
    if (target != 0)
        return (target->flags >> 1) & 1;
    return false;
}
}   // namespace f4m_1422243b0

// @f4 0x1422243d0
namespace f4m_1422243d0 {
struct Owner_1422243d0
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
    void* unk48;
};

struct Target_1422243d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool FUN_1422243d0(Owner_1422243d0* owner)
{
    Target_1422243d0* target = (Target_1422243d0*)owner->unk48;
    if (target != 0)
        return ((target->flags >> 2) & 1) != 0;
    return false;
}
}   // namespace f4m_1422243d0

// @f4 0x1422243f0
namespace f4m_1422243f0 {
// src: PC_PDB_2019 0x1422243f0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_events
                {
                    // An event dispatcher; the implementation behind pImpl keeps its flags at 0x10.
                    class EventDispatcher
                    {
                    public:
                        bool MayHaveEnterFrameHandler() const;

                    private:
                        struct EventDispatcherImpl
                        {
                            uint8_t m_reserved[0x10];
                            unsigned short Flags;
                        };

                        uint8_t m_reserved[0x48];
                        EventDispatcherImpl* pImpl;
                    };

                    // src: PC_PDB_2019 0x1422243f0
                    bool EventDispatcher::MayHaveEnterFrameHandler() const
                    {
                        return pImpl ? (pImpl->Flags & 1) != 0 : false;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422243f0

// @f4 0x142224410
namespace f4m_142224410 {
struct Object_142224410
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
    void* child;   
};

struct Child_142224410
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;   
};

bool FUN_142224410(Object_142224410* object)
{
    Child_142224410* child = (Child_142224410*)object->child;
    if (child != 0)
        return ((child->flags >> 6) & 1) != 0;
    return false;
}
}   // namespace f4m_142224410

// @f4 0x142224430
namespace f4m_142224430 {
struct ExtraData_142224430
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;     
};

struct Object_142224430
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
    ExtraData_142224430* extra;   
};

uint32_t FUN_142224430(Object_142224430* object)
{
    ExtraData_142224430* extra = object->extra;
    if (extra != 0)
        return (extra->flags >> 5) & 1;
    return 0;
}
}   // namespace f4m_142224430

// @f4 0x142224450
namespace f4m_142224450 {
struct DataHolder_142224450
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t flags;     
};

struct Owner_142224450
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
    DataHolder_142224450* holder;   
};

bool FUN_142224450(Owner_142224450* owner)
{
    DataHolder_142224450* holder = owner->holder;
    if (holder != 0)
        return ((holder->flags >> 3) & 1) != 0;
    return false;
}
}   // namespace f4m_142224450

// @f4 0x142224680
namespace f4m_142224680 {
// src: PC_PDB_2019 0x142224680

namespace Scaleform {
namespace GFx {

class DisplayObject;

class ASString {
public:
    const void* pNode;
};

namespace EventId {
enum IdCode {
    Id_Dummy = 0
};
}

namespace AS3 {

class EventChains {
public:
    void RemoveFromChain(EventId::IdCode id, GFx::DisplayObject* obj);
};

namespace Instances {
namespace fl_events {

struct ChainHolder142224680 {
    char f00[0x10];
    char* f10;              // 0x10
    char f18[0x138];
    EventChains chains;     // 0x150
    char f151[0xef];
    const void* s240;       // 0x240
    char f248[0x20];
    const void* s268;       // 0x268
    const void* s270;       // 0x270
    const void* s278;       // 0x278
    const void* s280;       // 0x280
    char f288[0x38];
    const void* s2c0;       // 0x2c0
    char f2c8[0x10];
    const void* s2d8;       // 0x2d8
    const void* s2e0;       // 0x2e0
    const void* s2e8;       // 0x2e8
    char f2f0[0x08];
    const void* s2f8;       // 0x2f8
    const void* s300;       // 0x300
    const void* s308;       // 0x308
    char f310[0x08];
    const void* s318;       // 0x318
    const void* s320;       // 0x320
};

struct VM142224680 {
    char f00[0x2d0];
    ChainHolder142224680* holder; // 0x2d0
};

struct Traits142224680 {
    char f00[0x70];
    unsigned char f70_low : 5; // 0x70
    unsigned char f70_b5 : 1;
    char f71[0x07];
    unsigned int f78;       // 0x78
    char f7c[0x04];
    VM142224680* vm;        // 0x80
};

struct Counter142224680 {
    char f00[0x12];
    unsigned char c12;      // 0x12
    unsigned char c13;      // 0x13
};

class EventDispatcher {
public:
    char f00[0x28];
    unsigned long long traitsRaw; // 0x28
    char f30[0x18];
    Counter142224680* counter;    // 0x48
    char f50[0x10];
    GFx::DisplayObject* dispObj;  // 0x60

protected:
    void OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener);
};

void EventDispatcher::OnRemoveEventListener(const ASString& type, bool useCapture, unsigned long long listener) {
    Traits142224680* tr = (Traits142224680*)(traitsRaw & ~1ULL);
    VM142224680* vm = tr->vm;
    ChainHolder142224680* h = vm->holder;
    if (!h) {
        return;
    }
    const void* s = type.pNode;
    int id;
    if (s == h->s270) {
        *(unsigned int*)(h->f10 + 0x2f80) |= 0x80000u;
        id = 2;
    } else if (s == h->s278) {
        id = 0x1000015;
    } else if (s == h->s280) {
        id = 0x1000016;
    } else if (s == h->s240) {
        id = 0x1000011;
    } else if (s == h->s268) {
        id = 0x1000012;
    } else if (s == h->s2c0) {
        id = 0x1000013;
    } else {
        if (h->s2e8 == s || h->s308 == s || h->s2d8 == s || h->s2e0 == s ||
            h->s300 == s || h->s2f8 == s || h->s320 == s || h->s318 == s) {
            if (useCapture) {
                if (counter->c12 < 0xff) {
                    --counter->c12;
                }
            } else {
                if (counter->c13 < 0xff) {
                    --counter->c13;
                }
            }
        }
        return;
    }

    if (listener != 0) {
        return;
    }
    Traits142224680* trRaw = (Traits142224680*)traitsRaw;
    switch (trRaw->f78) {
    case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
    case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b: case 0x1c: case 0x1d:
        if (((unsigned char)~((unsigned char)(((const unsigned char*)trRaw)[0x70] >> 5))) & 1) {
            vm->holder->chains.RemoveFromChain((EventId::IdCode)id, dispObj);
        }
        break;
    default:
        break;
    }
}

}
}
}
}
}
}   // namespace f4m_142224680

// @f4 0x1422247d0
namespace f4m_1422247d0 {
// src: PC_PDB_2019 0x1422247d0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Alloc are named by their offset)
    class MemoryHeap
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
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, 0); }
        static void* Realloc(void* oldPtr, size_t newSize) { return DAT_146577eb0->Realloc(oldPtr, newSize); }
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object;
            class Traits;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer and from another pointer,
            // the destructor, operator=, AddRef, Release); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                SPtr(const SPtr& other) : pObject(other.pObject) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other);

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base): the ActionScript display object
                    class DisplayObject : public GASRefCountBase
                    {
                    };
                }
            }
        }
    }

    // the library's ConstructArray helper (the SDK's name), reduced to the one form this function uses
    template <class T>
    inline void ConstructArray(T* pdata, size_t count, const T& val)
    {
        for (size_t i = 0; i < count; ++i)
            new (pdata + i) T(val);
    }

    // src: PDB 1.10.155 (class template, members pHeap, Size, Reserved, Static and Data, PushBack); the inline buffer holds 32 elements
    template <class T, int Count, int Tag>
    class ArrayStaticBuff
    {
    public:
        typedef T ValueType;

        void PushBack(const T& val);

    private:
        MemoryHeap* pHeap;
        size_t Size;
        size_t Reserved;
        ValueType Static[Count];
        ValueType* Data;
    };

    // written after the Scaleform GFx 4.3 source: appends to the fixed buffer while it has room; when it is full the
    // storage moves to the heap at twice the size (the references are moved by a block copy and the rest filled with null
    // pointers), and a full heap array doubles through a realloc; then the value is stored at the end
    template <>
    void ArrayStaticBuff<GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>, 32, 2>::PushBack(const GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>& val)
    {
        const int Count = 32;
        typedef GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject> T;

        if (Size < Count)
        {
            Static[Size++] = val;
            return;
        }
        if (Size == Count)
        {
            Reserved *= 2;
            Data = static_cast<T*>(pHeap ? pHeap->Alloc(Reserved * sizeof(T), 0) : Memory::AllocAutoHeap(this, Reserved * sizeof(T)));
            memcpy(Data, Static, sizeof(Static));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        else if (Size >= Reserved)
        {
            Reserved *= 2;
            Data = static_cast<T*>(Memory::Realloc(Data, Reserved * sizeof(T)));
            ConstructArray(Data + Size, Reserved - Size, T());
        }
        Data[Size++] = val;
    }

}
}   // namespace f4m_1422247d0

// @f4 0x142224b70
namespace f4m_142224b70 {
struct Object_142224f10;

struct Value_142224b70 {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Element_142224b70 {
    uint64_t unk00;
    Value_142224b70 value;
};

struct Container_142224b70 {
    Element_142224b70* data;   
    uint64_t size;             
};
void FUN_142224f80(Object_142224f10*, Object_142224f10*, uint64_t);
void FUN_1420c6b30(Value_142224b70* value);
void FUN_1420c6890(Value_142224b70* value);
void FUN_142936d6e(void* dest, const void* src, uint64_t size);

void FUN_142224b70(Container_142224b70* container, uint64_t index)
{
    if (container->size == 1) {
        FUN_142224f80(reinterpret_cast<Object_142224f10*>(container), reinterpret_cast<Object_142224f10*>(container), 0);
        return;
    }

    Value_142224b70* value = &container->data[index].value;
    int32_t bits = value->bits;
    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            FUN_1420c6b30(value);
        else
            FUN_1420c6890(value);
    }

    uint64_t remaining = container->size - index - 1;
    FUN_142936d6e(&container->data[index], &container->data[index + 1], remaining * sizeof(Element_142224b70));
    --container->size;
}
}   // namespace f4m_142224b70

// @f4 0x142224c20
namespace f4m_142224c20 {
// src: PC_PDB_2019 0x142224c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, comparison)
    template <class Item>
    class Ptr
    {
    public:
        bool operator==(const Item* other) const { return pObject == other; }

        Item* pObject;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class Item, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class Item, class Heap, class Growth>
    struct ArrayDataBase
    {
        Item* Data;
        unsigned __int64 Size;
        Growth Policy;
    };

    template <class Item, class Heap, class Growth>
    struct ArrayData : public ArrayDataBase<Item, Heap, Growth>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveAt)
    template <class Item, class Heap, class Growth>
    class ArrayBase<ArrayData<Item, Heap, Growth> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        Item& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveAt(unsigned __int64 index);

        ArrayData<Item, Heap, Growth> Data;
    };

    template <class Item, int Id, class Growth>
    class ArrayLH : public ArrayBase<ArrayData<Item, AllocatorLH<Item, Id>, Growth> >
    {
    };

    // src: PDB 1.10.155 (members)
    template <class Key, class Mapped>
    struct HashNode
    {
        Key First;
        Mapped Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class Item>
    struct HashsetNodeEntry
    {
        __int64 NextInChain;
        Item Value;

        bool IsEmpty() const { return NextInChain == -2; }   // an empty slot's chain mark
    };

    // src: PDB 1.10.155 (member, table layout, iterators, E)
    template <class Item, class Slot>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}

            Item& operator*() const { return const_cast<HashSetBase*>(this->pHash)->E(this->Index).Value; }
            Item* operator->() const { return &(operator*()); }
        };

        Slot& E(unsigned __int64 index) const { return ((Slot*)(pTable + 1))[index]; }

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member, iterator types, Begin, End)
    template <class Key, class Mapped>
    class Hash
    {
    public:
        typedef HashSetBase<HashNode<Key, Mapped>, HashsetNodeEntry<HashNode<Key, Mapped> > > NodeSet;
        typedef typename NodeSet::Iterator Iterator;

        Iterator Begin() { return mHash.Begin(); }
        Iterator End() { return mHash.End(); }

        NodeSet mHash;
    };

    namespace GFx
    {
        class MovieDefImpl;

        // src: PDB 1.10.155 (member)
        class ASString
        {
        public:
            struct ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base; the hash's template chain is written as one level)
        template <class Mapped>
        class ASStringHash : public Hash<ASString, Mapped>
        {
        };

        namespace AS3
        {
            class VM;
            class VMAbcFile;
            class Traits;

            namespace Abc
            {
                // src: PDB 1.10.155 (size; its members are not used here)
                class File
                {
                public:
                    uint8_t unknown000[0x170];
                };
            }

            namespace ASVM
            {
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.pObject; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (slots 0-7, member, GetVM)
            class Traits
            {
            public:
                virtual void ForEachChild_GC();
                virtual ~Traits();
                virtual void Finalize_GC();
                virtual bool IsGlobal() const;
                virtual void GetName() const;
                virtual void GetQualifiedName() const;
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown008[0x78];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, dereference)
            template <class Item>
            class SPtr
            {
            public:
                Item& operator*() const { return *pObject; }

                Item* pObject;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (members, kinds, helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kVTableInd = 7,
                    kVTableIndClosure = 17
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    uint8_t unknown000[0x8];
                    V2U _2;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsValidWeakRef() const;
                const Traits& GetTraits() const { return *value.VS._2.pTraits; }
                Object* GetClosure() const { return value.VS._2.VObj; }

                unsigned long Flags;
                void* Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (GetValueTraits)
            class VM
            {
            public:
                Traits& GetValueTraits(const Value& value) const;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base, nested types, RemoveListenersForMovieDef)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        struct Listener
                        {
                            unsigned int Priority;
                            Value mFunction;
                        };

                        typedef ArrayLH<Listener, 2, ArrayDefaultPolicy> ListenerList;

                        struct ListenersHash : public ASStringHash<ListenerList*>
                        {
                        };

                    protected:
                        void RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash);
                    };

                    void EventDispatcher::RemoveListenersForMovieDef(MovieDefImpl* defimpl, ListenersHash& hash)
                    {
                        for (ListenersHash::Iterator pos = hash.Begin(); pos != hash.End(); ++pos)
                        {
                            ListenerList* listeners = pos->Second;
                            for (unsigned __int64 index = 0; index < listeners->GetSize();)
                            {
                                Listener& entry = (*listeners)[index];
                                VMAbcFile* file = 0;

                                if (entry.mFunction.IsValidWeakRef())
                                {
                                    // a method slot names its traits directly; a closure through its object
                                    switch (entry.mFunction.GetKind())
                                    {
                                    case Value::kVTableInd:
                                        file = entry.mFunction.GetTraits().GetFilePtr();
                                        break;
                                    case Value::kVTableIndClosure:
                                        file = entry.mFunction.GetClosure()->GetTraits().GetFilePtr();
                                        break;
                                    default:
                                        file = GetVM().GetValueTraits(entry.mFunction).GetFilePtr();
                                        break;
                                    }

                                    if (file)
                                    {
                                        const ASVM::AbcFileWithMovieDef& abcFile =
                                            static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                        if (abcFile.pDefImpl == defimpl)
                                        {
                                            listeners->RemoveAt(index);
                                            continue;
                                        }
                                    }
                                }
                                ++index;
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142224c20

// @f4 0x142224da0
namespace f4m_142224da0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142224c20(Object*, void*, void*);

void FUN_142224da0(Object* apArg1, void* apArg2)
{
    if (apArg1->m48 != 0)
    {
        FUN_142224c20(apArg1, apArg2, apArg1->m48);
        FUN_142224c20(apArg1, apArg2, &apArg1->m48->m8);
    }
}
}   // namespace f4m_142224da0

// @f4 0x142224de0
namespace f4m_142224de0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class WeakProxy;
}
}
}

namespace Scaleform {
namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Object;

class Class;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class Function;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
class ThunkFunction;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Namespace;
}
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
class Traits;
}
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Traits;

class Value
{
public:
    union Extra
    {
        Scaleform::GFx::AS3::WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        Scaleform::GFx::ASStringNode* VStr;
        Scaleform::GFx::AS3::Object* VObj;
        Scaleform::GFx::AS3::Class* VClass;
        Scaleform::GFx::AS3::Instances::Function* VFunct;
        const Scaleform::GFx::AS3::ThunkInfo* VThunk;
        Scaleform::GFx::AS3::Instances::ThunkFunction* VThunkFunct;
        Scaleform::GFx::AS3::Instances::fl::Namespace* VNs;
        Scaleform::GFx::AS3::InstanceTraits::Traits* ITr;
        Scaleform::GFx::AS3::ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Scaleform::GFx::AS3::Object* VObj;
        const Scaleform::GFx::AS3::Traits* pTraits;
    };

    struct VStruct
    {
        Scaleform::GFx::AS3::Value::V1U _1;
        Scaleform::GFx::AS3::Value::V2U _2;
    };

    union VU
    {
        double VNumber;
        Scaleform::GFx::AS3::Value::VStruct VS;
    };

    unsigned long Flags;
    Scaleform::GFx::AS3::Value::Extra Bonus;
    Scaleform::GFx::AS3::Value::VU value;
};
}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        unsigned int Priority;
        Scaleform::GFx::AS3::Value mFunction;
    };
};
}
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142224de0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher::Listener) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_142224de0

// @f4 0x142224e80
namespace f4m_142224e80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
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
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;
void FUN_1422197f0(void*);

namespace Scaleform {
template <int Stat>
class NewOverrideBase
{
public:
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_events {
class EventDispatcher
{
public:
    class ListenersHash
    {
    public:
        void* pTable;
    };

    struct EventDispatcherImpl : public NewOverrideBase<323>
    {
        ListenersHash CaptureListeners;
        ListenersHash Listeners;
        unsigned short Flags;
        unsigned char CaptureButtonHandlersCnt;
        unsigned char ButtonHandlersCnt;
    };
};
}
}
}
}

template <class T>
class AutoPtr
{
public:
    void Reset(T* p, bool owner);
    T* pObject;
    bool Owner;
};

typedef GFx::AS3::Instances::fl_events::EventDispatcher::EventDispatcherImpl EventDispatcherImpl;

// src: PC_PDB_2019 0x142224e80
template <>
void AutoPtr<EventDispatcherImpl>::Reset(EventDispatcherImpl* p, bool owner)
{
    if (pObject != p)
    {
        if (pObject != 0 && Owner)
        {
            EventDispatcherImpl* old = pObject;
            Owner = false;
            FUN_1422197f0(&old->Listeners);   // ~EventDispatcherImpl: ~ListenersHash, last member first
            FUN_1422197f0(&old->CaptureListeners);
            DAT_146577eb0->Free(old);
        }
        pObject = p;
    }
    Owner = (p != 0 && owner) ? true : false;
}
}
}   // namespace f4m_142224e80

// @f4 0x142224f10
namespace f4m_142224f10 {
struct Element_142224f10
{
    uint32_t unk00;      
    uint32_t unk04;      
    uint32_t unk08;      
    uint32_t unk0c;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
};

struct Object_142224f10
{
    Element_142224f10* data;
    uint64_t size;
};

void FUN_142224f80(Object_142224f10* array, Object_142224f10* other, uint64_t count);

void FUN_142224f10(Object_142224f10* array, uint64_t count)
{
    uint64_t oldSize = array->size;
    FUN_142224f80(array, array, count);

    if (count > oldSize)
    {
        Element_142224f10* element = &array->data[oldSize];
        uint64_t remaining = count - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace f4m_142224f10

// @f4 0x142224f80
namespace f4m_142224f80 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): resizing without constructing; shrinking releases the dropped values.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 {
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kThunk = 9
    };
    enum
    {
        kKindMask = 0x1F,
        kWeakRef = 0x200
    };

    struct VU
    {
        UPInt First;   // the value union, copied as two words
        UPInt Second;
    };

    Value() : Flags(kUndefined), pWeakProxy(0) {}
    Value(const Value& other) : Flags(other.Flags), pWeakProxy(other.pWeakProxy), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunk; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal; the shared symbol list does not name it

public:
    unsigned Flags;
    void* pWeakProxy;
    VU value;
};

namespace Instances { namespace fl_events {
class EventDispatcher
{
public:
    struct Listener
    {
        Listener() : Priority(0) {}

        int Priority;
        Value mValue;
    };
};
} }
} }

// src: PC_PDB_2019 0x142224f80
template void ArrayDataBase<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, AllocatorLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

}
}   // namespace f4m_142224f80
