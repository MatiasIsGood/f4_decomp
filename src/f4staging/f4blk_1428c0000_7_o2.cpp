// src/f4staging/f4blk_1428c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428c7080
namespace f4m_1428c7080 {
// The engine's pooled string.  src: symbol map (??0BSFixedString@@QEAA@PEBD@Z, ??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

// An RGBA colour.  src: modding community (NiColorA)
struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

// The particle-system modifier base class (src: RTTI); its constructor is FUN_141c651d0.
class BSPSysModifier_FUN_141c651d0
{
public:
    BSPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
    virtual ~BSPSysModifier_FUN_141c651d0();

    BSFixedString name;
    uint32_t order;
    bool active;
    void* system;
    void* target;
    void* next;
};

// Fades particles through three colours.  src: RTTI (BSPSysSimpleColorModifier)
class BSPSysSimpleColorModifier : public BSPSysModifier_FUN_141c651d0
{
public:
    BSPSysSimpleColorModifier(const char* name, const NiColorA& color1, const NiColorA& color2, const NiColorA& color3,
                              float fadeInEnd, float fadeOutStart, float color1End, float color2Start, float color2End,
                              float color3Start) throw();

    NiColorA color1;
    NiColorA color2;
    NiColorA color3;
    float fadeInEnd;
    float fadeOutStart;
    float color1End;
    float color2Start;
    float color2End;
    float color3Start;
    bool initialized;
};

// src: RTTI (the vtable stored is BSPSysSimpleColorModifier's)
BSPSysSimpleColorModifier::BSPSysSimpleColorModifier(const char* name, const NiColorA& color1, const NiColorA& color2,
                                                     const NiColorA& color3, float fadeInEnd, float fadeOutStart,
                                                     float color1End, float color2Start, float color2End,
                                                     float color3Start) throw()
    : BSPSysModifier_FUN_141c651d0(BSFixedString(name), 3000)
{
    this->color1 = color1;
    this->color2 = color2;
    this->color3 = color3;
    this->fadeInEnd = fadeInEnd;
    this->fadeOutStart = fadeOutStart;
    this->color1End = color1End;
    this->color2Start = color2Start;
    this->color2End = color2End;
    this->color3Start = color3Start;
    initialized = false;
}
}   // namespace f4m_1428c7080

// @f4 0x1428c7460
namespace f4m_1428c7460 {
struct NiRTTI_1428c7460
{
    const char* name;                 // 0x00
    const NiRTTI_1428c7460* base;     // 0x08
};

class NiObject_1428c7460
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual const NiRTTI_1428c7460* GetRTTI();   // 0x10
};

struct ParticleSystem_1428c7460
{
    char pad000[0x160];
    NiObject_1428c7460* colorSource;  // 0x160
};

extern NiRTTI_1428c7460 DAT_145c0bf40;

static inline int IsKindOf_1428c7460(const NiRTTI_1428c7460* rtti, NiObject_1428c7460* object)
{
    if (!object)
        return 0;
    for (const NiRTTI_1428c7460* r = object->GetRTTI(); r; r = r->base)
    {
        if (r == rtti)
            return 1;
    }
    return 0;
}

// src: RTTI (BSPSysSimpleColorModifier, virtual slot 44)
class BSPSysSimpleColorModifier
{
public:
    char pad00[0x20];
    ParticleSystem_1428c7460* target;   // 0x20
    char pad28[0x78 - 0x28];
    uint8_t sourceIsKind;               // 0x78

    void FUN_1428c7460();
};

void FUN_141c65070(BSPSysSimpleColorModifier* modifier);

// Runs the base update, then records whether the target's color source is of the DAT_145c0bf40 kind.
void BSPSysSimpleColorModifier::FUN_1428c7460()
{
    FUN_141c65070(this);
    if (target)
        sourceIsKind = IsKindOf_1428c7460(&DAT_145c0bf40, target->colorSource);
}
}   // namespace f4m_1428c7460

// @f4 0x1428c74d0
namespace f4m_1428c74d0 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned char u78;
};
extern void* DAT_14309d6a8[];
void FUN_141c65180(Object* apThis);

Object* FUN_1428c74d0(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_14309d6a8;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	apThis->u70 = 0;
	apThis->u78 = 0;
	return apThis;
}
}   // namespace f4m_1428c74d0

