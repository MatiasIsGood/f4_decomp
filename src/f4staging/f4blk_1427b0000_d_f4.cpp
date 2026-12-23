// src/f4staging/f4blk_1427b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <new>

// @f4 0x1427bd1d0
namespace f4m_1427bd1d0 {
// src: PC_PDB_2019 0x1427bd1d0
extern __declspec(thread) int DAT_146a8c9c0;
struct Context { int previous;Context(int value):previous(DAT_146a8c9c0){DAT_146a8c9c0=value;}~Context(){DAT_146a8c9c0=previous;} };

extern int DAT_1438cce00;struct Heap{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Heap DAT_1438cc980;
extern void* DAT_142c92da8[];struct String_FUN_141b41ca0{void* value;String_FUN_141b41ca0();};struct Base_FUN_141b94ee0{virtual void Slot0();unsigned count;Base_FUN_141b94ee0();};
class BSShaderTextureSet:Base_FUN_141b94ee0{public:virtual void Slot0();String_FUN_141b41ca0 strings[10];BSShaderTextureSet(){}static void* operator new(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}};
BSShaderTextureSet* FUN_1427bd1d0(){Context context(0x3b);return new BSShaderTextureSet;}
}   // namespace f4m_1427bd1d0

// @f4 0x1427bdcc0
namespace f4m_1427bdcc0 {
// The engine's thread-local memory context.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Selects a memory context for the current thread and restores the previous one on scope exit.  src: reasoned name
struct AllocatorContext {
    AllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocatorContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// The engine heap.  src: PC_PDB_2019 0x141b0efd0 (class of Allocate)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: RTTI
class NiObjectNET {
public:
    virtual ~NiObjectNET();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

protected:
    // src: PC_PDB_2019 0x141b97f10
    NiObjectNET();
};

// src: RTTI
class NiProperty : public NiObjectNET {
public:
    virtual ~NiProperty();
};

// Bit flags of a Gamebryo object.  src: PC_PDB_2019 0x141bab400 (NiBinaryStreamSave<NiTFlags<unsigned short, NiProperty>>)
template <class T, class Owner>
class NiTFlags {
public:
    NiTFlags() : flags(0) {}

    void SetBit(bool value, T mask)
    {
        if (value) {
            flags |= mask;
        } else {
            flags &= ~mask;
        }
    }

    void SetField(T value, T mask, T position) { flags = (flags & ~mask) | (value << position); }

    T flags;
};

// src: RTTI
class NiAlphaProperty : public NiProperty {
public:
    enum AlphaFunction {
        ALPHA_ONE,
        ALPHA_ZERO,
        ALPHA_SRCCOLOR,
        ALPHA_INVSRCCOLOR,
        ALPHA_DESTCOLOR,
        ALPHA_INVDESTCOLOR,
        ALPHA_SRCALPHA,
        ALPHA_INVSRCALPHA,
        ALPHA_DESTALPHA,
        ALPHA_INVDESTALPHA,
        ALPHA_SRCALPHASAT
    };

    enum TestFunction {
        TEST_ALWAYS,
        TEST_LESS,
        TEST_EQUAL,
        TEST_LESSEQUAL,
        TEST_GREATER,
        TEST_NOTEQUAL,
        TEST_GREATEREQUAL,
        TEST_NEVER
    };

    // src: PC_PDB_2019 0x1401d11c0
    NiAlphaProperty()
    {
        flags.flags = 0xEC;
        alphaTestRef = 0;
    }
    virtual ~NiAlphaProperty();

    // src: PC_PDB_2019 0x1401d1d20
    void SetAlphaBlending(bool blending) { flags.SetBit(blending, 0x1); }

    // src: PC_PDB_2019 0x1401d1ec0
    void SetSrcBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1E, 1); }

    // src: reasoned name (pairs with SetSrcBlendMode)
    void SetDestBlendMode(AlphaFunction mode) { flags.SetField(mode, 0x1E0, 5); }

    // src: reasoned name
    void SetAlphaTesting(bool testing) { flags.SetBit(testing, 0x200); }

    // src: reasoned name
    void SetTestMode(TestFunction mode) { flags.SetField(mode, 0x1C00, 10); }

    // src: reasoned name
    void SetTestRef(uint8_t ref) { alphaTestRef = ref; }

    // src: reasoned name
    void SetNoSorter(bool noSorter) { flags.SetBit(noSorter, 0x8000); }

