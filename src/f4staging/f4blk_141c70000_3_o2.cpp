// src/f4staging/f4blk_141c70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c733e0
namespace f4m_141c733e0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c72980();

void FUN_141c733e0(void)
{
    FUN_141c72980();
    return;
}
}   // namespace f4m_141c733e0

// @f4 0x141c73400
namespace f4m_141c73400 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c73400(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c73400

// @f4 0x141c73460
namespace f4m_141c73460 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c190;

class NiPSysGravityFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityFieldModifier::GetRTTI() const
{
    return &DAT_145c0c190;
}
}   // namespace f4m_141c73460

// @f4 0x141c73510
namespace f4m_141c73510 {
// NiPSysGravityStrengthCtlr::CreateClone (vtable slot 26): makes a new controller on the game
// heap (memory context 0x3E) and copies the float-controller members into it.

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void FUN_141c80240(void* self);
void FUN_141c7fec0(void* self, void* clone, void* cloning);

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void* DAT_142e2ae38;  // NiPSysGravityStrengthCtlr vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_FUN_141c73510
{
	explicit ContextSave_FUN_141c73510(uint32_t a_context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = old; }
	uint32_t old;
};

struct NiPSysGravityStrengthCtlr
{
	void* vtbl;
	char pad08[0x60 - 8];
};

NiObject* FUN_141c73510(NiPSysGravityStrengthCtlr* self, NiCloningProcess* cloning)
{
	ContextSave_FUN_141c73510 save(0x3E);
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(NiPSysGravityStrengthCtlr), 0, false);
	NiPSysGravityStrengthCtlr* clone;
	if (memory) {
		FUN_141c80240(memory);
		clone = (NiPSysGravityStrengthCtlr*)memory;
		clone->vtbl = &DAT_142e2ae38;
	} else
		clone = 0;
	FUN_141c7fec0(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace f4m_141c73510

// @f4 0x141c735f0
namespace f4m_141c735f0 {
void FUN_141c7fed0();

void FUN_141c735f0(void)
{
    FUN_141c7fed0();
    return;
}
}   // namespace f4m_141c735f0

// @f4 0x141c73600
namespace f4m_141c73600 {
void FUN_141c7ff10();

void FUN_141c73600(void)
{
    FUN_141c7ff10();
    return;
}
}   // namespace f4m_141c73600

// @f4 0x141c73610
namespace f4m_141c73610 {
void FUN_141c7ffc0();

void FUN_141c73610(void)
{
    FUN_141c7ffc0();
    return;
}
}   // namespace f4m_141c73610

// @f4 0x141c73620
namespace f4m_141c73620 {
void FUN_141c7ffd0();

void FUN_141c73620(void)
{
    FUN_141c7ffd0();
    return;
}
}   // namespace f4m_141c73620

// @f4 0x141c73630
namespace f4m_141c73630 {
void FUN_141c7ffe0();

void FUN_141c73630(void)
{
    FUN_141c7ffe0();
    return;
}
}   // namespace f4m_141c73630

// @f4 0x141c736f0
namespace f4m_141c736f0 {
struct DispatchObject141c736f0 { const void* dispatch; };
extern const char DAT_142e2ae38[];
void FUN_141c801f0(DispatchObject141c736f0* self);

DispatchObject141c736f0* FUN_141c736f0(DispatchObject141c736f0* self)
{
    FUN_141c801f0(self);
    self->dispatch = DAT_142e2ae38;
    return self;
}
}   // namespace f4m_141c736f0

// @f4 0x141c73720
namespace f4m_141c73720 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142e2ae38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141c73720();
};
// Base class constructor.
void FUN_141c80240(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141c73720()
{
    FUN_141c80240(this);
    vftable = DAT_142e2ae38;
    return this;
}
}   // namespace f4m_141c73720

// @f4 0x141c73750
namespace f4m_141c73750 {
extern "C" extern const void* DAT_145c0bdd0[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool FUN_141c64c50(Host* self, Arg2* arg2);

bool FUN_141c73750(Host* self, Arg2* arg2) {
    if (!FUN_141c64c50(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)DAT_145c0bdd0) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace f4m_141c73750

// @f4 0x141c737f0
namespace f4m_141c737f0 {
struct Inner_141c737f0
{
    uint8_t unk00[0x48];
    uint32_t value; // 0x48
};

struct Object_141c737f0
{
    void FUN_141c737f0(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner_141c737f0* inner; // 0x58
};

// Copies the inner object's value out.
void Object_141c737f0::FUN_141c737f0(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace f4m_141c737f0

// @f4 0x141c73800
namespace f4m_141c73800 {
void FUN_141c73800(void *object, float value) {
  char *bytes = static_cast<char *>(object);
  void *nested = *reinterpret_cast<void **>(bytes + 0x58);
  *reinterpret_cast<float *>(static_cast<char *>(nested) + 0x48) = value;
}
}   // namespace f4m_141c73800

// @f4 0x141c73810
namespace f4m_141c73810 {
void FUN_141c73640();

void FUN_141c73810(void)
{
    FUN_141c73640();
    return;
}
}   // namespace f4m_141c73810

// @f4 0x141c73820
namespace f4m_141c73820 {
void FUN_141c64950();

void FUN_141c73820(void)
{
    FUN_141c64950();
    return;
}
}   // namespace f4m_141c73820

// @f4 0x141c73830
namespace f4m_141c73830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c64950(void*, int);

void* FUN_141c73830(void* apArg1, int apArg2)
{
    FUN_141c64950(apArg1, apArg2);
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
}   // namespace f4m_141c73830

// @f4 0x141c73890
namespace f4m_141c73890 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c1a8;

class NiPSysGravityStrengthCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGravityStrengthCtlr::GetRTTI() const
{
    return &DAT_145c0c1a8;
}
}   // namespace f4m_141c73890

// @f4 0x141c738a0
namespace f4m_141c738a0 {
struct Self141c738a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float FUN_141c738a0(Self141c738a0* self)
{
    return self->value;
}
}   // namespace f4m_141c738a0

// @f4 0x141c738b0
namespace f4m_141c738b0 {
struct Self141c738b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
void FUN_141c738b0(Self141c738b0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141c738b0

// @f4 0x141c739c0
namespace f4m_141c739c0 {
// Particle modifier that scales a particle by age: it grows from birth, then fades out.
// Class name from the RTTI vtable ??_7NiPSysGrowFadeModifier@@6B@.
class NiPSysGrowFadeModifier {
public:
    void CopyMembers(NiPSysGrowFadeModifier* pkDest);

    void* m_pkVTable;              // 0x00
    uint32_t m_uiUnk08;            // 0x08
    uint32_t m_uiUnk0C;            // 0x0C
    void* m_pkName;                // 0x10
    uint32_t m_uiOrder;            // 0x18
    uint32_t m_uiUnk1C;            // 0x1C
    void* m_pkTarget;              // 0x20
    bool m_bActive;                // 0x28
    uint8_t m_ucUnk29;             // 0x29
    uint16_t m_usUnk2A;            // 0x2A
    uint32_t m_uiUnk2C;            // 0x2C
    float m_fGrowTime;             // 0x30
    uint16_t m_usGrowGeneration;   // 0x34
    float m_fFadeTime;             // 0x38
    uint16_t m_usFadeGeneration;   // 0x3C
    float m_fBaseScale;            // 0x40
};

// Copies the shared base state of a grow/fade modifier to a clone target.
void FUN_141c64e00(NiPSysGrowFadeModifier* pkSource, NiPSysGrowFadeModifier* pkDest);

// CopyMembers  // src: RTTI
void NiPSysGrowFadeModifier::CopyMembers(NiPSysGrowFadeModifier* pkDest)
{
    FUN_141c64e00(this, pkDest);
    pkDest->m_fGrowTime = m_fGrowTime;
    pkDest->m_usGrowGeneration = m_usGrowGeneration;
    pkDest->m_fFadeTime = m_fFadeTime;
    pkDest->m_usFadeGeneration = m_usFadeGeneration;
    pkDest->m_fBaseScale = m_fBaseScale;
}
}   // namespace f4m_141c739c0

// @f4 0x141c73a10
namespace f4m_141c73a10 {
// NiPSysGrowFadeModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, then the grow/fade times and generations and the base scale.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float growTime;           // +0x30
	uint16_t growGeneration;  // +0x34
	char pad36[2];
	float fadeTime;           // +0x38
	uint16_t fadeGeneration;  // +0x3C
	char pad3E[2];
	float baseScale;          // +0x40
};

void FUN_141c64e40(NiPSysGrowFadeModifier* self, NiStream* stream);

void FUN_141c73a10(NiPSysGrowFadeModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	StreamRead(stream, &self->growTime, 4);
	StreamRead(stream, &self->growGeneration, 2);
	StreamRead(stream, &self->fadeTime, 4);
	StreamRead(stream, &self->fadeGeneration, 2);
	StreamRead(stream, &self->baseScale, 4);
}
}   // namespace f4m_141c73a10

// @f4 0x141c73ae0
namespace f4m_141c73ae0 {
void FUN_141c64ee0();

void FUN_141c73ae0(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141c73ae0

// @f4 0x141c73af0
namespace f4m_141c73af0 {
void FUN_141c64f10();

void FUN_141c73af0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141c73af0

// @f4 0x141c73b00
namespace f4m_141c73b00 {
class BinaryStream
{
public:
    virtual ~BinaryStream();
    virtual bool IsOpen() const;
    virtual void Seek(int64_t offset);
    virtual uint64_t Tell() const;
    virtual void Flush();
    virtual uint64_t Read(void* data, uint32_t size);
    virtual uint64_t Write(const void* data, uint32_t size);

    uint64_t position;
};

struct StreamHeader
{
    uint32_t version;
    char author[64];
    char processingScript[64];
    char exportScript[64];
    char sourcePath[260];
};

struct ObjectGroup;
struct StreamGroups
{
    uint32_t capacityAndFlags;
    union
    {
        ObjectGroup* inlineGroups[4];
        ObjectGroup** allocation;
    };
    uint32_t size;
};

template<class Value>
struct StreamArray
{
    void* dispatch;
    Value* data;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t count;
    uint32_t growth;
};

struct StreamObject;
struct SearchPath;

struct NiStream
{
    void* dispatch;
    StreamHeader header;
    StreamGroups groups;
    uint32_t fileVersion;
    uint32_t userVersion;
    char fileName[260];
    bool saveLittleEndian;
    bool sourceLittleEndian;
    SearchPath* searchPath;
    StreamArray<StreamObject*> objects;
    StreamArray<uint32_t> objectSizes;
    StreamArray<StreamObject*> topLevelObjects;
    StreamArray<const char*> fixedStrings;
    BinaryStream* inputStream;
    BinaryStream* outputStream;

    template<class Field>
    void Write(const Field& field)
    {
        BinaryStream* output = outputStream;
        output->position += output->Write(&field, sizeof(Field));
    }
};

struct ParticleModifier
{
    void* dispatch;
    uint32_t references;
    const char* name;
    uint32_t order;
    void* target;
    bool active;
};

struct GrowFadeModifier : ParticleModifier
{
    float growTime;
    uint16_t growGeneration;
    float fadeTime;
    uint16_t fadeGeneration;
    float baseScale;
};

void FUN_141c64f60(const ParticleModifier* modifier, NiStream* stream);

void FUN_141c73b00(const GrowFadeModifier* modifier, NiStream* stream)
{
    FUN_141c64f60(modifier, stream);
    stream->Write(modifier->growTime);
    stream->Write(modifier->growGeneration);
    stream->Write(modifier->fadeTime);
    stream->Write(modifier->fadeGeneration);
    stream->Write(modifier->baseScale);
}
}   // namespace f4m_141c73b00

// @f4 0x141c73e70
namespace f4m_141c73e70 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned short u34;
	char pad36[0x2];
	unsigned int u38;
	unsigned short u3c;
	char pad3e[0x2];
	unsigned int u40;
};
extern void* DAT_142e2b078[];
void FUN_141c65180(Object* apThis);

Object* FUN_141c73e70(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e2b078;
	apThis->u30 = 0;
	apThis->u34 = 0;
	apThis->u38 = 0;
	apThis->u3c = 0;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace f4m_141c73e70

// @f4 0x141c73eb0
namespace f4m_141c73eb0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c73c40();

void FUN_141c73eb0(void)
{
    FUN_141c73c40();
    return;
}
}   // namespace f4m_141c73eb0

// @f4 0x141c73ed0
namespace f4m_141c73ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c73ed0(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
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
}   // namespace f4m_141c73ed0

// @f4 0x141c73f30
namespace f4m_141c73f30 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c1c0;

class NiPSysGrowFadeModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysGrowFadeModifier::GetRTTI() const
{
    return &DAT_145c0c1c0;
}
}   // namespace f4m_141c73f30

// @f4 0x141c73f40
namespace f4m_141c73f40 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(void* pool, int* initFlag) throw();
extern void* FUN_141b0efd0(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void FUN_141b0f2e0(void* pool, void* block, int flags) throw();
extern const void* const DAT_142e2b208[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

class NiCloningProcess;
class NiPSysInitialRotAngleCtlr;
extern void FUN_141c80240(NiPSysInitialRotAngleCtlr* controller) throw();
extern void FUN_141c7fec0(NiPSysInitialRotAngleCtlr* source, NiPSysInitialRotAngleCtlr* clone, NiCloningProcess& cloning) throw();

// src: RTTI NiPSysInitialRotAngleCtlr
class NiPSysInitialRotAngleCtlr {
public:
    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, block, 0);
    }
    NiPSysInitialRotAngleCtlr()
    {
        FUN_141c80240(this);
        vtable = DAT_142e2b208;
    }
    NiPSysInitialRotAngleCtlr* CreateClone(NiCloningProcess& cloning);

    const void* const* vtable;
    char baseData[0x58];
};

// src: RTTI NiPSysInitialRotAngleCtlr, virtual slot 26 (NiObject::CreateClone)
NiPSysInitialRotAngleCtlr* NiPSysInitialRotAngleCtlr::CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext context(0x3e);
    NiPSysInitialRotAngleCtlr* clone = new NiPSysInitialRotAngleCtlr;
    FUN_141c7fec0(this, clone, cloning);
    return clone;
}
}   // namespace f4m_141c73f40
