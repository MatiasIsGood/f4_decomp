// src/f4staging/f4blk_142140000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <d3d11.h>

// @f4 0x14214f0c0
namespace f4m_14214f0c0 {
// src: PC_PDB_2019 0x14214f0c0

namespace Scaleform
{
namespace Render
{

class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    virtual void Release();

    volatile long m_refCount;   // +0x08
};

void RenderBuffer::Release()
{
    if (_InterlockedDecrement(&m_refCount) == 0)
        delete this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214f0c0

// @f4 0x14214f0e0
namespace f4m_14214f0e0 {
extern "C" void FUN_14210ec90(void* pFence);

struct FenceWrapper
{
    uint8_t pad0[0x8];
    volatile int refCount;
    uint8_t padc[0x4];
    void* pNext;
    void* pPrev;
};

struct RenderSync
{
    uint8_t pad0[0xb8];
    void* pDeviceContext;
    uint8_t padc0[0x8];
    FenceWrapper* pNextEndFrameFence;

    void FUN_14214f0e0(uint64_t handle);
};

void RenderSync::FUN_14214f0e0(uint64_t handle)
{
    if (handle != 0)
    {
        FUN_14210ec90((FenceWrapper*)handle);
        if (((FenceWrapper*)handle)->refCount == 1)
        {
            ((FenceWrapper*)handle)->pNext = pNextEndFrameFence;
            ((FenceWrapper*)handle)->pPrev = &pDeviceContext;
            pNextEndFrameFence->pPrev = (FenceWrapper*)handle;
            pNextEndFrameFence = (FenceWrapper*)handle;
        }
    }
}
}   // namespace f4m_14214f0e0

// @f4 0x14214f140
namespace f4m_14214f140 {
// Empty stub: returns immediately without touching any state.
void FUN_14214f140() {
}
}   // namespace f4m_14214f140

// @f4 0x14214f150
namespace f4m_14214f150 {
void FUN_14214f150(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_14214f150

// @f4 0x14214f180
namespace f4m_14214f180 {
void FUN_14214f180(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_14214f180

// @f4 0x14214f1b0
namespace f4m_14214f1b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct MeshCacheItem
{
    MeshCacheItem* previous;
    MeshCacheItem* next;
    uint8_t unknown010[0x08];
    int32_t slotIndex;
    uint8_t unknown01c[0x04];
    uint8_t unknown020[0x20];
    int64_t size;
};

struct MeshCacheListSet
{
    uint8_t unknown000[0x08];
    struct ListSlot
    {
        uint8_t unknown000[0x10];
        int64_t unknown010;
    } Slots[6];
};

}

}

void FUN_14214f1b0(Scaleform::Render::MeshCacheListSet* object, Scaleform::Render::MeshCacheItem* item)
{
    item->previous->next = item->next;
    item->next->previous = item->previous;
    int32_t slot = item->slotIndex;
    item->previous = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    item->next = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    object->Slots[slot].unknown010 -= item->size;
}
}   // namespace f4m_14214f1b0

// @f4 0x14214f1f0
namespace f4m_14214f1f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    bool RequiresBlend() const;
};

}

}

extern float DAT_142c48d60;

bool FUN_14214f1f0(const Scaleform::Render::Cxform* object)
{
    return DAT_142c48d60 > object->M[0][3];
}
}   // namespace f4m_14214f1f0

// @f4 0x14214f200
namespace f4m_14214f200 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_14214f210(void*);

void FUN_14214f200(Object* apArg1)
{
    FUN_14214f210(&apArg1->m10);
}
}   // namespace f4m_14214f200

// @f4 0x14214f210
namespace f4m_14214f210 {
struct Image_14214f210 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual int GetFormat();
};

struct PrimitiveFillData_14214f210 {
    int type;
    unsigned char unk04[3];
    unsigned char unk07;
    char unk08[8];
    Image_14214f210* textures[2];

    bool RequiresBlend() const;
};

// src: PC_PDB_2019 0x14214f210
bool PrimitiveFillData_14214f210::RequiresBlend() const {
    switch (type) {
    case 0:
    case 1:
        return false;
    case 2:
        return unk07 != 0xff;
    case 5:
    case 9:
    case 11:
        for (int i = 0; i < 2; ++i) {
            if (textures[i]) {
                switch (textures[i]->GetFormat()) {
                case 3:
                case 4:
                case 54:
                case 56:
                case 63:
                case 200:
                    break;
                default:
                    return true;
                }
            }
        }
        return false;
    default:
        return true;
    }
}
}   // namespace f4m_14214f210

