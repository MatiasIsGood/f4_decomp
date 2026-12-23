// src/f4staging/f4blk_142260000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14226a220
namespace f4m_14226a220 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a220
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteSInt30(int v) {
    if (v >= -32 && v <= 31) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v >= -8192 && v <= 8191) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v >= -2097152 && v <= 2097151) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace f4m_14226a220

// @f4 0x14226a5d0
namespace f4m_14226a5d0 {
struct ScaleformArrayData
{
    unsigned char* Data;       // 0x00
    unsigned __int64 Size;      // 0x08
    unsigned __int64 Capacity;  // 0x10
    void* Heap;                 // 0x18
};

struct PathDataEncoder
{
    ScaleformArrayData* Data;  // 0x00
};

extern "C" void FUN_142267f80(ScaleformArrayData* self, void* heap, unsigned __int64 capacity);

unsigned int FUN_14226a5d0(PathDataEncoder* encoder, unsigned int v)
{
    unsigned __int64 newSize = encoder->Data->Size + 1;
    ScaleformArrayData* data = encoder->Data;
    if (v <= 0x7F)
    {
        unsigned char byte = (unsigned char)(v * 2);
        void* heap = data->Heap;
        if (newSize < data->Size)
        {
            if (newSize < (data->Capacity >> 1))
                FUN_142267f80(data, heap, newSize);
        }
        else
        {
            if (newSize > data->Capacity)
                FUN_142267f80(data, heap, newSize + (newSize >> 2));
        }
        unsigned char* buffer = data->Data;
        data->Size = newSize;
        unsigned char* dest = &buffer[newSize - 1];
        if (dest != nullptr)
            *dest = byte;
        return 1;
    }
    unsigned char firstByte = (unsigned char)((v * 2) | 1);
    void* firstHeap = data->Heap;
    if (newSize < data->Size)
    {
        if (newSize < (data->Capacity >> 1))
            FUN_142267f80(data, firstHeap, newSize);
    }
    else
    {
        if (newSize > data->Capacity)
            FUN_142267f80(data, firstHeap, newSize + (newSize >> 2));
    }
    unsigned char* firstBuffer = data->Data;
    data->Size = newSize;
    unsigned char* firstDest = &firstBuffer[newSize - 1];
    if (firstDest != nullptr)
        *firstDest = firstByte;

    unsigned __int64 secondSize = encoder->Data->Size + 1;
    ScaleformArrayData* nextData = encoder->Data;
    unsigned char secondByte = (unsigned char)(v >> 7);
    void* secondHeap = nextData->Heap;
    if (secondSize < nextData->Size)
    {
        if (secondSize < (nextData->Capacity >> 1))
            FUN_142267f80(nextData, secondHeap, secondSize);
    }
    else
    {
        if (secondSize > nextData->Capacity)
            FUN_142267f80(nextData, secondHeap, secondSize + (secondSize >> 2));
    }
    unsigned char* secondBuffer = nextData->Data;
    nextData->Size = secondSize;
    unsigned char* secondDest = &secondBuffer[secondSize - 1];
    if (secondDest != nullptr)
        *secondDest = secondByte;
    return 2;
}
}   // namespace f4m_14226a5d0

// @f4 0x14226a720
namespace f4m_14226a720 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226a720
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteUInt30(unsigned int v) {
    if (v <= 63) {
        Data->PushBack(static_cast<uint8_t>(v << 2));
        return 1;
    }
    if (v <= 16383) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 1));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        return 2;
    }
    if (v <= 4194303) {
        Data->PushBack(static_cast<uint8_t>((v << 2) | 2));
        Data->PushBack(static_cast<uint8_t>(v >> 6));
        Data->PushBack(static_cast<uint8_t>(v >> 14));
        return 3;
    }
    Data->PushBack(static_cast<uint8_t>((v << 2) | 3));
    Data->PushBack(static_cast<uint8_t>(v >> 6));
    Data->PushBack(static_cast<uint8_t>(v >> 14));
    Data->PushBack(static_cast<uint8_t>(v >> 22));
    return 4;
}
}   // namespace f4m_14226a720

// @f4 0x14226aac0
namespace f4m_14226aac0 {
namespace Scaleform {
    struct ArrayDefaultPolicy {
        size_t Capacity;
    };

    template <typename T, int SID>
    struct AllocatorDH {};

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataBase {
        T* Data;
        size_t Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, size_t newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
            size_t oldSize = Size;
            if (newSize < oldSize) {
                if (newSize < Policy.Capacity / 2) {
                    Reserve(pheapAddr, newSize);
                }
            } else if (newSize > Policy.Capacity) {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }
    };

    template <typename T, typename Allocator, typename SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
        const void* pHeap;

        void PushBack(const T& val) {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            ::new (this->Data + this->Size - 1) T(val);
        }
    };

    template <typename T, int SID, typename SizePolicy>
    class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> {};

    namespace Render {
        template <typename Container>
        class PathDataEncoder {
        public:
            Container* Data;
            unsigned int WriteHLine(int x);
            unsigned int WriteVLine(int y);
            unsigned int WriteSInt30(int v);
            unsigned int WriteUInt30(unsigned int v);
        };
    }
}

// src: PC_PDB_2019 0x14226aac0
template <>
unsigned int Scaleform::Render::PathDataEncoder<Scaleform::ArrayDH<unsigned char, 2, Scaleform::ArrayDefaultPolicy> >::WriteVLine(int y) {
    if (y >= -2048 && y <= 2047) {
        Data->PushBack(static_cast<uint8_t>((y << 4) | 2));
        Data->PushBack(static_cast<uint8_t>(y >> 4));
        return 2;
    }
    Data->PushBack(static_cast<uint8_t>((y << 4) | 3));
    Data->PushBack(static_cast<uint8_t>(y >> 4));
    Data->PushBack(static_cast<uint8_t>(y >> 12));
    Data->PushBack(static_cast<uint8_t>(y >> 20));
    return 3;
}
}   // namespace f4m_14226aac0

// @f4 0x14226af00
namespace f4m_14226af00 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14226af00(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_1421281b0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14226af00

// @f4 0x14226af40
namespace f4m_14226af40 {
void FUN_1421281b0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_14226af40(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_1421281b0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_14226af40

// @f4 0x14226afc0
namespace f4m_14226afc0 {
extern uint8_t DAT_142edf9d0;

void FUN_14226b010(void* self, void* a2, void* a3, void* a4, uint32_t a5);
void FUN_1421281b0(void* object);

struct Constructed_14226afc0
{
    void* vtable;        
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;         
};

Constructed_14226afc0* FUN_14226afc0(Constructed_14226afc0* self, void* a2, void* a3, void* a4, uint32_t a5, void* a6)
{
    FUN_14226b010(self, a2, a3, a4, a5);

    self->vtable = &DAT_142edf9d0;

    if (a6 != 0)
        FUN_1421281b0(a6);

    self->unk38 = a6;
    return self;
}
}   // namespace f4m_14226afc0
