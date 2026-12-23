// src/f4staging/f4blk_142100000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142109000
namespace f4m_142109000 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask40(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x40;
    } else {
        fields[3040] &= ~0x40;
    }
}
}   // namespace f4m_142109000

// @f4 0x142109020
namespace f4m_142109020 {
struct Object_142109020
{
    uint8_t unk00[0x3];
    uint8_t value; // 0x03
};

// Sets the 8-bit field at offset 0x3.
void FUN_142109020(Object_142109020* object, uint8_t value)
{
    object->value = value;
}
}   // namespace f4m_142109020

// @f4 0x142109030
namespace f4m_142109030 {
void FUN_142109090(void* object, void* field);

struct Owner_142109030
{
    void FUN_142109030(float value);

    char pad000[0x88];
    void* target;               // 0x88
    char pad090[0x21c8 - 0x90];
    uint8_t field21c8[3];       // 0x21c8
    uint8_t alpha;              // 0x21cb
};

static inline uint8_t Min_(uint8_t a, uint8_t b) { return a < b ? a : b; }
void Owner_142109030::FUN_142109030(float value)
{
    uint8_t scaled = (uint8_t)(uint32_t)(value * 255.0f);
    alpha = Min_(scaled, (uint8_t)0xff);
    FUN_142109090(target, field21c8);
}
}   // namespace f4m_142109030

// @f4 0x142109070
namespace f4m_142109070 {
void FUN_142109090(void* target, const uint32_t* value);

// Reasoned: stores the setting (0x21c8) and passes it to the target at 0x88.
struct FUN_142109070_Object
{
    void FUN_142109070(const uint32_t* value);

    uint8_t  unk0000[0x88];
    void*    target;  // 0x88
    uint8_t  unk0090[0x2138];
    uint32_t setting; // 0x21c8
};

void FUN_142109070_Object::FUN_142109070(const uint32_t* value)
{
    uint32_t& s = setting;
    s = *value;
    FUN_142109090(target, &s);
}
}   // namespace f4m_142109070

// @f4 0x142109090
namespace f4m_142109090 {
namespace Scaleform { namespace Render {

class Color
{
public:
    Color() {}
    Color(const Color& o) : Raw(o.Raw) {}
    bool operator!=(Color c) const { return Raw != c.Raw; }
    void operator=(const Color& o) { Raw = o.Raw; }
    unsigned long Raw;
};

namespace ContextImpl {

class EntryData
{
public:
    char pad00[0xcc];
    Color BackgroundColor;              // 0xcc
};

class EntryPage;

struct EntryPageSlots
{
    char pad00[0x28];
    EntryData* data[1];                 // 0x28
};

struct EntryPageHeader
{
    char pad00[0x20];
    EntryPageSlots* owner;              // 0x20
};

class Entry
{
public:
    EntryData* getReadOnlyData() const
    {
        EntryPageHeader* page = (EntryPageHeader*)((uintptr_t)this & ~(uintptr_t)0xfff);
        int64_t offset = (char*)this - (char*)page - 0x38;
        unsigned int index = (unsigned int)(offset / 0x38);
        return page->owner->data[index];
    }

protected:
    EntryData* getWritableData(unsigned int changeBits);

    char pad00[0x38];
};

}

class TreeContainer : public ContextImpl::Entry
{
};

class TreeRoot : public TreeContainer
{
public:
    void SetBackgroundColor(const Color& color);
};

// src: PC_PDB_2019 0x142109090
void TreeRoot::SetBackgroundColor(const Color& color)
{
    if (getReadOnlyData()->BackgroundColor != color)
        getWritableData(0x1000)->BackgroundColor = color;
}

} }
}   // namespace f4m_142109090

// @f4 0x142109130
namespace f4m_142109130 {
struct Object;

struct Object
{
    uint8_t pad0[0x2fe0];
    unsigned char m2fe0; // +0x2fe0
};

void FUN_142140ea0(void*);

void FUN_142109130(Object* apArg1)
{
    FUN_142140ea0(&apArg1->m2fe0);
}
}   // namespace f4m_142109130

