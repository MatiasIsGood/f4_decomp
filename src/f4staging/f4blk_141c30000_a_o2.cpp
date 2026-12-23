// src/f4staging/f4blk_141c30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x141c3a030
namespace f4m_141c3a030 {
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;void FUN_141b0f450(MemoryManager*,int*);typedef __m128 Value;struct Retained{void* field0;void* field8;void* field10;float x,y,z,w;Value GetValue()const{return _mm_loadu_ps(&x); }};struct Interpolator_FUN_141c1f090{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;Interpolator_FUN_141c1f090(const Value&) throw();};
struct Controller{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Retained* retained;Interpolator_FUN_141c1f090* FUN_141c3a030(unsigned short);};
Interpolator_FUN_141c1f090* Controller::FUN_141c3a030(unsigned short index){if(DAT_1438cce00!=2)FUN_141b0f450(&DAT_1438cc980,&DAT_1438cce00);void* memory=DAT_1438cc980.Allocate(sizeof(Interpolator_FUN_141c1f090),0,false);if(memory)return new(memory)Interpolator_FUN_141c1f090(retained->GetValue());return 0;}
}   // namespace f4m_141c3a030

// @f4 0x141c3a0a0
namespace f4m_141c3a0a0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI DAT_145c0a8a0;  // NiColorInterpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: modding community (Gamebryo NiColorA)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: reasoned layout: NiColorExtraData holds its color at +0x18
struct ColorExtraDataView {
    void* unk00;
    void* unk08;
    void* unk10;
    NiColorA color;  // 18
};

// src: RTTI (.?AVNiColorExtraDataController@@); fields from this function
struct ColorExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ColorExtraDataView* extraData;  // 58
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

void FUN_141c1f260(ColorControllerObject* interpolator, NiColorA value);  // NiColorInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiColorExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiColorInterpolator) the extra data's current color as its pose value.
void FUN_141c3a0a0(ColorExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* color;
    if (!interpolator) {
        color = 0;
    } else {
        bool kind = IsKindOf(&DAT_145c0a8a0, interpolator);
        color = kind ? interpolator : 0;
    }
    FUN_141c1f260(color, controller->extraData->color);
}
}   // namespace f4m_141c3a0a0

// @f4 0x141c3a120
namespace f4m_141c3a120 {
struct MemoryManager;
struct ColorInterpolator;
struct ColorExtraDataController;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ColorInterpolator* FUN_141c31d30(void* memory, bool useDefault, float time, bool initialize);

ColorInterpolator* FUN_141c3a120(ColorExtraDataController* controller, void* target, bool useDefault,
                                void* context, float time, bool initialize)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x60, 0, false);
    return memory ? FUN_141c31d30(memory, useDefault, time, initialize) : 0;
}
}   // namespace f4m_141c3a120

// @f4 0x141c3a190
namespace f4m_141c3a190 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e21c28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c3a190();
};
// Base class constructor.
void FUN_141c553b0(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c3a190()
{
    FUN_141c553b0(this);
    vftable = DAT_142e21c28;
    return this;
}
}   // namespace f4m_141c3a190

// @f4 0x141c3a1c0
namespace f4m_141c3a1c0 {
// FUN_141c3a1c0: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c3a1c0 {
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();  // 190
};

struct Object_141c3a1c0 {
    uint64_t unk00;  // 00

    void FUN_141c3a1c0(Inner_141c3a1c0* a_object);
};

void Object_141c3a1c0::FUN_141c3a1c0(Inner_141c3a1c0* a_object)
{
    a_object->Unk32();
}
}   // namespace f4m_141c3a1c0

// @f4 0x141c3a1e0
namespace f4m_141c3a1e0 {
void FUN_141c39ea0();

void FUN_141c3a1e0(void)
{
    FUN_141c39ea0();
    return;
}
}   // namespace f4m_141c3a1e0

// @f4 0x141c3a1f0
namespace f4m_141c3a1f0 {
void FUN_141c550a0();

void FUN_141c3a1f0(void)
{
    FUN_141c550a0();
    return;
}
}   // namespace f4m_141c3a1f0

// @f4 0x141c3a200
namespace f4m_141c3a200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c550a0(void*, int);

