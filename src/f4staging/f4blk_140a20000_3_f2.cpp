// src/f4staging/f4blk_140a20000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a23a10
namespace f4m_140a23a10 {
class GFxValue
{
public:
    void* unk00;                     
    uint32_t flags;                  
    uint32_t unk0c;                  
    void* object;                    
    uint8_t unk18[0x8];              
};

struct BSFixedStringCS_140a23a10
{
    uint64_t unk00;                  
};

struct FXCrosshairBase_140a23a10
{
    uint8_t unk00[0x4d0];            
};

struct CrosshairModeSink_140a23a10
{
    uint8_t unk00[0x20];             
};

struct RolloverSink_140a23a10
{
    uint8_t unk00[0x18];             
};

struct PointerArray_140a23a10
{
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

struct DisplayInfo_140a23a10
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct NiPoint2_140a23a10
{
    float x;
    float y;
};

struct Movie_140a23a10
{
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
    virtual void getDisplayInfo(DisplayInfo_140a23a10* info); 
};

struct Timer_140a23a10
{
    uint8_t unk00[0x1d0];            
};

struct Crosshair_140a23a10
{
    void* unk00;                     
    GFxValue value;        
    uint8_t unk28[0x28];             
    void* eventSinkVtable;           
    uint8_t unk58[0x38];             
    PointerArray_140a23a10 pointerArray; 
    uint8_t unka8[0x50];             
    FXCrosshairBase_140a23a10 fxBase; 
    CrosshairModeSink_140a23a10 crosshairModeSink; 
    RolloverSink_140a23a10 rolloverSink;           
    BSFixedStringCS_140a23a10 fixedString;         
    uint64_t unk608;                 
    uint64_t unk610;                 
    float unk618;                    
    float unk61c;                    
    float unk620;                    
    float unk624;                    
    float unk628;                    
    uint8_t unk62c;                  
};

extern "C" {
    extern void* DAT_142d150f8[];
    extern void* DAT_142d15148[];
    extern char DAT_142d151d0[];
    extern char DAT_142c4ffe0[];
    extern void* DAT_142c4a948[];
}
extern uint32_t DAT_145a60cf8;
extern BSFixedStringCS_140a23a10 DAT_145a60cf0;
extern void DAT_142bc8730();
extern uint32_t DAT_146541f70;
extern float DAT_14375fe98;
extern float DAT_142c4b7a8;
extern uint8_t DAT_143782760;

const void* FUN_140a4f6e0(Crosshair_140a23a10* self, const GFxValue& value, const char* name);
void FUN_140a22a70(Crosshair_140a23a10* self, const GFxValue& value, const char* name, const void* params);
GFxValue* GetChildElement(GFxValue* parent, GFxValue& result, const char* name);
void FUN_140a25210(FXCrosshairBase_140a23a10* fxBase, GFxValue* value);
void FUN_1420b9c80(void* iface, GFxValue* value, void* object);
void FUN_140a124c0(CrosshairModeSink_140a23a10* sink);
void FUN_140a24fc0(RolloverSink_140a23a10* sink);
void FUN_141b42740(BSFixedStringCS_140a23a10* string, const char* text);
void FUN_142936bcc(void (*fn)());
void FUN_141b42770(BSFixedStringCS_140a23a10* dest, const BSFixedStringCS_140a23a10* source);
Movie_140a23a10* FUN_1420f13a0(GFxValue* value);
void FUN_140a22d40(Crosshair_140a23a10* self, uint8_t mode);
void FUN_14210dbe0(Timer_140a23a10* timer, FXCrosshairBase_140a23a10* fxBase);
void FUN_14210def0(Timer_140a23a10* timer, float scale);
void FUN_14210dd70(Timer_140a23a10* timer);

Crosshair_140a23a10* FUN_140a23a10(Crosshair_140a23a10* self, const GFxValue& value, const char* name)
{
    const void* params = FUN_140a4f6e0(self, value, name);
    FUN_140a22a70(self, value, name, params);

    FXCrosshairBase_140a23a10* fxBase = &self->fxBase;
    self->unk00 = DAT_142d150f8;
    self->eventSinkVtable = DAT_142d15148;

    {
        GFxValue child;
        GFxValue* childValue = GetChildElement(&self->value, child, DAT_142d151d0);
        FUN_140a25210(fxBase, childValue);
        unsigned int childFlags = child.flags >> 6;
        bool isRef = (childFlags & 1) != 0;
        if (isRef)
            FUN_1420b9c80(child.unk00, &child, child.object);
    }

    FUN_140a124c0(&self->crosshairModeSink);
    FUN_140a24fc0(&self->rolloverSink);

    if ((DAT_145a60cf8 & 1) == 0)
    {
        DAT_145a60cf8 |= 1;
        FUN_141b42740(&DAT_145a60cf0, DAT_142c4ffe0);
        FUN_142936bcc(DAT_142bc8730);
    }
    FUN_141b42770(&self->fixedString, &DAT_145a60cf0);

    uint64_t scaleBase = DAT_146541f70;
    float scale = static_cast<float>(scaleBase);
    self->unk61c = 10.0f;
    self->unk618 = scale;
    self->unk620 = 100.0f;
    self->unk624 = 10.0f;

    float currentScale = DAT_14375fe98;
    float maxScale = DAT_142c4b7a8;
    float resultScale;
    if (currentScale > maxScale)
        resultScale = maxScale;
    else if (currentScale < 0.0f)
        resultScale = 0.0f;
    else
        resultScale = currentScale;
    self->unk628 = resultScale;

    self->unk62c = DAT_143782760;

    Movie_140a23a10* movie = FUN_1420f13a0(&self->value);
    DisplayInfo_140a23a10 display;
    movie->getDisplayInfo(&display);
    NiPoint2_140a23a10 bottomRight = { display.unk08, display.unk0c };
    NiPoint2_140a23a10 topLeft = { display.unk00, display.unk04 };
    self->unk608 = *reinterpret_cast<uint64_t*>(&topLeft);
    self->unk610 = *reinterpret_cast<uint64_t*>(&bottomRight);

    FUN_140a22d40(self, self->unk62c);

    {
        PointerArray_140a23a10* array = &self->pointerArray;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
        if (index != 0xffffffff)
        {
            void** data = static_cast<void**>(array->allocator.data);
            void** slot = &data[index];
            if (slot)
                *slot = fxBase;
        }
    }

    Timer_140a23a10 timer;
    FUN_14210dbe0(&timer, fxBase);
    FUN_14210def0(&timer, self->unk628);
    FUN_14210dd70(&timer);

    return self;
}
}   // namespace f4m_140a23a10

// @f4 0x140a23dc0
namespace f4m_140a23dc0 {
extern "C" void FUN_14210dbe0(void* self, void* src);
extern "C" void FUN_14210def0(void* self, float value);
extern "C" void FUN_14210dd70(void* self);
extern "C" float DAT_14375fe98;
extern "C" float DAT_142c4b7a8;

struct Cls_140a23dc0 {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0x530];
    float unk628;
};

extern "C" void FUN_140a23dc0(Cls_140a23dc0* self)
{
    float xmm1 = DAT_14375fe98;
    if (xmm1 == self->unk628) {
        return;
    }
    float xmm0 = DAT_142c4b7a8;
    if (!(xmm1 > xmm0)) {
        xmm0 = 0.0f;
        if (!(xmm1 < xmm0)) {
            xmm0 = xmm1;
        }
    }
    self->unk628 = xmm0;
    uint8_t local[0x1d0];
    FUN_14210dbe0(local, &self->unk_f8);
    FUN_14210def0(local, self->unk628);
    FUN_14210dd70(local);
}
}   // namespace f4m_140a23dc0