// @f4 0x14214f3d0
namespace f4m_14214f3d0 {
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

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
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
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class BlendPrimitive;

class RenderTarget;

class HAL
{
public:
    struct BlendStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::BlendPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pLayerAlpha;
        bool LayerAlphaCleared;
        bool NoLayerParent;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14214f3d0
template <>
void ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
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
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14214f3d0

// @f4 0x14214f480
namespace f4m_14214f480 {
// src: PC_PDB_2019 0x14214f480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their position only)
    class MemoryHeap
    {
    public:
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void slot4() = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return DAT_146577eb0->AllocAutoHeap(thisPtr, size, &info); }
        static void* Realloc(void* oldPtr, size_t newSize) { return DAT_146577eb0->Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { DAT_146577eb0->Free(ptr); }
    };

    // src: PDB 1.10.155 (struct template, allocation through the local heap)
    template <class T, int StatTag>
    struct AllocatorLH
    {
        static void* Alloc(const void* heapAddr, size_t size) { return Memory::AllocAutoHeap(heapAddr, size, AllocInfo(StatTag)); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Memory::Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Memory::Free(ptr); }
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, member Capacity)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t GetMinCapacity() const { return MinCap; }
        size_t GetGranularity() const { return Gran; }
        bool NeverShrinking() const { return NoShrink; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    namespace Render
    {
        class HAL
        {
        public:
            // src: PDB 1.10.155 (struct, size 0x310; the members are not used here)
            struct RenderTargetEntry
            {
                unsigned char unknown000[0x310];
            };
        };
    }

    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> >::Reserve(const void* pheapAddr, size_t newCapacity)
    {
        typedef AllocatorLH<Render::HAL::RenderTargetEntry, 2> Allocator;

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
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Realloc(Data, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            else
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Alloc(pheapAddr, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            Policy.SetCapacity(newCapacity);
        }
    }
}
}   // namespace f4m_14214f480

// @f4 0x14214f530
namespace f4m_14214f530 {
void FUN_14214f600(void* array, void* self, uint64_t newSize);

struct Element32_14214f530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner_14214f530 {
    Element32_14214f530* data;
    uint64_t size;
};

void FUN_14214f530(ArrayOwner_14214f530* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    FUN_14214f600(array, array, newSize);

    if (newSize > oldSize) {
        Element32_14214f530* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace f4m_14214f530

// @f4 0x14214f5a0
namespace f4m_14214f5a0 {
struct Container_14214f5a0 {
    uint8_t* data;       
    uint64_t count;      
};

void FUN_14214f6e0(Container_14214f5a0* container, Container_14214f5a0* unused, uint64_t newCount);
void FUN_14214a110(void* element, uint64_t count);

void FUN_14214f5a0(Container_14214f5a0* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    FUN_14214f6e0(container, container, newCount);
    if (newCount > oldCount)
        FUN_14214a110(container->data + oldCount * 0x310, newCount - oldCount);
}
}   // namespace f4m_14214f5a0

// @f4 0x14214f6e0
namespace f4m_14214f6e0 {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    namespace Render { namespace HAL { struct RenderTargetEntry { char data[0x310]; }; } }

    template <class T, int Stat>
    struct AllocatorLH {};

    template <int MinCap, int Gran, int NoShrink>
    struct ArrayConstPolicy {
        UPInt Capacity;
        UPInt GetCapacity() const { return Capacity; }
    };

    template <class T>
    struct ConstructorMov {
        static void DestructArray(T* p, UPInt count);
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase {
        T* Data;
        UPInt Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    };

    // src: PC_PDB_2019 0x14214f6e0
    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace f4m_14214f6e0

// @f4 0x14214f790
namespace f4m_14214f790 {
struct Node_14214f790
{
    virtual void unk00();
    virtual void unk08(int code);
    uint64_t unk08Data;                  
    Node_14214f790* next;                
};

struct Result_14214f790
{
    uint8_t unk00[0x20];                 
    void* firstValue;                    
    void* secondValue;                   
};

struct Intermediate_14214f790
{
    uint8_t unk00[0x20];                 
    Result_14214f790* result;            
};

struct Holder_14214f790
{
    Intermediate_14214f790* unk00;       
};

struct Manager_14214f790
{
    virtual void unk00() = 0; virtual void unk08() = 0; virtual void unk10() = 0; virtual void unk18() = 0;
    virtual void unk20() = 0; virtual void unk28() = 0; virtual void unk30() = 0; virtual void unk38() = 0;
    virtual void unk40() = 0; virtual void unk48() = 0; virtual void unk50() = 0; virtual void unk58() = 0;
    virtual void unk60() = 0; virtual void unk68() = 0; virtual void unk70() = 0; virtual void unk78() = 0;
    virtual void unk80() = 0; virtual void unk88() = 0; virtual void unk90() = 0; virtual void unk98() = 0;
    virtual void unka0() = 0; virtual void unka8() = 0; virtual void unkb0() = 0; virtual void unkb8() = 0;
    virtual void unkc0() = 0; virtual void unkc8() = 0; virtual void unkd0() = 0; virtual void unkd8() = 0;
    virtual void unke0() = 0; virtual void unke8() = 0; virtual void unkf0() = 0; virtual void unkf8() = 0;
    virtual void unk100() = 0; virtual void unk108() = 0; virtual void unk110() = 0; virtual void unk118() = 0;
    virtual void unk120() = 0; virtual void unk128() = 0; virtual void unk130() = 0; virtual void unk138() = 0;
    virtual void unk140() = 0; virtual void unk148() = 0; virtual void unk150() = 0; virtual void unk158() = 0;
    virtual void unk160() = 0; virtual void unk168() = 0; virtual void unk170() = 0; virtual void unk178() = 0;
    virtual void unk180() = 0; virtual void unk188() = 0; virtual void unk190() = 0; virtual void unk198() = 0;
    virtual void unk1a0() = 0; virtual void unk1a8() = 0; virtual void unk1b0() = 0; virtual void unk1b8() = 0;
    virtual void unk1c0() = 0; virtual void unk1c8() = 0; virtual void unk1d0() = 0; virtual void unk1d8() = 0;
    virtual void unk1e0() = 0; virtual void unk1e8() = 0; virtual void unk1f0() = 0; virtual void unk1f8() = 0;
    virtual void unk200() = 0; virtual void unk208() = 0; virtual void unk210() = 0; virtual void unk218() = 0;
    virtual void unk220() = 0; virtual void unk228() = 0; virtual void unk230() = 0; virtual void unk238() = 0;
    virtual void unk240() = 0; virtual void unk248() = 0; virtual void unk250() = 0; virtual void unk258() = 0;
    virtual void unk260() = 0; virtual void unk268() = 0; virtual void unk270() = 0; virtual void unk278() = 0;
    virtual void unk280() = 0; virtual void unk288() = 0; virtual void unk290() = 0; virtual void unk298() = 0;
    virtual void unk2a0() = 0; virtual void unk2a8() = 0; virtual void unk2b0() = 0; virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8(int code, void** first, void** second) = 0;
};

struct Object_14214f790
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20() = 0;
    uint64_t unk08Data;                  
    uint32_t flags;                      
    uint32_t unk14;                      
    uint64_t marker;                     
    Node_14214f790* head;                
    uint8_t unk28[0x250];                
    Holder_14214f790* holder;            
    uint64_t count;                      
    uint8_t unk288[0x38408];             
    Manager_14214f790* manager;          
};

static inline Node_14214f790* End_14214f790(uint64_t* marker)
{
    return marker ? reinterpret_cast<Node_14214f790*>(marker - 1) : 0;
}

bool FUN_14214f790(Object_14214f790* object)
{
    if (!object->unk20())
        return false;

    if (object->flags & 0x2000)
    {
        if (object->count > 0)
        {
            Manager_14214f790* manager = object->manager;
            Holder_14214f790* holder = object->holder;
            void* first;
            void* second;
            manager->unk2c8(1, &first, &second);

            Intermediate_14214f790* intermediate = holder->unk00;
            if (intermediate && first)
            {
                Result_14214f790* result = intermediate->result;
                result->firstValue = first;
                if (second)
                    result->secondValue = second;
            }
        }

        Node_14214f790* node = object->head;
        while (node != End_14214f790(&object->marker))
        {
            Node_14214f790* next = node->next;
            node->unk08(3);
            node = next;
        }

        object->flags &= ~0x2000u;
    }

    return true;
}
}   // namespace f4m_14214f790

// @f4 0x14214f860
namespace f4m_14214f860 {
// Empty stub: returns immediately without touching any state.
void FUN_14214f860() {
}
}   // namespace f4m_14214f860

// @f4 0x14214f870
namespace f4m_14214f870 {
// Empty stub: returns immediately without touching any state.
void FUN_14214f870() {
}
}   // namespace f4m_14214f870

// @f4 0x14214f880
namespace f4m_14214f880 {
// Empty stub: returns immediately without touching any state.
void FUN_14214f880() {
}
}   // namespace f4m_14214f880

// @f4 0x14214f890
namespace f4m_14214f890 {
// Empty stub: returns immediately without touching any state.
void FUN_14214f890() {
}
}   // namespace f4m_14214f890

// @f4 0x14214f8a0
namespace f4m_14214f8a0 {
extern unsigned char DAT_14657d42c;
namespace Scaleform {
namespace Render {
enum BlendMode { BlendLayer=2, BlendLighten=5, BlendDarken, BlendDifference, BlendOverlay=13, BlendHardLight };
template<class T> class Matrix2x4 { public: T M[2][4]; };
class Texture;
struct VertexFormat;
struct ImageFillMode {
  unsigned char Fill;
  explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
  ImageFillMode(const ImageFillMode &other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc { enum ShaderType { DefaultShader=0x20000 }; };
struct VertexShaderDesc;
struct Uniform;
struct ShaderPair {
  const void *pVS, *pVDesc, *pFS, *pFDesc;
  const VertexFormat *pVFormat;
};
class Texture;
}
template<class U, class S> class ShaderInterfaceBase {
public:
  float UniformData[1088];
  bool UniformSet[25];
  Texture *Textures[4];
  bool PrimitiveOpen;
  void BeginPrimitive() {
    if (!PrimitiveOpen) {
      PrimitiveOpen=true;
      memset(UniformSet,0,sizeof(UniformSet));
      memset(Textures,0,sizeof(Textures));
    }
  }
  void SetUniform(const S&, unsigned, const float *, unsigned, unsigned, unsigned);
};
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair> {
public:
  void *pHal;
  ShaderPair CurShaders;
  bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat *);
  void SetTexture(ShaderPair, unsigned, Render::Texture *, ImageFillMode, unsigned);
  void Finish(unsigned);
};
}
template<class S, class V, class U, class I, class T> class StaticShaderManager {
public:
  void SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi);
};
template<class S, class V, class U, class I, class T>
// src: PC_PDB_2019 0x14214f8a0
void StaticShaderManager<S,V,U,I,T>::SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi) {
  int shader=S::DefaultShader;
  switch(mode) {
  case BlendLayer: shader=0x160001; break;
  case BlendLighten: shader=0x160000; break;
  case BlendDarken: shader=0x160010; break;
  case BlendDifference: shader=0x160002; break;
  case BlendOverlay: shader=0x160008; break;
  case BlendHardLight: shader=0x160004; break;
  default: if (!DAT_14657d42c) DAT_14657d42c=1; break;
  }
  psi->SetStaticShader(static_cast<typename S::ShaderType>(shader),pvf);
  psi->BeginPrimitive();
  const D3D1x::ShaderPair &shaders=psi->CurShaders;
  psi->SetUniform(shaders,12,mvp.M[0],8,0,0);
  psi->SetUniform(shaders,20,texgen[0].M[0],8,0,0);
  psi->SetTexture(shaders,17,ptextures[0],ImageFillMode(1),0);
  if (ptextures[1]) {
    psi->SetUniform(shaders,20,texgen[1].M[0],8,2,0);
    psi->SetTexture(shaders,7,ptextures[1],ImageFillMode(1),0);
  }
  if (ptextures[2]) {
    psi->SetUniform(shaders,20,texgen[2].M[0],8,2,0);
    psi->SetTexture(shaders,0,ptextures[2],ImageFillMode(1),0);
  }
  psi->Finish(1);
}
template class StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>;
}
}
}   // namespace f4m_14214f8a0

// @f4 0x14214fb90
namespace f4m_14214fb90 {
// Scaleform::Render::ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetColor
// src: PC_PDB_2019 0x14214fb90
namespace Scaleform {
namespace Render {

class Color
{
public:
    unsigned char Blue, Green, Red, Alpha;
    Color(const Color& c) : Blue(c.Blue), Green(c.Green), Red(c.Red), Alpha(c.Alpha) {}
    unsigned char GetRed() const { return Red; }
    unsigned char GetGreen() const { return Green; }
    unsigned char GetBlue() const { return Blue; }
    unsigned char GetAlpha() const { return Alpha; }
    void GetRGBAFloat(float* r, float* g, float* b, float* a) const
    {
        const float scale = 1.0f / 255.0f;
        *r = GetRed() * scale;
        *g = GetGreen() * scale;
        *b = GetBlue() * scale;
        *a = GetAlpha() * scale;
    }
};

namespace D3D1x { struct Uniform; struct ShaderPair; }

struct ShaderInterface_14214fb90
{
    void FUN_142152070(const D3D1x::ShaderPair& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch); // SetUniform
    void FUN_14214fb90(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch);
};

void ShaderInterface_14214fb90::FUN_14214fb90(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch)
{
    float rgba[4];
    c.GetRGBAFloat(&rgba[0], &rgba[1], &rgba[2], &rgba[3]);
    FUN_142152070(sd, var, rgba, 4, index, batch);
}

}
}
}   // namespace f4m_14214fb90

// @f4 0x14214fc20
namespace f4m_14214fc20 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_142152070(void*, void*, int, void*, int, int, int);

void FUN_14214fc20(void* apArg1, void* apArg2, Object* apArg3, int apArg4, int apArg5)
{
    FUN_142152070(apArg1, apArg2, 5, apArg3, 4, apArg4, apArg5);
    FUN_142152070(apArg1, apArg2, 4, &apArg3->m10, 4, apArg4, apArg5);
}
}   // namespace f4m_14214fc20

// @f4 0x14214fcb0
namespace f4m_14214fcb0 {
struct Object_14214fcb0;
struct Object2_14214fcb0;
struct Object3_14214fcb0;
struct Object4_14214fcb0;
struct Object5_14214fcb0;

struct Object_14214fcb0
{
    virtual void unk0();
    virtual void unk8(Object_14214fcb0*, void*);
};

struct Object2_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    uint8_t pad8[0x18];
    union {
        struct {
            Object3_14214fcb0* m20; 
            Object5_14214fcb0* m28; 
        };
        void* slots[2];
    };
};

struct Object3_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};

struct Object4_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
};

struct Object5_14214fcb0
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
};