// @f4 0x142109140
namespace f4m_142109140 {
// Copies one 32-bit value from the source word to the destination word.
void FUN_142109140(int* dst, const int* src)
{
    *dst = *src;
}
}   // namespace f4m_142109140

// @f4 0x142109150
namespace f4m_142109150 {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};



void FUN_142109150(Object* apThis, unsigned char auiArg1, unsigned char auiArg2, unsigned char auiArg3, unsigned char auiArg4)
{
	apThis->u2 = (unsigned char)auiArg1;
	apThis->u1 = (unsigned char)auiArg2;
	apThis->u3 = (unsigned char)((unsigned char)auiArg4);
	apThis->u0 = (unsigned char)auiArg3;
}
}   // namespace f4m_142109150

// @f4 0x142109170
namespace f4m_142109170 {
// Stores a value through the given pointer.
void FUN_142109170(int *target, int value)
{
    *target = value;
}
}   // namespace f4m_142109170

// @f4 0x142109180
namespace f4m_142109180 {
// Reasoned: a mode at 0x2224 clamped to 1.
struct FUN_142109180_Object
{
    void FUN_142109180(uint32_t mode);

    uint8_t  unk0000[0x2224];
    uint32_t mode; // 0x2224
};

void FUN_142109180_Object::FUN_142109180(uint32_t value)
{
    mode = value <= 1 ? value : 1;
}
}   // namespace f4m_142109180

// @f4 0x1421091a0
namespace f4m_1421091a0 {
uint8_t FUN_1421091a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg2) >= 16)) {
        if (!(static_cast<uint32_t>(arg3) >= 16)) {
            *reinterpret_cast<uint8_t*>(static_cast<uint64_t>(static_cast<uint32_t>(arg2)) + arg1 + 0x2f54) = static_cast<uint8_t>(arg3);
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x2f50);
            if (!(static_cast<uint32_t>(arg3) < value2)) {
                *reinterpret_cast<uint32_t*>(arg1 + 0x2f50) = static_cast<uint32_t>(arg3 + 0x1);
                return 1;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_1421091a0

// @f4 0x1421091d0
namespace f4m_1421091d0 {
// An object with a preferred value at +0x40 (-1 when unset) and the value in use at +0x44.
struct PreferredValue_1421091d0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	int m_preferred;  // 40
	int m_current;    // 44

	void FUN_1421091d0(int a_fallback);
};

// Uses the preferred value when it is set, otherwise the fallback.
void PreferredValue_1421091d0::FUN_1421091d0(int a_fallback)
{
	m_current = (m_preferred == -1) ? a_fallback : m_preferred;
}
}   // namespace f4m_1421091d0

// @f4 0x1421091e0
namespace f4m_1421091e0 {
extern "C" void FUN_14210ebf0(void* self);
extern "C" void FUN_14210ec90(void* self);

struct Cls_1421091e0 {
    uint8_t unk00[0x20];
    void* ptr20;
};

extern "C" void FUN_1421091e0(Cls_1421091e0* self, void* arg)
{
    if (arg != nullptr) {
        FUN_14210ebf0(arg);
    }
    if (self->ptr20 != nullptr) {
        FUN_14210ec90(self->ptr20);
    }
    self->ptr20 = arg;
}
}   // namespace f4m_1421091e0

// @f4 0x142109220
namespace f4m_142109220 {
namespace Scaleform {
namespace Render {
template<class T>
class Point {
public:
    T x;
    T y;
    inline Point() {}
    inline Point(const Point<T>& pt) { SetPoint(pt); }
    inline void SetPoint(T x2, T y2) { x = x2; y = y2; }
    inline void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;
}
namespace GFx {
class InteractiveObject;

class MovieImpl {
public:
    struct DragState {
        InteractiveObject* pCharacter;
        InteractiveObject* pTopmostEntity;
        bool LockCenter;
        bool Bound;
        Render::PointF BoundLT;
        Render::PointF BoundRB;
        Render::PointF CenterDelta;
        unsigned MouseIndex;
    };

    char pad00[0x28c8];
    DragState CurrentDragStates[1];

    void SetDragState(const DragState& st);
};

// src: PC_PDB_2019 0x142109220
void MovieImpl::SetDragState(const DragState& st)
{
    CurrentDragStates[st.MouseIndex] = st;
}
}
}
}   // namespace f4m_142109220

// @f4 0x1421092c0
namespace f4m_1421092c0 {
struct FUN_1421092c0_Entry
{
    void*   object;
    uint8_t unk08[0x28];
};

// Reasoned: sets the object of entry i (48-byte entries at 0x28d0).
struct FUN_1421092c0_Table
{
    void FUN_1421092c0(uint32_t index, void* object);

    uint8_t             unk0000[0x28d0];
    FUN_1421092c0_Entry entries[1]; // 0x28d0
};

void FUN_1421092c0_Table::FUN_1421092c0(uint32_t index, void* object)
{
    entries[index].object = object;
}
}   // namespace f4m_1421092c0

// @f4 0x1421092e0
namespace f4m_1421092e0 {
// FUN_1421092e0: passes the call on to the object held at +0x88.
// src: reasoned (name unknown)
struct Inner_1421092e0 {
    uint64_t unk00;  // 00

    void FUN_1421cee90();
};

struct Object_1421092e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    Inner_1421092e0* inner;  // 88

    void FUN_1421092e0();
};

void Object_1421092e0::FUN_1421092e0()
{
    inner->FUN_1421cee90();
}
}   // namespace f4m_1421092e0

// @f4 0x1421092f0
namespace f4m_1421092f0 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void target();
};
struct Obj {
    char m_pad[0x18];
    Base* m_obj;
};

