// src/f4staging/f4blk_141dd0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dde070
namespace f4m_141dde070 {
struct hkContainerHeapAllocator;

template <typename T, typename A>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

struct hclSimClothInstance {
    uint8_t pad00[0x10];
    const void* m_field10;
    uint8_t pad18[0x68];
    int32_t m_field80;
};

struct hclClothInstance {
    uint8_t pad00[0x10];
    const void* m_clothData;
    uint32_t m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    uint8_t pad30[0x30];
};

class hclCharacterUtils {
public:
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance);
};

extern "C" void FUN_141dde0d0(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);

// src: PC_PDB_2019 0x141dde070
void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance* clothInstance)
{
    int index = 0;
    if (clothInstance->m_simClothInstances.m_size > index) {
        do {
            hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances.m_data[index];
            if (((hclSimClothInstance*)simClothInstance->m_field10)->m_field80 >= 0) {
                FUN_141dde0d0(clothInstance, simClothInstance);
            }
            ++index;
        } while (index < clothInstance->m_simClothInstances.m_size);
    }
}
}   // namespace f4m_141dde070

// @f4 0x141dde0d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141dde0d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Partial Havok cloth types (only the members this function reads; layouts from the PDB / disassembly).
class hclSimClothData
{
public:
    struct CollidableTransformMap
    {
        int m_transformSetIndex;                                    // 0x80
        hkArray<hkInt32, hkContainerHeapAllocator> m_transformIndices;  // 0x88
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;        // 0x98
    };

    char pad00[0x80];
    CollidableTransformMap m_collidableTransformMap;                // 0x80
};

class hclTransformSet
{
public:
    char pad00[0x10];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;     // 0x10
};

class hclCollidable
{
public:
    char pad00[0x20];
    hkTransformf m_transform;                                       // 0x20
    hkVector4f m_linearVelocity;                                    // 0x60
    hkVector4f m_angularVelocity;                                   // 0x70
};

class hclSimClothInstance
{
public:
    char pad00[0x10];
    const hclSimClothData* m_simClothData;                          // 0x10
    char pad18[0xd0 - 0x18];
    hkArray<hclCollidable*, hkContainerHeapAllocator> m_instanceCollidables;    // 0xd0
};

class hclClothInstance
{
public:
    char pad00[0x40];
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;        // 0x40
};

class hclCharacterUtils
{
public:
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);
};

// src: PC_PDB_2019 0x141dde0d0
void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hclTransformSet* transformSet = clothInstance->m_transformSets[simClothData->m_collidableTransformMap.m_transformSetIndex];

    for (int i = 0; i < simClothInstance->m_instanceCollidables.getSize(); i++)
    {
        hclCollidable* collidable = simClothInstance->m_instanceCollidables[i];
        const hkMatrix4f& boneTransform = transformSet->m_transforms[simClothData->m_collidableTransformMap.m_transformIndices[i]];

        hkMatrix4f worldFromCollidable;
        worldFromCollidable.setMulAffine(boneTransform, simClothData->m_collidableTransformMap.m_offsets[i]);
        worldFromCollidable.get(collidable->m_transform);
        collidable->m_linearVelocity.setZero();
        collidable->m_angularVelocity.setZero();
    }
}
}   // namespace f4m_141dde0d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dde270
namespace f4m_141dde270 {
struct ElementPair_141ddecd0;

struct Holder_141dde270 {
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    void** items;     
    int count;        
};

struct LocalObject_141dde270 {
    __m128 unk00;     
    __m128 unk10;     
    __m128 unk20;     
};

void FUN_141dde820(void* first, void* second, float value, float factor, LocalObject_141dde270* out);
void FUN_141ddecd0(ElementPair_141ddecd0*, void*);

void FUN_141dde270(Holder_141dde270* holder, void* first, void* second, float value, float factor)
{
    LocalObject_141dde270 local;
    FUN_141dde820(first, second, value, factor, &local);
    for (int i = 0; i < holder->count; ++i) {
        FUN_141ddecd0(reinterpret_cast<ElementPair_141ddecd0*>(holder->items[i]), &local);
    }
}
}   // namespace f4m_141dde270

// @f4 0x141dde2f0
namespace f4m_141dde2f0 {
extern void FUN_141dde820(void*, void*, float, float, void*);
extern void FUN_141ddecd0(void*, void*);

// Address-taken staging local (Q5 debt-free: plain array).
void FUN_141dde2f0(void* p1, void* p2, void* p3, float f4, float f5)
{
    uint64_t local[6];
    FUN_141dde820(p2, p3, f4, f5, local);
    FUN_141ddecd0(p1, local);
}
}   // namespace f4m_141dde2f0

