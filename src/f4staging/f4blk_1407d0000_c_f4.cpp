// src/f4staging/f4blk_1407d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1407dc130
namespace f4m_1407dc130 {
extern long DAT_145c08e70;

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    NiPointer& operator=(T* rhs)
    {
        T* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    T* object;
};

class DisplacementSource
{
public:
    virtual ~DisplacementSource();

    long refCount;  // 08
};

template <class T>
class SourcePointer
{
public:
    SourcePointer() : object(0) {}

    SourcePointer& operator=(T* rhs)
    {
        T* old = object;
        if (rhs != old)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* object;
};

struct NiPoint2
{
    NiPoint2(const NiPoint2& other) : x(other.x), y(other.y) {}

    float x;
    float y;
};

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

struct WaterCamera
{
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
    NiPoint2 position;  // D0
};

extern WaterCamera* DAT_145aa4388;
extern void* DAT_1458d0ab0;

NiRefObject* FUN_1407e0b70(void* manager, NiPoint3* position);

// src: RTTI (TESWaterDisplacement vtable)
class TESWaterDisplacement : public NiRefObject
{
public:
    TESWaterDisplacement(float magnitude, void* owner, DisplacementSource* source);
    virtual ~TESWaterDisplacement();

    SourcePointer<DisplacementSource> source;  // 10
    void* owner;                               // 18
    float magnitude;                           // 20
    uint32_t unk24;                            // 24
    bool active;                               // 28
    NiPointer<NiRefObject> object;             // 30
};

TESWaterDisplacement::TESWaterDisplacement(float magnitude, void* owner, DisplacementSource* source)
    : owner(owner), magnitude(magnitude), active(false)
{
    this->source = source;
    NiPoint3 position(0.0f, 0.0f, 0.0f);
    if (DAT_145aa4388)
    {
        NiPoint2 cameraPosition = DAT_145aa4388->position;
        position.x = cameraPosition.x;
        position.y = cameraPosition.y;
        position.z = this->magnitude;
    }
    object = FUN_1407e0b70(DAT_1458d0ab0, &position);
}
}   // namespace f4m_1407dc130

// @f4 0x1407dc430
namespace f4m_1407dc430 {
// The base of every reference-counted scene object.  src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
    // The count of live objects (ms_uiObjects).  src: modding community (Gamebryo)
    static long DAT_145c08e70;
};
// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    NiPointer& operator=(T* object)
    {
        T* old = pObject;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pointer;
        if (object != old) {
            if (object)
                _InterlockedIncrement(&object->refCount);
            pointer = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return pointer; }
    T* pointer;
};

// src: PC_PDB_2019 (class name)
class NiTexture : public NiRefObject {
};

// The base of the shader materials.  src: PC_PDB_2019 (class name)
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    // The rest of the base material.  src: reasoned
    char unk10[0x28];
};
// The material of a water surface.  src: PC_PDB_2019 (class name, field names)
class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiPointer<NiTexture> spStaticReflectionMap;
    NiPointer<NiTexture> spNormalMap01;
    NiPointer<NiTexture> spNormalMap02;
    NiPointer<NiTexture> spNormalMap03;
    // The colours and parameters up to the reflection plane (NiColorA kShallowColor to kNormalsAmplitude).  src: reasoned
    char kShallowColor[0xf0];
    // The reflection plane (an NiPlane).  src: reasoned
    float kReflectPlane[4];
    int uwTexOffsetX;
    int uwTexOffsetY;
    bool bUpdateConstants;
    bool bUseDefaultReflectionTexture;
    bool bUseSSR;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The texture loader.  src: PC_PDB_2019 (namespace name)
namespace BSTextureDB {
    // src: PC_PDB_2019 (struct name)
    struct DBTraits;
}
// The engine's resource loaders.  src: PC_PDB_2019 (namespace name)
namespace BSResource {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode { RC_OK = 0 };
    // src: PC_PDB_2019 (class name)
    template <class Traits>
    class EntryDB;
    // src: PC_PDB_2019 (struct name)
    template <class Traits, class DB>
    struct EntryDBTraits {
        // src: PC_PDB_2019 (struct name)
        struct CArgs;
    };
    // src: PC_PDB_2019 (class name)
    template <class T, class Args>
    class Entry;
    // A handle to a resource that may still be loading.  src: PC_PDB_2019 (class name); layout src: reasoned
    template <class E, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        E* pEntry;
    };
}
namespace BSTextureDB {
    // src: PC_PDB_2019 (type names)
    typedef BSResource::EntryDB<DBTraits> DBType;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<DBTraits, DBType>::CArgs>, DBType> HandleType;
    // src: PC_PDB_2019 (bound name); parameter names src: reasoned
    BSResource::ErrorCode Request(const char* name, HandleType& handle, bool a3, bool a4, unsigned int a5, unsigned int a6,
                                  bool a7, bool a8, bool a9);
}

// src: PC_PDB_2019 (class name)
class TESWaterForm;
// TESWaterForm::GetNoiseTextureName  // src: PC_PDB_2019
const char* FUN_14048a780(TESWaterForm* form, unsigned int index);

// Whether the water noise textures are used.  src: reasoned
extern bool DAT_14374a638;

// The noise textures of a water form.  src: PC_PDB_2019 (class name, field names)
class TESWaterNormals : public NiRefObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial);
    unsigned char ucFlags;
    TESWaterForm* pWaterType;
    float fNoiseScale;
    BSTSmartPointer<BSWaterShaderMaterial> spWaterMaterial;
    BSTextureDB::HandleType hNormalMap01;
    BSTextureDB::HandleType hNormalMap02;
    BSTextureDB::HandleType hNormalMap03;
};

TESWaterNormals::TESWaterNormals(TESWaterForm* apType, BSWaterShaderMaterial* apMaterial)
{
    MemoryContextScope context(0x22);
    ucFlags = 0;
    pWaterType = apType;
    fNoiseScale = 0.0f;
    spWaterMaterial = apMaterial;
    if (DAT_14374a638) {
        BSTextureDB::Request(FUN_14048a780(apType, 0), hNormalMap01, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(FUN_14048a780(apType, 1), hNormalMap02, false, false, 0, 0, false, false, true);
        BSTextureDB::Request(FUN_14048a780(apType, 2), hNormalMap03, false, false, 0, 0, false, false, true);
    }
}
}   // namespace f4m_1407dc430
