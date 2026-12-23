// src/f4staging/f4blk_142150000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142155070
namespace f4m_142155070 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;

void FUN_142155070(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            DAT_146577eb0->vf12(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace f4m_142155070

// @f4 0x1421550b0
namespace f4m_1421550b0 {
struct Object1478a0_1421550b0 {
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
    virtual void unk60(void* arg);
};

struct Node1478a0_1421550b0 {
    uint8_t unk000[0x7f0];
    Node1478a0_1421550b0* next;          
};

extern Object1478a0_1421550b0* DAT_146577eb0;

void FUN_1421550b0(Node1478a0_1421550b0** handle)
{
    Node1478a0_1421550b0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0_1421550b0* next = node->next;
        DAT_146577eb0->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace f4m_1421550b0

// @f4 0x1421550f0
namespace f4m_1421550f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* DAT_146577eb0;

void FUN_1421550f0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            DAT_146577eb0->vf12(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace f4m_1421550f0

// @f4 0x142155130
namespace f4m_142155130 {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct Interface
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
    virtual void unknown060(Node* node) = 0;
};

extern Interface* DAT_146577eb0;

void FUN_142155130(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        Interface* iface = DAT_146577eb0;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace f4m_142155130

// @f4 0x142155170
namespace f4m_142155170 {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


}  // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class RefCountVImpl;
void FUN_14210ec90(RefCountVImpl* obj);   // RefCountVImpl::Release

// src: PC_PDB_2019 (Scaleform::RefCountVImpl)
class RefCountVImpl
{
public:
    void Release() { FUN_14210ec90(this); }
};

// src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
template <class C> class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* pObject;
};

namespace Render {

struct VertexElement;

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
class VertexFormat : public RefCountVImpl
{
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyCount, int PageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        const K* pKeys;      // 00
        uint64_t Hash;       // 08
        uint64_t Index;      // 10
        uint64_t Size;       // 18
        Ptr<V> pValue;       // 20
    };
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

    void freePages(bool keepLast);

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 0x142155170
template <class T, int PageSize> void PagedItemBuffer<T, PageSize>::freePages(bool keepLast)
{
    Page* p = pPages;
    Page* last = 0;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
            p->Items[i].~T();
        if (last)
            DAT_146577eb0->Free(last);
        last = p;
        p = p->pNext;
    }
    if (last)
    {
        if (keepLast)
            last->Count = 0;
        else
        {
            DAT_146577eb0->Free(last);
            last = 0;
        }
    }
    pPages = last;
    pLast = last;
}

template class PagedItemBuffer<MultiKeyCollection<VertexElement, VertexFormat, 32, 8>::ValueItem, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142155170

// @f4 0x142155250
namespace f4m_142155250 {
// src: PC_PDB_2019 0x142155250
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12 (+0x60)
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };

template <class T, int PageSize> class PagedItemBuffer
{
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLastPage;
    void freePages(bool keepLast);
};

template <>
void PagedItemBuffer<VertexElement, 32>::freePages(bool keepLast)
{
    Page* page = pPages;
    Page* prev = 0;
    while (page)
    {
        if (prev)
            DAT_146577eb0->Free(prev);
        prev = page;
        page = page->pNext;
    }
    if (prev)
    {
        if (keepLast)
            prev->Count = 0;
        else
        {
            DAT_146577eb0->Free(prev);
            prev = 0;
        }
    }
    pPages = prev;
    pLastPage = prev;
}

}}
}   // namespace f4m_142155250

// @f4 0x142155300
namespace f4m_142155300 {
uint64_t FUN_142155300(int64_t argument1)
{
  uint32_t value1;

  value1 = *(int *)(argument1 + 0x38ba8) + 1U & 7;
  *(uint32_t *)(argument1 + 0x38ba8) = value1;
  return *(uint64_t *)(argument1 + 0x38b68 + (uint64_t)value1 * 8);
}
}   // namespace f4m_142155300

// @f4 0x142155320
namespace f4m_142155320 {
// src: PC_PDB_2019 0x142155320
namespace Scaleform {
namespace Render {
class HAL {
protected:
    class Scaleform::Render::HAL * getThis();
};
}
}

class Scaleform::Render::HAL * Scaleform::Render::HAL::getThis()
{
    return this;
}
}   // namespace f4m_142155320

// @f4 0x142155330
namespace f4m_142155330 {
namespace Scaleform { namespace Render {

struct HALInitParams
{
    void* pMemoryManager;
    unsigned int ConfigFlags;
    void* RenderThreadId;
    void* pTextureManager;
    void* pRenderBufferManager;
    unsigned int RenderQueueSize;
};

struct VertexFormat;

class HAL
{
public:
    virtual ~HAL();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void mapVertexFormat(int fill, const VertexFormat* sourceFormat, const VertexFormat** single,
                                 const VertexFormat** batch, const VertexFormat** instanced, unsigned meshType);
protected:
    virtual bool initHAL(const HALInitParams& params);

    char padHAL[0x38658 - 8];
};

namespace D3D1x {
class ShaderManager {};
class ShaderInterface {};
}

extern const VertexFormat DAT_143872f68;

template <class SManager, class SInterface>
class ShaderHAL : public HAL
{
protected:
    virtual bool initHAL(const HALInitParams& params);

    const VertexFormat* MappedXY16iAlphaTexture[3];
    const VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x142155330
template <class SManager, class SInterface>
bool ShaderHAL<SManager, SInterface>::initHAL(const HALInitParams& params)
{
    if (!HAL::initHAL(params))
        return false;
    mapVertexFormat(5, &DAT_143872f68, &MappedXY16iAlphaTexture[0], &MappedXY16iAlphaTexture[1], &MappedXY16iAlphaTexture[2], 0);
    mapVertexFormat(2, &DAT_143872f68, &MappedXY16iAlphaSolid[0], &MappedXY16iAlphaSolid[1], &MappedXY16iAlphaSolid[2], 0);
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

}}
}   // namespace f4m_142155330

// @f4 0x1421553d0
namespace f4m_1421553d0 {
struct ListItem_1421553d0
{
    virtual void unk00();
    virtual void unk08(uint32_t arg);
    uint64_t field08;                       
    ListItem_1421553d0* next;             
};

struct ListOwner_1421553d0
{
    uint64_t unk00;                       
    uint64_t field08;                       
    ListItem_1421553d0 sentinel;          
};

void FUN_1421553d0(ListOwner_1421553d0* owner, uint32_t arg)
{
    ListItem_1421553d0* current = owner->sentinel.next;
    uint64_t* mark = &owner->sentinel.field08;
    while (current != (mark ? reinterpret_cast<ListItem_1421553d0*>(reinterpret_cast<char*>(mark) - 8) : 0))
    {
        ListItem_1421553d0* next = current->next;
        current->unk08(arg);
        current = next;
    }
}
}   // namespace f4m_1421553d0

// @f4 0x142155430
namespace f4m_142155430 {
struct Owner_142155430
{
    uint8_t unk00[0x374c8];    
    uint64_t unk374c8;         
    uint8_t unk374d0[0x1148];  
    uint64_t unk38618;         
};

void FUN_142152070(void* target, void* data, int id, int other, int value, int zero1, int zero2);

void FUN_142155430(Owner_142155430* owner, int mode, int value, int other)
{
    void* data = &owner->unk38618;
    switch (mode)
    {
    case 0:
        FUN_142152070(&owner->unk374c8, data, 22, other, value, 0, 0);
        break;
    case 1:
        FUN_142152070(&owner->unk374c8, data, 11, other, value, 0, 0);
        break;
    }
}
}   // namespace f4m_142155430

// @f4 0x142155780
namespace f4m_142155780 {
struct ID3D11Buffer;

class ID3D11DeviceContext
{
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
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned* pStrides, const unsigned* pOffsets);  // 90
};

extern const unsigned DAT_142ebc350[];  // unit-square vertex stride
extern const unsigned DAT_142ebc354[];  // unit-square vertex offset

namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class HAL
			{
			public:
				virtual void setBatchUnitSquareVertexStream();

				uint8_t unk00008[0x38688];
				ID3D11DeviceContext* pDeviceContext;  // 38690
				uint8_t unk38698[0x228];
				ID3D11Buffer* pBatchUnitSquareVB;     // 388C0
			};

			// src: PC_PDB_2019 0x142155780
			void HAL::setBatchUnitSquareVertexStream()
			{
				ID3D11Buffer* pb = pBatchUnitSquareVB;
				pDeviceContext->IASetVertexBuffers(0, 1, &pb, DAT_142ebc350, DAT_142ebc354);
			}
		}
	}
}
}   // namespace f4m_142155780