void FUN_14214fcb0(Object2_14214fcb0* apArg1, Object_14214fcb0* apArg2, Object4_14214fcb0* apArg3)
{
    if (apArg2 != 0)
    {
        apArg2->unk8(apArg2, apArg3);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->unk10();
    }
    apArg1->m20 = (Object3_14214fcb0*)apArg2;
    if (apArg3 != 0)
    {
        apArg3->unk8();
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->unk10();
    }
    apArg1->slots[1] = apArg3;
    if (apArg1->m20 != 0 && apArg3 != 0)
    {
        apArg1->unk8();
        return;
    }
    apArg1->unk10();
}
}   // namespace f4m_14214fcb0

// @f4 0x14214fd50
namespace f4m_14214fd50 {
namespace Scaleform {
namespace Render {
class RenderSync {
protected:
    void ReleaseOutstandingFrames();

private:
    unsigned char FrameState[0xb0];
};

namespace D3D1x {
class FenceWrapperList {
public:
    void SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);
};

template <class T> class DevicePtr {
public:
    DevicePtr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

private:
    T* pObject;
};

class RenderSync : public Render::RenderSync {
public:
    bool SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);

private:
    DevicePtr<ID3D11Device> pDevice;
    DevicePtr<ID3D11DeviceContext> pDeviceContext;
    FenceWrapperList Fences;
};

// src: PC_PDB_2019 0x14214fd50
bool RenderSync::SetDevice(ID3D11Device* device, ID3D11DeviceContext* context)
{
    if (device && context) {
        D3D11_QUERY_DESC desc = {};
        desc.Query = D3D11_QUERY_EVENT;
        ID3D11Query* query = nullptr;
        const HRESULT result = device->CreateQuery(&desc, &query);
        if (query) {
            query->Release();
            pDevice = device;
            pDeviceContext = context;
        }
        if (FAILED(result))
            return false;
    } else {
        pDevice = nullptr;
        pDeviceContext = nullptr;
        ReleaseOutstandingFrames();
    }
    Fences.SetDevice(device, context);
    return true;
}
}
}
}
}   // namespace f4m_14214fd50

