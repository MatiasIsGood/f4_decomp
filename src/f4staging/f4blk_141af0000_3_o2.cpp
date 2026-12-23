// src/f4staging/f4blk_141af0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <windows.h>
#include <math.h>
#include <xapobase.h>
#include <string.h>

// @f4 0x141af3040
namespace f4m_141af3040 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

struct Provider {
    virtual int Get00();
    virtual int Get08();
    virtual float Get10();
    virtual float Get18();
    virtual int Get20();
    virtual float Get28();
    virtual int Get30();
    virtual float Get38();
    virtual float Get40();
    virtual float Get48();
    virtual float Get50();
};

struct Channel {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    float level;
    int32_t valueA;
    int32_t valueB;
    uint32_t zero;
    float valueC;
    float valueD;
    int32_t valueE;
    float valueF;
    int32_t valueG;
    float valueH;
    float valueJ;
    float valueI;
    float valueK;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t startTick;
    uint64_t endTick;
};

struct ChannelSet {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Channel channels[2];

    void FUN_141af3040(uint8_t index, Provider* source, uint64_t duration);
};

void ChannelSet::FUN_141af3040(uint8_t index, Provider* source, uint64_t duration)
{
    if (!source)
        return;
    if (index >= 2)
        return;
    Channel* c = &channels[index];
    uint64_t now = GetTickCount64();
    c->level = 100.0f;
    c->startTick = now;
    c->zero = 0;
    c->endTick = now + duration;
    c->valueA = source->Get00();
    c->valueB = source->Get08();
    c->valueC = source->Get10();
    c->valueD = source->Get18();
    c->valueE = source->Get20();
    c->valueF = source->Get28();
    c->valueG = source->Get30();
    c->valueH = source->Get38();
    c->valueI = source->Get48();
    c->valueJ = source->Get40();
    c->valueK = source->Get50();
}
}   // namespace f4m_141af3040

// @f4 0x141af3400
namespace f4m_141af3400 {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int FUN_141af3400(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::FUN_141af3400(int value)
{
    return value;
}
}   // namespace f4m_141af3400

// @f4 0x141af3410
namespace f4m_141af3410 {
// Returns the second argument unchanged.
int FUN_141af3410(int, int value) { return value; }
}   // namespace f4m_141af3410

// @f4 0x141af3420
namespace f4m_141af3420 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141af3420(bool enable);
};