void FUN_1421092f0(Obj* self) { self->m_obj->target(); }
}   // namespace f4m_1421092f0

// @f4 0x142109420
namespace f4m_142109420 {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class MovieImpl;
}
}
namespace Scaleform {
namespace GFx {
class MovieImpl {
public:
    void SetGeolocationInterval(int geolocationId, int interval);
};
}
}

uint8_t FUN_14210ec90(int64_t *);

// src: PC_PDB_2019 0x142109420
void Scaleform::GFx::MovieImpl::SetGeolocationInterval(int geolocationId, int interval)
{
    uint8_t *self = (uint8_t *)this;
    struct { int64_t *v; } w_v1;

    w_v1.v = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x10) + 0x18)))(self + 0x10,0xb);
    if (w_v1.v != (int64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*w_v1.v + 0x28)))(w_v1.v,geolocationId,interval);
        FUN_14210ec90(w_v1.v);
    }
    return;
}
}   // namespace f4m_142109420

// @f4 0x1421094a0
namespace f4m_1421094a0 {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48();
    virtual void* Alloc(unsigned __int64 size, const void* info); // +0x50
};

struct Viewport_1421094a0 {
    int f00, f04, f08, f0c, f10, f14, f18, f1c, f20, f24, f28; // 0x2c bytes

    static void* operator new(unsigned __int64 sz, MemoryHeap* h) {
        return h->Alloc(sz, 0);
    }
    static void operator delete(void*, MemoryHeap*) {}
};

struct MovieImpl_1421094a0 {
    char pad00[0x40];
    MemoryHeap* pHeap;              // +0x40
    char pad48[0x2F40];
    Viewport_1421094a0* pViewport;  // +0x2F88

    void SetViewport_1421094a0(const Viewport_1421094a0& vp);
};

void MovieImpl_1421094a0::SetViewport_1421094a0(const Viewport_1421094a0& vp) {
    if (!pViewport) {
        pViewport = new (pHeap) Viewport_1421094a0(vp);
    } else {
        *pViewport = vp;
    }
}
}
}   // namespace f4m_1421094a0

// @f4 0x142109790
namespace f4m_142109790 {
struct Object;

struct Object
{
    uint8_t pad0[0x2230];
    unsigned char m2230; // +0x2230
};

void FUN_1421ad5a0(void*);

void FUN_142109790(Object* apArg1)
{
    FUN_1421ad5a0(&apArg1->m2230);
}
}   // namespace f4m_142109790

