// src/f4staging/f4blk_142330000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <d3d11.h>

// @f4 0x14233b060
namespace f4m_14233b060 {
extern void FUN_14233c940(uint64_t, uint64_t);

int64_t FUN_14233b060(int64_t argument1)
{
  int *value1;
  int64_t value2;

  FUN_14233c940((uint64_t)(argument1), (uint64_t)(1));
  value2 = *(int64_t *)(argument1 + 8) +
           ((uint64_t)*(uint32_t *)(*(int64_t *)(argument1 + 8) + 8) * 5 + 2) * 8;
  if (value2 != 0) {
    *(uint64_t *)(value2 + 0x20) = 0;
  }
  value1 = (int *)(*(int64_t *)(argument1 + 8) + 8);
  *value1 = *value1 + 1;
  return value2;
}
}   // namespace f4m_14233b060

// @f4 0x14233b0b0
namespace f4m_14233b0b0 {
// src: PC_PDB_2019 0x14233b0b0 (Scaleform::Render, PagedItemBuffer and VertexElement: names in the decorated names)
// src: PDB 1.10.155 (the layout of PagedItemBuffer and its Page)
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    uint8_t unknown000[0x8];
};

template <class T, unsigned int N>
class PagedItemBuffer
{
public:
    struct Page
    {
        uint8_t unknown000[0x8];
        unsigned int Count;
        T Items[N];
    };

    // src: PC_PDB_2019 0x14233b0b0
    T* AddItems(T* source, unsigned int count);

private:
    // src: PC_PDB_2019 0x14233c9c0
    void ensureCountAvailable(unsigned int count);

    uint8_t unknown000[0x8];
    Page* pLast;
};

template <>
VertexElement* PagedItemBuffer<VertexElement, 32>::AddItems(VertexElement* source, unsigned int count)
{
    ensureCountAvailable(count);
    VertexElement* start = pLast->Items + pLast->Count;
    if (count != 0)
    {
        VertexElement* dest = start;
        for (unsigned int i = 0; i < count; ++i)
        {
            new (dest) VertexElement(*source);
            ++dest;
            ++source;
        }
    }
    pLast->Count += count;
    return start;
}

}
}
}   // namespace f4m_14233b0b0

// @f4 0x14233b120
namespace f4m_14233b120 {
// Object whose virtual slots are reset below.  src: reasoned name
struct ResetTarget;

// Virtual table prefix of the reset target.  src: reasoned name
struct ResetTargetVtbl {
    void* pad000[23];                                  // +0x00 .. +0xb7
    void (*slot0b8)(ResetTarget*, int, int, int);      // +0xb8
    void* pad0c0[36];                                  // +0xc0 .. +0x1df
    void (*slot1e0)(ResetTarget*, int, int, int);      // +0x1e0
    void* pad1e8[3];                                   // +0x1e8 .. +0x1ff
    void (*slot200)(ResetTarget*, int, int, int);      // +0x200
    void* pad208[4];                                   // +0x208 .. +0x227
    void (*slot228)(ResetTarget*, int, int, int);      // +0x228
};

struct ResetTarget {
    ResetTargetVtbl* vtable;
};

// Owner of the reset target.  src: reasoned name
struct ResetOwner;

// Subsystem that holds the reset target.  src: reasoned name
struct ResetSubsystem {
    char pad000[0x38690];
    ResetTarget* target;
};

// Owner of the subsystem.  src: reasoned name
struct ResetOwner {
    char pad000[0x1148];
    ResetSubsystem* subsystem;
    char pad1150[0x28];
    void* handle1178;   // +0x1178
    void* handle1180;   // +0x1180
    void* handle1188;   // +0x1188
};

// Clears the target's virtual state and the owner's handles.  src: reasoned name
void FUN_14233b120(ResetOwner* self)
{
    ResetSubsystem* subsystem = *(ResetSubsystem**)((char*)self + 0x1148);
    ResetTarget* target = subsystem->target;

    target->vtable->slot228(target, 0, 0, 0);
    target->vtable->slot200(target, 0, 0, 0);
    target->vtable->slot0b8(target, 0, 0, 0);
    target->vtable->slot1e0(target, 0, 0, 0);

    self->handle1178 = 0;
    self->handle1188 = 0;
    self->handle1180 = 0;
}
}   // namespace f4m_14233b120

