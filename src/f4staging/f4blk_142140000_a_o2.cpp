// src/f4staging/f4blk_142140000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14214a000
namespace f4m_14214a000 {
// Empty stub: returns immediately without touching any state.
void FUN_14214a000() {
}
}   // namespace f4m_14214a000

// @f4 0x14214a010
namespace f4m_14214a010 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14214a010()
{
    return false;
}
}   // namespace f4m_14214a010

// @f4 0x14214a020
namespace f4m_14214a020 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void FUN_14214a020(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace f4m_14214a020

// @f4 0x14214a030
namespace f4m_14214a030 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ec90(void*);

void FUN_14214a030(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_14214a030

// @f4 0x14214a060
namespace f4m_14214a060 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ec90(void*);

void FUN_14214a060(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_14214a060

// @f4 0x14214a110
namespace f4m_14214a110 {
void FUN_142330a60(void* object);

struct Tail_14214a110
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint32_t unk28;      
    uint32_t unk2c;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint32_t unk40;      
};

struct Element_14214a110
{
    void* unk00;                 
    uint64_t unk08;              
    void* unk10;                 
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    uint64_t unk40;              
    uint64_t unk48;              
    uint64_t unk50;              
    uint64_t unk58;              
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unka0;              
    uint64_t unka8;              
    uint64_t unkb0;              
    uint64_t unkb8;              
    uint64_t unkc0;              
    uint64_t unkc8;              
    uint64_t unkd0;              
    uint64_t unkd8;              
    uint64_t unke0;              
    uint64_t unke8;              
    uint64_t unkf0;              
    uint64_t unkf8;              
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
    uint64_t unk1a0;             
    uint64_t unk1a8;             
    uint64_t unk1b0;             
    uint64_t unk1b8;             
    uint64_t unk1c0;             
    uint64_t unk1c8;             
    uint64_t unk1d0;             
    uint64_t unk1d8;             
    uint64_t unk1e0;             
    uint64_t unk1e8;             
    uint64_t unk1f0;             
    uint64_t unk1f8;             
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
    uint64_t unk2a0;             
    uint64_t unk2a8;             
    uint64_t unk2b0;             
    uint64_t unk2b8;             
    uint64_t unk2c0;             
    Tail_14214a110 tail;         
};

void FUN_14214a110(Element_14214a110* element, uint64_t count)
{
    if (count == 0)
        return;

    do {
        if (element)
        {
            element->unk00 = 0;
            FUN_142330a60(&element->unk10);

            Tail_14214a110* tail = &element->tail;
            tail->unk08 = 0;
            tail->unk10 = 0;
            tail->unk18 = 0;
            tail->unk20 = 0;
            tail->unk2c = 1;
            tail->unk28 = 1;
            tail->unk38 = 0;
            tail->unk30 = 0;
            tail->unk40 = 0;
        }
        ++element;
    } while (--count != 0);
}
}   // namespace f4m_14214a110

// @f4 0x14214a380
namespace f4m_14214a380 {
struct View_14214a380;
struct RenderBuffer_14214a380;
struct DepthBuffer_14214a380;
struct Texture_14214a380;
struct Resource_14214a380;
struct Manager_14214a380;
struct ViewHolder_14214a380;
struct Device_14214a380;

struct Object_14214a380 {
    uint32_t width; 
    uint32_t height; 
};

struct View_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void release_14214a380();
};

struct Resource_14214a380 {
    uint64_t unk00; 
    void* unk08; 
};

struct ViewHolder_14214a380 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    View_14214a380* view; 
};

typedef ViewHolder_14214a380* (*GetDepthViewFn_14214a380)(DepthBuffer_14214a380*);

struct DepthVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* release; 
    GetDepthViewFn_14214a380 getView; 
};

struct DepthBuffer_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void release_14214a380();
    virtual ViewHolder_14214a380* getView_14214a380();
};

struct Texture_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual uint32_t getFormat_14214a380();

    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint32_t width; 
    uint32_t height; 
    uint32_t unk38; 
    uint8_t unk3c; 
    uint8_t valid; 
    uint16_t unk3e; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    Resource_14214a380* resource; 
};

typedef int (*GetViewFn_14214a380)(Manager_14214a380*, void*, uint32_t, View_14214a380**);

struct ManagerVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    GetViewFn_14214a380 getView; 
};

struct Manager_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual void unk20_14214a380();
    virtual void unk28_14214a380();
    virtual void unk30_14214a380();
    virtual void unk38_14214a380();
    virtual void unk40_14214a380();
    virtual int getView_14214a380(void* resource, uint32_t index, View_14214a380** view);
};

typedef RenderBuffer_14214a380* (*CreateRenderTargetFn_14214a380)(Device_14214a380*, Object_14214a380*, uint32_t, uint32_t, Texture_14214a380*);
typedef DepthBuffer_14214a380* (*CreateDepthBufferFn_14214a380)(Device_14214a380*, Object_14214a380*, bool);

