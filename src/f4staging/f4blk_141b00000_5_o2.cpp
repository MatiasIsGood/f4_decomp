// src/f4staging/f4blk_141b00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xapobase.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141b05090
namespace f4m_141b05090 {
namespace
{
// src: RTTI
class BSStateVariableFilter_XAPO : public CXAPOBase
{
public:
    virtual void Process(unsigned int auiInputParamCount,
                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                         unsigned int auiOutputParamCount,
                         XAPO_PROCESS_BUFFER_PARAMETERS* apOutputParams,
                         int abIsEnabled);

private:
    // src: reasoned from the per-channel state-variable filter and its coefficients.
    float lowPass[8];
    float bandPass[8];
    float sampleRate;
    float frequencyCoefficient;
    float damping;
    unsigned int channelCount;
    int outputMode;
};

// src: PC_PDB_2019 0x141b05090
void BSStateVariableFilter_XAPO::Process(unsigned int auiInputParamCount,
                                         const XAPO_PROCESS_BUFFER_PARAMETERS* apInputParams,
                                         unsigned int,
                                         XAPO_PROCESS_BUFFER_PARAMETERS*,
                                         int abIsEnabled)
{
    if (abIsEnabled == 0 || auiInputParamCount == 0 || apInputParams == nullptr
        || apInputParams->BufferFlags != XAPO_BUFFER_VALID)
        return;

    float* pBuffer = static_cast<float*>(apInputParams->pBuffer);
    float fpassOutputA[4];

    for (unsigned int frame = 0; frame < apInputParams->ValidFrameCount; frame++)
    {
        for (unsigned int i = 0; i < channelCount; i++)
        {
            const float fInput = *pBuffer++;
            const float residual = fInput - lowPass[i];
            const float dampedBand = bandPass[i] * damping;
            const float highPassOutput = residual - dampedBand;
            fpassOutputA[0] = highPassOutput;
            // Q14: Retain the order of state updates and response calculations.
            const float fBandpassOutput = frequencyCoefficient * highPassOutput + bandPass[i];
            const float lowPassOutput = frequencyCoefficient * fBandpassOutput + lowPass[i];
            fpassOutputA[2] = fBandpassOutput;
            fpassOutputA[3] = lowPassOutput + highPassOutput;
            bandPass[i] = fBandpassOutput;
            lowPass[i] = lowPassOutput;
            fpassOutputA[1] = lowPassOutput;
            *(pBuffer - 1) = fpassOutputA[outputMode];
        }
    }
}
}
}   // namespace f4m_141b05090

// @f4 0x141b052a0
namespace f4m_141b052a0 {
// src: PC_PDB_2019 0x141b052a0
namespace
{
// Cache entry of BSCXAPOCache<BSOverdrive_XAPO,16>: an XAPO effect object with a
// COM-style reference count at 0x2c and the overdrive gain/threshold settings at
// 0x30..0x48 (total size 0x50).
struct BSOverdrive_XAPO
{
    virtual void vf00();
    virtual int AddRef();
    virtual void Release();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void ResetState();

    char gap08[0x24];
    int m_lReferenceCount;
    unsigned int uiChannelCount;
    float fInputGain;
    float fOutputGain;
    float fLowThreshold;
    float fHighThreshold;
    float fInverseThresholdDelta;
    float fThresholdRatio;
    char gap4c[4];
};

// Fixed-size pool of XAPO effects; QFreeObject hands out a slot whose reference
// count is one, raising it for the caller, or allocates a fresh effect.
template <class T, unsigned int N>
struct BSCXAPOCache
{
    T ObjectCacheA[N];

    T* QFreeObject();
};
}

extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_143843050[];
extern unsigned char DAT_142e0a308[];

void FUN_141b0f450(void* cbuffer, unsigned int* initFence);
void* FUN_141b0efd0(void* cbuffer, unsigned int size, unsigned int alignment, bool zero);
void FUN_141b016c4(void* object, const void* registrationProperties);

BSOverdrive_XAPO* BSCXAPOCache<BSOverdrive_XAPO, 16>::QFreeObject()
{
    BSOverdrive_XAPO* found = 0;
    unsigned int index = 0;
    while (index < 16)
    {
        BSOverdrive_XAPO* object = &ObjectCacheA[index];
        if (object->m_lReferenceCount == 1)
        {
            if (object->AddRef() == 2)
            {
                found = object;
                object->ResetState();
            }
            else
            {
                object->Release();
            }
        }
        ++index;
        if (!found)
            continue;
        return found;
    }
    if (!found)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

        found = (BSOverdrive_XAPO*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
        if (!found)
            return found;

        FUN_141b016c4(found, DAT_143843050);
        found->uiChannelCount = 0;
        *(void**)found = DAT_142e0a308;
        found->fInputGain = 1.0f;
        found->fOutputGain = 1.0f;
        found->fLowThreshold = 0.25f;
        found->fHighThreshold = 0.75f;
        found->fInverseThresholdDelta = 2.0f;
        found->fThresholdRatio = 3.0f;
        return found;
    }
    return found;
}
}   // namespace f4m_141b052a0

