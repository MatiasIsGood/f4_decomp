// src/f4staging/f4blk_140d60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d6b0d0
namespace f4m_140d6b0d0 {
void FUN_141caece0(char*);
extern char DAT_142d3f030[];
extern char DAT_142d3f048[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140d6b0d0(char* arg0, char* arg1, uint8_t arg2, uint8_t arg3)
{
    *reinterpret_cast<char**>((arg0 + 0x24)) = reinterpret_cast<char*>(0x1000000);
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) = 0;
    *reinterpret_cast<char**>(((arg0 + 0x38) - 0x38)) = DAT_142d3f030;
    *reinterpret_cast<char**>(((arg0 + 0x38) - 0x30)) = DAT_142d3f048;
    FUN_141caece0((arg0 + 0x38));
    *reinterpret_cast<uint8_t*>((arg0 + 0x50)) = arg2;
    *reinterpret_cast<uint8_t*>((arg0 + 0x51)) = arg3;
    *reinterpret_cast<char**>((arg0 + 0x30)) = arg1;
    return arg0;
}
}   // namespace f4m_140d6b0d0

// @f4 0x140d6b1c0
namespace f4m_140d6b1c0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145ac66b0;
extern void* DAT_142d3eff8[];
extern void* DAT_142d3efe0[];
unsigned __int64 FUN_141b886a0();
void FUN_140d6d140(unsigned __int64, Object*);

void FUN_140d6b1c0(Object* apThis)
{
	apThis->pVtable = DAT_142d3eff8;
	unsigned __int64 r0 = FUN_141b886a0();
	FUN_140d6d140(r0, apThis);
	DAT_145ac66b0 = 0;
	apThis->pVtable = DAT_142d3efe0;
}
}   // namespace f4m_140d6b1c0

// @f4 0x140d6b340
namespace f4m_140d6b340 {
void FUN_141caed10(char*);
extern char DAT_142d3ec88[];
extern char DAT_142d3ee10[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140d6b340(char* arg0)
{
    FUN_141caed10((arg0 + 0x38));
    *reinterpret_cast<char**>(arg0) = DAT_142d3ee10;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d3ec88;
}
}   // namespace f4m_140d6b340

// @f4 0x140d6b3a0
namespace f4m_140d6b3a0 {
class NiAVObject;
class NiTexture;

namespace BSGraphics
{
    // src: PC_PDB_2019 renderer declarations. The current degrade level is inferred from its use.
    class Texture
    {
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned int : 32;
        unsigned char : 8;

    public:
        unsigned char degradeLevel;
    };

    class Renderer
    {
    public:
        void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
        unsigned int GetTextureMaxDegradeLevel(const Texture* texture) const;
    };

    extern Renderer gRenderer;
}

namespace BSResource
{
    class Stream;
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCount> class BSTSmartPointer;

template<>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
    BSResource::Stream* pObject;
};

// src: RTTI and PC_PDB_2019 NiTexture layout
class NiObject : public NiRefObject
{
};

class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 base classes and fields
class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();
};

class BSShaderProperty
{
public:
    class ForEachVisitor
    {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture);
    };
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor
{
public:
    virtual int operator()(NiTexture* apTexture);

    NiAVObject* pPlayer3d;
    NiAVObject* pPlayer3d1stPerson;
    unsigned int uiWantState;
    bool bDegradeAll;
    bool bForceUpgrade;
    bool bNoUpgrade;
    bool bCalculateWantState;
    unsigned int AdditionalDegrade;
};

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 batch function declarations
    struct TextureModifyBatch;
    bool TryAddToBatch(TextureModifyBatch& batch, NiTexture* texture, volatile unsigned int* limit,
                       unsigned int& count, unsigned int degradeLevel);
    bool SubmitBatch(TextureModifyBatch& batch);
}

extern bool DAT_145ac65b8; // src: PC_PDB_2019 bForcedUpdate
extern bool DAT_143791e30;
extern bool DAT_145ac65b9;
extern bool DAT_145ac65ba;
extern volatile unsigned int DAT_145ac65bc;
extern BSTextureStreamer::TextureModifyBatch* DAT_145ac65c8;
extern unsigned int DAT_145ac65d0;

// src: reasoned names from the texture flags' use
enum TextureFlags
{
    kInModifyBatch = 1 << 4,
    kUpdatePass = 1 << 5,
    kAllowAdditionalDegrade = 1 << 6,
    kForcedUpgrade = 1 << 7
};