// @f4 0x141dde340
namespace f4m_141dde340 {
// 16-byte vector transformed by the element pass.
struct Vec4 {
    float v[4];
};

// 48-byte affine transform produced by the setup pass.
struct Transform {
    float rows[3][4];
};

// Layout of the object reached through the first parameter.
struct CountHolder {
    char pad0[0x40];
    uint32_t count;
};

struct Context {
    char pad0[0x10];
    CountHolder* counts;
    char pad18[0x10];
    Vec4* elements;
};

// Computes a transform from the inputs and writes it to the out parameter.
void FUN_141dde820(void* a, void* b, float c, float d, Transform* out);

// Applies a transform to one vector, writing the result to out.
void FUN_1416542e0(Vec4* out, const Transform* transform, const Vec4* in);

// FUN_141dde340: builds a transform once, then applies it to every element.
void FUN_141dde340(Context* context, void* arg2, void* arg3, float arg4, float arg5) {
    Transform local;
    FUN_141dde820(arg2, arg3, arg4, arg5, &local);

    uint32_t count = context->counts->count;
    for (int i = 0; (uint32_t)i < count; ++i) {
        Vec4* element = &context->elements[i];
        FUN_1416542e0(element, &local, element);
    }
}
}   // namespace f4m_141dde340

// @f4 0x141dde3d0
namespace f4m_141dde3d0 {
struct SourceData_141dde3d0 {
    __m128 unk00;                     
    __m128 unk10;                     
    __m128 unk20;                     
    __m128 unk30;                     
};

struct Target_141dde3d0 {
    uint8_t unk00[0x120];             
    SourceData_141dde3d0 data;        
};

struct FlagResult_141dde3d0 {
    uint8_t unk00[0x1e];              
    uint8_t allowed;                  
};

struct ErrorContext_141dde3d0 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    char message[0x200];              
};

extern char DAT_142e45f50[];

FlagResult_141dde3d0* FUN_141ddaf30(Target_141dde3d0* target);
void FUN_1416de070(ErrorContext_141dde3d0* context, char* message, uint32_t capacity);
void FUN_14174d030(ErrorContext_141dde3d0* context, const char* text);
void FUN_1416ddfb0(uint32_t id, char* message, const char* file, uint32_t line);
void FUN_1416de130(ErrorContext_141dde3d0* context);

void FUN_141dde3d0(Target_141dde3d0* target, const SourceData_141dde3d0* data)
{
    if (FUN_141ddaf30(target)->allowed) {
        target->data = *data;
        return;
    }

    ErrorContext_141dde3d0 context;
    FUN_1416de070(&context, context.message, 0x200);
    FUN_14174d030(&context, DAT_142e45f50);
    FUN_1416ddfb0(0x763ab3b, context.message, "Utilities\\Character\\hclCharacterUtils.cpp", 0x122);
    FUN_1416de130(&context);
}
}   // namespace f4m_141dde3d0

// @f4 0x141dde490
namespace f4m_141dde490 {
struct hkOstream_141dde490
{
    char reserved[0x20];
};

void FUN_1416de070(hkOstream_141dde490* stream, char* buffer, int size) throw();
hkOstream_141dde490* FUN_14174d030(hkOstream_141dde490* stream, const char* text) throw();
void FUN_1416ddfb0(uint32_t id, const char* message, const char* file, int line) throw();
void FUN_1416de130(hkOstream_141dde490* stream) throw();

extern const char DAT_142e45f50[];

struct Info_141dde490
{
    char pad00[0x1e];
    char flag;                      // 0x1e
};

struct Node_141dde490
{
    char pad00[0x150];
    int32_t index;                  // 0x150
    int32_t subIndex;               // 0x154
};

struct Entry_141dde490
{
    char pad00[0x10];
    char* items;                    // 0x10
};

struct Input_141dde490
{
    char pad00[0x10];
    Node_141dde490* node;           // 0x10
    char pad18[0x120 - 0x18];
    char target[1];                 // 0x120
};

Info_141dde490* FUN_141ddaf30(Input_141dde490* input);
void FUN_141507e20(void* target, void* item);

struct Owner_141dde490
{
    char pad00[0x40];
    Entry_141dde490** entries;      // 0x40

    void FUN_141dde490(Input_141dde490* input);
};

void Owner_141dde490::FUN_141dde490(Input_141dde490* input)
{
    if (FUN_141ddaf30(input)->flag)
    {
        Node_141dde490* node = input->node;
        FUN_141507e20(input->target, entries[node->index]->items + (int64_t)node->subIndex * 64);
    }
    else
    {
        char buffer[0x200];
        hkOstream_141dde490 stream;
        FUN_1416de070(&stream, buffer, 0x200);
        FUN_14174d030(&stream, DAT_142e45f50);
        FUN_1416ddfb0(0x763ab3b, buffer, "Utilities\\Character\\hclCharacterUtils.cpp", 0x134);
        FUN_1416de130(&stream);
    }
}
}   // namespace f4m_141dde490