// @f4 0x14233b1b0
namespace f4m_14233b1b0 {
// Does nothing (an empty override or callback).
void FUN_14233b1b0()
{
}
}   // namespace f4m_14233b1b0

// @f4 0x14233b1c0
namespace f4m_14233b1c0 {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void FUN_14233ca40(Container* object, void* context, uint64_t size);

void FUN_14233b1c0(Container* object, void* context)
{
    Data* data = object->data;
    if (data == NULL)
    {
        FUN_14233ca40(object, context, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    FUN_14233ca40(object, context, capacity * 2 + 2);
}
}   // namespace f4m_14233b1c0

// @f4 0x14233b210
namespace f4m_14233b210 {
struct Entry
{
    uint8_t unknown000[8];
    uint64_t count;
    int64_t unknown010;
    uint8_t unknown018[0x20];
};

struct Object
{
    Entry* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Entry* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_14233b210(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer[i].unknown010 != -2)
                object->buffer[i].unknown010 = -2;
        }
        DAT_146577eb0->unknown060(object->buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_14233b210

// @f4 0x14233b270
namespace f4m_14233b270 {
// The global memory manager singleton used to release list nodes.
extern void* DAT_146577eb0;

// Clears the sub-object that follows the two list links.
extern void FUN_142155170(void* subObject, uint32_t value);

// Virtual interface of the global memory manager; block release is the thirteenth slot.
struct MemoryManager {
    virtual void reserve00() = 0;
    virtual void reserve01() = 0;
    virtual void reserve02() = 0;
    virtual void reserve03() = 0;
    virtual void reserve04() = 0;
    virtual void reserve05() = 0;
    virtual void reserve06() = 0;
    virtual void reserve07() = 0;
    virtual void reserve08() = 0;
    virtual void reserve09() = 0;
    virtual void reserve10() = 0;
    virtual void reserve11() = 0;
    virtual void releaseBlock(void* block) = 0;
};

// A singly linked node: the next link is the first member.
struct ListNode {
    ListNode* next;
};

// A list holder: head and tail links followed by the sub-object to clear.
struct ListNodeHolder {
    ListNode* head;
    ListNode* tail;
    void* subObject;
};

// FUN_14233b270: releases every node of the linked list and clears the holder.
void FUN_14233b270(ListNodeHolder* self)
{
    ListNode* current = self->head;
    ListNode* previous = NULL;

    while (current != NULL) {
        if (previous != NULL) {
            ((MemoryManager*)DAT_146577eb0)->releaseBlock(previous);
        }
        previous = current;
        current = current->next;
    }
    if (previous != NULL) {
        ((MemoryManager*)DAT_146577eb0)->releaseBlock(previous);
        previous = NULL;
    }

    self->head = previous;
    self->tail = previous;
    FUN_142155170(&self->subObject, 0);
}
}   // namespace f4m_14233b270

// @f4 0x14233b330
namespace f4m_14233b330 {
// Does nothing (an empty override or callback).
void FUN_14233b330()
{
}
}   // namespace f4m_14233b330

// @f4 0x14233b340
namespace f4m_14233b340 {
namespace Scaleform {

// src: Scaleform SDK (Ptr<C>)
template <class C> class Ptr
{
public:
    C* pObject;
};

namespace Render {

class SystemVertexFormat;

// src: PC_PDB_2019 (Scaleform::Render::VertexElement)
struct VertexElement
{
    bool operator==(const VertexElement& other) const { return Offset == other.Offset && Attribute == other.Attribute; }

    unsigned int Offset;      // 00
    unsigned int Attribute;   // 04
};

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
struct VertexFormat
{
    unsigned int Size;                   // 00
    VertexElement* pElements;            // 08
    Ptr<SystemVertexFormat> pSysFormat;  // 10
};

// src: PC_PDB_2019 (Scaleform::Render::PagedItemBuffer)
template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;              // 00
        unsigned int Count;       // 08
        T Items[PageSize];        // 10
    };

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyPageSize, int ValuePageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        K* pKeys;               // 00
        unsigned int KeyCount;  // 08
        V Value;                // 10
    };

    V* Find(K* keys, unsigned int count);

    PagedItemBuffer<K, KeyPageSize> KeyBuffer;              // 00
    PagedItemBuffer<ValueItem, ValuePageSize> ValueBuffer;  // 10
};

// src: PC_PDB_2019 0x14233b340
template <class K, class V, int KeyPageSize, int ValuePageSize>
V* MultiKeyCollection<K, V, KeyPageSize, ValuePageSize>::Find(K* keys, unsigned int count)
{
    typename PagedItemBuffer<ValueItem, ValuePageSize>::Page* p = ValueBuffer.pPages;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
        {
            ValueItem& item = p->Items[i];
            if (item.KeyCount == count)
            {
                unsigned int j;
                for (j = 0; j < count; j++)
                {
                    if (!(item.pKeys[j] == keys[j]))
                        break;
                }
                if (j == count)
                    return &item.Value;
            }
        }
        p = p->pNext;
    }
    return 0;
}

template class MultiKeyCollection<VertexElement, VertexFormat, 32, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14233b340

// @f4 0x14233b400
namespace f4m_14233b400 {
class Manager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038(int zero, int one, void** entry);
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078(void* entry, int zero);
    virtual void unknown080(int zero, int one, void** entry);
};

struct Inner
{
    uint8_t unknown000[0x38690];
    Manager* unknown38690;
};

struct Object
{
    uint8_t unknown000[0x18];
    void* unknown018;
    Inner* unknown020;
};

void FUN_14233b400(Object* object, bool release)
{
    void* entry = object->unknown018;
    if (entry != NULL)
    {
        object->unknown020->unknown38690->unknown078(entry, 0);
        if (release)
            object->unknown020->unknown38690->unknown080(0, 1, &object->unknown018);
        else
            object->unknown020->unknown38690->unknown038(0, 1, &object->unknown018);
    }
}
}   // namespace f4m_14233b400

// @f4 0x14233b480
namespace f4m_14233b480 {
// src: PC_PDB_2019 0x14233b480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (ShaderInterface::Finish and its local ShaderConstantRange), in our own words.
namespace Scaleform
{
    namespace Render
    {
        struct VertexFormat;

        // src: PDB 1.10.155 (class: the platform part of a vertex format)
        class SystemVertexFormat
        {
        public:
            virtual ~SystemVertexFormat();

            unsigned char unknownField008[8];
        };

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            SystemVertexFormat* pSysFormat;
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class: the input layout the vertex format maps to)
            class SysVertexFormat : public SystemVertexFormat
            {
            public:
                ID3D11InputLayout* pVDecl;              // +0x10
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform table is used here)
            struct VertexShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };
            struct FragShaderDesc
            {
                unsigned char unknownField000[0x20];
                const UniformVar* Uniforms;             // +0x20
            };

            // src: PDB 1.10.155 (struct)
            struct VertexShader
            {
                const VertexShaderDesc* pDesc;          // +0x0
                ID3D11VertexShader* pProg;              // +0x8
                int UniformOffset[25];                  // +0x10
            };

            // src: PDB 1.10.155 (struct)
            struct FragShader
            {
                const FragShaderDesc* pDesc;            // +0x0
                ID3D11PixelShader* pProg;               // +0x8
                unsigned __int64 Offset;                // +0x10
                int UniformOffset[25];                  // +0x18
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };

            // src: PDB 1.10.155 (class; the context is the only member used here)
            class HAL
            {
            public:
                ID3D11Buffer* getNextConstantBuffer();

                unsigned char unknownField000[0x38690];
                ID3D11DeviceContext* pDeviceContext;    // +0x38690
            };

            // src: PDB 1.10.155 (struct: one stage's window into the mapped constant buffer)
            struct ShaderConstantRange
            {
                ShaderConstantRange(HAL* phal, float* data) : UniformData(data), pConstantBuffer(0), pHal(phal) {}

                void Update(int offset, int size, int shadowLocation)
                {
                    if (offset < 0)
                        return;

                    if (pConstantBuffer == 0)
                    {
                        pConstantBuffer = pHal->getNextConstantBuffer();
                        pHal->pDeviceContext->Map(pConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &MappedBuffer);
                    }
                    memcpy((float*)MappedBuffer.pData + (offset / sizeof(float)), UniformData + shadowLocation,
                           size * sizeof(float));
                }

                void Finish(bool bfragment)
                {
                    if (pConstantBuffer)
                    {
                        pHal->pDeviceContext->Unmap(pConstantBuffer, 0);
                        if (bfragment)
                            pHal->pDeviceContext->PSSetConstantBuffers(0, 1, &pConstantBuffer);
                        else
                            pHal->pDeviceContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);
                    }
                }

                float* UniformData;                     // +0x0
                D3D11_MAPPED_SUBRESOURCE MappedBuffer;  // +0x8
                ID3D11Buffer* pConstantBuffer;          // +0x18
                HAL* pHal;                              // +0x20
            };

            // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform shadow data and the set flags)
            class ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount) { PrimitiveOpen = false; }