// @f4 0x14214fe70
namespace f4m_14214fe70 {
struct Obj_14214fe70
{
    char pad[20];
    int f;
    void FUN_14214fe70(int v);
};

void Obj_14214fe70::FUN_14214fe70(int v)
{
    f = v;
}
}   // namespace f4m_14214fe70

// @f4 0x14214fe80
namespace f4m_14214fe80 {
// Empty stub: returns immediately without touching any state.
void FUN_14214fe80() {
}
}   // namespace f4m_14214fe80

// @f4 0x14214fe90
namespace f4m_14214fe90 {
// ---------------------------------------------------------------------------
// Scaleform render types the target touches. These stand in for the Scaleform
// headers that are not part of the shared set.
// ---------------------------------------------------------------------------

namespace Scaleform
{
namespace Render
{

class Texture;
struct VertexFormat;

template <class T>
class Size
{
public:
    Size() { }
    Size(T width, T height) : Width(width), Height(height) { }
    Size(const Size& src) : Width(src.Width), Height(src.Height) { }

    T Width;
    T Height;
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

// The SIMD build gives the matrix rows 16-byte alignment.
template <>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(NoInitType) { }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = v2;
        M[0][3] = v3;
        M[1][0] = v4;
        M[1][1] = v5;
        M[1][2] = v6;
        M[1][3] = v7;
    }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }

    // Concatenate m and the current matrix: m happens first, then the original.
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    friend const Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
    {
        return Matrix2x4<T>(m1).Prepend(m2);
    }

    static Matrix2x4 Translation(T dx, T dy)
    {
        return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                            0.0, 1.0, 0.0, dy);
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                            0.0, sy,  0.0, 0.0);
    }
};

typedef Matrix2x4<float> Matrix2F;

namespace D3D1x
{

struct ShaderDesc
{
    enum ShaderType
    {
        ST_DrawableCompare = 1179648,
    };
};

struct VertexShaderDesc
{
};

struct Uniform
{
};

class ShaderPair;
class Texture;
class ShaderInterface;

} // namespace D3D1x

// Common base of the platform shader interfaces: the uniform shadow block, the
// "uniform was set" flags, the bound textures and the open-primitive flag.
template <class UniformT, class ShaderPairT>
class ShaderInterfaceBase
{
protected:
    // Stand-in for the uniform shadow block that precedes the tracked state.
    char      pad_UniformData[0x1100];
    bool      UniformSet[25];
    Texture*  Textures[4];
    bool      PrimitiveOpen;

public:
    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
};

template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                            const VertexFormat* pvf, ShaderInterfaceT* psi, unsigned flags = 0);

    bool DrawableFinish(unsigned srcCount, Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                        const Matrix2F& mvpOriginal, ShaderInterfaceT* psi, unsigned flags = 0);
};

namespace D3D1x
{

class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
};

} // namespace D3D1x

// src: PC_PDB_2019 0x14214fe90
// Selects the drawable-compare shader, opens the primitive, builds the matrix
// that maps the unit quad over the whole viewport and finishes the drawable.
template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
bool StaticShaderManager<ShaderDescT, VertexShaderDescT, UniformT, ShaderInterfaceT, TextureT>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    ShaderInterfaceT* psi, unsigned flags)
{
    if (!psi->SetStaticShader(ShaderDescT::ST_DrawableCompare, pvf))
        return false;
    psi->BeginPrimitive();

    // Make the mvp cover the entire viewport.
    Matrix2F mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
}

template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                   D3D1x::ShaderInterface, D3D1x::Texture>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    D3D1x::ShaderInterface* psi, unsigned flags);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214fe90