// @f4 0x141b053b0
namespace f4m_141b053b0 {
struct BSCXAPOWrapperVtbl
{
    virtual void s0();
    virtual int s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
};

struct BSCXAPOWrapper : BSCXAPOWrapperVtbl
{
    uint8_t pad0[0x24];
    int m_state;
    uint8_t pad30[0x58];
};

struct BSCXAPOCache
{
    BSCXAPOWrapper m_objects[16];
};

extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b040e0(void* p);

BSCXAPOWrapper* FUN_141b053b0(BSCXAPOCache* self)
{
    BSCXAPOWrapper* p = 0;
    unsigned int i = 0;
    do
    {
        if (i >= 16)
            break;
        BSCXAPOWrapper* e = &self->m_objects[i];
        if (e->m_state == 1)
        {
            int r = e->s1();
            if (r == 2)
            {
                p = e;
                e->s17();
            }
            else
            {
                e->s2();
            }
        }
        ++i;
    } while (p == 0);

    if (p == 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x88, 0, 0);
        p = mem != 0 ? (BSCXAPOWrapper*)FUN_141b040e0(mem) : (BSCXAPOWrapper*)0;
    }
    return p;
}
}   // namespace f4m_141b053b0

// @f4 0x141b054e0
namespace f4m_141b054e0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141b054e0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141b054e0* next;
};

struct Table_FUN_141b054e0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141b054e0* entries;
};

void FUN_141b05680(Table_FUN_141b054e0* table, Entry_FUN_141b054e0* entries, unsigned int hash, Entry_FUN_141b054e0* source);

void FUN_141b054e0(Table_FUN_141b054e0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141b054e0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141b054e0* entries = (Entry_FUN_141b054e0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141b054e0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141b054e0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141b05680(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141b054e0

// @f4 0x141b055f0
namespace f4m_141b055f0 {
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Pool_141b055f0 {
    char unk0000[0x30];
    char storage[0x9600];  // 30
    char unk9630[8];
    char* next;            // 9638
    char unk9640[0xc];
    unsigned int used;     // 964c
};

// src: reasoned; clears the pool storage and resets the allocation cursor. Name unknown.
void FUN_141b055f0(Pool_141b055f0* pool)
{
    memset(pool->storage, 0, 0x9600);
    pool->next = pool->storage;
    pool->used = 0;
}
}   // namespace f4m_141b055f0

// @f4 0x141b05630
namespace f4m_141b05630 {
// Does nothing (an empty override or callback).
void FUN_141b05630()
{
}
}   // namespace f4m_141b05630

// @f4 0x141b05640
namespace f4m_141b05640 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And38And40And48And50And58And60And68(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 48) = 0;
    *reinterpret_cast<uint64_t*>(fields + 56) = 0;
    *reinterpret_cast<uint64_t*>(fields + 64) = 0;
    *reinterpret_cast<uint64_t*>(fields + 72) = 0;
    *reinterpret_cast<uint64_t*>(fields + 80) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
}
}   // namespace f4m_141b05640

// @f4 0x141b05670
namespace f4m_141b05670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141b03b80(void*);

void FUN_141b05670(Object* apArg1)
{
    FUN_141b03b80(&apArg1->m8);
}
}   // namespace f4m_141b05670

// @f4 0x141b05680
namespace f4m_141b05680 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_141b04870(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141b05680(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141b04870(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141b05680

// @f4 0x141b057d0
namespace f4m_141b057d0 {
// The sine function.  src: reasoned name
extern "C" float sinf(float aValue);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0x74];
    float m_f74;  // 0x74
};

// Stores the scaled sine of the ratio.
// src: reasoned name
void FUN_141b057d0(Self* self, float a2, float a3)
{
    self->m_f74 = sinf(a2 * 3.14159274f / a3) * 2.0f;
}
}   // namespace f4m_141b057d0

// @f4 0x141b05830
namespace f4m_141b05830 {
extern const float DAT_142dcaa74;

float FUN_141b05830(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value)) * DAT_142dcaa74;
}
}   // namespace f4m_141b05830

// @f4 0x141b05840
namespace f4m_141b05840 {
extern const float DAT_142c4b18c;

float FUN_141b05840(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value >> 8)) * DAT_142c4b18c;
}
}   // namespace f4m_141b05840

// @f4 0x141b05860
namespace f4m_141b05860 {
extern const float DAT_142e0a4e4;

float FUN_141b05860(const int* value)
{
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *value >> 12)) * DAT_142e0a4e4;
}
}   // namespace f4m_141b05860

// @f4 0x141b05880
namespace f4m_141b05880 {
// Sample reader of the integer matrix mix: packed 24 bit samples, scaled by 2^-23.
float FUN_141b05880(const void* sample)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(sample);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 8)) * 1.1920928955078125e-07f;
}
}   // namespace f4m_141b05880

// @f4 0x141b058b0
namespace f4m_141b058b0 {
// Sample reader of the integer matrix mix: 20 bit samples in packed 24 bits, scaled by 2^-19.
float FUN_141b058b0(const void* sample)
{
    const unsigned char* bytes = static_cast<const unsigned char*>(sample);
    const int value = ((((bytes[2] << 8) | bytes[1]) << 8) | bytes[0]) << 8;
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), value >> 12)) * 1.9073486328125e-06f;
}
}   // namespace f4m_141b058b0

// @f4 0x141b058e0
namespace f4m_141b058e0 {
// Sample reader of the integer matrix mix: 16 bit samples, scaled by 2^-15.
float FUN_141b058e0(const void* sample)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return _mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const short*>(sample))) * 3.0517578125e-05f;
}
}   // namespace f4m_141b058e0

// @f4 0x141b058f0
namespace f4m_141b058f0 {
// Sample reader of the integer matrix mix: unsigned 8 bit samples, centred on 128 and scaled by 2^-7.
float FUN_141b058f0(const void* sample)
{
    // Q14: the scalar conversion instruction; a plain cast to float compiles to the packed conversion
    return (_mm_cvtss_f32(_mm_cvtsi32_ss(_mm_setzero_ps(), *static_cast<const unsigned char*>(sample))) - 128.0f) * 0.0078125f;
}
}   // namespace f4m_141b058f0