// @f4 0x1428c7520
namespace f4m_1428c7520 {
struct NiRTTI
{
    const char* name;
    const NiRTTI* base;
    const NiRTTI* GetBaseRTTI() const { return base; }
};
extern NiRTTI DAT_145c0bf40, DAT_145c0bf28;
struct NiNode;
struct BSGeometry;
struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* AsObject();
    virtual NiNode* AsNode();
    virtual void* AsSwitch();
    virtual void* AsFadeNode();
    virtual void* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    template <class T> static T* DynamicCast(const NiRTTI* type, NiObject* object)
    {
        if (object && object->IsKindOf(type))
            return static_cast<T*>(object);
        return 0;
    }
    bool IsKindOf(const NiRTTI* type) const
    {
        for (const NiRTTI* r = GetRTTI(); r; r = r->GetBaseRTTI())
            if (r == type)
                return true;
        return false;
    }
};
struct NiAVObject : NiObject
{
};
template <class T> struct NiPointer
{
    T* m_pObject;
    T* get() const { return m_pObject; }
    operator T*() const { return get(); }
};
struct BSShaderMaterial;
struct BSShaderProperty
{
    char propertyState[0x58];
    NiPointer<BSShaderMaterial> material;
    BSShaderMaterial* GetMaterial() const { return material; }
};
extern void FUN_1427bc560(BSShaderProperty*, BSShaderMaterial*, bool);
struct BSGeometry : NiAVObject
{
    char geometryState[0x130];
    NiPointer<BSShaderProperty> shaderProperty;
    BSShaderProperty* GetShaderProperty() const { return shaderProperty; }
};
template <typename T> struct NiTObjectArray
{
    const T& operator[](unsigned int index) const { return m_pBase[index]; }
    unsigned short GetSize() const { return m_usESize; }
    void* vtable;
    T* m_pBase;
    unsigned short m_usMaxSize, m_usESize, m_usCount, m_usGrowBy;
};

typedef NiTObjectArray<NiPointer<NiAVObject>> MeshArray;
struct NiNode : NiAVObject
{
    char nodeState[0x118];
    MeshArray m_kChildren;
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren[i]; }
    unsigned int GetChildCount() const { return m_kChildren.GetSize(); }
};
struct NiMeshPSysData : NiObject
{
    char dataState[0xc];
    unsigned short m_usVertices;
    unsigned short GetVertexCount() const { return m_usVertices; }
    NiAVObject* GetParticleMesh(unsigned int i) const { return m_spParticleMeshes.get()->GetAt(i); }
    char particleState[0x9a];
    NiPointer<NiNode> m_spParticleMeshes;
    bool m_bFillPoolsOnLoad;
    unsigned int m_uiDefaultPoolSize;
    NiTObjectArray<MeshArray*> m_kPools;
    unsigned short GetNumPools() const { return m_kPools.GetSize(); }
    unsigned int GetPoolSize(unsigned int index) const { return m_kPools[index]->GetSize(); }
};
extern MeshArray* FUN_141c66d50(NiMeshPSysData*, unsigned int);
struct NiPSysMeshUpdateModifier : NiObject
{
    char modifierState[0x28];
    MeshArray m_kMeshes;
    unsigned int GetMeshCount() const { return m_kMeshes.GetSize(); }
    NiAVObject* GetMesh(unsigned int j) const { return j < m_kMeshes.GetSize() ? m_kMeshes[j].get() : 0; }
};
struct ModifierEntry
{
    ModifierEntry* next;
    ModifierEntry* prev;
    NiPointer<NiObject> value;
    static NiPointer<NiObject>& GetNext(ModifierEntry*& p)
    {
        NiPointer<NiObject>& item = p->value;
        p = p->next;
        return item;
    }
};
struct NiParticleSystem
{
    char geometryState[0x160];
    NiPointer<NiMeshPSysData> data;
    void* particleState;
    ModifierEntry* head;
    ModifierEntry* tail;
    unsigned int count;
    unsigned int GetModifierCount() const { return count; }
    NiMeshPSysData* GetData() const { return data; }
    NiObject* GetModifierAt(unsigned int index) const
    {
        if (index < count)
        {
            unsigned int i = 0;
            for (ModifierEntry* p = head; p;)
            {
                NiObject* value = ModifierEntry::GetNext(p);
                if (i++ == index)
                    return value;
            }
        }
        return 0;
    }
};
struct CreateUniqueMaterialFunctor
{
    __forceinline int operator()(BSGeometry* geometry) const
    {
        BSShaderProperty* property = geometry->GetShaderProperty();
        if (property)
            FUN_1427bc560(property, property->GetMaterial(), true);
        return 0;
    }
};
// The recursive visit returns its control enum in a full integer register.
extern int FUN_1428c7970(NiAVObject*, CreateUniqueMaterialFunctor&);
static __forceinline int Visit(NiAVObject* object, CreateUniqueMaterialFunctor& visitor)
{
    int result = 0;
    if (!object)
        return 0;
    if (BSGeometry* geometry = object->AsGeometry())
    {
        return visitor(geometry);
    }
    else if (NiNode* node = object->AsNode())
    {
        unsigned int count = node->GetChildCount();
        for (unsigned int i = 0; i < count && result != 1; ++i)
            result = FUN_1428c7970(node->GetAt(i), visitor);
    }
    return result;
}
class BSPSysSimpleColorModifier
{
    char modifierState[0x20];
    NiPointer<NiParticleSystem> m_pkTarget;
    NiParticleSystem* GetTarget() const { return m_pkTarget; }