                float UniformData[1088];                // +0x0
                bool UniformSet[25];                    // +0x1100
                unsigned char unknownField1119[0x1140 - 0x1119];
                bool PrimitiveOpen;                     // +0x1140
                unsigned char unknownField1141[0x1148 - 0x1141];
            };

            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase
            {
            public:
                void Finish(unsigned meshCount);

                HAL* pHal;                              // +0x1148
                ShaderPair CurShaders;                  // +0x1150
                ID3D11VertexShader* pLastVS;            // +0x1178
                ID3D11PixelShader* pLastFS;             // +0x1180
                ID3D11InputLayout* pLastDecl;           // +0x1188
            };

            void ShaderInterface::Finish(unsigned meshCount)
            {
                ShaderInterfaceBase::Finish(meshCount);

                ShaderConstantRange shaderConstantRangeFS(pHal, UniformData);
                ShaderConstantRange shaderConstantRangeVS(pHal, UniformData);
                for (int i = 0; i < 25; i++)
                {
                    if (UniformSet[i])
                    {
                        if (CurShaders.pFS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeFS.Update(CurShaders.pFS->UniformOffset[i],
                                                         CurShaders.pFDesc->Uniforms[i].Size,
                                                         CurShaders.pFDesc->Uniforms[i].ShadowOffset);
                        }
                        else if (CurShaders.pVS->UniformOffset[i] >= 0)
                        {
                            shaderConstantRangeVS.Update(CurShaders.pVS->UniformOffset[i],
                                                         CurShaders.pVDesc->Uniforms[i].Size,
                                                         CurShaders.pVDesc->Uniforms[i].ShadowOffset);
                        }
                    }
                }

                shaderConstantRangeVS.Finish(false);
                shaderConstantRangeFS.Finish(true);
                memset(UniformSet, 0, sizeof(UniformSet));

                ID3D11DeviceContext* pdevice = pHal->pDeviceContext;
                if (pLastVS != CurShaders.pVS->pProg)
                {
                    pdevice->VSSetShader(CurShaders.pVS->pProg, 0, 0);
                    pLastVS = CurShaders.pVS->pProg;
                }

                ID3D11InputLayout* pdecl = ((SysVertexFormat*)CurShaders.pVFormat->pSysFormat)->pVDecl;
                if (pLastDecl != pdecl)
                {
                    pdevice->IASetInputLayout(pdecl);
                    pLastDecl = pdecl;
                }

                if (pLastFS != CurShaders.pFS->pProg)
                {
                    pdevice->PSSetShader(CurShaders.pFS->pProg, 0, 0);
                    pLastFS = CurShaders.pFS->pProg;
                }
            }
        }
    }
}
}   // namespace f4m_14233b480

