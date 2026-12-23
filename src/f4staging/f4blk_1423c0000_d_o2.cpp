// src/f4staging/f4blk_1423c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423cd3c0
namespace f4m_1423cd3c0 {
struct Record_1423cd3c0 { unsigned char unknown[0x40]; double origin; double unknown2[2]; double extent; };

void FUN_1423cd3c0(const Record_1423cd3c0* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace f4m_1423cd3c0

// @f4 0x1423cd3d0
namespace f4m_1423cd3d0 {
void FUN_1423cd3f0(void* apThis, void** apOut);

void** FUN_1423cd3d0(void* apThis, void** apOut)
{
	*apOut = 0;
	FUN_1423cd3f0(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cd3d0

// @f4 0x1423cd4b0
namespace f4m_1423cd4b0 {
struct EventPayload;
struct DisplayEvent
{
    EventPayload* payload;
    struct EventReference* reference;
};

struct EventReference
{
    void* vtable;
    void* movie;
    void* owner;
    uint32_t references;
};

struct MovieRoot;

struct MovieState
{
    void* stateSlots[16];
    MovieRoot* root;
};

struct PointerEvent
{
    uint64_t eventState[8];
    double x;
    double y;
};

struct DragHandler
{
    void* vtable;
    void* owner;
    void* callback;
    void* target;
    void* state;
    MovieState* movie;
    void* capture;
    void* dragTarget;
    double dragY;
    double dragX;
    double originX;
    double originY;

    void FUN_1423cd4b0(void* sender, const PointerEvent* position);
};

DisplayEvent* FUN_14205fb80(DisplayEvent* event, unsigned eventId, MovieRoot* root);
void FUN_1420d8800(MovieRoot* root, DisplayEvent* event);
void FUN_1421aca00(EventReference* reference);

void DragHandler::FUN_1423cd4b0(void* sender, const PointerEvent* position)
{
    if (!position)
    {
        MovieRoot* root = movie->root;
        DisplayEvent event;
        FUN_1420d8800(root, FUN_14205fb80(&event, 0x3f1, root));
        EventReference* reference = event.reference;
        if (--reference->references == 0)
            FUN_1421aca00(reference);
    }
    else
    {
        dragX = position->x - originX;
        dragY = position->y - originY;
    }
}
}   // namespace f4m_1423cd4b0

// @f4 0x1423cd530
namespace f4m_1423cd530 {
struct Record_1423cd530 { unsigned char unknown[0x40]; double value; unsigned char gap[16]; double offset; };

void FUN_1423cd530(Record_1423cd530* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace f4m_1423cd530

// @f4 0x1423cd7e0
namespace f4m_1423cd7e0 {
// src: reasoned name
struct Variant_1423c6600;

struct Value_1423cd7e0 {
    int32_t type;        
    uint32_t unk04;      
    uint64_t data;       
    double number;       
    uint64_t unk18;      
};
void FUN_1420c6b30(Variant_1423c6600*);
void FUN_1420c6890(Variant_1423c6600*);

static inline void ReleaseValue_1423cd7e0(Value_1423cd7e0* value, int bitsCopy)
{
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30(reinterpret_cast<Variant_1423c6600*>(value));
        else
            FUN_1420c6890(reinterpret_cast<Variant_1423c6600*>(value));
    }
}

struct Inner_1423cd7e0 {
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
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
    void* target;      
};

struct Holder_1423cd7e0 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    Inner_1423cd7e0* inner;   
    uint64_t unk30;           
    uint64_t unk38;           
    double x;                 
    double y;                 
};

extern "C" char DAT_142eb3c50;

void FUN_1420dc340(void* obj, void* output, void* arg, const char* className, uint32_t count, Value_1423cd7e0* values);

void FUN_1423cd7e0(Holder_1423cd7e0* holder, void* arg)
{
    Value_1423cd7e0 values[2];
    values[0].type = 4;
    values[0].data = 0;
    values[0].number = holder->x;
    values[1].type = 4;
    values[1].data = 0;
    values[1].number = holder->y;

    void* result;
    FUN_1420dc340(holder->inner->target, &result, arg, &DAT_142eb3c50, 2, values);

    Value_1423cd7e0* p = values + 2;
    for (int i = 1; i >= 0; --i) {
        p -= 1;
        ReleaseValue_1423cd7e0(p, p->type);
    }
}
}   // namespace f4m_1423cd7e0

// @f4 0x1423cdac0
namespace f4m_1423cdac0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property getter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorGet(UInt32& result)
{
    result = (static_cast<uint8_t>(redOffset) << 16) | (static_cast<uint8_t>(greenOffset) << 8) | static_cast<uint8_t>(blueOffset);
}

}
}
}
}
}
}   // namespace f4m_1423cdac0

// @f4 0x1423cdaf0
namespace f4m_1423cdaf0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property setter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorSet(const Value&, UInt32 value)
{
    redMultiplier = greenMultiplier = blueMultiplier = 0.0;
    redOffset = static_cast<float>((value >> 16) & 0xFF);
    greenOffset = static_cast<float>((value >> 8) & 0xFF);
    blueOffset = static_cast<float>(value & 0xFF);
}

}
}
}
}
}
}   // namespace f4m_1423cdaf0

// @f4 0x1423cdb50
namespace f4m_1423cdb50 {
void FUN_1423cdb70(void* apThis, void** apOut);

void** FUN_1423cdb50(void* apThis, void** apOut)
{
	*apOut = 0;
	FUN_1423cdb70(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cdb50