    NiTFlags<uint16_t, NiProperty> flags;
    uint8_t alphaTestRef;
};

// src: RTTI
class NiAVObject {
public:
    virtual ~NiAVObject();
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
    virtual void AttachProperty(NiAlphaProperty* property);
};

// The object at +0x140 of BSShaderData that also receives the alpha property.  src: reasoned name
class BSShaderDataTarget {
public:
    virtual ~BSShaderDataTarget();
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
    virtual void SetAlphaProperty(NiAlphaProperty* property);
};

// src: PC_PDB_2019 0x1427bdcc0 (class of AddAlphaProperty)
class BSShaderData {
public:
    // src: PC_PDB_2019 0x1427bdcc0
    void AddAlphaProperty(NiAVObject* object);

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
    bool alphaBlending;
    NiAlphaProperty::AlphaFunction srcBlendMode;
    NiAlphaProperty::AlphaFunction destBlendMode;
    bool alphaTesting;
    NiAlphaProperty::TestFunction testMode;
    uint8_t alphaTestRef;
    bool noSorter;
    uint16_t unk8E;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    bool unk9C;
    uint8_t unk9D;
    uint16_t unk9E;
    uint32_t unkA0;
    uint32_t unkA4;
    uint64_t unkA8;
    uint64_t unkB0;
    uint8_t unkB8;
    uint8_t unkB9;
    uint8_t unkBA;
    bool unkBB;
    uint32_t unkBC;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSShaderDataTarget* unk140;
};

// src: PC_PDB_2019 0x1427bdcc0
void BSShaderData::AddAlphaProperty(NiAVObject* object)
{
    AllocatorContext context(0x1C);
    if ((alphaBlending || alphaTesting) && !unkBB) {
        NiAlphaProperty* alpha = new (MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false)) NiAlphaProperty;
        alpha->SetAlphaBlending(alphaBlending);
        alpha->SetSrcBlendMode(srcBlendMode);
        alpha->SetDestBlendMode(destBlendMode);
        alpha->SetAlphaTesting(alphaTesting);
        alpha->SetTestRef(alphaTestRef);
        alpha->SetTestMode(testMode);
        if (unk9C) {
            alpha->flags.SetBit(true, 0x4000);
        }
        alpha->SetNoSorter(noSorter);
        if (unk140) {
            unk140->SetAlphaProperty(alpha);
        }
        object->AttachProperty(alpha);
    }
}
}   // namespace f4m_1427bdcc0

// @f4 0x1427bdea0
namespace f4m_1427bdea0 {
// Creates the shader property that matches the shader data's type.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019 (class name)
class BSShaderProperty {
};

// src: PC_PDB_2019 (class name)
class BSLightingShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1427cc880
    BSLightingShaderProperty();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
};

// src: PC_PDB_2019 (class name)
class BSWaterShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x142831a00
    BSWaterShaderProperty();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

// src: PC_PDB_2019 (class name)
class BSEffectShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1427caac0
    BSEffectShaderProperty();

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
    uint64_t unk80;
};

// src: PC_PDB_2019 (class name)
class BSSkyShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x14287c260
    BSSkyShaderProperty();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: PC_PDB_2019 (class name)
class BSGrassShaderProperty : public BSShaderProperty {
public:
    // src: PC_PDB_2019 0x1428256b0
    BSGrassShaderProperty();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};

// src: PC_PDB_2019 (class name)
class BSShaderData {
public:
    // src: PC_PDB_2019 0x1427bdea0
    BSShaderProperty* GetShaderProperty();

    uint32_t unk00;
    uint32_t shaderType;  // src: reasoned name
};

// src: PC_PDB_2019 0x1427bdea0
BSShaderProperty* BSShaderData::GetShaderProperty()
{
    ScopedMemoryContext context(0x1C);
    BSShaderProperty* property = 0;
    switch (shaderType) {
    case 0:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSLightingShaderProperty), 0, false)) BSLightingShaderProperty;
        break;
    case 1:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSWaterShaderProperty), 0, false)) BSWaterShaderProperty;
        break;
    case 2:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSEffectShaderProperty), 0, false)) BSEffectShaderProperty;
        break;
    case 3:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSSkyShaderProperty), 0, false)) BSSkyShaderProperty;
        break;
    case 4:
        property = new (MemoryManager::Instance().Allocate(sizeof(BSGrassShaderProperty), 0, false)) BSGrassShaderProperty;
        break;
    }
    return property;
}
}   // namespace f4m_1427bdea0