  protected:
    void EnsureUniqueMaterials();
};
// src: PC_PDB_2019 0x1428c7520
void BSPSysSimpleColorModifier::EnsureUniqueMaterials()
{
    NiMeshPSysData* data = NiObject::DynamicCast<NiMeshPSysData>(&DAT_145c0bf40, GetTarget()->GetData());
    if (!data)
        return;
    CreateUniqueMaterialFunctor createMatFunctor;
    unsigned short poolCount = data->GetNumPools();
    for (unsigned int i = 0; i < poolCount; ++i)
    {
        unsigned int count = data->GetPoolSize(i);
        MeshArray* pool = FUN_141c66d50(data, i);
        for (unsigned int j = 0; j < count; ++j)
        {
            Visit((*pool)[j], createMatFunctor);
        }
    }
    unsigned int modifierCount = GetTarget()->GetModifierCount();
    for (unsigned int i = 0; i < modifierCount; ++i)
    {
        NiObject* object = GetTarget()->GetModifierAt(i);
        if (NiPSysMeshUpdateModifier* modifier =
                NiObject::DynamicCast<NiPSysMeshUpdateModifier>(&DAT_145c0bf28, object))
        {
            unsigned int count = modifier->GetMeshCount();
            for (unsigned int j = 0; j < count; ++j)
                Visit(modifier->GetMesh(j), createMatFunctor);
        }
    }
    int count = data->GetVertexCount();
    for (unsigned short i = 0; i < count; ++i)
        Visit(data->GetParticleMesh(i), createMatFunctor);
}
}   // namespace f4m_1428c7520

// @f4 0x1428c7960
namespace f4m_1428c7960 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428c6fb0();

void FUN_1428c7960(void)
{
    FUN_1428c6fb0();
    return;
}
}   // namespace f4m_1428c7960

// @f4 0x1428c7970
namespace f4m_1428c7970 {
// src: PC_PDB_2019 0x1428c7970
class NiNode;
class BSGeometry;
class BSTriShape;

class NiAVObject
{
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void vf09();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSShaderMaterial;
class BSShaderProperty
{
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);
    char pad00[0x58];
    BSShaderMaterial* pMaterial; // +0x58
};
class BSGeometry : public NiAVObject
{
public:
    char pad008[0x138 - 0x8];
    BSShaderProperty* pShaderProperty; // +0x138
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};


namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

namespace {
struct CreateUniqueMaterialFunctor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
    {
        BSShaderProperty* pProperty = apGeometry->pShaderProperty;
        if (pProperty)
            pProperty->SetMaterial(pProperty->pMaterial, true);
        return BSVisit::kContinue;
    }
};
}

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<CreateUniqueMaterialFunctor>(NiAVObject*, CreateUniqueMaterialFunctor&);
}   // namespace f4m_1428c7970

// @f4 0x1428c7a50
namespace f4m_1428c7a50 {
struct Inner_1428c7a50 {
    char pad00[0x58];
    void* value;  // 58
};
struct Source_1428c7a50 {
    char pad00[0x138];
    Inner_1428c7a50* inner;  // 138
};
void FUN_1427bc560(Inner_1428c7a50* inner, void* value, bool flag);

// Runs FUN_1427bc560 on the source's inner object (+0x138) when there is one; answers 0.
uint32_t FUN_1428c7a50(void* unused, Source_1428c7a50* source)
{
    Inner_1428c7a50* inner = source->inner;
    if (inner) {
        FUN_1427bc560(inner, inner->value, true);
    }
    return 0;
}
}   // namespace f4m_1428c7a50