// src: PC_PDB_2019 0x140d6b3a0
int ProcessObjects::operator()(NiTexture* apTexture)
{
    int result = 1;
    if (!apTexture)
        return result;

    if (BSGraphics::Texture* rendererTexture = apTexture->pRendererTexture)
    {
        const bool allowAdditionalDegrade = (apTexture->uiFlags & kAllowAdditionalDegrade) != 0;
        if (allowAdditionalDegrade || rendererTexture->degradeLevel > 0)
        {
            const unsigned int currentDegradeLevel = rendererTexture->degradeLevel;
            unsigned int wantedDegradeLevel = uiWantState;
            if (allowAdditionalDegrade)
            {
                const unsigned int additionalDegrade = AdditionalDegrade;
                if (additionalDegrade < 100)
                {
                    unsigned int h, w;
                    BSGraphics::gRenderer.GetTextureDimensions(rendererTexture, w, h);
                    wantedDegradeLevel += additionalDegrade;
                }
            }

            bool useMaxDegradeLevel = false;
            if (DAT_145ac65b8 && DAT_143791e30)
            {
                const unsigned int nameLength = apTexture->m_kName.QLength();
                if (nameLength > 6)
                {
                    const char* name = apTexture->m_kName.QString();
                    const char suffixSeparator = name[static_cast<size_t>(nameLength) - 6];
                    // Q14: Express the single permitted separator as a character range.
                    if (suffixSeparator >= '_' && static_cast<unsigned char>(suffixSeparator) == '_')
                    {
                        const char suffix = name[static_cast<size_t>(nameLength) - 5];
                        useMaxDegradeLevel = suffix == 'N' || suffix == 'S' || suffix == 'n' || suffix == 's';
                    }
                }
            }

            unsigned int degradeLevel;
            if (useMaxDegradeLevel)
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
            }
            else
            {
                degradeLevel = BSGraphics::gRenderer.GetTextureMaxDegradeLevel(rendererTexture);
                if (wantedDegradeLevel < degradeLevel)
                    degradeLevel = wantedDegradeLevel;
            }

            const unsigned int flags = apTexture->uiFlags;
            const bool updatePass = (flags >> 5) & 1;
            if (updatePass == DAT_145ac65ba)
            {
                const unsigned int previousDegradeLevel = apTexture->DesiredDegradeLevel;
                if (previousDegradeLevel < degradeLevel)
                    degradeLevel = previousDegradeLevel;
            }

            const bool inModifyBatch = (flags >> 4) & 1;
            if (!inModifyBatch &&
                ((!bNoUpgrade && currentDegradeLevel > degradeLevel) || rendererTexture->degradeLevel < degradeLevel))
            {
                if (BSTextureStreamer::TryAddToBatch(*DAT_145ac65c8, apTexture, &DAT_145ac65bc, DAT_145ac65d0, degradeLevel))
                {
                    apTexture->uiFlags |= kInModifyBatch;
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
                    if (bForceUpgrade)
                        apTexture->uiFlags |= kForcedUpgrade;
                }
                else
                {
                    DAT_145ac65b9 |= BSTextureStreamer::SubmitBatch(*DAT_145ac65c8);
                    result = 0;
                }
            }
            else
            {
                // Q14: Evaluate the batch flag again on the path where no texture was added.
                const bool alreadyQueued = (flags >> 4) & 1;
                if (alreadyQueued && apTexture->DesiredDegradeLevel > degradeLevel)
                    apTexture->DesiredDegradeLevel = static_cast<unsigned char>(degradeLevel);
            }

            if (DAT_145ac65ba)
                apTexture->uiFlags |= kUpdatePass;
            else
                apTexture->uiFlags &= ~kUpdatePass;
        }
    }
    return result;
}
}   // namespace f4m_140d6b3a0

