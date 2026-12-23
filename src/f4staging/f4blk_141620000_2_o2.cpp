// src/f4staging/f4blk_141620000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141622180
namespace f4m_141622180 {
struct Obj {
    char m_pad_0x0[0x388];
    void* m_value;
};

void* FUN_141622180(Obj* self) { return self->m_value; }
}   // namespace f4m_141622180

// @f4 0x141622190
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141622190 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class NiMatrix3 {
public:
    float entry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3 &rot);
};

class NiAVObject {
public:
    char header[0x30];
    NiTransform m_kLocal;
    char rest[0x148 - 0x70];
    struct BoneEntry *m_pBones;
};

struct BoneEntry {
    NiTransform m_kLocal;
    char pad[0x88 - sizeof(NiTransform)];
    NiAVObject *m_pObject;
    char tail[0xa0 - 0x90];
};

extern const NiTransform DAT_145c08db0;

struct BSFlattenedBoneRef {
    NiAVObject *pObject;
    int iIndex;
    inline const NiTransform *GetLocalTransform() const {
        const NiTransform *result = &DAT_145c08db0;
        if (pObject) {
            if (iIndex >= 0) {
                BoneEntry &entry = pObject->m_pBones[iIndex];
                result = &entry.m_kLocal;
                if (entry.m_pObject)
                    result = &entry.m_pObject->m_kLocal;
            } else {
                result = &pObject->m_kLocal;
            }
        }
        return result;
    }
};

struct hkbGeneratorOutput {
    struct Tracks {
        char masterHeader[0x10];
        struct {
            short capacity, numData, dataOffset, elementSizeBytes;
            float onFraction;
            char flags, type;
            char pad[2];
        } trackHeaders[3];
    } *m_tracks;
    hkQsTransformf *accessPoseLocal() {
        return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->trackHeaders[2].dataOffset);
    }
};

struct hkbCharacter {
    char header[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char rest[0xd8 - 0x38];
};

extern void FUN_141ba94c0(NiQuaternion *self, const NiMatrix3 &rot);

class BShkbAnimationGraph {
public:
    char header[0x1c8];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator BoneMappingAlloc;
    BSTArrayBase BoneMappingBase;
    void SyncFromTargetImpl();
    const BSFlattenedBoneRef &BoneRef(unsigned i) const { return static_cast<const BSFlattenedBoneRef *>(BoneMappingAlloc.data)[i]; }
};

// src: PC_PDB_2019 0x141622190
void BShkbAnimationGraph::SyncFromTargetImpl() {
    hkQsTransformf *pose = CharacterInstance.m_generatorOutput->accessPoseLocal();
    for (unsigned i = 0; i < BoneMappingBase.size; ++i) {
        if (!BoneRef(i).pObject)
            continue;
        const NiTransform *local = BoneRef(i).GetLocalTransform();
        NiQuaternion niquat;
        FUN_141ba94c0(&niquat, local->m_Rotate);
        hkVector4f pos;
        pos(3) = 0.0f;
        hkQuaternionf &rot = pose[i].m_rotation;
        rot.m_vec(0) = niquat.m_fX;
        rot.m_vec(1) = niquat.m_fY;
        rot.m_vec(2) = niquat.m_fZ;
        rot.m_vec(3) = niquat.m_fW;
        rot.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        pos(0) = local->m_Translate.x;
        pos(1) = local->m_Translate.y;
        pos(2) = local->m_Translate.z;
        pose[i].m_translation = pos;
    }
}
}   // namespace f4m_141622190
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141622310
namespace f4m_141622310 {
struct BSFixedString_141622310
{
    const char* data;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed) throw();
void FUN_141b41ed0(BSFixedString_141622310* self, const BSFixedString_141622310* other) throw();     // BSFixedString::operator=

extern BSFixedString_141622310 DAT_145b02d00;

struct Entry_141622310
{
    const char* key;
    int value;
    Entry_141622310* next;
};

struct Table_141622310
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    uint32_t free;              // 0x08
    uint32_t pad0c;
    Entry_141622310* sentinel;  // 0x10
    uint64_t pad18;
    Entry_141622310* entries;   // 0x20

    Entry_141622310* Find(const BSFixedString_141622310& key) throw()
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        Entry_141622310* found = 0;
        if (entries)
        {
            Entry_141622310* e = &entries[hash & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key.data)
                    {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }
};

inline Entry_141622310* Find_141622310(Table_141622310* table, Entry_141622310* entries, uint32_t hash, const char* const* key)
{
    Entry_141622310* result = 0;
    if (entries)
    {
        Entry_141622310* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct NameData_141622310
{
    char pad00[0x80];
    Table_141622310 table;                  // 0x80
    char padA8[0xf0 - 0xa8];
    BSFixedString_141622310* names;         // 0xf0
    uint64_t padF8;
    uint32_t nameCount;                     // 0x100
};

struct IndexData_141622310
{
    char pad00[0x10];
    int* indices;           // 0x10
    int count;              // 0x18
};

IndexData_141622310* FUN_1417043a0(void* source) throw();

struct Owner_141622310
{
    char pad000[0x370];
    NameData_141622310* data;       // 0x370
    void* source;                   // 0x378

    bool FUN_141622310(BSFixedString_141622310* out);
};

bool Owner_141622310::FUN_141622310(BSFixedString_141622310* out)
{
    IndexData_141622310* indexData = FUN_1417043a0(source);
    if (indexData)
    {
        Table_141622310* table = &data->table;
        uint32_t hash;
        FUN_141b10830(&hash, DAT_145b02d00.data, 0);
        Entry_141622310* found = Find_141622310(table, table->entries, hash, &DAT_145b02d00.data);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            int nameIndex = indexData->indices[index];
            if (nameIndex >= 0 && (uint32_t)nameIndex < data->nameCount)
            {
                FUN_141b41ed0(out, &data->names[(uint32_t)nameIndex]);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141622310