// @f4 0x1421097a0
namespace f4m_1421097a0 {
// An object holding two pointers at +0x10 and +0x18 and a flag byte at +0x20.
struct PairAndFlag_1421097a0
{
	void* unk00;
	void* unk08;
	void* m_first;   // 10
	void* m_second;  // 18
	bool m_flag;     // 20

	void FUN_1421097a0(void* a_first, void* a_second, bool a_flag);
};

// Sets both pointers and the flag.
void PairAndFlag_1421097a0::FUN_1421097a0(void* a_first, void* a_second, bool a_flag)
{
	m_first = a_first;
	m_second = a_second;
	m_flag = a_flag;
}
}   // namespace f4m_1421097a0

// @f4 0x142109ac0
namespace f4m_142109ac0 {
struct MemoryManager_142107e60;

struct ManagerVtbl_142109ac0;

struct Manager_142109ac0
{
    ManagerVtbl_142109ac0* vtbl;
};

struct ManagerVtbl_142109ac0
{
    void* unk00;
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
    void* unk58;
    void (*unk60)(Manager_142109ac0* self, void* block);
};

extern MemoryManager_142107e60* DAT_146577eb0;

struct Block_142109ac0
{
    int refCount;
};

struct Source_142109ac0
{
    uint8_t unk00[0x70];
    Block_142109ac0* block;   // 70
};

struct Slot_142109ac0
{
    uint8_t unk00[0x28];
    Block_142109ac0* block;   // 28
    uint8_t unk30[0x30];
};

struct Owner_142109ac0
{
    uint8_t unk00[0x2958];
    Slot_142109ac0 slots[15];  // 2958
    uint8_t unk2ef8[0x5c];
    uint8_t slotIndex[16];     // 2f54
};

void FUN_1421e3eb0(void* block);
Block_142109ac0* FUN_1421e5170(Source_142109ac0* source);

static inline void Release_142109ac0(Block_142109ac0* block)
{
    if (block != 0)
    {
        if (--block->refCount <= 0)
        {
            FUN_1421e3eb0(block);
            Manager_142109ac0* manager = (Manager_142109ac0*)DAT_146577eb0;
            manager->vtbl->unk60(manager, block);
        }
    }
}

void FUN_142109ac0(Owner_142109ac0* owner, Source_142109ac0* source, uint32_t index)
{
    Slot_142109ac0* slot = &owner->slots[owner->slotIndex[index]];
    if (source == 0)
    {
        Release_142109ac0(slot->block);
        slot->block = 0;
        return;
    }
    Block_142109ac0* block = source->block;
    if (block == 0)
    {
        block = FUN_1421e5170(source);
    }
    if (block != 0)
    {
        ++block->refCount;
    }
    Release_142109ac0(slot->block);
    slot->block = block;
}
}   // namespace f4m_142109ac0

// @f4 0x142109b90
namespace f4m_142109b90 {
// Reasoned: a mode at 0x2220 clamped to 1.
struct FUN_142109b90_Object
{
    void FUN_142109b90(uint32_t mode);

    uint8_t  unk0000[0x2220];
    uint32_t mode; // 0x2220
};

void FUN_142109b90_Object::FUN_142109b90(uint32_t value)
{
    mode = value <= 1 ? value : 1;
}
}   // namespace f4m_142109b90

// @f4 0x142109bb0
namespace f4m_142109bb0 {
struct Ref_142109bb0 {
    void FUN_1421281b0() throw();
    void FUN_142128e20() throw();
};

struct Obj_142109bb0 {
    char pad[0x48];
    Ref_142109bb0* ref;   // 0x48
    void FUN_142109bb0(Ref_142109bb0* newRef);
};

void Obj_142109bb0::FUN_142109bb0(Ref_142109bb0* newRef)
{
    if (newRef)
        newRef->FUN_1421281b0();
    if (ref)
        ref->FUN_142128e20();
    ref = newRef;
}
}   // namespace f4m_142109bb0

