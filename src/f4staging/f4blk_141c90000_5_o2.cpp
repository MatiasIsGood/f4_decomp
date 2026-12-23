// src/f4staging/f4blk_141c90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiTransform.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "Setting.h"
#include <type_traits>

// @f4 0x141c95150
namespace f4m_141c95150 {
class BSUtilities
{
public:
    static void ApplyTransformToVerticesAndNormals(const NiTransform& aTrans, unsigned int aiVertCount, NiPoint3* apInVerts, NiPoint3* apOutVerts, NiPoint3* apInNorms, NiPoint3* apOutNorms);
};

// src: PC_PDB_2019 0x141c95150
void BSUtilities::ApplyTransformToVerticesAndNormals(const NiTransform& aTrans, unsigned int aiVertCount, NiPoint3* apInVerts, NiPoint3* apOutVerts, NiPoint3* apInNorms, NiPoint3* apOutNorms)
{
    // Q14: The mix of indexed access and local references preserves the store order and addressing.
    const NiMatrix3& kRot = aTrans.m_Rotate;
    for (unsigned int i = 0; i < aiVertCount; i++)
    {
        if (apOutVerts)
        {
            const NiPoint3& point = apInVerts[i];
            NiPoint3& kOut = apOutVerts[i];
            kOut.x = (aTrans.m_Rotate.m_pEntry[0].m_pt[0] * point.x
                + aTrans.m_Rotate.m_pEntry[1].m_pt[0] * point.y
                + aTrans.m_Rotate.m_pEntry[2].m_pt[0] * point.z) * aTrans.m_fScale + aTrans.m_Translate.x;
            kOut.y = (kRot.m_pEntry[0].m_pt[1] * point.x
                + kRot.m_pEntry[1].m_pt[1] * point.y
                + kRot.m_pEntry[2].m_pt[1] * point.z) * aTrans.m_fScale + aTrans.m_Translate.y;
            kOut.z = (aTrans.m_Rotate.m_pEntry[0].m_pt[2] * apInVerts[i].x
                + aTrans.m_Rotate.m_pEntry[1].m_pt[2] * apInVerts[i].y
                + aTrans.m_Rotate.m_pEntry[2].m_pt[2] * apInVerts[i].z) * aTrans.m_fScale + aTrans.m_Translate.z;
        }
        if (apOutNorms)
        {
            const NiPoint3& point = apInNorms[i];
            NiPoint3& kOut = apOutNorms[i];
            kOut.x = kRot.m_pEntry[0].m_pt[0] * point.x
                + kRot.m_pEntry[1].m_pt[0] * point.y
                + kRot.m_pEntry[2].m_pt[0] * point.z;
            kOut.y = kRot.m_pEntry[0].m_pt[1] * point.x
                + kRot.m_pEntry[1].m_pt[1] * point.y
                + kRot.m_pEntry[2].m_pt[1] * point.z;
            apOutNorms[i].z = kRot.m_pEntry[0].m_pt[2] * apInNorms[i].x
                + kRot.m_pEntry[1].m_pt[2] * apInNorms[i].y
                + kRot.m_pEntry[2].m_pt[2] * apInNorms[i].z;
        }
    }
}
}   // namespace f4m_141c95150

// @f4 0x141c952f0
namespace f4m_141c952f0 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

extern char DAT_145edb530[];

// src: CRT import (strcpy_s); copies the text into the first global MAX_PATH buffer. Name unknown.
int FUN_141c952f0(const char* text)
{
    return strcpy_s(DAT_145edb530, 0x104, text);
}
}   // namespace f4m_141c952f0

// @f4 0x141c95310
namespace f4m_141c95310 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

extern char DAT_145edb640[];

// src: CRT import (strcpy_s); copies the text into the second global MAX_PATH buffer. Name unknown.
int FUN_141c95310(const char* text)
{
    return strcpy_s(DAT_145edb640, 0x104, text);
}
}   // namespace f4m_141c95310