// @f4 0x141dde560
namespace f4m_141dde560 {
// Minimal stand-ins at the layouts from the PDB declaration.
class hkVector4f {
public:
    float m_x, m_y, m_z, m_w;
};

class hkQuaternionf {
public:
    float m_x, m_y, m_z, m_w;
};

class hkQsTransformf {
public:
    hkVector4f m_translation;    // +0
    hkQuaternionf m_rotation;    // +16
    hkVector4f m_scale;          // +32
};                               // size 48

class hkBool {
public:
    char m_bool;
};

class hclSimClothInstance;

template <class T>
struct hkArrayT {
    T* m_data;      // +0
    int m_size;     // +8
    int m_capacity; // +12
};

class hclClothInstance {
public:
    char m_base[16];                                        // +0  hkReferencedObject
    const void* m_clothData;                                // +16
    unsigned int m_currentState;                            // +24
    float m_stateTiming;                                    // +28
    hkArrayT<hclSimClothInstance*> m_simClothInstances;     // +32
};

// src: PC_PDB_2019 0x141dde560
class hclCharacterUtils {
public:
    static void teleport(hclClothInstance* clothInstance,
                         hkQsTransformf const& previousWorldFromModel,
                         hkQsTransformf const& newWorldFromModel,
                         hkQsTransformf& worldDeltaOut,
                         hkBool repositionCollidables);
private:
    static void _calculateWorldDelta(hkQsTransformf const& previousWorldFromModel,
                                     hkQsTransformf const& newWorldFromModel,
                                     hkQsTransformf& worldDeltaOut);
    static void _teleport(hclSimClothInstance* simClothInstance,
                          hkQsTransformf& worldDelta,
                          hkBool repositionCollidables);
};

void hclCharacterUtils::teleport(hclClothInstance* clothInstance,
                                 hkQsTransformf const& previousWorldFromModel,
                                 hkQsTransformf const& newWorldFromModel,
                                 hkQsTransformf& worldDeltaOut,
                                 hkBool repositionCollidables)
{
    _calculateWorldDelta(previousWorldFromModel, newWorldFromModel, worldDeltaOut);
    for (int i = 0; i < clothInstance->m_simClothInstances.m_size; ++i)
    {
        _teleport(clothInstance->m_simClothInstances.m_data[i], worldDeltaOut, repositionCollidables);
    }
}
}   // namespace f4m_141dde560

// @f4 0x141dde5e0
namespace f4m_141dde5e0 {
class hkVector4f
{
public:
    float x, y, z, w;
};

class hkQuaternionf
{
public:
    float x, y, z, w;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;                               // +0x00
    hkQuaternionf m_rotation;                               // +0x10
    hkVector4f m_scale;                                     // +0x20
};

class hkBool
{
public:
    char m_bool;                                            // +0x00
};

class hclSimClothInstance
{
public:
    unsigned char m_pad_0000[480];
};

class hclCharacterUtils
{
public:
    static void teleport(hclSimClothInstance* simClothInstance, hkQsTransformf const& previousWorldFromModel,
                         hkQsTransformf const& newWorldFromModel, hkBool repositionCollidables);

private:
    static void _calculateWorldDelta(hkQsTransformf const& previousWorldFromModel, hkQsTransformf const& newWorldFromModel,
                                     hkQsTransformf& worldDelta);
    static void _teleport(hclSimClothInstance* simClothInstance, hkQsTransformf& worldDelta, hkBool repositionCollidables);
};

// src: PC_PDB_2019 0x141dde5e0
void hclCharacterUtils::teleport(hclSimClothInstance* simClothInstance, hkQsTransformf const& previousWorldFromModel,
                                 hkQsTransformf const& newWorldFromModel, hkBool repositionCollidables)
{
    hkQsTransformf worldDelta;

    _calculateWorldDelta(previousWorldFromModel, newWorldFromModel, worldDelta);
    _teleport(simClothInstance, worldDelta, repositionCollidables);
}
}   // namespace f4m_141dde5e0

// @f4 0x141dde630
namespace f4m_141dde630 {
// Looks up the current element (index at +0x18 into the table at +0x58 of the object at +0x10) and returns, as a
// Havok-style boolean, what FUN_141dde680 answers for it with the other four arguments passed on.
struct hkBool
{
	char m_bool;

	hkBool() {}
	hkBool(bool a_value) { m_bool = static_cast<char>(a_value); }
	operator bool() const { return m_bool != 0; }
};

struct Element;

struct ElementTable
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
	Element** elements;
};

struct Cursor
{
	void* unk00;
	void* unk08;
	ElementTable* table;
	int32_t index;
};