// @f4 0x1421557d0
namespace f4m_1421557d0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421557d0() {
}
}   // namespace f4m_1421557d0

// @f4 0x1421557e0
namespace f4m_1421557e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421557e0() {
}
}   // namespace f4m_1421557e0

// @f4 0x1421557f0
namespace f4m_1421557f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421557f0() {
}
}   // namespace f4m_1421557f0

// @f4 0x142155800
namespace f4m_142155800 {
// src: PC_PDB_2019 0x142155800
struct ID3D11Buffer;
struct ID3D11DeviceContext
{
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4(); virtual void V5();
    virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void __stdcall IASetVertexBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned int* pStrides, const unsigned int* pOffsets); // slot 18 (+0x90)
    virtual void __stdcall IASetIndexBuffer(ID3D11Buffer* pIndexBuffer, int Format, unsigned int Offset); // slot 19 (+0x98)
};

namespace Scaleform { namespace Render {

struct VertexFormat { unsigned int Size; };

class ComplexMesh
{
public:
    struct FillRecord
    {
        void* pFill;
        const VertexFormat* pFormats[3];   // +0x08
        unsigned int VertexByteOffset;     // +0x20
    };
};

class MeshCacheItem { public: char pad[0x58]; };

namespace D3D1x {

struct MeshBuffer_142155800 { char pad[0x40]; ID3D11Buffer* pBuffer; };

class MeshCacheItem : public Render::MeshCacheItem
{
public:
    MeshBuffer_142155800* pVertexBuffer;   // +0x58
    MeshBuffer_142155800* pIndexBuffer;    // +0x60
    unsigned int VBAllocOffset;            // +0x68
    char pad6c[0xc];
    unsigned __int64 IBAllocOffset;        // +0x78
};

class HAL
{
public:
    virtual unsigned __int64 setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase);
    char pad08[0x38688];
    ID3D11DeviceContext* pDeviceContext;   // +0x38690
};

unsigned __int64 HAL::setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase)
{
    MeshCacheItem* pmesh = (MeshCacheItem*)pmeshBase;
    ID3D11Buffer* pb = pmesh->pVertexBuffer->pBuffer;
    unsigned int byteOffset = fr.VertexByteOffset + pmesh->VBAllocOffset;
    unsigned int vertexSize = fr.pFormats[formatIndex]->Size;
    pDeviceContext->IASetVertexBuffers(0, 1, &pb, &vertexSize, &byteOffset);
    pDeviceContext->IASetIndexBuffer(pmesh->pIndexBuffer->pBuffer, 0x39, 0);
    return (unsigned int)(pmesh->IBAllocOffset / sizeof(unsigned short));
}

} } }
}   // namespace f4m_142155800

