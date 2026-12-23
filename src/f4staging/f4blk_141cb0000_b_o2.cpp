// src/f4staging/f4blk_141cb0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141cbb190
namespace f4m_141cbb190 {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveTreePage {
    TreeKey keys[204];
    ArchiveTreePage* children[205];
    unsigned char reserved[4];
    unsigned count;
    
};
typedef ArchiveTreePage TreePage;

extern void FUN_141cba300(TreePage*, unsigned first, unsigned last);
extern void FUN_141b7ba90(TreePage*, unsigned first, unsigned last);
extern void FUN_141b79580(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* FUN_141cbb190(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 102) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        FUN_141cba300(right, 0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 102) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        FUN_141b7ba90(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        FUN_141cba300(page, index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        FUN_141b79580(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        FUN_141b79580(left, dest, page, 0, index);
        FUN_141b79580(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace f4m_141cbb190

// @f4 0x141cbb4c0
namespace f4m_141cbb4c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_141b586a0(void*);

void FUN_141cbb4c0(Object* apArg1)
{
    FUN_141b586a0(&apArg1->m10);
}
}   // namespace f4m_141cbb4c0

// @f4 0x141cbb4d0
namespace f4m_141cbb4d0 {
struct Object;

struct Object
{
	char pad00[0x98d98];
	unsigned __int64 u98d98;
};

unsigned __int64 FUN_141cb0d60(unsigned __int64);
void FUN_141cb9310(unsigned __int64);

void FUN_141cbb4d0(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u98d98)
	{
	unsigned __int64 r0 = FUN_141cb0d60(auiArg1);
	apThis->u98d98 = r0;
	}
	FUN_141cb9310(auiArg1);
}
}   // namespace f4m_141cbb4d0

// @f4 0x141cbb510
namespace f4m_141cbb510 {
class NiTexture;
template<class T> class NiPointer;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
    enum ErrorCode { kNone, kNotExist };
    struct FileID { unsigned int uiFile, uiExt; };
    struct ID : FileID { unsigned int uiDir; };
    struct EntryBase {
        ID NameID;
        long Ctrl;
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase*);
    };
    template<class T, class Args> class Entry : public EntryBase {};
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class E, class DB> class RHandleType {
    public:
        E* pEntry;
    };
    template<class E> class EntryQueue {
    public:
        void Push(E*);
        char pad[24];
    };
}
static __forceinline bool Pending_141cbb510(const void* owner, BSResource::EntryBase* e)
{
    if (!owner) return false;
    unsigned int s = (unsigned int)e->Ctrl & 0x70000000u;
    if (s == 0x20000000u || s == 0x10000000u) return true;
    return false;
}

namespace BSTextureStreamer {
    typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
    struct TextureEscalateRequest { TextureHandle handle; };
}

namespace BSResource {
    template<> class EntryDB<BSTextureDB::DBTraits> {
    public:
        char pad[0x22700];
        EntryQueue<BSTextureStreamer::TextureEntry> releaseQueues[64];
        volatile uint32_t releaseCount;
    };
}
extern BSTextureStreamer::TextureDB* DAT_1458d0800;

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T*);
        char pad[0x400];
    };
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        PtrMultiProdCons<T, 2 * N, M> used;
        PtrMultiProdCons<T, 2 * N, M> free;
    };
}

struct RingQueue_141cb8160;
void* RingQueuePop_141cb8160(RingQueue_141cb8160*);

class BSEventFlag {
public:
    HANDLE hEvent;
};

namespace BSTextureStreamer {
    class Manager {
    public:
        BSResource::ErrorCode WaitForStreamedHandle(const TextureHandle& arHandle);
        char pad0[0x98580];
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        char pad1[0x98da0 - 0x98d80];
        BSEventFlag HasWork;
        BSEventFlag AnyTextureComplete;
        char pad2[0x99a50 - 0x98db0];
        bool bRun;
    };
}