struct DeviceVtable_14214a380 {
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    CreateRenderTargetFn_14214a380 createRenderTarget; 
    void* unk38; 
    CreateDepthBufferFn_14214a380 createDepthBuffer; 
};

struct Device_14214a380 {
    virtual void unk00_14214a380();
    virtual void unk08_14214a380();
    virtual void unk10_14214a380();
    virtual void unk18_14214a380();
    virtual void unk20_14214a380();
    virtual void unk28_14214a380();
    virtual RenderBuffer_14214a380* createRenderTarget_14214a380(Object_14214a380* size, uint32_t arg4, uint32_t format, Texture_14214a380* texture);
    virtual void unk38_14214a380();
    virtual DepthBuffer_14214a380* createDepthBuffer_14214a380(Object_14214a380* size, bool flag);
};

struct Hal_14214a380 {
    uint8_t unk00[0xa0]; 
    Device_14214a380* device; 
    uint8_t unka8[0x385e0]; 
    Manager_14214a380* manager; 
};

void FUN_14204f300(RenderBuffer_14214a380* renderBuffer, View_14214a380* renderTargetView, DepthBuffer_14214a380* depthBuffer, View_14214a380* depthStencilView);

RenderBuffer_14214a380* FUN_14214a380(Hal_14214a380* hal, Texture_14214a380* texture, bool useDepth)
{
    if (texture == 0 || texture->valid != 1)
        return 0;

    Object_14214a380 size;
    size.width = texture->width;
    size.height = texture->height;

    DeviceVtable_14214a380* vtable = *(DeviceVtable_14214a380**)hal->device;
    Device_14214a380* device = hal->device;
    uint32_t format = texture->getFormat_14214a380();
    RenderBuffer_14214a380* buffer = vtable->createRenderTarget(device, &size, 4, format, texture);
    if (buffer == 0)
        return 0;

    Manager_14214a380* manager = hal->manager;
    Resource_14214a380* resource = texture->resource;
    View_14214a380* depthView = 0;
    View_14214a380* renderView = 0;
    ManagerVtable_14214a380* managerVtable = *(ManagerVtable_14214a380**)manager;
    int status = managerVtable->getView(manager, resource->unk08, 0, &renderView);

    RenderBuffer_14214a380* result = buffer;
    if (status >= 0)
    {
        DepthBuffer_14214a380* depth = 0;
        if (useDepth)
        {
            Object_14214a380 depthSize;
            depthSize.width = texture->width;
            depthSize.height = texture->height;
            DepthBuffer_14214a380* created = hal->device->createDepthBuffer_14214a380(&depthSize, true);
            depth = created;
            if (created != 0)
            {
                DepthVtable_14214a380* depthVtable = *(DepthVtable_14214a380**)created;
                ViewHolder_14214a380* holder = depthVtable->getView(depth);
                if (holder != 0)
                    depthView = holder->view;
            }
        }
        FUN_14204f300(buffer, renderView, depth, depthView);
        if (depth != 0)
            depth->release_14214a380();
    }
    else
    {
        result = 0;
    }

    if (renderView != 0)
        renderView->release_14214a380();

    return result;
}
}   // namespace f4m_14214a380

// @f4 0x14214a620
namespace f4m_14214a620 {
struct Interface_142147d80;

struct Interface_14214a620
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Holder_14214a620
{
    Interface_14214a620* unk00;
    Interface_14214a620* unk08;
    Interface_14214a620* unk10;
};
void FUN_14210ec90(Interface_142147d80*);

void FUN_14214a620(Holder_14214a620* holder)
{
    Interface_14214a620* first = holder->unk10;
    if (first)
        first->unk10();

    Interface_14214a620* second = holder->unk08;
    if (second)
        second->unk10();

    Interface_14214a620* third = holder->unk00;
    if (third)
        FUN_14210ec90((Interface_142147d80*)third);
}
}   // namespace f4m_14214a620

// @f4 0x14214a770
namespace f4m_14214a770 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14214a770
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };


    void FUN_14210ec90(void* object);

    namespace Render
    {
        class MaskPrimitive
        {
        public:
            // RefCountImpl::Release, not yet named in the shared symbol map.
            void Release() { FUN_14210ec90(this); }
        };

        template<class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        namespace HAL
        {
            struct MaskStackEntry
            {
                Ptr<MaskPrimitive> pPrimitive;
                bool               OldViewportValid;
                Rect<int>          OldViewRect;
            };
        }
    }

    template void ConstructorMov<Render::HAL::MaskStackEntry >::DestructArray(Render::HAL::MaskStackEntry* p, UPInt count);
}
}   // namespace f4m_14214a770