// @f4 0x142109bf0
namespace f4m_142109bf0 {
// src: PC_PDB_2019 0x142109bf0
// Scaleform::GFx::MovieImpl::SetMultitouchInputMode

// Scaleform::RefCountVImpl::Release, bound to 0x14210ec90 by the shared symbol map.
extern "C" void FUN_14210ec90(void* object);

class MmtInterface {
public:
    virtual ~MmtInterface();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual bool SetMultitouchInputMode(int mode);
};

class MmtGetter {
public:
    virtual ~MmtGetter();
    virtual void AddRef();
    virtual void GetRefCount();
    virtual MmtInterface* GetInterface(int id);
};

struct MmtCtx {
    MmtInterface* interface;
};

namespace Scaleform { namespace GFx {

class MovieImpl {
public:
    enum MultitouchInputMode {
        MIM_NoMultitouch,
        MIM_OneFinger,
        MIM_MultipleFinger
    };

    void SetMultitouchInputMode(MultitouchInputMode mode);

private:
    char _movieBase[0x10];
    MmtGetter _objectInterface;
    char _fields[0x3110 - 0x10 - sizeof(MmtGetter)];
    MultitouchInputMode MultitouchMode;
};

// src: PC_PDB_2019 0x142109bf0
void MovieImpl::SetMultitouchInputMode(MultitouchInputMode mode)
{
    MmtCtx ctx;
    ctx.interface = _objectInterface.GetInterface(7);
    if (ctx.interface) {
        if (ctx.interface->SetMultitouchInputMode(mode))
            MultitouchMode = mode;
        FUN_14210ec90(ctx.interface);
    }
}

} }
}   // namespace f4m_142109bf0

// @f4 0x142109d50
namespace f4m_142109d50 {
// src: PC_PDB_2019 0x142109d50 (function name, parameter name)
// src: PDB 1.10.155 (class, member and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class Timer, GetTicks)
    class Timer
    {
    public:
        static unsigned __int64 GetTicks();
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members pPlayNext, SetPause as a virtual)
        class InteractiveObject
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
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void unknown2a0();
            virtual void unknown2a8();
            virtual void unknown2b0();
            virtual void unknown2b8();
            virtual void unknown2c0();
            virtual void unknown2c8();
            virtual void unknown2d0();
            virtual void unknown2d8();
            virtual void unknown2e0();
            virtual void unknown2e8();
            virtual void unknown2f0();
            virtual void SetPause(bool pause);

            unsigned char unknown300[0x90 - 0x8];
            InteractiveObject* pPlayNext;
        };

        // src: PDB 1.10.155 (flag test and set helpers of the library)
        template <unsigned flagBit, class T>
        inline bool G_IsFlagSet(T flags)
        {
            return (flags & flagBit) != 0;
        }

        template <unsigned flagBit, class T>
        inline void G_SetFlag(T& flags, bool state)
        {
            if (state)
                flags |= flagBit;
            else
                flags &= ~flagBit;
        }

        // src: PDB 1.10.155 (class, members StartTickMs, PauseTickMs, pPlayListHead, Flags; SetPause)
        class MovieImpl
        {
        public:
            enum
            {
                Flag_Paused = 0x100000
            };

            virtual void SetPause(bool pause);

            unsigned char unknown008[0x2918 - 0x8];
            unsigned __int64 StartTickMs;
            unsigned __int64 PauseTickMs;
            unsigned char unknown2928[0x2f68 - 0x2928];
            InteractiveObject* pPlayListHead;
            unsigned char unknown2f70[0x2f80 - 0x2f70];
            unsigned long Flags;
        };

        void MovieImpl::SetPause(bool pause)
        {
            if ((G_IsFlagSet<Flag_Paused>(Flags) && pause) || (!G_IsFlagSet<Flag_Paused>(Flags) && !pause))
                return;
            G_SetFlag<Flag_Paused>(Flags, pause);
            if (pause)
                PauseTickMs = Timer::GetTicks() / 1000;
            else
                StartTickMs += (Timer::GetTicks() / 1000 - PauseTickMs);

            InteractiveObject* pnextCh = 0;
            for (InteractiveObject* pcurCh = pPlayListHead; pcurCh; pcurCh = pnextCh)
            {
                pnextCh = pcurCh->pPlayNext;
                pcurCh->SetPause(pause);
            }
        }
    }
}
}   // namespace f4m_142109d50