// @f4 0x14233b780
namespace f4m_14233b780 {
struct Entry_14233b780
{
    char pad000[0x10];
    uint64_t first;     // 0x10
    uint64_t second;    // 0x18
    uint64_t third;     // 0x20
    char pad028[0x38 - 0x28];
};

struct Value_14233b780
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Table_14233b780
{
    char* data;         // 0x00
    int64_t FUN_14233a510(void* key, Value_14233b780* out);
    bool FUN_14233b780(void* key, Value_14233b780* out);
};

bool Table_14233b780::FUN_14233b780(void* key, Value_14233b780* out)
{
    int64_t index = FUN_14233a510(key, out);
    if (index >= 0)
    {
        Entry_14233b780* entry = (Entry_14233b780*)(data + 0x20 + index * sizeof(Entry_14233b780));
        if (entry)
        {
            if (out)
            {
                out->first = entry->first;
                out->second = entry->second;
                out->third = entry->third;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14233b780

// @f4 0x14233b8d0
namespace f4m_14233b8d0 {
struct Obj {
    char m_pad[0x37168];
    int m_value;
};

int FUN_14233b8d0(Obj* self) { return self->m_value; }
}   // namespace f4m_14233b8d0

// @f4 0x14233b8e0
namespace f4m_14233b8e0 {
struct Object_14233b8e0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_14233b8e0(const Object_14233b8e0* object)
{
    return object->value;
}
}   // namespace f4m_14233b8e0

// @f4 0x14233b8f0
namespace f4m_14233b8f0 {
namespace Scaleform
{
    namespace Render
    {
        struct VertexElement;
        class SystemVertexFormat;
        class ProfileViews;

        template <class C>
        class VFPtr
        {
        public:
            C* pObject;
        };

        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            VFPtr<SystemVertexFormat> pSysFormat;
        };

        template <class K, class V, int InitArraySize, int PageSize>
        class MultiKeyCollection
        {
        public:
            V* Find(K* pkeys, unsigned count);
            V* Add(K** pkeysCopy, K* pkeys, unsigned count);

            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
        };

        inline unsigned AlignUp(unsigned v, unsigned a) { return (v + a - 1) & ~(a - 1); }

        namespace D3D1x
        {
            struct ShaderDesc;
            struct VertexShaderDesc;
            struct Uniform;
            class ShaderInterface;
            class Texture;
        }

        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        class StaticShaderManager
        {
        public:
            virtual ~StaticShaderManager();

            const VertexFormat* GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align);

            MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
            ProfileViews* Profiler;
            void* VertexFormatComputedHash;
        };

        // src: PC_PDB_2019 0x14233b8f0
        template <class ShaderDesc, class VShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
        const VertexFormat* StaticShaderManager<ShaderDesc, VShaderDesc, Uniform, ShaderInterface, NativeTexture>::GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned align)
        {
            VertexElement* pkeys = pelements;
            VertexFormat* pformat = VFormats.Find(pkeys, count);
            if (pformat)
                return pformat;
            pformat = VFormats.Add(&pelements, pkeys, count);
            if (!pformat)
                return 0;
            VertexFormat* __restrict pf = pformat;
            pf->Size = (size + align - 1) & ~(align - 1);
            pf->pElements = pelements;
            return pformat;
        }

        template const VertexFormat* StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface, D3D1x::Texture>::GetVertexFormat(VertexElement*, unsigned, unsigned, unsigned);
    }
}
}   // namespace f4m_14233b8f0

// @f4 0x14233b970
namespace f4m_14233b970 {
// Reasoned: whether the stage counter at 0x37168 has reached 2.
struct FUN_14233b970_Object
{
    bool FUN_14233b970() const;

    uint8_t unk00000[0x37168];
    int32_t stage; // 0x37168
};

bool FUN_14233b970_Object::FUN_14233b970() const
{
    return stage >= 2;
}
}   // namespace f4m_14233b970

// @f4 0x14233b980
namespace f4m_14233b980 {
// src: PC_PDB_2019 0x14233b980 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
class ID3D11PixelShader;

class ID3D11Device
{
public:
        virtual void unknown000() = 0;
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void unknown058() = 0;
        virtual void unknown060() = 0;
        virtual void unknown068() = 0;
        virtual void unknown070() = 0;
        virtual long CreatePixelShader(const void* byteCode, size_t length, void* classLinkage, ID3D11PixelShader** shader) = 0;
};

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct, the uniform's location in the constant buffer)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct, the binary, its size and the uniform table; the other members are not used here)
            struct FragShaderDesc
            {
                unsigned char unknown000[0x10];
                const unsigned char* pBinary;
                int BinarySize;
                const UniformVar* Uniforms;
                unsigned char unknown028[8];
            };

            enum { SU_Count = 25 };

            // src: PDB 1.10.155 (struct, the pixel shader and the uniform offsets)
            struct FragShader
            {
                const FragShaderDesc* pDesc;
                ID3D11PixelShader* pProg;
                size_t Offset;
                int UniformOffset[SU_Count];

                bool Init(ID3D11Device* pdevice, const FragShaderDesc* pd);
            };

            bool FragShader::Init(ID3D11Device* pdevice, const FragShaderDesc* pd)
            {
                pDesc = pd;
                if (!(pdevice->CreatePixelShader(pDesc->pBinary, pDesc->BinarySize, 0, &pProg) >= 0))
                    return false;

                for (unsigned uniform = 0; uniform < SU_Count; ++uniform)
                {
                    UniformOffset[uniform] = pd->Uniforms[uniform].Location * 16;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_14233b980

// @f4 0x14233ba40
namespace f4m_14233ba40 {
namespace Scaleform
{
// src: PC_PDB_2019 0x14233ba40
template <class T>
class Ptr
{
public:
    T*& GetRawRef() { return pObject; } // src: reasoned from the writable object reference

private:
    T* pObject; // src: reasoned from the stored object pointer
};

namespace Render
{
namespace D3D1x
{
// src: PC_PDB_2019 0x14233ba40
struct ShaderDesc
{
    enum ShaderType : int;
    enum ShaderVersion : int;
};

// src: PC_PDB_2019 0x14233ba40
struct UniformVar
{
    short Location; // src: reasoned from the shader register index
    short ShadowOffset; // src: reasoned from the uniform descriptor layout
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount;
    unsigned char BatchSize;
};

// src: PC_PDB_2019 0x14233ba40
struct BatchVar;

// src: PC_PDB_2019 0x14233ba40
struct VertexShaderDesc
{
    struct VertexAttrDesc
    {
        const char* Name; // src: reasoned from the input semantic name
        unsigned int Index; // src: reasoned from the input semantic index
    };

    ShaderDesc::ShaderType Type;
    ShaderDesc::ShaderVersion Version;
    unsigned int Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[8];
};

// src: reasoned from the number of shader uniform offsets
struct Uniform
{
    enum UniformType
    {
        SU_Count = 25
    };
};

// src: PC_PDB_2019 0x14233ba40
struct VertexShader
{
    const VertexShaderDesc* pDesc;
    Ptr<ID3D11VertexShader> pProg;
    int UniformOffset[Uniform::SU_Count];

    bool Init(ID3D11Device* pdevice, const VertexShaderDesc* pd);
};

// src: PC_PDB_2019 0x14233ba40
bool VertexShader::Init(ID3D11Device* pdevice, const VertexShaderDesc* pd)
{
    pDesc = pd;
    if (FAILED(pdevice->CreateVertexShader(pDesc->pBinary, pDesc->BinarySize, nullptr,
                                          &pProg.GetRawRef())))
        return false;

    const int BytesPerRegister = 16; // src: reasoned from the shader register width
    for (unsigned int uniform = 0; uniform < Uniform::SU_Count; ++uniform)
        UniformOffset[uniform] = pd->Uniforms[uniform].Location * BytesPerRegister;
    return true;
}
}
}
}
}   // namespace f4m_14233ba40

// @f4 0x14233bb00
namespace f4m_14233bb00 {
struct Device_14233bb00
{
    virtual void unk00_14233bb00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18_14233bb00() = 0;
    virtual void unk20_14233bb00() = 0;
    virtual void unk28_14233bb00() = 0;
    virtual void unk30_14233bb00() = 0;
    virtual void unk38_14233bb00() = 0;
    virtual void unk40_14233bb00() = 0;
    virtual void unk48_14233bb00() = 0;
    virtual void unk50_14233bb00() = 0;
    virtual void unk58_14233bb00() = 0;
    virtual void unk60_14233bb00() = 0;
    virtual void unk68_14233bb00() = 0;
    virtual void unk70_14233bb00() = 0;
    virtual void unk78_14233bb00() = 0;
    virtual void unk80_14233bb00() = 0;
    virtual void unk88_14233bb00() = 0;
    virtual void unk90_14233bb00() = 0;
    virtual void unk98_14233bb00() = 0;
    virtual void unka0_14233bb00() = 0;
    virtual void unka8_14233bb00() = 0;
    virtual void unkb0_14233bb00() = 0;
    virtual void unkb8_14233bb00() = 0;
    virtual void unkc0_14233bb00() = 0;
    virtual void unkc8_14233bb00() = 0;
    virtual void unkd0_14233bb00() = 0;
    virtual void unkd8_14233bb00() = 0;
    virtual void unke0_14233bb00() = 0;
    virtual void unke8_14233bb00() = 0;
    virtual void unkf0_14233bb00() = 0;
    virtual void unkf8_14233bb00() = 0;
    virtual void unk100_14233bb00() = 0;
    virtual void unk108_14233bb00() = 0;
    virtual void unk110_14233bb00() = 0;
    virtual void unk118_14233bb00() = 0;
    virtual void unk120_14233bb00() = 0;
    virtual uint32_t unk128() = 0;
};

struct HAL_14233bb00
{
    uint8_t unk00[0x38688];                 
    Device_14233bb00* device;               
};

struct ShaderDesc_14233bb00
{
    uint8_t unk00[4];                       
    uint32_t level;                         
    uint8_t unk08[8];                       
    void* code;                             
};

struct VertexShader_14233bb00
{
    uint8_t unk00[0x78];                    
};

struct FragShader_14233bb00
{
    uint8_t unk00[0x80];                    
};

struct ShaderManager_14233bb00
{
    uint8_t unk00[0x38];                         
    FragShader_14233bb00 fragShaders[0x507];     
    VertexShader_14233bb00 vertexShaders[0x1fb]; 
    Device_14233bb00* device;                    
    uint32_t level;                              
};

extern "C" ShaderDesc_14233bb00* DAT_143877ee0[0x1fb];
extern "C" ShaderDesc_14233bb00* DAT_143873060[0x507];

bool FUN_142343cd0(uint32_t level);
bool FUN_14233ba40(VertexShader_14233bb00* shader, Device_14233bb00* device, const ShaderDesc_14233bb00* desc);
bool FUN_14233b980(FragShader_14233bb00* shader, Device_14233bb00* device, const ShaderDesc_14233bb00* desc);

bool FUN_14233bb00(ShaderManager_14233bb00* manager, HAL_14233bb00* hal)
{
    Device_14233bb00* device = hal->device;
    if (device)
        device->unk08();

    Device_14233bb00* oldDevice = manager->device;
    if (oldDevice)
        oldDevice->unk10();

    manager->device = device;
    manager->level = 3;

    switch (device->unk128())
    {
    case 0x9100:
    case 0x9200:
        manager->level = 0;
        break;
    case 0x9300:
        manager->level = 1;
        break;
    case 0xa000:
    case 0xa100:
        manager->level = 2;
        break;
    }

    if (manager->level == 3 && !FUN_142343cd0(3))
        manager->level = 2;
    if (manager->level == 2 && !FUN_142343cd0(2))
        manager->level = 1;
    if (manager->level == 1 && !FUN_142343cd0(1))
        manager->level = 0;
    if (manager->level == 0 && !FUN_142343cd0(0))
        return false;

    for (uint32_t vertexIndex = 0; vertexIndex < 0x1fb; ++vertexIndex)
    {
        ShaderDesc_14233bb00* desc = DAT_143877ee0[vertexIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!FUN_14233ba40(&manager->vertexShaders[vertexIndex], manager->device, desc))
            return false;
    }

    for (uint32_t fragIndex = 0; fragIndex < 0x507; ++fragIndex)
    {
        ShaderDesc_14233bb00* desc = DAT_143873060[fragIndex];
        if (!desc)
            continue;
        if (desc->level != manager->level)
            continue;
        if (!desc->code)
            continue;
        if (!FUN_14233b980(&manager->fragShaders[fragIndex], manager->device, desc))
            return false;
    }

    return true;
}
}   // namespace f4m_14233bb00