// src: PC_PDB_2019 0x141cbb510
BSResource::ErrorCode BSTextureStreamer::Manager::WaitForStreamedHandle(const TextureHandle& arHandle)
{
    bool escalated = false;
    while (true) {
        if (!Pending_141cbb510(arHandle.pEntry, arHandle.pEntry)) break;
        if (!escalated) {
            TextureEscalateRequest* request = static_cast<TextureEscalateRequest*>(
                RingQueuePop_141cb8160(reinterpret_cast<RingQueue_141cb8160*>(&EscalateQueue.free)));
            escalated = request != 0;
            if (escalated) {
                TextureEntry* entry = arHandle.pEntry;
                _InterlockedIncrement(&entry->Ctrl);
                TextureEntry* old = request->handle.pEntry;
                if (entry != old) {
                    request->handle.pEntry = entry;
                    if (old) {
                        TextureDB* db = DAT_1458d0800;
                        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old)) {
                            unsigned int i = db->releaseCount + 0x3f;
                            db->releaseQueues[i & 0x3f].Push(old);
                        }
                    }
                }
                EscalateQueue.used.Add(request);
                SetEvent(HasWork.hEvent);
            }
        }
        if (bRun) {
            SetEvent(HasWork.hEvent);
            WaitForSingleObjectEx(AnyTextureComplete.hEvent, 16u, FALSE);
        }
    }
    bool missing = false;
    if (arHandle.pEntry) {
        unsigned int state = 0x70000000 & arHandle.pEntry->Ctrl;
        missing = state == 0x50000000 || state == 0;
    }
    return missing ? BSResource::kNotExist : BSResource::kNone;
}
}   // namespace f4m_141cbb510

// @f4 0x141cbb6a0
namespace f4m_141cbb6a0 {
struct Page
{
    unsigned char data[0x22000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x22000 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141cbb6a0() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141cbb6a0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cbb6a0

// @f4 0x141cbb780
namespace f4m_141cbb780 {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void FUN_141cbb780(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace f4m_141cbb780

// @f4 0x141cbb7c0
namespace f4m_141cbb7c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b13f70(void*, uint32_t, uint32_t);

void FUN_141cbb7c0(void*, uint32_t value2, uint32_t value3)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), value2 * value3, 8);
}
}   // namespace f4m_141cbb7c0

// @f4 0x141cbb820
namespace f4m_141cbb820 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_141cbb820(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_141cbb820

// @f4 0x141cbb870
namespace f4m_141cbb870 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void FUN_141b0f450(int* state);
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142e2f118[];

class NiCloningProcess;

class BSWindModifier
{
public:
    const void* const* vtable;
    void* unk08;
    void* name;
    uint32_t order;
    uint32_t unk1c;
    void* target;
    bool active;
    uint32_t unk2c;
    float strength;

    BSWindModifier* FUN_141c65180();
    void FUN_141c64e00(BSWindModifier* clone, NiCloningProcess& process);

    void CopyMembers(BSWindModifier* clone, NiCloningProcess& process)
    {
        FUN_141c64e00(clone, process);
        clone->strength = strength;
    }

    BSWindModifier* CreateClone(NiCloningProcess& process);
};

// src: RTTI (BSWindModifier vtable, slot 26 = NiObject::CreateClone)
// Clones the wind modifier: builds a new one and copies the base modifier data and the strength.
BSWindModifier* BSWindModifier::CreateClone(NiCloningProcess& process)
{
    if (DAT_1438cce00 != 2)
        DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
    BSWindModifier* clone;
    void* memory = DAT_1438cc980.Allocate(0x38, 0, false);
    if (memory)
    {
        clone = static_cast<BSWindModifier*>(memory);
        clone->FUN_141c65180();
        clone->strength = 1.0f;
        clone->vtable = DAT_142e2f118;
        clone->order = 0xfa0;
    }
    else
    {
        clone = 0;
    }
    CopyMembers(clone, process);
    return clone;
}
}   // namespace f4m_141cbb870

// @f4 0x141cbb910
namespace f4m_141cbb910 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned int u30;
};

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
};

void FUN_141c64e00();

void FUN_141cbb910(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	unsigned int v0 = apThis->u30;
	apArg1->u30 = v0;
}
}   // namespace f4m_141cbb910

// @f4 0x141cbb940
namespace f4m_141cbb940 {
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

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void FUN_141cbb940(File* file);
};