// @f4 0x1421558a0
namespace f4m_1421558a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct HAL;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
    Object5* m60; // +0x60
    int m68; // +0x68
    uint8_t pad6c[0xc];
    unsigned __int64 m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct HAL
{
    unsigned __int64 setVertexArray(Object6* pbatch, Object* pmeshBase);
    uint8_t pad0[0x38690];
    Object4* m38690; // +0x38690
};

struct Object4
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
    virtual void vf18(int, int, void*, void*, void*);
    virtual void vf19(void*, int, int);
};

struct Object5
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};


// src: PC_PDB_2019 0x1421558a0
unsigned __int64 HAL::setVertexArray(Object6* pbatch, Object* pmeshBase)
{
    void* tmp;
    int tmp2;
    int value = pmeshBase->m68;
    Object5* value2 = pmeshBase->m60;
    Object4* value3 = this->m38690;
    tmp = pmeshBase->m58->m40;
    tmp2 = value;
    value3->vf19(value2->m40, 0 + 0x39, 0);
    this->m38690->vf18(0, 0 + 1, &tmp, pbatch->m30, &tmp2);
    return pmeshBase->m78 >> 1;
}
}   // namespace f4m_1421558a0

// @f4 0x142155940
namespace f4m_142155940 {
struct Vtbl_142155940 {
    virtual void unk00();
    virtual int unk08();
};

struct Obj_142155940 {
    uint8_t pad[0x358];
    Vtbl_142155940 inner;
};

struct Item_142155940 {
    uint8_t pad[0x10];
    int type;
};

struct List_142155940;

int FUN_142328b70(List_142155940* list);
Item_142155940* FUN_142328b60(List_142155940* list, int index);

struct Arg_142155940 {
    uint8_t pad[0x50];
    List_142155940* list;
};

bool FUN_142155940(Obj_142155940* obj, Arg_142155940* arg)
{
    if (obj->inner.unk08() >= 2)
        return true;

    List_142155940* list = arg->list;
    uint32_t count = (uint32_t)FUN_142328b70(list);
    for (uint32_t i = 0; i < count; i++)
    {
        if (FUN_142328b60(list, (int)i)->type == 8)
            return true;
    }
    return false;
}
}   // namespace f4m_142155940