// @f4 0x141c95330
namespace f4m_141c95330 {
void* FUN_141c95330(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141c95330

// @f4 0x141c95340
namespace f4m_141c95340 {
class DispatchInterface141c95340_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_145c08f18[];

uint32_t FUN_141c95340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    if (value2 != 0) {
        return 0;
    }
    if (arg2 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141c95340_24*>(arg2)->Invoke();
    if (callResult1 != reinterpret_cast<uintptr_t>(DAT_145c08f18)) {
        return 0;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value5) = arg2;
    return 0;
}
}   // namespace f4m_141c95340

// @f4 0x141c953a0
namespace f4m_141c953a0 {
// The object queried for a pointer; the called entry is vtable slot 18.
// src: reasoned name
class QuerySource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void* Query();
};

// Holds the flag byte the query result is stored into.  src: reasoned name
struct FlagHolder {
    uint8_t* m_flag;  // +0x00
};

// Stores whether the query returned anything and returns the stored flag.
// src: reasoned name
bool StoreQueryResult(FlagHolder* self, QuerySource* source)
{
    *self->m_flag = source->Query() != NULL;
    return *self->m_flag != 0;
}
}   // namespace f4m_141c953a0

// @f4 0x141c95860
namespace f4m_141c95860 {
struct Object {
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
};

int FUN_141c95860(Object* self, uint8_t** arg);

int FUN_141c95860(Object* self, uint8_t** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (self) {
        **arg = (self->v18() != 0);
        result = (**arg != 0);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = self->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = FUN_141c95860(child, arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141c95860

// @f4 0x141c95920
namespace f4m_141c95920 {
struct NiRTTI;
extern const NiRTTI DAT_145c08f18;

namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
} // namespace BSVisit

class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unused18();
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject {
public:
    uint8_t pad8[0x120];
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

struct FindNodeVisitor {
    NiNode** outNode;

    BSVisit::BSVisitControl operator()(NiNode* node) const {
        if (!*outNode && node->GetRTTI() == &DAT_145c08f18) {
            *outNode = node;
        }
        return BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x141c95920
BSVisit::BSVisitControl FUN_141c95920(NiAVObject* ap3D, FindNodeVisitor& visitor) {
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    if (ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            result = visitor(node);
            uint32_t count = node->m_usSize;
            for (uint32_t i = 0; i < count && result != BSVisit::kStop; ++i) {
                NiAVObject* child = node->m_pBase[i];
                if (child) {
                    result = FUN_141c95920(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141c95920

// @f4 0x141c95a10
namespace f4m_141c95a10 {
extern const __m128 DAT_142c48f50;

struct MatrixRows
{
    __m128 x;
    __m128 y;
    __m128 z;
};

void FUN_141c95a10(const __m128& x, const __m128& y, const __m128& z,
    MatrixRows& rows)
{
    const __m128 colX = _mm_load_ps(x.m128_f32);
    const __m128 colY = _mm_load_ps(y.m128_f32);
    const __m128 colW = _mm_load_ps(DAT_142c48f50.m128_f32);
    const __m128 colZ = _mm_load_ps(z.m128_f32);
    const __m128 xyLow = _mm_shuffle_ps(colX, colY, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(colX, colY, 0xee);
    const __m128 zwLow = _mm_shuffle_ps(colZ, colW, 0x44);
    const __m128 zwHigh = _mm_shuffle_ps(colZ, colW, 0xee);
    const __m128 rowZ = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    const __m128 rowX = _mm_shuffle_ps(xyLow, zwLow, 0x88);
    const __m128 rowY = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
    _mm_store_ps(rows.x.m128_f32, rowX);
    _mm_store_ps(rows.y.m128_f32, rowY);
    _mm_store_ps(rows.z.m128_f32, rowZ);
}
}   // namespace f4m_141c95a10

// @f4 0x141c95a70
namespace f4m_141c95a70 {
extern __declspec(thread) uint64_t DAT_146a8cb20;
extern uint64_t DAT_1461ddc68;

uint64_t FUN_141c95a70()
{
    const uint64_t value241 = DAT_146a8cb20;
    if (value241 != 0) {
        return (value241 + 0x2220);
    } else {
        const uint64_t value331 = DAT_1461ddc68;
        return (value331 + 0x2220);
    }
}
}   // namespace f4m_141c95a70

// @f4 0x141c95aa0
namespace f4m_141c95aa0 {
// src: reasoned; copies a 4x4 float matrix from aligned rows into an unaligned destination. Name unknown.
void FUN_141c95aa0(float* destination, const __m128* source)
{
    _mm_storeu_ps(destination, source[0]);
    _mm_storeu_ps(destination + 4, source[1]);
    _mm_storeu_ps(destination + 8, source[2]);
    _mm_storeu_ps(destination + 12, source[3]);
}
}   // namespace f4m_141c95aa0

// @f4 0x141c95c20
namespace f4m_141c95c20 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x2c];
    Object3* m38; // +0x38
};

struct Object3
{
    uint8_t pad0[0x34];
    int m34; // +0x34
};

extern __declspec(thread) unsigned char DAT_146a8cb11;

bool FUN_141c95c20(void* __formal, Object* arpTexture)
{
    if (DAT_146a8cb11 == 0 && arpTexture->m0 != 0)
    {
        if (arpTexture->m0->m8 == 1)
        {
            if (!(arpTexture->m0->m38 != 0 && arpTexture->m0->m38->m34 != 1))
            {
                goto L_40;
            }
        }
        return false;
    }
    L_40: ;
    return true;
}
}   // namespace f4m_141c95c20

// @f4 0x141c95d10
namespace f4m_141c95d10 {
void* FUN_141b7cd40(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* FUN_141c95d10(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = FUN_141b7cd40(apThis, 0x104, apName, "textures\\");
	return apThis;
}
}   // namespace f4m_141c95d10

// @f4 0x141c95d50
namespace f4m_141c95d50 {
// Does nothing (an empty override or callback).
void FUN_141c95d50()
{
}
}   // namespace f4m_141c95d50

// @f4 0x141c95e90
namespace f4m_141c95e90 {
extern __declspec(thread) uint8_t DAT_146a8cb11;

// src: reasoned name from the thread-local allocation context override.
struct ScopedAllocationContext {
    uint32_t previous;

    void Enter(uint32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

namespace BSResource {
    class IEntryDB;
    struct EntryBase;
    bool UnregisterDBExtension(uint32_t extensionID, IEntryDB*& database); // src: PC_PDB_2019 0x141b7d3d0

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* entry); // src: PC_PDB_2019 0x141b6e100
    };
}

// src: PC_PDB_2019 0x14036d3e0 for the type, reasoned names for the extension registrations.
namespace BSTextureDB {
    struct ExtensionRegistration {
        uint32_t baseID;
        uint32_t extensionID;
        uint32_t fallbackID;
    };

    struct TextureIDs {
        ExtensionRegistration dds;
        ExtensionRegistration tga;
        ExtensionRegistration bgsm;
    };

    void KillSDM();
}

// src: PC_PDB_2019 0x14036d3e0
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: reasoned names from entry queue and cache shutdown.
struct TextureEntryQueue {
    BSResource::EntryBase* head;
    BSResource::EntryBase* tail;
    uint64_t count;

    void FUN_1400f06c0(BSResource::EntryBase* entry);
};

struct TextureEntryBucketQueue {
    enum { BucketCount = 64 };
    TextureEntryQueue queues[BucketCount];
    uint32_t current;

    TextureEntryQueue& BucketAtOffset(int32_t offset)
    {
        const uint32_t absoluteIndex = current + (BucketCount + offset);
        const uint32_t cycleStart = absoluteIndex & ~(BucketCount - 1u);
        return queues[absoluteIndex ^ cycleStart];
    }
};

struct TextureEntryStore;

struct ReleaseQueuedEntries {
    TextureEntryStore* store;
};

struct FindReleasableEntry {
    bool* found;
    BSResource::EntryBase** entry;
};

class _141c98c00_Lock {
public:
    void WithReadLock_141c98c00(void* callback);
};

void FUN_141c98d80(TextureEntryBucketQueue* queue, ReleaseQueuedEntries* callback);

struct TextureEntryStore {
    std::aligned_storage<0x80, 8>::type entryPool;
    _141c98c00_Lock cacheLock;
    std::aligned_storage<0x22578, 8>::type cacheStorage;
    TextureEntryBucketQueue releaseQueue;
};

class TextureEntryDB {
public:
    virtual ~TextureEntryDB();
    virtual void Flush();

    std::aligned_storage<0xf8, 8>::type databaseState;
    TextureEntryStore store;

    void ReleaseEntry(BSResource::EntryBase* entry)
    {
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
            store.releaseQueue.BucketAtOffset(-1).FUN_1400f06c0(entry);
        }
    }
};

class TextureDBSingletonOwner {
public:
    virtual ~TextureDBSingletonOwner();
};

extern TextureEntryDB* DAT_1458d0800;
extern TextureDBSingletonOwner* DAT_145edb748;
extern TextureDBSingletonOwner* DAT_145c0a220;

// src: PC_PDB_2019 0x141c95e90
void BSTextureDB::KillSDM()
{
    ScopedAllocationContext context;
    context.Enter(17);

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().bgsm.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().tga.extensionID, pDB);
    BSResource::UnregisterDBExtension(BSTSingletonImplicit<TextureIDs>::QInstance().dds.extensionID, pDB);

    DAT_1458d0800->Flush();
    TextureEntryDB* database = DAT_1458d0800;
    const uint8_t previousDrainMode = DAT_146a8cb11;
    DAT_146a8cb11 = 1;
    TextureEntryStore* store = &database->store;
    TextureEntryBucketQueue* releaseQueue = &store->releaseQueue;
    ReleaseQueuedEntries drain = {store};
    size_t passes = TextureEntryBucketQueue::BucketCount;
    do {
        FUN_141c98d80(releaseQueue, &drain);
    } while (--passes);
    DAT_146a8cb11 = previousDrainMode;

    bool found;
    BSResource::EntryBase* entry;
    memset(&found, 0, sizeof(found));
    FindReleasableEntry finder = {&found, &entry};
    entry = nullptr;
    DAT_1458d0800->store.cacheLock.WithReadLock_141c98c00(&finder);
    if (entry) {
        DAT_1458d0800->ReleaseEntry(entry);
    }

    if (DAT_1458d0800) {
        DAT_1458d0800->~TextureEntryDB();
        DAT_1458d0800 = nullptr;
    }

    TextureDBSingletonOwner* owner = DAT_145edb748;
    if (owner == DAT_145c0a220 && owner) {
        DAT_145c0a220 = nullptr;
    }
    delete owner;

    context.Leave();
}
}   // namespace f4m_141c95e90