void NiCamera::FUN_141af3420(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141af3420

// @f4 0x141af3450
namespace f4m_141af3450 {
// FUN_141af3450: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141af3450 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

struct SmallArray_141af3450 {
    void FUN_141af3450(bool a_freeMemory);

    SmallArrayAllocator_141af3450 allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray_141af3450::FUN_141af3450(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141af3450

// @f4 0x141af34b0
namespace f4m_141af34b0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_141af34b0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_141af34b0

// @f4 0x141af3500
namespace f4m_141af3500 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142e09978[];
void FUN_141b0f450(void*, void*);
void FUN_141aee4b0(Result1*);

Result1* FUN_141af3500()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_141aee4b0(r1);
	r1->pVtable = DAT_142e09978;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141af3500

// @f4 0x141af3570
namespace f4m_141af3570 {
struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual int32_t unknown048(uint64_t first, uint64_t second, uint64_t third, uint32_t fourth, uint32_t fifth, uint64_t sixth, uint64_t seventh);
};

struct Source
{
    uint8_t unknown000[8];
    Handler* handler;
};

bool FUN_141af3570(Source* source, uint64_t first, uint64_t second, uint64_t third, uint64_t value)
{
    Handler* target = source->handler;
    return target->unknown048(first, second, third, 0, 0xffffffff, 0, value) >= 0;
}
}   // namespace f4m_141af3570

// @f4 0x141af35b0
#pragma push_macro("BSAudio_DESTRUCTOR_DECLARED")
namespace f4m_141af35b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAudio_DESTRUCTOR_DECLARED
#define BSAudio_DESTRUCTOR_DECLARED
class BSAudio {
public:
    virtual ~BSAudio();
};
#endif

void FUN_141af35b0(void*, BSAudio* product)
{
    delete product;
}
}   // namespace f4m_141af35b0
#pragma pop_macro("BSAudio_DESTRUCTOR_DECLARED")

// @f4 0x141af35d0
namespace f4m_141af35d0 {
// Does nothing (an empty override or callback).
void FUN_141af35d0()
{
}
}   // namespace f4m_141af35d0

// @f4 0x141af35e0
namespace f4m_141af35e0 {
// Does nothing (an empty override or callback).
void FUN_141af35e0()
{
}
}   // namespace f4m_141af35e0

// @f4 0x141af3840
namespace f4m_141af3840 {
extern const char DAT_142c4bb83[];
extern const char DAT_142e09ae0[];
extern const char DAT_142e09b48[];

void FUN_140044040(void* output, const char* text, uint32_t flags);
void FUN_14006e150(void* output, const char* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct DeviceData_141af3840
{
    char name[0x200];                      
    union {
        uint32_t flags;                    
        uint8_t flagBits;                  
    };                                     
    uint8_t unk204[2];                     
    uint16_t unk206;                       
    uint32_t unk208;                       
    uint8_t unk20c[6];                     
    uint16_t unk212;                       
    uint8_t unk214[4];                     
    uint32_t unk218;                       
    uint8_t unk21c[0x10];                  
};

struct DeviceInfo_141af3840
{
    uint16_t unk00;                        
    uint8_t unk02[0x1fe];                  
    DeviceData_141af3840 data;             
};

struct DeviceList_141af3840
{
    virtual void unk00() = 0;              
    virtual void unk08() = 0;              
    virtual void unk10() = 0;              
    virtual void unk18(uint32_t* count) = 0;                                  
    virtual void unk20(uint32_t index, DeviceInfo_141af3840* info) = 0;        
};

struct Context_141af3840
{
    void* unk00;                           
    DeviceList_141af3840* devices;         
};

void FUN_141af3840(Context_141af3840* context, void* output)
{
    FUN_140044040(output, DAT_142c4bb83, 0);

    DeviceInfo_141af3840 info;
    char buffer[0x400];
    int selected = -1;
    uint32_t count = 0;
    context->devices->unk18(&count);

    for (uint32_t index = 0; index < count; ++index)
    {
        info.unk00 = 0;
        memset(info.unk02, 0, sizeof(info.unk02));
        memset(&info.data, 0, sizeof(info.data));

        context->devices->unk20(index, &info);

        if (selected == -1 && (info.data.flagBits & 8))
            selected = (int)index;

        FormatTextBuffer(buffer, 0x400, DAT_142e09ae0, index, info.data.name,
                         info.data.unk206, info.data.unk218, info.data.unk208,
                         info.data.unk212, info.data.flags);
        FUN_14006e150(output, buffer);
    }

    if (selected == -1)
        selected = 0;

    FormatTextBuffer(buffer, 0x400, DAT_142e09b48, selected);
    FUN_14006e150(output, buffer);
}
}   // namespace f4m_141af3840

// @f4 0x141af39e0
namespace f4m_141af39e0 {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAudioEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAudioEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAudio>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAudioEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAudioEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAudioEntry* BSFixedStringIBSTCreatorBSAudioEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries)
{
    BSFixedStringIBSTCreatorBSAudioEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141af39e0

// @f4 0x141af3b20
namespace f4m_141af3b20 {
class BSCXAPOWrapper;

int FUN_141af3b20(const BSCXAPOWrapper*)
{
    return 0;
}
}   // namespace f4m_141af3b20

// @f4 0x141af3b30
namespace f4m_141af3b30 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_141af3b30(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141af3b30

// @f4 0x141af3b50
namespace f4m_141af3b50 {
// src: PC_PDB_2019 0x141af3b50  (`anonymous namespace'::MonitorAPO::LockForProcess)
long FUN_141af3b50(CXAPOBase* pThis, unsigned int auiInputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
                   unsigned int auiOutputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
{
    if (auiInputParamCount && apInputParams)
    {
        float ratio = 1.0f;
        const WAVEFORMATEX* pFormat = apInputParams[0].pFormat;
        *(unsigned int*)((char*)pThis + 0x30) = pFormat->nChannels;
        ratio /= (float)apInputParams[0].pFormat->nSamplesPerSec * *(float*)((char*)pThis + 0x3c);
        float r = powf(0.5f, ratio);
        *(float*)((char*)pThis + 0x38) = powf(r, (float)apInputParams[0].MaxFrameCount);
    }
    else
    {
        *(unsigned int*)((char*)pThis + 0x30) = 0;
        *(unsigned int*)((char*)pThis + 0x38) = 0;
    }
    // Qualified member call suppresses virtual dispatch -> direct tail call to
    // the decorated CXAPOBase::LockForProcess symbol, as in the original.
    return pThis->CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}
}   // namespace f4m_141af3b50

// @f4 0x141af3c00
namespace f4m_141af3c00 {
// Stand-in for the container this move request runs on.  src: layout from the call site —
// a flag dword, an 8-byte item-buffer slot, and the BSTArrayBase part at +0x88.
struct ItemContainer {
    unsigned int flags;        // bit 31 set: use the buffer slot's address as-is
    unsigned int pad04;
    void* items;               // inline buffer start; read as a block pointer when bit 31 is clear
    unsigned char pad10[0x78];
    BSTArrayBase base;         // +0x88: the part that receives the MoveItems call
};

// Forwards a move request to the container's base part: the item buffer (its address, or the
// block pointer stored in the slot when flag bit 31 is clear) plus a fixed 16-byte item size.
void FUN_141af3c00(ItemContainer* container, unsigned int destIndex, unsigned int srcIndex, unsigned int count)
{
    void* items;
    if ((container->flags & 0x80000000u) != 0) {
        items = &container->items;
    } else {
        items = container->items;
    }
    container->base.MoveItems(items, destIndex, srcIndex, count, 0x10);
}
}   // namespace f4m_141af3c00

// @f4 0x141af3c40
namespace f4m_141af3c40 {
// Does nothing (an empty override or callback).
void FUN_141af3c40()
{
}
}   // namespace f4m_141af3c40

// @f4 0x141af3c50
namespace f4m_141af3c50 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

struct I3DL2Reverb {
  float wetDryMix;
  int room, roomHF;
  float roomRolloffFactor, decayTime, decayHFRatio;
  int reflections;
  float reflectionsDelay;
  int reverb;
  float reverbDelay, diffusion, density, hfReference;
};
struct NativeReverb {
  float wetDryMix;
  unsigned reflectionsDelay;
  unsigned char reverbDelay, rearDelay, positionLeft, positionRight;
  unsigned char positionMatrixLeft, positionMatrixRight, earlyDiffusion,
      lateDiffusion;
  unsigned char lowEQGain, lowEQCutoff, highEQGain, highEQCutoff;
  float roomFilterFrequency, roomFilterMain, roomFilterHF;
  float reflectionsGain, reverbGain, decayTime, density, roomSize;
};
extern void FUN_141af4560(const I3DL2Reverb *, NativeReverb *);
struct AudioVoice;
struct VoiceMethods {
  void *voiceMethods[6];
  long (*setEffectParameters)(AudioVoice *, unsigned, const void *, unsigned,
                              unsigned);
};
struct AudioVoice {
  VoiceMethods *methods;
};
template <class T> static inline T mix(T start, T end, float t) {
  float a = float(start);
  float b = float(end);
  return static_cast<T>(a + (b - a) * t);
}
struct ReverbTransition {
  I3DL2Reverb start, target;
  void *effect;
  AudioVoice *voice;
  unsigned __int64 startTime, endTime;
};
struct BSXAudio2Graph {
  char graphState[0x18];
  ReverbTransition reverbs[2];
  void UpdateReverb();
};
// src: BSXAudio2Graph virtual slot and its two reverb transitions
void BSXAudio2Graph::UpdateReverb() {
  for (ReverbTransition &reverb : reverbs) {
    if (!reverb.voice || reverb.endTime <= 0)
      continue;
    unsigned __int64 now = GetTickCount64();
    I3DL2Reverb blend;
    NativeReverb native;
    if (now < reverb.endTime) {
      float t = float(now - reverb.startTime) /
                float(reverb.endTime - reverb.startTime);

      blend.wetDryMix = 100.0f;
      blend.room = mix(reverb.start.room, reverb.target.room, t);
      blend.roomHF = mix(reverb.start.roomHF, reverb.target.roomHF, t);
      blend.roomRolloffFactor = 0.0f;
      blend.decayTime = mix(reverb.start.decayTime, reverb.target.decayTime, t);
      blend.decayHFRatio =
          mix(reverb.start.decayHFRatio, reverb.target.decayHFRatio, t);
      blend.reflections =
          mix(reverb.start.reflections, reverb.target.reflections, t);
      blend.reflectionsDelay =
          mix(reverb.start.reflectionsDelay, reverb.target.reflectionsDelay, t);
      blend.reverb = mix(reverb.start.reverb, reverb.target.reverb, t);
      blend.reverbDelay =
          mix(reverb.start.reverbDelay, reverb.target.reverbDelay, t);
      blend.diffusion = mix(reverb.start.diffusion, reverb.target.diffusion, t);
      blend.density = mix(reverb.start.density, reverb.target.density, t);
      blend.hfReference =
          mix(reverb.start.hfReference, reverb.target.hfReference, t);
      FUN_141af4560(&blend, &native);
    } else {
      reverb.startTime = reverb.endTime = 0;
      memcpy_s(&reverb.start, sizeof(reverb.start), &reverb.target,
               sizeof(reverb.target));
      FUN_141af4560(&reverb.start, &native);
    }

    reverb.voice->methods->setEffectParameters(reverb.voice, 0, &native,
                                               sizeof(native), 0);
  }
}
}   // namespace f4m_141af3c50

// @f4 0x141af3ec0
namespace f4m_141af3ec0 {
// Does nothing (an empty override or callback).
void FUN_141af3ec0()
{
}
}   // namespace f4m_141af3ec0