// @f4 0x1421559c0
namespace f4m_1421559c0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421559c0()
{
    return true;
}
}   // namespace f4m_1421559c0

// @f4 0x1421559d0
namespace f4m_1421559d0 {
// Constant affirmative answer for the interior-cell world location query.
bool FUN_1421559d0()
{
    return true;
}
}   // namespace f4m_1421559d0

// @f4 0x1421559e0
namespace f4m_1421559e0 {
// src: PC_PDB_2019 0x1421559e0
namespace Scaleform {

class RefCountVImpl
{
public:
    void FUN_14210ec90(); // RefCountVImpl::Release (non-virtual)
};

namespace Render {

struct ShaderObject_1421559e0
{
    char pad[0x10];
    RefCountVImpl* pProg; // +0x10
    void Shutdown()
    {
        if (pProg)
            pProg->FUN_14210ec90();
        pProg = 0;
    }
};

class HAL
{
public:
    virtual ~HAL();
protected:
    virtual bool shutdownHAL();
};

namespace D3D1x { class ShaderManager; class ShaderInterface; }

template <class SManager, class SInterface> class ShaderHAL : public HAL
{
public:
    char pad08[0x38650];
    ShaderObject_1421559e0* VertexShaders[3];  // +0x38658
    ShaderObject_1421559e0* PixelShaders[3];   // +0x38670
protected:
    virtual bool shutdownHAL();
};

template <class SManager, class SInterface> bool ShaderHAL<SManager, SInterface>::shutdownHAL()
{
    if (!HAL::shutdownHAL())
        return false;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (VertexShaders[i])
            VertexShaders[i]->Shutdown();
        VertexShaders[i] = 0;
        if (PixelShaders[i])
            PixelShaders[i]->Shutdown();
        PixelShaders[i] = 0;
    }
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} }
}   // namespace f4m_1421559e0