// @f4 0x142109e40
namespace f4m_142109e40 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void Unknown87();
    virtual void Unknown88();
    virtual void Unknown89();
    virtual void Unknown90();
    virtual void Unknown91();
    virtual void Unknown92();
    virtual void Unknown93();
    virtual void Unknown94();
    virtual void Unknown95();
    virtual void Unknown96();
    virtual void Unknown97();
    virtual void Unknown98();
    virtual void Unknown99();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x390
};

// An object with an optional part at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Part* part;

    void FUN_142109e40(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_142109e40(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_142109e40

// @f4 0x142109e60
namespace f4m_142109e60 {
// Three floats.
struct Point3_142109e60
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	void FUN_142109e60(float a_x, float a_y, float a_z);
};

// Sets the three components.
void Point3_142109e60::FUN_142109e60(float a_x, float a_y, float a_z)
{
	x = a_x;
	y = a_y;
	z = a_z;
}
}   // namespace f4m_142109e60

// @f4 0x142109e70
namespace f4m_142109e70 {
struct Value
{
    float element1;
    float element2;
    float element3;
    float element4;
    float element5;
    float element6;
    float element7;
    float element8;
    float element9;
    float element10;
    float element11;
    float element12;
    float element13;
    float element14;
    float element15;
    float element16;
};

struct Destination
{
    char prefix[16];
    Value value;
};

void FUN_142109e70(Destination* destination, const Value* source)
{
    destination->value.element1 = source->element1;
    destination->value.element2 = source->element2;
    destination->value.element3 = source->element3;
    destination->value.element4 = source->element4;
    destination->value.element5 = source->element5;
    destination->value.element6 = source->element6;
    destination->value.element7 = source->element7;
    destination->value.element8 = source->element8;
    destination->value.element9 = source->element9;
    destination->value.element10 = source->element10;
    destination->value.element11 = source->element11;
    destination->value.element12 = source->element12;
    destination->value.element13 = source->element13;
    destination->value.element14 = source->element14;
    destination->value.element15 = source->element15;
    destination->value.element16 = source->element16;
}
}   // namespace f4m_142109e70

// @f4 0x142109ed0
namespace f4m_142109ed0 {
extern "C" void FUN_142109ed0(void* self, void* arg)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x18);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (*GetFunc)(void*, void*);
    void* result = reinterpret_cast<GetFunc>(vtable[0x10])(obj, nullptr);
    if (result != nullptr) {
        void** rvtable = *reinterpret_cast<void***>(result);
        typedef void (*CallFunc)(void*, void*);
        CallFunc call = reinterpret_cast<CallFunc>(rvtable[7]);
        call(result, arg);
    }
}
}   // namespace f4m_142109ed0

// @f4 0x142109fa0
namespace f4m_142109fa0 {
struct Scaleform__GFx__MovieImpl
{
    void SetSafeRect(float x, float y, float width, float height)
    {
        ((float*)this)[0x100 / 4] = x;
        (((float*)this))[0x104 / 4] = y;
        ((float*)this)[0x108 / 4] = width;
        ((float*)this)[0x10c / 4] = height;
    }
};

void FUN_142109fa0(void* apThis, const Scaleform__GFx__MovieImpl* arLocation)
{
    Scaleform__GFx__MovieImpl* pThis;
    pThis = (Scaleform__GFx__MovieImpl*)apThis;
    float x;
    x = ((float*)arLocation)[0];
    pThis->SetSafeRect(x, ((((float*)arLocation))[1]), (((float*)arLocation)[2]), (((float*)arLocation)[3]));
}
}   // namespace f4m_142109fa0

// @f4 0x142109fd0
namespace f4m_142109fd0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2F80Mask4000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[3040] |= 0x4000;
    } else {
        fields[3040] &= ~0x4000;
    }
}
}   // namespace f4m_142109fd0