// @f4 0x1428c7a80
namespace f4m_1428c7a80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_1428c7a80(void* apArg1, int apArg2)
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
}   // namespace f4m_1428c7a80

// @f4 0x1428c7b00
namespace f4m_1428c7b00 {
class NiRTTI;
class BSPSysSimpleColorModifier;
extern const NiRTTI DAT_146733300;

// src: RTTI identifies the receiver of FUN_1428c7b00. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPSysSimpleColorModifier_GetRTTI(const BSPSysSimpleColorModifier*)
{
    return &DAT_146733300;
}
}   // namespace f4m_1428c7b00

// @f4 0x1428c7c10
namespace f4m_1428c7c10 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};

void FUN_141c64e00();

void FUN_1428c7c10(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	apArg1->u30 = apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = apThis->u38;
	unsigned int v0 = apThis->u3c;
	apArg1->u3c = v0;
}
}   // namespace f4m_1428c7c10

// @f4 0x1428c7c50
namespace f4m_1428c7c50 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierLoadView {
    void* vtable;
    void* unk08;
    void* unk10;
    uint32_t value18;  // 18
    uint32_t unk1C;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void FUN_141c64e40(BSPSysLODModifierLoadView* object, PairStream& stream);  // the base class's LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them, and sets the word at +0x18 to 1.
void LoadBinary(BSPSysLODModifierLoadView* object, PairStream& stream)
{
    FUN_141c64e40(object, stream);
    PairLoadBinary(stream, object->value30);
    PairLoadBinary(stream, object->value34);
    PairLoadBinary(stream, object->value38);
    PairLoadBinary(stream, object->value3C);
    object->value18 = 1;
}
}   // namespace f4m_1428c7c50

// @f4 0x1428c7d00
namespace f4m_1428c7d00 {
void FUN_141c64ee0();

void FUN_1428c7d00(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_1428c7d00

// @f4 0x1428c7d10
namespace f4m_1428c7d10 {
void FUN_141c64f10();

void FUN_1428c7d10(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_1428c7d10

// @f4 0x1428c7d20
namespace f4m_1428c7d20 {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVBSPSysLODModifier@@); the fields this function streams
struct BSPSysLODModifierStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t value30;  // 30
    uint32_t value34;  // 34
    uint32_t value38;  // 38
    uint32_t value3C;  // 3C
};

void FUN_141c64f60(BSPSysLODModifierStreamView* object, PairStream& stream);  // the base class's SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by BSPSysLODModifier) and RTTI. Streams the base part, then
// 4 fields in the order the format keeps them.
void SaveBinary(BSPSysLODModifierStreamView* object, PairStream& stream)
{
    FUN_141c64f60(object, stream);
    PairSaveBinary(stream, object->value30);
    PairSaveBinary(stream, object->value34);
    PairSaveBinary(stream, object->value38);
    PairSaveBinary(stream, object->value3C);
}
}   // namespace f4m_1428c7d20

// @f4 0x1428c7f90
namespace f4m_1428c7f90 {
// Target: FUN_1428c7f90 (170 bytes)
struct R { char pad[0x108]; unsigned __int64 flags; char pad2[0x1b8 - 0x110]; float value; };
struct Q { char pad[0x48]; R* r; };
struct P { char pad[0x138]; Q* q; char pad2[0x188 - 0x140]; float cur; float prev; float other; };
struct Obj { char pad[0x20]; P* p; char pad2[0x30 - 0x28]; float lo; float hi; float b; float a; };

bool FUN_1428c7f90(Obj* self)
{
    P* p = self->p;
    Q* q = p->q;
    if (q) {
        R* r = q->r;
        float a = 1.0f;
        float b = 1.0f;
        if (!(bool)((r->flags >> 15) & 1) && r->value > self->lo) {
            float v = r->value;
            if (v > self->hi) {
                b = self->b;
                a = self->a;
            } else {
                float t = (v - self->lo) / (self->hi - self->lo);
                b = (self->b - 1.0f) * t + 1.0f;
                a = (self->a - 1.0f) * t + 1.0f;
            }
        }
        p->prev = p->cur;
        p->cur = b;
        self->p->other = a;
    }
    return true;
}
}   // namespace f4m_1428c7f90
