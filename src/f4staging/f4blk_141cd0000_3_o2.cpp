// src/f4staging/f4blk_141cd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd3080
namespace f4m_141cd3080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_141cd2660(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141cd3080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_141cd2660(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141cd3080

// @f4 0x141cd31d0
namespace f4m_141cd31d0 {
struct HashMap_141cd31d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141ccf6f0(HashMap_141cd31d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141cd2d90(HashMap_141cd31d0* map);

void FUN_141cd31d0(HashMap_141cd31d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ccf6f0(map, map->entries, keyHash, key, value, &result))
        FUN_141cd2d90(map);
}
}   // namespace f4m_141cd31d0

// @f4 0x141cd3300
namespace f4m_141cd3300 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);
struct QueueObject { virtual void unused0(); virtual void Release(); uint32_t refCount; uint32_t pad0; };
struct QueueEntry { QueueObject* object; char payload[0x60]; };
struct QueueBlock { char header[0x18]; QueueEntry entries[1]; };
struct QueueOwner {
    char pad0[0x08];
    QueueBlock* block;
    char pad1[0x08];
    uint32_t count;
    uint32_t pad2;
    void* workerState;
    char pad3[0x08];
    uint32_t pendingCount;
    uint32_t pad4;
    void* doneEvent;
};
void FUN_141cd3300(QueueOwner* owner)
{
    if (owner->count != 0) {
        WaitForSingleObjectEx(owner->doneEvent, 0xFFFFFFFF, 0);
        QueueBlock* block = owner->block;
        if (block) {
            uint32_t n = owner->count;
            if (n != 0) {
                uint64_t remaining = n;
                QueueEntry* entry = &block->entries[0];
                do {
                    QueueObject* object = entry->object;
                    if (object) {
                        long left = _InterlockedDecrement((long*)&object->refCount);
                        if (left == 0)
                            object->Release();
                    }
                    entry = (QueueEntry*)((char*)entry + 0x68);
                } while (--remaining);
            }
            owner->count = 0;
        }
        if (owner->workerState)
            owner->pendingCount = 0;
    }
}
}   // namespace f4m_141cd3300