hkBool FUN_141dde680(Element* a_element, void* a_first, void* a_second, void* a_third, void* a_fourth);

hkBool FUN_141dde630(Cursor* a_cursor, void* a_first, void* a_second, void* a_third, void* a_fourth)
{
	bool result = FUN_141dde680(a_cursor->table->elements[a_cursor->index], a_first, a_second, a_third, a_fourth);
	return result;
}
}   // namespace f4m_141dde630

// @f4 0x141ddecd0
namespace f4m_141ddecd0 {
struct Entry_141ddecd0 {
    uint64_t unk00;
    uint64_t unk08;
};

struct CountSource_141ddecd0 {
    uint8_t pad[0x40];
    uint32_t count;
};

struct ElementPair_141ddecd0 {
    uint8_t unk00[0x10];
    CountSource_141ddecd0* source;
    Entry_141ddecd0* firstTable;
    uint8_t unk20[8];
    Entry_141ddecd0* secondTable;
};

void FUN_1416542e0(void* entry, void* context, void* entryAgain);

void FUN_141ddecd0(ElementPair_141ddecd0* self, void* context)
{
    uint32_t count = self->source->count;
    for (uint32_t i = 0; i < count; i++)
    {
        int index = (int)i;
        Entry_141ddecd0* first = &self->firstTable[index];
        FUN_1416542e0(first, context, first);
        Entry_141ddecd0* second = &self->secondTable[index];
        FUN_1416542e0(second, context, second);
    }
}
}   // namespace f4m_141ddecd0

// @f4 0x141ddef00
namespace f4m_141ddef00 {
struct Collidable {
    char pad0[0x20];
    hkTransformf m_transform; // +0x20..+0x5f
    hkVector4f m_linearVel;   // +0x60
    hkVector4f m_angularVel;  // +0x70
};

struct ConstraintSet {
    char pad0[0x18];
    int m_type; // +0x18
};

struct ConstraintEntry {
    int m_index;
    struct State {
        char pad0[0x10];
        hkTransformf m_transform; // +0x10
    }* m_state;
};

struct SimClothData {
    char pad0[0x40];
    hkUint32 m_numParticles; // +0x40
    char pad44[0x74];
    hkArray<ConstraintSet*> m_constraintSets; // +0xb8, size +0xc0
};

class hclSimClothInstance {
public:
    char pad0[0x10];
    SimClothData* m_data; // +0x10
    hkArray<hkVector4f> m_positions;     // +0x18..+0x27
    hkArray<hkVector4f> m_prevPositions; // +0x28..+0x37
    char pad38[0x78];
    hkArray<ConstraintEntry> m_constraintEntries; // +0xb0, size +0xb8
    char padc0[0x10];
    hkArray<Collidable*> m_collidables; // +0xd0, size +0xd8
    char pade0[0x40];
    hkTransformf m_worldFromSimCloth; // +0x120

    ConstraintEntry::State* findState(int idx) {
        for (int i = 0; i < m_constraintEntries.getSize(); ++i) {
            if (m_constraintEntries[i].m_index == idx) {
                return m_constraintEntries[i].m_state;
            }
        }
        return 0;
    }

    void FUN_141ddef00(const hkQsTransformf& xform, hkBool transformCollidables);
};

void hclSimClothInstance::FUN_141ddef00(const hkQsTransformf& xform, hkBool transformCollidables) {
    hkUint32 numParticles = m_data->m_numParticles;
    for (hkUint32 i = 0; i < numParticles; ++i) {
        m_positions[i].setTransformedPos(xform, m_positions[i]);
        m_prevPositions[i].setTransformedPos(xform, m_prevPositions[i]);
    }
    m_worldFromSimCloth.setMul(xform, m_worldFromSimCloth);

    for (int i = 0; i < m_data->m_constraintSets.getSize(); ++i) {
        const ConstraintSet* cs = m_data->m_constraintSets[i];
        if (cs->m_type == 6) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(xform, st->m_transform);
        } else if (cs->m_type == 0x11) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(xform, st->m_transform);
        }
    }

    if (transformCollidables) {
        hkTransformf xformT;
        {
            hkFloat32 mat[16];
            xform.get4x4ColumnMajor(mat);
            xformT.set4x4ColumnMajor(mat);
        }

        for (int i = 0; i < m_collidables.getSize(); ++i) {
            Collidable* c = m_collidables[i];
            hkTransformf oldT;
            oldT = c->m_transform;
            c->m_transform.setMul(xformT, oldT);
            c->m_linearVel.setRotatedDir(xform.m_rotation, c->m_linearVel);
            c->m_angularVel.setRotatedDir(xform.m_rotation, c->m_angularVel);
        }
    }
}
}   // namespace f4m_141ddef00