void* FUN_141c3a200(void* apArg1, int apArg2)
{
    FUN_141c550a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c3a200

// @f4 0x141c3a260
namespace f4m_141c3a260 {
struct NiRTTI;
extern const NiRTTI DAT_145c0b9f8;

class NiColorExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorExtraDataController::GetRTTI() const
{
    return &DAT_145c0b9f8;
}
}   // namespace f4m_141c3a260

// @f4 0x141c3a270
namespace f4m_141c3a270 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword18To0And1CTo4And20To8And24ToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[6];
    dest[1] = src[7];
    dest[2] = src[8];
    dest[3] = src[9];
    return dest;
}
}   // namespace f4m_141c3a270

// @f4 0x141c3a370
namespace f4m_141c3a370 {
extern "C" {
    void FUN_141c54f00(void* param_rcx, void* param_rdx);
}

struct UnkObject {
    uint8_t unk00[0x60];
    uint32_t unk60;
};

void FUN_141c3a370(UnkObject* self, UnkObject* target) {
    FUN_141c54f00(self, target);
    uint32_t val = self->unk60;
    target->unk60 = val;
}
}   // namespace f4m_141c3a370

// @f4 0x141c3a3a0
namespace f4m_141c3a3a0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void FUN_141c3a3a0(File* file);
};

