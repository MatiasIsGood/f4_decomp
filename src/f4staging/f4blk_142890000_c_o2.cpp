// src/f4staging/f4blk_142890000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14289c010
namespace f4m_14289c010 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14289c010(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c010

// @f4 0x14289c050
namespace f4m_14289c050 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14289c050(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c050

// @f4 0x14289c090
namespace f4m_14289c090 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14289c090(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14289c090

// @f4 0x14289c0d0
namespace f4m_14289c0d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289c0d0(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c0d0

// @f4 0x14289c120
namespace f4m_14289c120 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289c120(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c120

// @f4 0x14289c170
namespace f4m_14289c170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14289c170(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_14289c170

// @f4 0x14289c250
namespace f4m_14289c250 {
struct ListNode
{
    ListNode* previous;
    ListNode* next;
};

struct NodeList
{
    ListNode* head;
};

struct Object
{
    NodeList* list;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* pool, int* state);

void FUN_14289c250(Object* object)
{
    NodeList* list = object->list;
    ListNode* node = list->head;

    node->next->previous = node->previous;
    node->previous->next = node->next;
    node->next = NULL;
    node->previous = NULL;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    DAT_1438cc980.Deallocate(node, false);
}
}   // namespace f4m_14289c250

// @f4 0x14289c380
namespace f4m_14289c380 {
extern uint8_t DAT_1467330a0;

void FUN_141c9cca0();
void FUN_1427acf60();
void FUN_1427d2190();
void FUN_14281a9f0();
void FUN_142827400();
void FUN_14283ae80();
void FUN_142861d60();
void FUN_14287d710();
void FUN_142885030();
void FUN_14289c7e0();

void FUN_14289c380()
{
    if (DAT_1467330a0 != 0) {
        FUN_141c9cca0();
        FUN_1427acf60();
        FUN_14289c7e0();
        FUN_1427d2190();
        FUN_14281a9f0();
        FUN_14287d710();
        DAT_1467330a0 = 0;
        FUN_14283ae80();
        FUN_142885030();
        FUN_142827400();
        FUN_142861d60();
    }
}
}   // namespace f4m_14289c380

// @f4 0x14289c3f0
namespace f4m_14289c3f0 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14289c3f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289c3f0

// @f4 0x14289c470
namespace f4m_14289c470 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14289c470(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14289c470

// @f4 0x14289c500
namespace f4m_14289c500 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_14289c500(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_14289c500

// @f4 0x14289c520
namespace f4m_14289c520 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_14289c520(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_14289c520

// @f4 0x14289c570
namespace f4m_14289c570 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_14289c570(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_14289c570

// @f4 0x14289c590
namespace f4m_14289c590 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_14289c590(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_14289c590

// @f4 0x14289c5d0
namespace f4m_14289c5d0 {
extern unsigned char DAT_1467330b0[];
extern void* DAT_1459d96a0;
void* FUN_14285fa50(void*);

void FUN_14289c5d0()
{
    if (DAT_1459d96a0 == 0)
    {
        DAT_1459d96a0 = FUN_14285fa50(DAT_1467330b0);
    }
}
}   // namespace f4m_14289c5d0

// @f4 0x14289c600
namespace f4m_14289c600 {
extern unsigned char DAT_1467330b0[];
extern void* DAT_1459d96a0;
void* FUN_14285fa50(void*);

void FUN_14289c600()
{
    if (DAT_1459d96a0 == 0)
    {
        DAT_1459d96a0 = FUN_14285fa50(DAT_1467330b0);
    }
}
}   // namespace f4m_14289c600

// @f4 0x14289c7e0
namespace f4m_14289c7e0 {
extern unsigned __int64 DAT_1467330f0;
extern unsigned __int64 DAT_1467330d8;
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1467330e0;
extern unsigned __int64 DAT_1467330e8;
extern char DAT_1461e0900[];
void FUN_141d0f4b0(void*, unsigned __int64);
void FUN_141b0f450(void*, void*);

void FUN_14289c7e0()
{
	unsigned __int64 v0 = DAT_1467330f0;
	if (v0)
	{
	FUN_141d0f4b0(DAT_1461e0900, v0);
	DAT_1467330f0 = 0;
	}
	unsigned __int64 v1 = DAT_1467330d8;
	if (v1)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	DAT_1467330d8 = 0;
	}
	unsigned __int64 v2 = DAT_1467330e0;
	if (v2)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v2, false);
	DAT_1467330e0 = 0;
	}
	unsigned __int64 v3 = DAT_1467330e8;
	if (v3)
	{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v3, false);
	DAT_1467330e8 = 0;
	}
}
}   // namespace f4m_14289c7e0

// @f4 0x14289c8e0
namespace f4m_14289c8e0 {
// src: PC_PDB_2019 0x14289c8e0 (BSShader/Shaders/BSDFCompositeShaderEnvmapAccumulator.cpp)
// BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture: finds the envmap slot holding the texture, or claims a
// free slot, or else the least recently used one (each slot is claimed through its interlocked use counter).
// Returns 0xff when no slot could be claimed.

namespace BSGraphics
{
    class Texture;
}

// One envmap slot.  Reasoned names.
struct EnvmapSlot
{
    BSGraphics::Texture* pTexture;   // 00
    unsigned int uiUnk08;            // 08
    unsigned int uiLastUsedFrame;    // 0c
};

extern unsigned int DAT_1438cad90;   // the number of envmap slots
extern EnvmapSlot* DAT_1467330d8;    // the envmap slots
extern long* DAT_1467330e0;          // one claim counter per slot

class BSDFCompositeShaderEnvmapAccumulator
{
public:
    static unsigned int FindIndexForTexture(BSGraphics::Texture* apTexture);
};

unsigned int BSDFCompositeShaderEnvmapAccumulator::FindIndexForTexture(BSGraphics::Texture* apTexture)
{
    unsigned int uiCount = DAT_1438cad90;
    unsigned int uiOldestFrame = 0xffffffff;
    bool bFound = false;
    unsigned int uiIndex = 0xff;

    for (unsigned int i = 0; i < uiCount && !bFound; ++i) {
        BSGraphics::Texture* pTexture = DAT_1467330d8[i].pTexture;
        if (apTexture == pTexture) {
            bFound = true;
            uiIndex = i;
        } else if (pTexture == 0) {
            if (_InterlockedIncrement(&DAT_1467330e0[i]) == 1) {
                bFound = true;
                uiIndex = i;
            }
        } else if (DAT_1467330d8[i].uiLastUsedFrame < uiOldestFrame) {
            if (_InterlockedIncrement(&DAT_1467330e0[i]) == 1) {
                if (uiIndex < uiCount)
                    _InterlockedExchange(&DAT_1467330e0[uiIndex], 0);
                uiOldestFrame = DAT_1467330d8[i].uiLastUsedFrame;
                uiIndex = i;
            }
        }
    }

    return uiIndex;
}
}   // namespace f4m_14289c8e0

// @f4 0x14289c9f0
namespace f4m_14289c9f0 {
namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;
        void* pTexture2D;
        void* pUAView;
        void* pStreamData;
        void* pRequestEventToWait;
        uint16_t field28;
        uint16_t field2a;
        uint8_t field2c;
        uint8_t field2d;
        uint8_t field2e;
        uint8_t field2f;
        uint8_t pad30[8];
        uint32_t uiRefCount;
        uint32_t uiCreationFrame;
        uint8_t uiMinLOD;
        uint8_t uiDegradeLevel;
        uint8_t usDesiredDegradeLevel;
        uint8_t usFlags;
    };

    class Renderer
    {
    public:
        void IncRef(Texture* apTexture);
        static bool CheckCompatibleWithArray(Texture const* apTexture, Texture const* apOther);
    };
}

struct UsedTextureEntry
{
    BSGraphics::Texture* texture;
    uint32_t refCount;
    uint32_t creationFrame;
};

extern BSGraphics::Texture* DAT_1467330f0;
extern UsedTextureEntry* DAT_1467330d8;
extern uint32_t* DAT_1467330e8;
extern uint32_t DAT_1467330fc;
extern uint32_t DAT_1467330f8;
extern uint32_t DAT_146721bb0;
extern BSGraphics::Renderer DAT_1461e0900;

extern "C" unsigned int FUN_14289c8e0(BSGraphics::Texture* apTexture);

class BSDFCompositeShaderEnvmapAccumulator
{
public:
    static unsigned int AssignUsedTexture(BSGraphics::Texture* apTexture);
};

// src: PC_PDB_2019 0x14289c9f0
unsigned int BSDFCompositeShaderEnvmapAccumulator::AssignUsedTexture(BSGraphics::Texture* apTexture)
{
    unsigned int result = 0xff;
    if (apTexture != 0)
    {
        BSGraphics::Texture* current = DAT_1467330f0;
        unsigned int guard = 1;
        bool allowed;

        if (current != 0)
        {
            allowed = apTexture->field28 == current->field28 &&
                      apTexture->field2a == current->field2a &&
                      apTexture->field2d == current->field2d &&
                      apTexture->field2e == current->field2e &&
                      apTexture->field2c >= current->field2c;
        }
        else
        {
            unsigned int previous = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&DAT_1467330fc), static_cast<long>(guard))) + 1;
            if (previous > guard)
            {
                uint32_t index = DAT_1467330e8[0];
                UsedTextureEntry* candidateEntry = &DAT_1467330d8[index];
                BSGraphics::Texture* candidate = candidateEntry->texture;
                if (candidate != 0)
                    allowed = BSGraphics::Renderer::CheckCompatibleWithArray(apTexture, candidate);
                else
                    allowed = apTexture->field2a == 0x80;
            }
            else
            {
                allowed = apTexture->field2a == 0x80;
            }
        }

        DAT_1467330fc = guard;

        if (allowed)
        {
            unsigned int index = FUN_14289c8e0(apTexture);
            result = index;
            if (index != 0xff)
            {
                UsedTextureEntry* entry = &DAT_1467330d8[index];
                entry->creationFrame = DAT_146721bb0;
                if (entry->texture != apTexture || entry->refCount != apTexture->uiRefCount)
                {
                    DAT_1461e0900.IncRef(apTexture);
                    entry->texture = apTexture;
                    entry->refCount = apTexture->uiRefCount;
                    unsigned int slot = static_cast<unsigned int>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&DAT_1467330f8), static_cast<long>(guard)));
                    DAT_1467330e8[slot] = index;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14289c9f0

// @f4 0x14289cb60
namespace f4m_14289cb60 {
namespace BSGraphics
{
    class Texture;

    class Renderer
    {
    public:
        void IncRef(Texture* texture);
        void DecRef(Texture* texture);
        Texture* CreateTextureArrayEmpty(Texture* texture, unsigned int count);
        void AddTextureToArray(Texture* texture, Texture* array, unsigned int slot);
    };
}

// Each pending entry occupies one sixteen-byte slot in the accumulator's table.
struct EnvmapSlot
{
    BSGraphics::Texture* texture;
    unsigned int sourceId;
    unsigned int stamp;
};

extern BSGraphics::Renderer DAT_1461e0900;
extern unsigned int DAT_1438cad90;
extern unsigned int DAT_1467330f8;
extern BSGraphics::Texture* DAT_1467330f0;
extern unsigned int* DAT_1467330e8;
extern EnvmapSlot* DAT_1467330d8;
extern volatile long* DAT_1467330e0;

namespace BSDFCompositeShaderEnvmapAccumulator
{
    void CopyPendingTexturesToArray()  // src: PC_PDB_2019 0x14289cb60
    {
        const unsigned int textureCount = DAT_1438cad90;
        const unsigned int pendingCount = DAT_1467330f8;

        if (pendingCount)
        {
            if (!DAT_1467330f0)
            {
                BSGraphics::Texture* firstTexture = DAT_1467330d8[DAT_1467330e8[0]].texture;
                DAT_1467330f0 = DAT_1461e0900.CreateTextureArrayEmpty(firstTexture, textureCount);
                DAT_1461e0900.IncRef(DAT_1467330f0);
            }

            for (unsigned int i = 0; i < pendingCount; ++i)
            {
                const unsigned int index = DAT_1467330e8[i];
                BSGraphics::Texture* texture = DAT_1467330d8[index].texture;
                DAT_1461e0900.AddTextureToArray(texture, DAT_1467330f0, index * 6);
                DAT_1461e0900.DecRef(texture);
            }

            DAT_1467330f8 = 0;
        }

        for (unsigned int i = 0; i < textureCount; ++i)
            _InterlockedExchange(&DAT_1467330e0[i], 0);
    }
}
}   // namespace f4m_14289cb60

// @f4 0x14289cc80
namespace f4m_14289cc80 {
extern void* DAT_1467330f0;

void* FUN_14289cc80()
{
    return DAT_1467330f0;
}
}   // namespace f4m_14289cc80

// @f4 0x14289cc90
namespace f4m_14289cc90 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_14289cc90(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace f4m_14289cc90

// @f4 0x14289cca0
namespace f4m_14289cca0 {
struct Obj {
    int m_value;
};

void FUN_14289cca0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_14289cca0

// @f4 0x14289ccb0
namespace f4m_14289ccb0 {
struct CompareRecord_14289ccb0 {
    uint8_t unk00[0x28];
    uint16_t field28;   
    uint16_t field2a;   
    uint8_t field2c;    
    uint8_t field2d;    
    uint8_t field2e;    
};

bool FUN_14289ccb0(const CompareRecord_14289ccb0* lhs, const CompareRecord_14289ccb0* rhs)
{
    if (lhs->field28 != rhs->field28)
        goto fail;
    if (lhs->field2a != rhs->field2a)
        goto fail;
    if (lhs->field2d != rhs->field2d)
        goto fail;
    if (lhs->field2e != rhs->field2e)
        goto fail;
    if (lhs->field2c < rhs->field2c)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace f4m_14289ccb0

// @f4 0x14289ccf0
namespace f4m_14289ccf0 {
extern unsigned char DAT_1430844f8[];
extern unsigned char DAT_14309aab8[];
extern unsigned char DAT_14309ab28[];
extern unsigned char DAT_1436cdad4[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_146733100;
__int64 FUN_141b0efd0(__int64, __int64, int, int);
void FUN_141b0f450(__int64, __int64);
void FUN_142890c10(__int64, __int64);

__int64 FUN_14289ccf0(__int64 obj)
{
    unsigned int value;
    unsigned int count;
    unsigned int value2;
    __int64 ptr;
    unsigned int count2;
    __int64 cursor;
    FUN_142890c10(obj, (__int64)DAT_1430844f8);
    value = 1;
    *(__int64*)obj = (__int64)DAT_14309aab8;
    count = 31;
    *(__int64*)((char*)obj + 0x10) = (__int64)DAT_14309ab28;
    again:
    value2 = count;
    --count;
    if (value2 != 0) {
        value += value;
        if (value < 256) goto again;
    }
    *(int*)((char*)obj + 0x12c) = value;
    *(int*)((char*)obj + 0x130) = value;
    *(__int64*)((char*)obj + 0x138) = (__int64)DAT_1436cdad4;
    *(int*)((char*)obj + 0x134) = value;
    if (*(int*)DAT_1438cce00 != 2) {
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
    }
    ptr = FUN_141b0efd0((__int64)DAT_1438cc980, (__int64)value << 4, 0, 0);
    *(__int64*)((char*)obj + 0x148) = ptr;
    if (ptr != 0) {
        count2 = *(int*)((char*)obj + 0x12c);
        if (count2 != 0) {
            cursor = ptr + 8;
            do {
                *(__int64*)cursor = 0;
                cursor += 16;
                --count2;
            } while (count2 != 0);
        }
    }
    *(int*)((char*)obj + 0x18) = 8;
    *(int*)((char*)obj + 0x150) = 0;
    DAT_146733100 = obj;
    return obj;
}
}   // namespace f4m_14289ccf0

// @f4 0x14289cdf0
namespace f4m_14289cdf0 {
struct Object;

struct Member128_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x110];
	Member128_Object k128;
};

extern unsigned __int64 DAT_146733100;
extern void* DAT_14309aab8[];
extern void* DAT_14309ab28[];
void FUN_140034fd0(void*);
void FUN_142890d10(Object*);

void FUN_14289cdf0(Object* apThis)
{
	apThis->pVtable = DAT_14309aab8;
	apThis->pVtable10 = DAT_14309ab28;
	DAT_146733100 = 0;
	FUN_140034fd0(&apThis->k128);
	FUN_142890d10(apThis);
}
}   // namespace f4m_14289cdf0

// @f4 0x14289ce40
namespace f4m_14289ce40 {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* DAT_146a8cb20;
extern RenderContext* DAT_1461ddc68;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(DAT_1461ddc68, stateOffset);
}

struct BSLightingShader {
    void FUN_14289ce40(uint32_t technique);
};

extern char DAT_14384fd30[];
void FUN_141d31e50(void* target, int mode, int first, int second);
void FUN_142892020(BSLightingShader* shader);

void BSLightingShader::FUN_14289ce40(uint32_t technique)
{
    FUN_141d31e50(DAT_14384fd30, 0xe, 0, 0);
    StateOf(DAT_146a8cb20).SetDepthMode(1);
    FUN_142892020(this);
}
}   // namespace f4m_14289ce40

// @f4 0x14289cec0
#pragma push_macro("WITH_STATE")
namespace f4m_14289cec0 {
// Sets up one image-space pass from a technique value: picks the two shaders, binds the
// vertex and pixel constant groups, sets per-technique texture and sampler state and
// uploads the constant buffers.

struct ImageSpacePass {
    uint8_t unk00[0x11c];
    uint32_t technique;
};

struct ShaderLayout {
    uint8_t header[0x74];
    uint8_t extraSlot;
};

struct ConstantGroup {
    void* buffer;
    float* data;
};

struct Texture {
    void* view;
    uint8_t unk08[0x34];
    uint8_t samplerMode;
};

struct TextureHolder {
    uint8_t unk00[0x38];
    Texture* texture;
};

struct Device;
struct DeviceOps {
    void* methods0[7];
    void (*vertexBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
    void* methods1[7];
    void (*unmap)(Device* device, void* buffer, uint32_t flags);
    void (*pixelBuffer)(Device* device, uint32_t slot, uint32_t count, ConstantGroup* group);
};
struct Device {
    DeviceOps* ops;
};

struct RenderState {
    uint32_t dirty;
    uint8_t unk04[0x10];
    uint32_t texturesDirty;
    uint32_t samplersDirty;
    uint8_t unk1C[0x8c];
    uint32_t depthMode;
    uint8_t unkAC[0x24];
    uint32_t rasterMode;
    uint8_t unkD4[0x28c];
    uint32_t addressMode[16];
    uint32_t filterMode[16];
    void* textures[16];
    uint32_t samplerModes[16];
    uint8_t unk4A0[0x180];
    void* vertexBuffers[3];
    void* pixelBuffers[3];

    void SetRasterMode(uint32_t mode)
    {
        if (rasterMode != mode) {
            dirty |= 0x10;
            rasterMode = mode;
        }
    }
    void SetAddressMode(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            addressMode[slot] = mode;
        }
    }
    void SetFilterMode(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            samplersDirty |= 1u << slot;
            filterMode[slot] = mode;
        }
    }
    void SetAddressModeB(uint32_t slot, uint32_t mode)
    {
        if (addressMode[slot] != mode) {
            addressMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetFilterModeB(uint32_t slot, uint32_t mode)
    {
        if (filterMode[slot] != mode) {
            filterMode[slot] = mode;
            samplersDirty |= 1u << slot;
        }
    }
    void SetTexture(uint32_t slot, Texture* texture, void* view)
    {
        if (textures[slot] != view) {
            textures[slot] = view;
            texturesDirty |= 1u << slot;
            if (texture && samplerModes[slot] != texture->samplerMode) {
                samplerModes[slot] = texture->samplerMode;
                samplersDirty |= 1u << slot;
            }
        }
    }
};

struct Renderer {
    uint8_t context[0x1b70];
    RenderState state;
};

extern __declspec(thread) Renderer* DAT_146a8cb20;
extern __declspec(thread) Device* DAT_146a8cb18;
extern Renderer* DAT_1461ddc68;
extern ShaderLayout* DAT_146732e10;
extern ShaderLayout* DAT_146732e28;
extern TextureHolder* DAT_146541fc0;
extern TextureHolder* DAT_146541fd8;
extern char DAT_1438c50a6;
extern uint32_t DAT_146721bd4;
extern float DAT_146721cdc[4];
extern float DAT_146722240[4];
extern char DAT_1461e0900;
extern char DAT_14384fd30;

bool FUN_142891db0(void* pass, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
uint32_t FUN_1428bda90(uint32_t technique);
uint32_t FUN_1428bdac0(uint32_t technique);
ConstantGroup* FUN_142803d20(void* owner, ShaderLayout* layout, uint32_t index);
ConstantGroup* FUN_142803c80(void* owner, ShaderLayout* layout, uint32_t index);
void FUN_1428a05f0(uint32_t mode);
void FUN_142805df0(void* owner, uint32_t slot, Texture* texture, uint32_t mode);
void FUN_141d20e30(void* owner, uint32_t slot, uint32_t address, uint32_t filter);
void FUN_14289fd50(ConstantGroup* group);
void FUN_141d31e50(void* target, uint32_t slot, uint32_t id, uint32_t flags);
void FUN_141d1ebb0();

#define WITH_STATE(call) { RenderState* st; if (DAT_146a8cb20) st = &DAT_146a8cb20->state; else st = &DAT_1461ddc68->state; st->call; }

uint32_t FUN_14289cec0(ImageSpacePass* pass, uint32_t requested)
{
    uint32_t technique = requested;
    if ((technique & 0x3f00) == 0x1200 && !DAT_1438c50a6)
        technique = (technique & 0xffffc9ff) | 0x900;
    uint32_t kind = (technique >> 8) & 0x3f;
    uint32_t vertexShader = FUN_1428bda90(technique);
    uint32_t pixelShader = FUN_1428bdac0(technique);
    bool ready = FUN_142891db0(pass, vertexShader, 0, 0, pixelShader);
    if (ready) {
        pass->technique = technique;
        ConstantGroup* vertexGroup = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
        ConstantGroup* pixelGroup = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
        WITH_STATE(SetFilterMode(0, 3))
        WITH_STATE(SetFilterMode(1, 3))
        WITH_STATE(SetFilterMode(2, 3))
        switch (kind) {
        case 2:
            FUN_1428a05f0(6);
            break;
        case 1:
        case 16:
            FUN_1428a05f0(4);
            FUN_1428a05f0(5);
            break;
        case 3:
        case 7:
            FUN_1428a05f0(3);
            break;
        case 4:
            FUN_1428a05f0(12);
            break;
        case 14:
            FUN_142805df0(&DAT_1461e0900, 10, DAT_146541fd8 ? DAT_146541fd8->texture : 0, 3);
            { RenderState* st; if (DAT_146a8cb20) st = &DAT_146a8cb20->state; else st = &DAT_1461ddc68->state; uint32_t* f = &st->filterMode[10]; if (*f != 0) { *f = 0; st->samplersDirty |= 0x400; } }
            break;
        case 8:
        case 19: {
            for (uint32_t slot = 0; slot < 16; ++slot) {
                Texture* t = DAT_146541fc0 ? DAT_146541fc0->texture : 0;
                void* view = t ? t->view : 0;
                WITH_STATE(SetTexture(slot, t, view))
                WITH_STATE(SetAddressModeB(slot, 3))
                WITH_STATE(SetFilterModeB(slot, 3))
            }
            RenderState& state = *(DAT_146a8cb20 ? &DAT_146a8cb20->state : &DAT_1461ddc68->state);
            state.SetAddressMode(15, 3);
            state.SetFilterMode(15, 1);
            break;
        }
        case 9:
        case 18:
            FUN_141d20e30(&DAT_1461e0900, 0, 3, 1);
            FUN_141d20e30(&DAT_1461e0900, 1, 3, 1);
            FUN_14289fd50(vertexGroup);
            break;
        }
        if ((technique & 0xa0) && kind != 12) {
            FUN_141d31e50(&DAT_14384fd30, 12, DAT_146721bd4, 0);
            uint8_t slot = DAT_146732e28->extraSlot;
            float* target = slot != 0xff ? pixelGroup->data + slot : DAT_146722240;
            memcpy_s(target, 16, DAT_146721cdc, 16);
        }
        FUN_141d1ebb0();
        if (vertexGroup->buffer)
            DAT_146a8cb18->ops->unmap(DAT_146a8cb18, vertexGroup->buffer, 0);
        if (pixelGroup->buffer)
            DAT_146a8cb18->ops->unmap(DAT_146a8cb18, pixelGroup->buffer, 0);
        FUN_141d1ebb0();
        RenderState& state = *(DAT_146a8cb20 ? &DAT_146a8cb20->state : &DAT_1461ddc68->state);
        if (vertexGroup->buffer != state.vertexBuffers[0]) {
            DAT_146a8cb18->ops->vertexBuffer(DAT_146a8cb18, 0, 1, vertexGroup);
            state.vertexBuffers[0] = vertexGroup->buffer;
        }
        if (pixelGroup->buffer != state.pixelBuffers[0]) {
            DAT_146a8cb18->ops->pixelBuffer(DAT_146a8cb18, 0, 1, pixelGroup);
            state.pixelBuffers[0] = pixelGroup->buffer;
        }
    }
    WITH_STATE(SetRasterMode(2))
    return ready;
}
}   // namespace f4m_14289cec0
#pragma pop_macro("WITH_STATE")