// @f4 0x141cd3420
namespace f4m_141cd3420 {
struct Page
{
    unsigned char data[0x400];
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
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141cd3420() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141cd3420() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3420

// @f4 0x141cd3490
namespace f4m_141cd3490 {
struct Page
{
    unsigned char data[0x3a70];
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
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141cd3490() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141cd3490() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3490

// @f4 0x141cd3500
namespace f4m_141cd3500 {
struct Page
{
    unsigned char data[0x3a70];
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
        if (page && where >= page->data + 0x3a70 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141cd3500() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141cd3500() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141cd3500

// @f4 0x141cd3650
namespace f4m_141cd3650 {
extern bool DAT_146098fd0;
extern int DAT_146098fe0[514];
extern float DAT_1460997f0[514];
extern int FUN_141b12c80(int limit);
extern float FUN_141b12e50(float low, float high);

float FUN_141cd3650(float coordinate) {
    if (!DAT_146098fd0) {
        int i;
        for (i = 0; i < 256; ++i) {
            DAT_146098fe0[i] = i;
            DAT_1460997f0[i] = FUN_141b12e50(-1.0f, 1.0f);
        }
        while (--i) {
            int value = DAT_146098fe0[i];
            int j = FUN_141b12c80(256);
            DAT_146098fe0[i] = DAT_146098fe0[j];
            DAT_146098fe0[j] = value;
        }
        for (i = 0; i < 258; ++i) {
            DAT_146098fe0[256 + i] = DAT_146098fe0[i];
            DAT_1460997f0[256 + i] = DAT_1460997f0[i];
        }
        DAT_146098fd0 = true;
    }
    float t = coordinate + 4096.0f;
    int lattice = static_cast<int>(t);
    int left = lattice & 255;
    int right = (left + 1) & 255;
    t -= static_cast<float>(lattice);
    float a = t * DAT_1460997f0[DAT_146098fe0[left]];
    float b = (t - 1.0f) * DAT_1460997f0[DAT_146098fe0[right]];
    float cube = t*t*t;
    float fourth = cube*t;
    float blend = 6.0f*(fourth*t) - 15.0f*fourth + 10.0f*cube;
    return a + blend*(b-a);
}
}   // namespace f4m_141cd3650

// @f4 0x141cd3920
namespace f4m_141cd3920 {
// src: PC_PDB_2019 0x141cd3920 (function name)
// src: PDB 1.10.155 (parameter names, the local kES, the Eigen class with its members and methods)

namespace SinglePrecision
{

// A symmetric 3x3 eigen solver: the matrix goes in mElement, the eigenvectors come back in its columns.
class Eigen
{
public:
    // eigenvalues in decreasing order, so the last column holds the vector of the smallest one
    void DecrSortEigenStuff()
    {
        Tridiagonal();
        QLAlgorithm();
        DecreasingSort();
    }

    void Tridiagonal();
    bool QLAlgorithm();
    void DecreasingSort();
    void GuaranteeRotation();

    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;
};

} // namespace SinglePrecision

// Fits a plane to vcount points (vstride bytes apart), each weighted by an optional float (wstride bytes apart,
// 1 when weights is null): the plane passes through the weighted mean and its normal is the direction of least
// spread, the eigenvector of the smallest eigenvalue of the weighted covariance. plane receives the normal and the
// constant (n . p + d = 0). It reports false even though the plane is written, as the game's code does.
bool getBestFitPlane(unsigned int vcount, const float* points, unsigned int vstride, const float* weights,
                     unsigned int wstride, float* plane)
{
    float originX = 0;
    float originY = 0;
    float originZ = 0;
    float weightTotal = 0;

    const char* source = (const char*)points;
    const char* weightSource = (const char*)weights;
    for (unsigned int i = 0; i < vcount; i++)
    {
        const float* point = (const float*)source;
        float weight = 1;
        if (weightSource)
        {
            weight = *(const float*)weightSource;
            weightSource += wstride;
        }
        originX += point[0] * weight;
        originY += point[1] * weight;
        originZ += point[2] * weight;
        weightTotal += weight;
        source += vstride;
    }

    float reciprocal = 1.0f / weightTotal;
    originX *= reciprocal;
    originY *= reciprocal;
    originZ *= reciprocal;

    float sumXX = 0;
    float sumXY = 0;
    float sumXZ = 0;
    float sumYY = 0;
    float sumYZ = 0;
    float sumZZ = 0;

    source = (const char*)points;
    weightSource = (const char*)weights;
    for (unsigned int i = 0; i < vcount; i++)
    {
        const float* point = (const float*)source;
        float weight = 1;
        if (weightSource)
        {
            weight = *(const float*)weightSource;
            weightSource += wstride;
        }
        float diffX = weight * (point[0] - originX);
        float diffY = weight * (point[1] - originY);
        float diffZ = weight * (point[2] - originZ);
        sumXX += diffX * diffX;
        sumXY += diffX * diffY;
        sumXZ += diffX * diffZ;
        sumYY += diffY * diffY;
        sumYZ += diffY * diffZ;
        sumZZ += diffZ * diffZ;
        source += vstride;
    }

    sumXX *= reciprocal;
    sumXY *= reciprocal;
    sumXZ *= reciprocal;
    sumYY *= reciprocal;
    sumYZ *= reciprocal;
    sumZZ *= reciprocal;

    SinglePrecision::Eigen kES;
    kES.mElement[0][0] = sumXX;
    kES.mElement[0][1] = sumXY;
    kES.mElement[0][2] = sumXZ;
    kES.mElement[1][0] = sumXY;
    kES.mElement[1][1] = sumYY;
    kES.mElement[1][2] = sumYZ;
    kES.mElement[2][0] = sumXZ;
    kES.mElement[2][1] = sumYZ;
    kES.mElement[2][2] = sumZZ;
    kES.DecrSortEigenStuff();

    float normalX = kES.mElement[0][2];
    float normalY = kES.mElement[1][2];
    float normalZ = kES.mElement[2][2];
    plane[0] = normalX;
    plane[1] = normalY;
    plane[2] = normalZ;
    plane[3] = -(normalX * originX + normalY * originY + normalZ * originZ);
    return false;
}
}   // namespace f4m_141cd3920

// @f4 0x141cd3f20
namespace f4m_141cd3f20 {
struct Transform_141cd3f20
{
    float a;                // 0x00
    char pad04[8];
    float b;                // 0x0c
    char pad10[8];
    float c;                // 0x18
    char pad1c[0x20];
    uint8_t keepSign;       // 0x3c
};

void FUN_141cd4530(Transform_141cd3f20* self);
void FUN_141cd4150(Transform_141cd3f20* self);
void FUN_141cd3f80(Transform_141cd3f20* self);

void FUN_141cd3f20(Transform_141cd3f20* self)
{
    FUN_141cd4530(self);
    FUN_141cd4150(self);
    FUN_141cd3f80(self);
    if (!self->keepSign)
    {
        self->a = -self->a;
        self->b = -self->b;
        self->c = -self->c;
    }
}
}   // namespace f4m_141cd3f20

// @f4 0x141cd3f80
namespace f4m_141cd3f80 {
namespace SinglePrecision {

class Eigen {
public:
    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;

    void DecreasingSort();
};

// src: PC_PDB_2019 0x141cd3f80
void Eigen::DecreasingSort()
{
    for (int i0 = 0; i0 <= 3 - 2; i0++) {
        int i1 = i0;
        float fMax = m_afDiag[i1];
        int i2;
        for (i2 = i0 + 1; i2 < 3; i2++) {
            if (m_afDiag[i2] > fMax) {
                i1 = i2;
                fMax = m_afDiag[i1];
            }
        }
        if (i1 != i0) {
            m_afDiag[i1] = m_afDiag[i0];
            m_afDiag[i0] = fMax;
            for (i2 = 0; i2 < 3; i2++) {
                float fTmp = mElement[i2][i0];
                mElement[i2][i0] = mElement[i2][i1];
                mElement[i2][i1] = fTmp;
                m_bIsRotation = !m_bIsRotation;
            }
        }
    }
}

}
}   // namespace f4m_141cd3f80