void FUN_141c54f40(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3a3a0(File* file)
{
    FUN_141c54f40(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c3a3a0

// @f4 0x141c3a3f0
namespace f4m_141c3a3f0 {
void FUN_141c54f80();

void FUN_141c3a3f0(void)
{
    FUN_141c54f80();
    return;
}
}   // namespace f4m_141c3a3f0

// @f4 0x141c3a400
namespace f4m_141c3a400 {
void FUN_141c54f90();

void FUN_141c3a400(void)
{
    FUN_141c54f90();
    return;
}
}   // namespace f4m_141c3a400

// @f4 0x141c3a410
namespace f4m_141c3a410 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void FUN_141c3a410(File* file);
};

void FUN_141c54fe0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3a410(File* file)
{
    FUN_141c54fe0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c3a410

// @f4 0x141c3a460
namespace f4m_141c3a460 {
struct ComparedRecord;
bool FUN_141c55020(const ComparedRecord* a_left, const ComparedRecord* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	int m_unk60;

	unsigned char FUN_141c3a460(const ComparedRecord* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord::FUN_141c3a460(const ComparedRecord* a_other) const
{
	if (!FUN_141c55020(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}
}   // namespace f4m_141c3a460

// @f4 0x141c3a4a0
namespace f4m_141c3a4a0 {
extern const unsigned char DAT_142e21e38[];        // NiFloatsExtraDataController vtable
extern unsigned char DAT_1438cc980[];              // MemoryManager cbuffer
extern unsigned DAT_1438cce00;                     // MemoryManager initFence
extern "C" __declspec(thread) int DAT_146a8c9c0;   // dynamic-initialization guard

extern "C" {
void FUN_141b0f450(unsigned char* buffer, unsigned int* fence);              // MemoryManager::UpdateInitState
void* FUN_141b0efd0(unsigned char* buffer, unsigned int size, unsigned int alignment, bool flag);  // MemoryManager::Allocate
void FUN_141c553b0(void* self);                                             // NiExtraDataController::NiExtraDataController
void FUN_141b41d40(void* string, const char* value);                        // BSFixedString::BSFixedString
}

struct BSFixedString
{
    const char* m_pData;
};

struct NiFloatsExtraDataController          // src: PDB 1.10.155
{
    const unsigned char* m_vftable;         // 0x00
    unsigned char m_pad08[0x58];
    int m_iFloatsExtraDataIndex;            // 0x60
    BSFixedString m_kCtlrID;                // 0x68

    static NiFloatsExtraDataController* CreateObject();   // src: PDB 1.10.155
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

// NiFloatsExtraDataController::CreateObject  // src: PDB 1.10.155
NiFloatsExtraDataController* NiFloatsExtraDataController::CreateObject()
{
    AllocationTagScope scope(0x74);

    if (DAT_1438cce00 != 2u)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    NiFloatsExtraDataController* object =
        (NiFloatsExtraDataController*)FUN_141b0efd0(DAT_1438cc980, 0x70u, 0u, false);
    if (object != nullptr)
    {
        FUN_141c553b0(object);
        object->m_vftable = DAT_142e21e38;
        object->m_iFloatsExtraDataIndex = -1;
        FUN_141b41d40(&object->m_kCtlrID, nullptr);
        DAT_146a8c9c0 = scope.saved;
        return object;
    }

    DAT_146a8c9c0 = scope.saved;
    return object;
}
}   // namespace f4m_141c3a4a0

// @f4 0x141c3a560
namespace f4m_141c3a560 {
extern "C" void FUN_141c55350(void* self);
extern "C" void FUN_141b41d40(void* self, uint32_t value);
extern "C" void* DAT_142e21e38;

struct NiFloatsExtraDataController_141c3a560 {
    void* vtable;
    uint8_t unk08[0x58];
    uint32_t unk60;
    uint8_t unk64[0x4];
    uint8_t unk68[0x10];
};

extern "C" NiFloatsExtraDataController_141c3a560* FUN_141c3a560(NiFloatsExtraDataController_141c3a560* self, uint32_t a2, uint32_t a3)
{
    FUN_141c55350(self);
    self->vtable = &DAT_142e21e38;
    self->unk60 = a3;
    FUN_141b41d40(&self->unk68, 0);
    return self;
}
}   // namespace f4m_141c3a560

// @f4 0x141c3a5b0
namespace f4m_141c3a5b0 {
extern "C" {
    void FUN_141b41e60(void* param);
    void FUN_141c550a0(void* param);
}

extern "C" {
    void* DAT_142e21e38[];
}

void FUN_141c3a5b0(void* param) {
    *(void**)param = DAT_142e21e38;
    FUN_141b41e60((uint8_t*)param + 0x68);
    FUN_141c550a0(param);
}
}   // namespace f4m_141c3a5b0

// @f4 0x141c3a5e0
namespace f4m_141c3a5e0 {
extern float DAT_142e1cc08;extern float DAT_142c75d78;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Values{void FUN_141bd1b50(unsigned,float);};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;void* field50;Values* values;unsigned index;bool FUN_141c25c70(float);void FUN_141c3a5e0(float&);};void Controller::FUN_141c3a5e0(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=DAT_142e1cc08;else if(FUN_141c25c70(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(values)values->FUN_141bd1b50(index,value);}}}
}   // namespace f4m_141c3a5e0

// @f4 0x141c3a670
namespace f4m_141c3a670 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiFloatInterpolator;
class NiFloatsExtraData;
float FUN_141bd1b70(NiFloatsExtraData* data, uint32_t index);       // the float at that index
NiFloatInterpolator* FUN_141c1df30(void* memory, float value);       // NiFloatInterpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataController@@); the fields this function reads
struct NiFloatsExtraDataControllerView {
    uint8_t unk00[0x58];
    NiFloatsExtraData* data;   // 58
    uint32_t index;            // 60
};

// src: RTTI (slot 58 of NiFloatsExtraDataController's vtable) and Gamebryo (CreatePoseInterpolator): a new float
// interpolator on the engine heap holding the controlled float's current value.
NiFloatInterpolator* CreatePoseInterpolator(NiFloatsExtraDataControllerView* controller)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
    if (memory) {
        return FUN_141c1df30(memory, FUN_141bd1b70(controller->data, controller->index));
    }
    return 0;
}
}   // namespace f4m_141c3a670

// @f4 0x141c3a6f0
namespace f4m_141c3a6f0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI DAT_145c0a880;  // NiFloatInterpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: reasoned layout: NiFloatsExtraData (an array of floats)
struct FloatsExtraDataView;

// src: RTTI (.?AVNiFloatsExtraDataController@@); fields from this function, names from the modding community
struct FloatsExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    FloatsExtraDataView* extraData;  // 58
    int floatsExtraDataIndex;        // 60
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

float FUN_141bd1b70(FloatsExtraDataView* data, int index);           // NiFloatsExtraData::GetValue (modding-community name)
void FUN_141c1e040(ColorControllerObject* interpolator, float value);  // NiFloatInterpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataController) and RTTI. Gives the
// interpolator (when it is a NiFloatInterpolator) the controlled float of the extra data as its pose value.
void FUN_141c3a6f0(FloatsExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* target;
    if (!interpolator) {
        target = 0;
    } else {
        bool kind = IsKindOf(&DAT_145c0a880, interpolator);
        target = kind ? interpolator : 0;
    }
    FUN_141c1e040(target, FUN_141bd1b70(controller->extraData, controller->floatsExtraDataIndex));
}
}   // namespace f4m_141c3a6f0

// @f4 0x141c3a770
namespace f4m_141c3a770 {
// Thread-safe singleton state for the floats extra-data controller.
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

// src: modding community (engine runtime helpers)
void FUN_141b0f450(void* singleton, int* guard);
void* FUN_141b0efd0(void* singleton, unsigned int size, unsigned int flags, unsigned int extra);
void* FUN_141c253a0(void* object, bool enabled, float value, unsigned char index);

// FUN_141c3a770: 99 bytes, NiFloatsExtraDataController virtual slot 60.
// Creates a controller-owned float record from the supplied value and index.
void* FUN_141c3a770(int slot, int flags, bool enabled, int reserved, float value, unsigned char index) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* record = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    if (record) {
        return FUN_141c253a0(record, enabled, value, index);
    }
    return nullptr;
}
}   // namespace f4m_141c3a770

// @f4 0x141c3a7e0
namespace f4m_141c3a7e0 {
class BSFixedString {
public:
    BSFixedString(const char* apString = nullptr) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    const char* QString() const throw();
    const char* m_data;
};

void* NiMalloc(size_t stSizeInBytes) throw();
void NiFree(void* pvMem) throw();
int FormatTextBuffer(char* acBuffer, size_t stBufferSize, const char* pcFormat, ...) throw();

class NiFloatsExtraDataController {
public:
    char pad[0x48];
    BSFixedString m_kExtraDataName;
    char pad2[0x08];
    int m_iFloatsExtraDataIndex;
    BSFixedString m_kCtlrID;

    virtual const char* GetCtlrID();
};

// src: PC_PDB_2019 0x141c3a7e0
const char* NiFloatsExtraDataController::GetCtlrID() {
    if (m_kCtlrID.QString()) {
        return m_kCtlrID.QString();
    }
    m_kCtlrID = BSFixedString(nullptr);
    const char* pcName = m_kExtraDataName.QString();
    if (pcName) {
        size_t stLen = strlen(pcName) + 15;
        char* pcBuffer = (char*)NiMalloc(stLen);
        FormatTextBuffer(pcBuffer, stLen, "%s[%d]", pcName, m_iFloatsExtraDataIndex);
        m_kCtlrID = BSFixedString(pcBuffer);
        NiFree(pcBuffer);
    }
    return m_kCtlrID.QString();
}
}   // namespace f4m_141c3a7e0

// @f4 0x141c3a8e0
namespace f4m_141c3a8e0 {
extern "C" void FUN_141c553b0(void* self);
extern "C" void FUN_141b41d40(void* self, uint32_t value);
extern "C" void* DAT_142e21e38;

struct NiFloatsExtraDataController_141c3a8e0 {
    void* vtable;
    uint8_t unk08[0x58];
    uint32_t unk60;
    uint8_t unk64[4];
    uint64_t unk68;
};

extern "C" NiFloatsExtraDataController_141c3a8e0* FUN_141c3a8e0(NiFloatsExtraDataController_141c3a8e0* self)
{
    FUN_141c553b0(self);
    self->unk60 = 0xFFFFFFFF;
    self->vtable = &DAT_142e21e38;
    FUN_141b41d40(&self->unk68, 0);
    return self;
}
}   // namespace f4m_141c3a8e0

// @f4 0x141c3a920
namespace f4m_141c3a920 {
// FUN_141c3a920: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c3a920 {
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
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object_141c3a920 {
    uint64_t unk00;  // 00

    void FUN_141c3a920(Inner_141c3a920* a_object);
};

void Object_141c3a920::FUN_141c3a920(Inner_141c3a920* a_object)
{
    a_object->Unk2F();
}
}   // namespace f4m_141c3a920

// @f4 0x141c3a940
namespace f4m_141c3a940 {
void FUN_141c3a4a0();

void FUN_141c3a940(void)
{
    FUN_141c3a4a0();
    return;
}
}   // namespace f4m_141c3a940

// @f4 0x141c3a950
namespace f4m_141c3a950 {
// FUN_141c3a950: NiFloatsExtraDataController, virtual function slot 0 (the deleting destructor).
// Releases the extra-data name, runs the NiExtraDataController teardown, then returns the object
// to its pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct NameString
{
    void* data;
};

void FUN_141b41e60(NameString* a_name);

class NiFloatsExtraDataController;

void FUN_141c550a0(NiFloatsExtraDataController* a_controller);

class NiFloatsExtraDataController
{
public:
    virtual ~NiFloatsExtraDataController() {}

    NiFloatsExtraDataController* FUN_141c3a950(unsigned int a_flags);

    unsigned char pad08[0x60];
    NameString extraDataName;
};

NiFloatsExtraDataController* NiFloatsExtraDataController::FUN_141c3a950(unsigned int a_flags)
{
    this->NiFloatsExtraDataController::~NiFloatsExtraDataController();
    FUN_141b41e60(&extraDataName);
    FUN_141c550a0(this);
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_141c3a950

// @f4 0x141c3a9d0
namespace f4m_141c3a9d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0ba08;

class NiFloatsExtraDataController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatsExtraDataController::GetRTTI() const
{
    return &DAT_145c0ba08;
}
}   // namespace f4m_141c3a9d0

// @f4 0x141c3aac0
namespace f4m_141c3aac0 {
extern "C" {
    void FUN_141c54f00(void* param_rcx, void* param_rdx);
}

struct UnkObject {
    uint8_t unk00[0x60];
    uint32_t unk60;
};

void FUN_141c3aac0(UnkObject* self, UnkObject* target) {
    FUN_141c54f00(self, target);
    uint32_t val = self->unk60;
    target->unk60 = val;
}
}   // namespace f4m_141c3aac0

// @f4 0x141c3aaf0
namespace f4m_141c3aaf0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void FUN_141c3aaf0(File* file);
};

void FUN_141c54f40(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3aaf0(File* file)
{
    FUN_141c54f40(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c3aaf0

// @f4 0x141c3ab40
namespace f4m_141c3ab40 {
void FUN_141c54f80();

void FUN_141c3ab40(void)
{
    FUN_141c54f80();
    return;
}
}   // namespace f4m_141c3ab40

// @f4 0x141c3ab50
namespace f4m_141c3ab50 {
void FUN_141c54f90();

void FUN_141c3ab50(void)
{
    FUN_141c54f90();
    return;
}
}   // namespace f4m_141c3ab50

// @f4 0x141c3ab60
namespace f4m_141c3ab60 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x60.  src: reasoned name
struct Record {
    char unknown000[0x60];
    uint32_t value;

    void FUN_141c3ab60(File* file);
};

void FUN_141c54fe0(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141c3ab60(File* file)
{
    FUN_141c54fe0(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141c3ab60

// @f4 0x141c3abb0
namespace f4m_141c3abb0 {
struct ComparedRecord_141c3abb0;
bool FUN_141c55020(const ComparedRecord_141c3abb0* a_left, const ComparedRecord_141c3abb0* a_right);

// A record compared field by field: the base comparison, then the value at +0x60.
struct ComparedRecord_141c3abb0
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_unk48;
	void* m_unk50;
	void* m_unk58;
	int m_unk60;

	unsigned char FUN_141c3abb0(const ComparedRecord_141c3abb0* a_other) const;
};

// Equal when the base comparison holds and the values at +0x60 are the same.
unsigned char ComparedRecord_141c3abb0::FUN_141c3abb0(const ComparedRecord_141c3abb0* a_other) const
{
	if (!FUN_141c55020(this, a_other))
		return false;
	return m_unk60 == a_other->m_unk60;
}
}   // namespace f4m_141c3abb0

// @f4 0x141c3abf0
namespace f4m_141c3abf0 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct FloatsExtraDataController
{
    const void* dispatch;
    std::aligned_storage<0x58, 8>::type controllerState;
    int32_t extraDataIndex;
    FixedString extraDataName;
};

extern const void* const DAT_142e22058[];
extern __declspec(thread) int32_t DAT_146a8c9c0;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141c553b0(FloatsExtraDataController* controller);
void FUN_141b41ca0(FixedString* name);

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = value;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

FloatsExtraDataController* FUN_141c3abf0()
{
    AllocationContext context;
    context.Enter(0x74);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FloatsExtraDataController* controller = static_cast<FloatsExtraDataController*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(FloatsExtraDataController), 0, false));

    if (controller)
    {
        FUN_141c553b0(controller);
        controller->dispatch = DAT_142e22058;
        controller->extraDataIndex = -1;
        FUN_141b41ca0(&controller->extraDataName);
        context.Leave();
        return controller;
    }
    context.Leave();
    return 0;
}
}   // namespace f4m_141c3abf0

// @f4 0x141c3acb0
namespace f4m_141c3acb0 {
struct Object;

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x58];
	unsigned int u60;
	char pad64[0x4];
	Member68_Object k68;
};

extern void* DAT_142e22058[];
void FUN_141c55350();
void FUN_141b41ca0(void*);

Object* FUN_141c3acb0(Object* apThis, void*, unsigned int auiArg2)
{
	FUN_141c55350();
	apThis->u60 = (unsigned int)auiArg2;
	apThis->pVtable = DAT_142e22058;
	FUN_141b41ca0(&apThis->k68);
	return apThis;
}
}   // namespace f4m_141c3acb0

// @f4 0x141c3acf0
namespace f4m_141c3acf0 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141c550a0(uint64_t);

extern unsigned char DAT_142e22058[];

uint64_t FUN_141c3acf0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(DAT_142e22058);
    FUN_141b41e60((arg1 + 0x68));
    return FUN_141c550a0(arg1);
}
}   // namespace f4m_141c3acf0

// @f4 0x141c3ad20
namespace f4m_141c3ad20 {
// Slot 42 of the NiFloatsExtraDataPoint3Controller vtable (src: RTTI). The controller
// refreshes the float value it drives and writes the resulting point into a point array.

extern float DAT_142e1cc08;

struct TargetObject {
    void** vtable;
};

struct Point3 {
    float x;
    float y;
    float z;
};

struct PointArray {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
    uint32_t unk1c;
    float* data;
};

struct Controller {
    void* vtable;
    void* unk08;
    uint16_t flags;
    uint16_t unk12;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
    uint32_t unk2c;
    float value;
    uint32_t unk34;
    void* unk38;
    uint32_t unk40;
    uint32_t unk44;
    TargetObject* target;
    uint32_t unk50;
    uint32_t unk54;
    PointArray* points;
    uint32_t index;
};

bool FUN_141c25c70(Controller* self, float value);
bool FUN_141bd1b50(PointArray* points, uint32_t index, float value);

typedef bool (*IsReadyFn)(TargetObject*);
typedef bool (*GetPointFn)(TargetObject*, float, void*, Point3*);

void FUN_141c3ad20(Controller* self, float* newValue)
{
    bool valueSet = (self->flags >> 5) & 1;

    if (valueSet) {
        self->value = DAT_142e1cc08;
    } else if (FUN_141c25c70(self, *newValue)) {
        if (!self->target)
            return;
        if (!((IsReadyFn)self->target->vtable[0x1c8 / 8])(self->target))
            return;
    }

    if (!self->target)
        return;

    Point3 point;
    if (!((GetPointFn)self->target->vtable[0x150 / 8])(self->target, self->value, self->unk38, &point))
        return;

    PointArray* points = self->points;
    if (points) {
        FUN_141bd1b50(points, self->index, point.x);
        FUN_141bd1b50(points, self->index + 1, point.y);
        FUN_141bd1b50(points, self->index + 2, point.z);
    }
}
}   // namespace f4m_141c3ad20

// @f4 0x141c3adf0
namespace f4m_141c3adf0 {
class MemoryManager;
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiPoint3Interpolator;
class NiFloatsExtraData;
float FUN_141bd1b70(NiFloatsExtraData* data, uint32_t index);   // the float at that index

// src: Gamebryo (NiPoint3)
struct NiPoint3Value {
    float x;
    float y;
    float z;

    NiPoint3Value(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

NiPoint3Interpolator* FUN_141c42d60(void* memory, const NiPoint3Value& value);   // NiPoint3Interpolator's constructor; returns it

// src: RTTI (.?AVNiFloatsExtraDataPoint3Controller@@); the fields this function reads
struct NiFloatsExtraDataPoint3ControllerView {
    uint8_t unk00[0x58];
    NiFloatsExtraData* data;   // 58
    uint32_t index;            // 60 (the first of three floats)
};

// src: RTTI (slot 58 of NiFloatsExtraDataPoint3Controller's vtable) and Gamebryo (CreatePoseInterpolator): a new
// point interpolator on the engine heap holding the three controlled floats.
NiPoint3Interpolator* CreatePoseInterpolator(NiFloatsExtraDataPoint3ControllerView* controller)
{
    NiFloatsExtraData* data = controller->data;
    float z = FUN_141bd1b70(data, controller->index + 2);
    float y = FUN_141bd1b70(data, controller->index + 1);
    float x = FUN_141bd1b70(data, controller->index);
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false);
    if (memory) {
        return FUN_141c42d60(memory, NiPoint3Value(x, y, z));
    }
    return 0;
}
}   // namespace f4m_141c3adf0

// @f4 0x141c3aec0
namespace f4m_141c3aec0 {
// src: modding community (Gamebryo NiRTTI: name, then the base class's RTTI)
struct ColorControllerRTTI {
    const char* name;                  // 00
    const ColorControllerRTTI* base;   // 08
};

extern ColorControllerRTTI DAT_145c0baf0;  // NiPoint3Interpolator::ms_RTTI (the class the interpolator must derive from)

// src: modding community (Gamebryo NiObject: GetRTTI is vtable slot 2)
class ColorControllerObject {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual const ColorControllerRTTI* GetRTTI();  // slot 2
};

// src: reasoned layout: NiFloatsExtraData (an array of floats)
struct FloatsExtraDataView;

// src: RTTI (.?AVNiFloatsExtraDataController@@); fields from this function, names from the modding community
struct FloatsExtraDataControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    FloatsExtraDataView* extraData;  // 58
    int floatsExtraDataIndex;        // 60
};

// src: modding community (Gamebryo NiIsKindOf, inlined)
inline bool IsKindOf(const ColorControllerRTTI* rtti, ColorControllerObject* object)
{
    if (!object) {
        return false;
    }
    for (const ColorControllerRTTI* r = object->GetRTTI(); r; r = r->base) {
        if (r == rtti) {
            return true;
        }
    }
    return false;
}

float FUN_141bd1b70(FloatsExtraDataView* data, int index);           // NiFloatsExtraData::GetValue (modding-community name)
// src: Gamebryo (NiPoint3)
struct Point3PoseValue {
    float x;
    float y;
    float z;

    Point3PoseValue(float px, float py, float pz) throw() : x(px), y(py), z(pz) {}
};

void FUN_141c42ee0(ColorControllerObject* interpolator, const Point3PoseValue& value);  // NiPoint3Interpolator::SetPoseValue (modding-community name)

// src: modding community (NiInterpController slot 59, overridden by NiFloatsExtraDataPoint3Controller) and RTTI. Gives
// the interpolator (when it is a NiPoint3Interpolator) the three controlled floats as its pose value.
void FUN_141c3aec0(FloatsExtraDataControllerView* controller, ColorControllerObject* interpolator)
{
    ColorControllerObject* target;
    if (!interpolator) {
        target = 0;
    } else {
        bool kind = IsKindOf(&DAT_145c0baf0, interpolator);
        target = kind ? interpolator : 0;
    }
    FloatsExtraDataView* data = controller->extraData;
    float z = FUN_141bd1b70(data, controller->floatsExtraDataIndex + 2);
    float y = FUN_141bd1b70(data, controller->floatsExtraDataIndex + 1);
    float x = FUN_141bd1b70(data, controller->floatsExtraDataIndex);
    FUN_141c42ee0(target, Point3PoseValue(x, y, z));
}
}   // namespace f4m_141c3aec0

// @f4 0x141c3af90
namespace f4m_141c3af90 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Controller_141c3af90
{
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    char data[0x58];
};

Controller_141c3af90* FUN_141c32640(void* memory, uint8_t flag, float value, uint8_t other);

Controller_141c3af90* FUN_141c3af90(void* self, void* unused, uint8_t flag, void* unused2, float value, uint8_t other)
{
    void* memory = new Controller_141c3af90;
    if (memory)
        return FUN_141c32640(memory, flag, value, other);
    return 0;
}
}   // namespace f4m_141c3af90