void FUN_141c64e40(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141cbb940(File* file)
{
    FUN_141c64e40(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cbb940

// @f4 0x141cbb990
namespace f4m_141cbb990 {
void FUN_141c64ee0();

void FUN_141cbb990(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141cbb990

// @f4 0x141cbb9a0
namespace f4m_141cbb9a0 {
void FUN_141c64f10();

void FUN_141cbb9a0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141cbb9a0

// @f4 0x141cbb9b0
namespace f4m_141cbb9b0 {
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

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void FUN_141cbb9b0(File* file);
};

void FUN_141c64f60(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141cbb9b0(File* file)
{
    FUN_141c64f60(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cbb9b0

// @f4 0x141cbba50
namespace f4m_141cbba50 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x14];
	unsigned int u30;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e2f118[];
void FUN_141b0f450(void*, void*);
void FUN_141c65180(Result1*);

Result1* FUN_141cbba50()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x38, 0, false));
	if (r1)
	{
	FUN_141c65180(r1);
	r1->u30 = 0x3f800000;
	r1->pVtable = DAT_142e2f118;
	r1->u18 = 0xfa0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141cbba50

// @f4 0x141cbbad0
namespace f4m_141cbbad0 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x14];
	unsigned int u30;
};
extern void* DAT_142e2f118[];
void FUN_141c65180(Object* apThis);

Object* FUN_141cbbad0(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e2f118;
	apThis->u30 = 0x3f800000;
	apThis->u18 = 0xfa0;
	return apThis;
}
}   // namespace f4m_141cbbad0

// @f4 0x141cbbb10
namespace f4m_141cbbb10 {
// A point or direction in space.  src: Gamebryo naming
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

float FUN_142936c80(float angle);
float FUN_142936c7a(float angle);

// The wind: its direction scaled by its strength.
extern NiPoint3 DAT_146098bf0;
// The height component used for the wind direction.
extern float DAT_145c08da8;

// Sets the wind from a speed and a compass angle in radians.
void FUN_141cbbb10(float speed, float angle)
{
    float strength = speed * 100.0f;
    float y = FUN_142936c80(angle);
    float x = FUN_142936c7a(angle);
    DAT_146098bf0 = NiPoint3(x, y, DAT_145c08da8) * strength;
}
}   // namespace f4m_141cbbb10

// @f4 0x141cbbba0
namespace f4m_141cbbba0 {
// src: reasoned layout. One particle of a particle system (32 bytes).
struct ParticleRecord {
    NiPoint3 position;  // 00
    float unk0C;
    float unk10;
    float birthTime;    // 14
    float unk18;
    float unk1C;
};

// src: reasoned layout. The particle data a modifier updates.
struct ParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;       // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    ParticleRecord* particles;  // 90
};

extern float DAT_146098bf0;  // the wind direction: x
extern float DAT_146098bf4;  // y
extern float DAT_146098bf8;  // z

// src: RTTI (.?AVBSWindModifier@@); fields from this function
class BSWindModifier {
public:
    virtual ~BSWindModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float strength;  // 30
};

// src: RTTI (slot 40 of BSWindModifier's vtable) and a reasoned name. Pushes every active particle along the wind by
// its age times the modifier's strength.
bool Update(BSWindModifier* modifier, float time, ParticleData* data)
{
    uint16_t count = data->activeCount;
    if (count) {
        ParticleRecord* particle = data->particles;
        uint32_t i = count;
        while (i) {
            --i;
            float age = time - particle->birthTime;
            float push = (age >= 0.0f ? age : 0.0f) * modifier->strength;
            float wx = DAT_146098bf0 * push;
            float wy = DAT_146098bf4 * push;
            float wz = DAT_146098bf8 * push;
            NiPoint3 moved = { wx + particle->position.x, wy + particle->position.y, wz + particle->position.z };
            particle->position = moved;
            ++particle;
        }
    }
    return true;
}
}   // namespace f4m_141cbbba0

// @f4 0x141cbbc30
namespace f4m_141cbbc30 {
void FUN_141cbba50();

void FUN_141cbbc30(void)
{
    FUN_141cbba50();
    return;
}
}   // namespace f4m_141cbbc30

// @f4 0x141cbbc40
namespace f4m_141cbbc40 {
void FUN_141c65250();

void FUN_141cbbc40(void)
{
    FUN_141c65250();
    return;
}
}   // namespace f4m_141cbbc40

// @f4 0x141cbbc50
namespace f4m_141cbbc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141cbbc50(void* apArg1, int apArg2)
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
}   // namespace f4m_141cbbc50

// @f4 0x141cbbcb0
namespace f4m_141cbbcb0 {
struct NiRTTI;
extern const NiRTTI DAT_146098be0;

class BSWindModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWindModifier::GetRTTI() const
{
    return &DAT_146098be0;
}
}   // namespace f4m_141cbbcb0

// @f4 0x141cbbcc0
namespace f4m_141cbbcc0 {
struct Self141cbbcc0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
float FUN_141cbbcc0(Self141cbbcc0* self)
{
    return self->value;
}
}   // namespace f4m_141cbbcc0

// @f4 0x141cbbcd0
namespace f4m_141cbbcd0 {
struct Self141cbbcd0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - float accessor at offset 0x30
void FUN_141cbbcd0(Self141cbbcd0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_141cbbcd0

// @f4 0x141cbbd80
namespace f4m_141cbbd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    uint8_t pad20[0x8];
    int m28;
    uint8_t pad2c[0x4];
    Object4* m30;
    uint8_t pad38[0x8];
    unsigned char m40;
    uint8_t pad41[0x27];
    unsigned char m68;
    uint8_t pad69[0xd7];
    int m140;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e2f298[];
void FUN_141b111f0(void*);
void FUN_141cbbfd0(void*);
void FUN_141cbdf20(void*);
void FUN_141cbdfe0(void*);
void FUN_141cf08a0(void*);

void FUN_141cbbd80(Object* apArg1)
{
    Object* thisPtr = apArg1;
    void* vt0 = DAT_142e2f298;
    thisPtr->m0 = vt0;
    FUN_141cbbfd0(thisPtr);
    Object2* value10 = (Object2*)thisPtr->m18;
    if (value10 != 0)
    {
        Object2* value8 = value10;
        if (thisPtr->m28 != 0)
        {
            uint64_t count = (uint32_t)thisPtr->m28;
            do
            {
                Object3* ptr = value8->m0;
                if (ptr != 0)
                {
                    long refCount = _InterlockedDecrement((long*)&ptr->m8);
                    if (refCount == 0)
                    {
                        ptr->vf1();
                    }
                }
                value8 = (Object2*)((uint8_t*)value8 + 8);
                --count;
            } while (count != 0);
        }
        FUN_141b111f0(&thisPtr->m18);
        thisPtr->m28 = 0;
    }
    Object4* root = thisPtr->m30;
    if (root != 0)
    {
        thisPtr->m30 = 0;
        long refCount = _InterlockedDecrement((long*)&root->m8);
        if (refCount == 0)
        {
            root->vf1();
        }
    }
    thisPtr->m10 = 0;
    thisPtr->m140 = 0;
    FUN_141cf08a0(&thisPtr->m68);
    FUN_141cbdfe0(&thisPtr->m40);
    Object4* root2 = thisPtr->m30;
    if (root2 != 0)
    {
        long refCount = _InterlockedDecrement((long*)&root2->m8);
        if (refCount == 0)
        {
            root2->vf1();
        }
    }
    FUN_141cbdf20(&thisPtr->m18);
    void* vt1 = DAT_142c4cc38;
    thisPtr->m0 = vt1;
    _InterlockedDecrement((long*)&DAT_145c08e70);
}
}   // namespace f4m_141cbbd80

// @f4 0x141cbbe70
namespace f4m_141cbbe70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void FUN_141cbbe70(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_141cbbe70(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141cbbe70

// @f4 0x141cbbeb0
namespace f4m_141cbbeb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

class BSMultiBoundRoom;

class BSPortalGraphEntry
{
public:
    void ResetRoomAccumList();

    char pad00[0x18];
    NiRefObject** roomData;       // 0x18
    uint32_t roomCapacity;        // 0x20
    uint32_t pad24;
    uint32_t roomCount;           // 0x28
};

// src: PC_PDB_2019 0x141cbbeb0
void BSPortalGraphEntry::ResetRoomAccumList()
{
    NiRefObject** data = roomData;
    if (data)
    {
        uint32_t size = roomCount;
        if (size != 0)
        {
            uint64_t count = size;
            NiRefObject** it = data;
            do
            {
                NiRefObject* room = *it;
                if (room && AtomicDecrement(&room->refCount) == 0)
                    room->DeleteThis();
                ++it;
            } while (--count != 0);
        }
        roomCount = 0;
    }
}
}   // namespace f4m_141cbbeb0

// @f4 0x141cbbf10
namespace f4m_141cbbf10 {
extern void* DAT_142c4a948;
extern unsigned int FUN_141b10d80(void* array, void* functor, unsigned int capacity, unsigned int elemSize);

class BSMultiBoundRoom {
public:
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct RoomArray {
    void* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

class BSPortalGraphEntry {
    char pad0[0x18];
    RoomArray lMultiBoundRoomAccumList;
public:
    void AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw();
};

static inline void incRef(BSMultiBoundRoom* p) throw()
{
    if (p) _InterlockedIncrement(&p->m_uiRefCount);
}

static inline void decRef(BSMultiBoundRoom* p) throw()
{
    if (p) {
        long count0 = _InterlockedDecrement(&p->m_uiRefCount);
        if (count0 == 0)
            p->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141cbbf10
void BSPortalGraphEntry::AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw()
{
    RoomArray* arr = &lMultiBoundRoomAccumList;
    unsigned int n = arr->size;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;

    if (n != 0) {
        do {
            if (found != 0xffffffff) break;
            BSMultiBoundRoom** p = (BSMultiBoundRoom**)arr->data;
            if (p[i] == apRoom) found = i;
            ++i;
        } while (i < n);
        if (found != 0xffffffff) return;
    }

    incRef(apRoom);

    void* functor[2];
    functor[0] = &DAT_142c4a948;
    functor[1] = arr;
    unsigned int idx = FUN_141b10d80((char*)arr + 0x10, functor, arr->capacity, 8);
    BSMultiBoundRoom** slot = (BSMultiBoundRoom**)arr->data + idx;
    if (slot) {
        *slot = apRoom;
        incRef(apRoom);
        *slot = apRoom;
    }
    decRef(apRoom);
}
}   // namespace f4m_141cbbf10

// @f4 0x141cbbfd0
namespace f4m_141cbbfd0 {
extern "C" unsigned char DAT_146098c08[];
extern "C" long _InterlockedDecrement(volatile long* value);

void FUN_141b109b0(void* lock);    // BSReadWriteLock::LockForWrite
void FUN_141b10c00(void* lock);    // BSReadWriteLock::UnlockWrite
void FUN_141cf0a50(void* frustum); // BSCompoundFrustum::Free

struct BSCompoundFrustum;

// Entry of the visibility scatter table: key, value, then the collision link.
struct VisibilityEntry
{
    const void* pKey;
    BSCompoundFrustum* pValue;
    VisibilityEntry* pNext;
};

struct VisibilityMap
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    VisibilityEntry* pTerminator;
    char gap18;
    char reserved[7];
    VisibilityEntry* pTable;
};

struct BSMultiBoundRoom
{
    void** pVtable;
    volatile long m_uiRefCount;
};

struct RoomPointer
{
    BSMultiBoundRoom* m_pObject;
};

struct BSPortalGraphEntry
{
    char base[0x30];
    RoomPointer spMultiBoundRoomRoot;
    char gap38[0x04];
    VisibilityMap kVisibilityMap;
};

// BSPortalGraphEntry::ClearVisibility  // src: PDB 1.10.155
void FUN_141cbbfd0(BSPortalGraphEntry* entry)
{
    int count;
    BSMultiBoundRoom* room;
    VisibilityEntry** p_pNext;
    VisibilityEntry* pTable = nullptr;
    int uiSize;

    FUN_141b109b0(DAT_146098c08);

    pTable = entry->kVisibilityMap.pTable;
    if (pTable != nullptr)
    {
        uiSize = entry->kVisibilityMap.uiSize;
        if (uiSize != 0)
        {
            p_pNext = &pTable->pNext;
            do
            {
                --uiSize;
                if (*p_pNext != nullptr)
                {
                    FUN_141cf0a50(*(BSCompoundFrustum**)(p_pNext - 1));
                    *p_pNext = nullptr;
                }
                p_pNext += 3;
            } while (uiSize != 0);
        }
    }
    else
    {
        entry->kVisibilityMap.uiSize = 0;
    }

    count = entry->kVisibilityMap.uiSize;
    entry->kVisibilityMap.uiFree = count;
    entry->kVisibilityMap.uiLastFree = count;
    FUN_141b10c00(DAT_146098c08);

    room = entry->spMultiBoundRoomRoot.m_pObject;
    if (room != nullptr)
    {
        entry->spMultiBoundRoomRoot.m_pObject = nullptr;
        long remaining = _InterlockedDecrement(&room->m_uiRefCount);
        if (remaining == 0)
        {
            void** vtable = (void**)room->pVtable;
            ((void(__fastcall*)(BSMultiBoundRoom*))vtable[1])(room);
        }
    }
}
}   // namespace f4m_141cbbfd0