// @f4 0x140d6b590
namespace f4m_140d6b590 {
// addr: 0x140d6b590
// src: PC_PDB_2019 0x140d6b590
// ProcessObjectsLocal call operator, texture manager


class NiAVObject;
class NiObject_140d6b590 { public: virtual ~NiObject_140d6b590(); unsigned long long refCount; };
namespace BSGraphics { struct Texture_140d6b590 { char pad[0x3d]; unsigned char ready; }; }

// src: reasoned, layout from public symbols
class NiTexture : public NiObject_140d6b590 {
public:
    bool GetFlag(int n) const { return ((uiFlags >> n) & 1) != 0; }
    void SetFlag(int n, bool b) { if (b) uiFlags |= (1u << n); else uiFlags &= ~(1u << n); }
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    BSGraphics::Texture_140d6b590* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};

struct TextureModifyBatch_140d6b590 { char pad[24]; };
bool FUN_141caefa0(TextureModifyBatch_140d6b590& b, NiTexture* t, unsigned int* a, unsigned int& c, unsigned int d);
bool FUN_141caefe0(TextureModifyBatch_140d6b590& b);
void FUN_141caef80(TextureModifyBatch_140d6b590& b);

extern unsigned int DAT_145ac65a0;
extern unsigned int DAT_145ac65a4;

class ProcessObjects_140d6b590 { public: virtual ~ProcessObjects_140d6b590(); virtual int operator()(NiTexture* t); char pad[32]; };

// src: PC_PDB_2019 0x140d6b590
class ProcessObjectsLocal : public ProcessObjects_140d6b590 {
public:
    NiAVObject* pRoot;
    TextureModifyBatch_140d6b590 Batch;
    bool Undo;
    bool Wait;
    virtual int FUN_140d6b590(NiTexture* apTexture);
};

int ProcessObjectsLocal::FUN_140d6b590(NiTexture* apTexture) {
    if (apTexture) {
        if (Undo) {
            apTexture->SetFlag(6, apTexture->GetFlag(11));
        }
        if (apTexture->GetFlag(6) || apTexture->pRendererTexture->ready > 0) {
            unsigned int level = Undo ? apTexture->SavedDegradeLevel : 0;
            if (!apTexture->GetFlag(4)) {
                if (FUN_141caefa0(Batch, apTexture, &DAT_145ac65a0, DAT_145ac65a4, level)) {
                    if (!Undo) {
                        apTexture->SavedDegradeLevel = apTexture->DesiredDegradeLevel;
                        apTexture->SetFlag(11, apTexture->GetFlag(6));
                        apTexture->SetFlag(6, false);
                    }
                    apTexture->SetFlag(4, true);
                    apTexture->DesiredDegradeLevel = (unsigned char)level;
                } else {
                    FUN_141caefe0(Batch);
                    FUN_141caef80(Batch);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140d6b590

// @f4 0x140d6b710
namespace f4m_140d6b710 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSResource {
    class CacheEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VCacheEvent@BSResource@@@@)
template <>
class BSTEventSink<BSResource::CacheEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSResource::CacheEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSResource::CacheEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSResource::CacheEvent>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d6b710

// @f4 0x140d6b760
namespace f4m_140d6b760 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d3efe0[];
extern unsigned char DAT_142d3eff8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145ac66b0;
void* FUN_140d6d140(void*, void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b886a0(Object*, int);

void* FUN_140d6b760(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d3eff8;
    void* result = FUN_141b886a0(apArg1, apArg2);
    FUN_140d6d140(result, apArg1);
    DAT_145ac66b0 = 0;
    apArg1->m0 = DAT_142d3efe0;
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
}   // namespace f4m_140d6b760

// @f4 0x140d6b7e0
namespace f4m_140d6b7e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct CellAttachDetachEvent;

// src: RTTI (BSTEventSink<CellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140d6b7e0(unsigned int flags);
};

template <>
void* BSTEventSink<CellAttachDetachEvent>::FUN_140d6b7e0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140d6b7e0

// @f4 0x140d6b830
namespace f4m_140d6b830 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVForEachVisitor@BSShaderProperty@@)
class BSShaderProperty {
public:
    class ForEachVisitor {
    public:
        virtual ~ForEachVisitor() {}
    };
};

// src: RTTI (slot 0 of BSShaderProperty::ForEachVisitor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSShaderProperty::ForEachVisitor* object, unsigned int flags)
{
    object->BSShaderProperty::ForEachVisitor::~ForEachVisitor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140d6b830

// @f4 0x140d6b880
namespace f4m_140d6b880 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b880(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b880

// @f4 0x140d6b8e0
namespace f4m_140d6b8e0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b8e0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b8e0

// @f4 0x140d6b940
namespace f4m_140d6b940 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b940(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b940

// @f4 0x140d6b9a0
namespace f4m_140d6b9a0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6b9a0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6b9a0

// @f4 0x140d6ba00
namespace f4m_140d6ba00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern char DAT_142d3ec88[];
extern char DAT_142d3ee10[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140d6ba00(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d3ee10;
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142d3ec88;
    if ((arg1 & 1) != 0) {
        int value1 = DAT_1438cce00;
        if (value1 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace f4m_140d6ba00

// @f4 0x140d6ba60
namespace f4m_140d6ba60 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6ba60(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6ba60

// @f4 0x140d6bac0
namespace f4m_140d6bac0 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bac0(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bac0

// @f4 0x140d6bb20
namespace f4m_140d6bb20 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bb20(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bb20

// @f4 0x140d6bb80
namespace f4m_140d6bb80 {
// ProcessObjects: a texture update stage that is also a BSShaderProperty::ForEachVisitor (second vtable at +8).
// src: RTTI
struct ProcessObjects {
    const void* const* vtable;
    const void* const* visitorVtable;
};

// vtables of ProcessObjects and of the BSShaderProperty::ForEachVisitor base (src: RTTI)
extern const void* const DAT_142d3ee10[];
extern const void* const DAT_142d3ec88[];

// MemoryManager pool, its init state, lazy init and Deallocate
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI: scalar deleting destructor of ProcessObjects (vtable slot 0)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor_140d6bb80(ProcessObjects* object, uint32_t flags)
{
    object->vtable = DAT_142d3ee10;
    object->visitorVtable = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bb80

// @f4 0x140d6bbe0
namespace f4m_140d6bbe0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// ProcessObjects (src: RTTI)
struct ProcessObjects {
    const void* const* vtable;
    const void* const* vtable08;
    char unknown10[0x28];
    char member38[8];
};

// src: RTTI vtable ??_7ProcessObjects@@6B@
extern const void* const DAT_142d3ee10[];
// src: RTTI vtable ??_7ForEachVisitor@BSShaderProperty@@6B@
extern const void* const DAT_142d3ec88[];
void FUN_141caed10(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the ProcessObjects vtable)
ProcessObjects* ProcessObjects_ScalarDeletingDestructor(ProcessObjects* object, uint32_t flags)
{
    FUN_141caed10(object->member38);
    object->vtable = DAT_142d3ee10;
    object->vtable08 = DAT_142d3ec88;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140d6bbe0

// @f4 0x140d6bc50
namespace f4m_140d6bc50 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140d6bc50(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140d6bc50

// @f4 0x140d6bcc0
namespace f4m_140d6bcc0 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSResource_CacheEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSResource_CacheEvent*));
}
}   // namespace f4m_140d6bcc0

// @f4 0x140d6bd50
namespace f4m_140d6bd50 {
extern int64_t DAT_145ac6648;
extern int64_t DAT_145ac6650;
extern uint32_t DAT_145ac6658;
extern bool DAT_145ac665c;

int64_t FUN_141b158f0();

bool FUN_140d6bd50(uint32_t checkInterval)
{
    bool expired = DAT_145ac665c;
    if (!expired && ++DAT_145ac6658 >= checkInterval)
    {
        DAT_145ac6658 = 0;
        const int64_t elapsed = FUN_141b158f0() - DAT_145ac6648;
        expired = elapsed > DAT_145ac6650;
        DAT_145ac665c = expired;
    }
    return expired;
}
}   // namespace f4m_140d6bd50

// @f4 0x140d6bdb0
namespace f4m_140d6bdb0 {
extern void* DAT_142d3eff8[]; // ??_7ArchiveCacheEvent@?A0x7dc506ac@@6B@

// src: RTTI (ArchiveCacheEvent sink in an anonymous namespace): a static event sink object.
struct ArchiveCacheEvent_140d6bdb0
{
    void** vtable;
};

extern ArchiveCacheEvent_140d6bdb0  DAT_145ac66c0; // the sink
extern ArchiveCacheEvent_140d6bdb0* DAT_145ac66b0; // pointer to it

void* FUN_141b886a0(); // event source
void  FUN_140d6c290(void* source, ArchiveCacheEvent_140d6bdb0* sink); // register

// Builds the static sink and registers it with the event source.
ArchiveCacheEvent_140d6bdb0* FUN_140d6bdb0()
{
    DAT_145ac66b0 = &DAT_145ac66c0;
    DAT_145ac66c0.vtable = DAT_142d3eff8;
    FUN_140d6c290(FUN_141b886a0(), &DAT_145ac66c0);
    return &DAT_145ac66c0;
}
}   // namespace f4m_140d6bdb0

// @f4 0x140d6be10
namespace f4m_140d6be10 {
// Destroys the singleton at DAT_145ac65c0 (virtual deleting destructor) and clears the pointer.

class Singleton140d6be10
{
public:
	virtual void* DeleteThis(uint32_t a_flags);
};

extern Singleton140d6be10* DAT_145ac65c0;

void FUN_140d6be10()
{
	if (DAT_145ac65c0)
		DAT_145ac65c0->DeleteThis(1);
	DAT_145ac65c0 = 0;
}
}   // namespace f4m_140d6be10

// @f4 0x140d6be50
namespace f4m_140d6be50 {
struct Object;
struct Object2;

struct Object
{
    uint32_t pad0[296];
    uint8_t m128;
    char pad129[0x95f];
    int8_t me00;
};

struct Object2
{
    virtual void vf0();
    virtual void vf3();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual float vf7();
};

extern Object* DAT_145aa4388;
extern float DAT_143791ea8;
extern bool DAT_145ac65dc;

static __forceinline void Help_1(float result)
{
    DAT_145ac65dc = 0;
    if (result >= DAT_143791ea8)
    {
        DAT_145ac65dc = 1;
    }
}

void FUN_140d6be50()
{
    union { Object* textureManager; unsigned char pad_1[8]; }; textureManager = DAT_145aa4388;
    if (((&textureManager->me00)[0] & 0x10) == 0)
    {
        auto t1 = (uint8_t*)textureManager;
        float result = ((Object2*)(t1 + 0x128))->vf7();
        Help_1(result);
    }
    else
    {
        DAT_145ac65dc = 1;
    }
}
}   // namespace f4m_140d6be50

// @f4 0x140d6be90
namespace f4m_140d6be90 {
extern uint8_t DAT_145ac65b9;
extern void* DAT_145ac65c8;

uint8_t FUN_141caefe0(void*);

void FUN_140d6be90()
{
    DAT_145ac65b9 |= FUN_141caefe0(DAT_145ac65c8);
}
}   // namespace f4m_140d6be90

// @f4 0x140d6bf10
namespace f4m_140d6bf10 {
extern const unsigned char DAT_142d3eff8[];
extern unsigned __int64 DAT_145ac66b0;
extern unsigned __int64 DAT_145ac66c0;

void* FUN_141b886a0();
void FUN_140d6c290(void* source, void* sink);

// BSTSingletonSDM<ArchiveCacheEvent, BSTSingletonSDMOpStaticBuffer>::InitSDM  // src: PDB 1.10.155
void FUN_140d6bf10()
{
    if (DAT_145ac66b0 == 0)
    {
        DAT_145ac66b0 = (unsigned __int64)&DAT_145ac66c0;
        DAT_145ac66c0 = (unsigned __int64)DAT_142d3eff8;
        void* eventSource = FUN_141b886a0();
        FUN_140d6c290(eventSource, &DAT_145ac66c0);
        DAT_145ac66b0 = (unsigned __int64)&DAT_145ac66c0;
    }
}
}   // namespace f4m_140d6bf10

// @f4 0x140d6bf60
namespace f4m_140d6bf60 {
extern "C" void* DAT_142d3eff8;
extern "C" void* DAT_145ac66b0;
extern "C" void* DAT_145ac66c0;
extern "C" void* FUN_141b886a0();
extern "C" void FUN_140d6c290(void* a, void* b);

extern "C" void FUN_140d6bf60()
{
    if (DAT_145ac66b0 != nullptr) {
        return;
    }
    void* rbx = &DAT_145ac66c0;
    DAT_145ac66b0 = rbx;
    DAT_145ac66c0 = &DAT_142d3eff8;
    void* rax = FUN_141b886a0();
    FUN_140d6c290(rax, rbx);
    DAT_145ac66b0 = rbx;
}
}   // namespace f4m_140d6bf60

// @f4 0x140d6bfd0
namespace f4m_140d6bfd0 {
// `anonymous_namespace'::ArchiveCacheEvent: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_ArchiveCacheEvent {
public:
    virtual ~Anonymous_namespace_ArchiveCacheEvent();
};

extern Anonymous_namespace_ArchiveCacheEvent* g_145ac66b0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::ArchiveCacheEvent,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_ArchiveCacheEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_ArchiveCacheEventSDM::KillSDM()
{
    if (g_145ac66b0) {
        g_145ac66b0->~Anonymous_namespace_ArchiveCacheEvent();
        g_145ac66b0 = nullptr;
    }
}
}   // namespace f4m_140d6bfd0
