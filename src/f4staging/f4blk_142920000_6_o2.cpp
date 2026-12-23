// src/f4staging/f4blk_142920000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1429265c0
namespace f4m_1429265c0 {
namespace Umbra {

inline const float &greaterDepth(const float &a, const float &b) { return a >= b ? a : b; }

struct BlockRasterBuffer {
    unsigned char firstX, firstY, endX, endY;
    const unsigned short *masks;
};

struct PixelRectangle {
    int left, top, right, bottom;
};

struct DepthTileCursor;

struct DepthBuffer {
    const void *owner;
    unsigned char *samples;
    float maximum;
    void raiseMaximum(float value);
    DepthTileCursor begin(const PixelRectangle &tiles) const;
};

struct DepthTileCursor {
    unsigned char *row;
    unsigned char *end;
    unsigned char *block;
    int xOffset;
    int last;
    int blocksLeft;
    void advance() {
        if (!blocksLeft) {
            if ((row += 1024) < end) {
                block = row + xOffset;
                blocksLeft = last;
            }
            return;
        }
        block += 64;
        --blocksLeft;
    }
};

inline DepthTileCursor DepthBuffer::begin(const PixelRectangle &tiles) const {
    DepthTileCursor cursor;
    unsigned char *firstRow = samples + tiles.top * 1024;
    cursor.row = firstRow;
    cursor.end = firstRow + (tiles.bottom - tiles.top) * 1024;
    cursor.xOffset = tiles.left * 64;
    cursor.block = firstRow + cursor.xOffset;
    cursor.last = (tiles.right - tiles.left) - 1;
    cursor.blocksLeft = cursor.last;
    return cursor;
}

inline void DepthBuffer::raiseMaximum(float value) { maximum = greaterDepth(maximum, value); }

namespace RasterOps {
    // src: PDB 1.10.155
    void updateDepthBufferReference(const BlockRasterBuffer &coverage, DepthBuffer &depth, float value) {
        const BlockRasterBuffer &buf = coverage;
        if ((buf.endX - buf.firstX) * (buf.endY - buf.firstY) == 0)
            return;
        PixelRectangle tiles = {buf.firstX * 2, buf.firstY, buf.endX * 2, buf.endY};
        depth.raiseMaximum(value);
        DepthTileCursor cursor = depth.begin(tiles);
        const int top = tiles.top, bottom = tiles.bottom, left = tiles.left, right = tiles.right;
        for (int y = top; y < bottom; ++y) {
            for (int x = left; x < right; ++x) {
                const unsigned mask = buf.masks[x + 2 * ((y - buf.firstY) * (buf.endX - buf.firstX) - buf.firstX)];
                float *pixels = reinterpret_cast<float *>(cursor.block);
                for (int bit = 0; bit < 16; ++bit) {
                    if (mask & (1u << bit))
                        pixels[bit] = greaterDepth(pixels[bit], value);
                }
                cursor.advance();
            }
        }
    }
}

}
}   // namespace f4m_1429265c0

// @f4 0x1429268d0
namespace f4m_1429268d0 {
uint64_t FUN_141b15b20(uint64_t);
uint64_t FUN_141b67100(uint64_t);

uint64_t FUN_1429268d0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value1)));
    FUN_141b15b20(arg1 + 0x98);
    FUN_141b15b20(arg1 + 0x18);
    return FUN_141b67100(arg1 + 0x70);
}
}   // namespace f4m_1429268d0

// @f4 0x142926af0
namespace f4m_142926af0 {
struct Object_142926af0 {
    char pad00[0x90];
    char name[1];  // 90
};
struct Name_142926af0 {
    void* data;
};
void* FUN_141b41d40(Name_142926af0* name);
void FUN_141b41fc0(void* to, void* from);
void FUN_141b41e60(Name_142926af0* name);

// Assigns a freshly built name to the member at +0x90.
void FUN_142926af0(Object_142926af0* object)
{
    Name_142926af0 name;
    FUN_141b41fc0(object->name, FUN_141b41d40(&name));
    FUN_141b41e60(&name);
}
}   // namespace f4m_142926af0

// @f4 0x142926bb0
namespace f4m_142926bb0 {
typedef bool* volatile SendPtr;

enum MEM_CONTEXT
{
    MC_INVALID = 0
};

namespace BSSystemMonitorMessageMemOps
{
    class MemOp
    {
    public:
        enum TYPE
        {
            TYPE_ALLOC = 0
        };
        MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext) throw();
    };
}

namespace BSTLocklessQueue
{
    template <class T, int N, int Z>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        unsigned int Count()
        {
            int iTail = uiTail & (N - 1);
            int iHead = uiHead & (N - 1);
            if (iTail >= iHead)
                return iTail - iHead;
            return iTail - iHead + N;
        }

    private:
        T* entries[N];
    public:
        volatile unsigned int uiHead;
        char padHead[0x100 - sizeof(unsigned int)];
        volatile unsigned int uiTail;
        char padTail[0x4200 - 0x4100 - sizeof(unsigned int)];
    };
}

class BSSystemMonitor
{
public:
    void SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

private:
    char pad00[8];
    HANDLE ClientMemOpMessageEvent;
    HANDLE MessageAvailEvent;
    char pad18[0x880E8];
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> ptrQueue;
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> popQueue;
    bool bSendMemOpMessages;
};

// src: PC_PDB_2019 0x142926bb0
void BSSystemMonitor::SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext)
{
    const bool* pbsend = &bSendMemOpMessages;
    if (*pbsend)
    {
        BSSystemMonitorMessageMemOps::MemOp* pMemOp =
            popQueue.Next();
        SendPtr pbsendVolatile = const_cast<bool*>(pbsend);
        while (pMemOp == nullptr)
        {
            if (!*pbsendVolatile)
                break;
            SetEvent(ClientMemOpMessageEvent);
            WaitForSingleObjectEx(MessageAvailEvent, 100, FALSE);
            pMemOp =
                popQueue.Next();
        }

        if (pMemOp)
        {
            if (*pbsendVolatile)
            {
                ptrQueue.Add(new (pMemOp) BSSystemMonitorMessageMemOps::MemOp(aeType, (unsigned __int64)apAddressC, auiSize, aeContext));

                if (ptrQueue.Count() > 0x400)
                    SetEvent(ClientMemOpMessageEvent);
            }
            else
            {
                popQueue.Add(pMemOp);
                SetEvent(MessageAvailEvent);
            }
        }
    }
}
}   // namespace f4m_142926bb0

// @f4 0x142926d80
namespace f4m_142926d80 {
struct TimerSlot_142926d80 {
    void* unk00;
    int64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern TimerSlot_142926d80 DAT_146733860[];
extern float DAT_143845850;

void* FUN_141b158f0();

void FUN_142926d80(int index)
{
    TimerSlot_142926d80* slot = &DAT_146733860[index];
    uint32_t previous = slot->unk10;
    slot->unk10 = 0;
    slot->unk14 = previous;
    slot->unk00 = FUN_141b158f0();
    float scaled = DAT_143845850 * 0.0f;
    slot->unk08 = (int64_t)scaled;
}
}   // namespace f4m_142926d80

// @f4 0x142926de0
namespace f4m_142926de0 {
struct TimerSlot_142926de0 {
    void* unk00;
    int64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern TimerSlot_142926de0 DAT_146733860[];
extern float DAT_143845854;
extern uint8_t DAT_1467338b0;

void* FUN_141b158f0();
void FUN_1429296a0(void* target, float* value);

void FUN_142926de0(int index)
{
    TimerSlot_142926de0* slot = &DAT_146733860[index];
    int64_t elapsed = (int64_t)FUN_141b158f0() - (int64_t)slot->unk00;
    float delta = (float)elapsed * DAT_143845854;
    float accumulated = delta + slot->unk10;
    slot->unk10 = accumulated;
    if (index == 0) {
        float local = accumulated;
        FUN_1429296a0(&DAT_1467338b0, &local);
    }
}
}   // namespace f4m_142926de0

// @f4 0x142926e60
namespace f4m_142926e60 {
struct Timer_142926e60 {
    int64_t start;   // 00
    char pad08[8];
    float total;     // 10
    char pad14[4];
};
extern Timer_142926e60 DAT_146733860[];
extern float DAT_143845854;
int64_t FUN_141b158f0();

// Adds the time since timer index started (in seconds, scale at 0x143845854) to its total.
void FUN_142926e60(int index)
{
    Timer_142926e60* timers = DAT_146733860;
    timers[index].total += static_cast<float>(FUN_141b158f0() - timers[index].start) * DAT_143845854;
}
}   // namespace f4m_142926e60

// @f4 0x142926eb0
namespace f4m_142926eb0 {
struct PerformanceTimerRecord {
    int64_t counterStart;
    int64_t elapsed;
    int64_t unknown10;
};

extern PerformanceTimerRecord DAT_146733860[];
extern float DAT_143845850;

int64_t FUN_141b158f0();

// src: reasoned name from taking a performance-counter sample and resetting elapsed time.
void StartIndexedPerformanceTimer(int index)
{
    PerformanceTimerRecord& timer = DAT_146733860[index];
    timer.counterStart = FUN_141b158f0();
    timer.elapsed = static_cast<int64_t>(DAT_143845850 * 0.0f);
}
}   // namespace f4m_142926eb0

// @f4 0x142926f70
namespace f4m_142926f70 {
extern uint8_t DAT_146733840[];
extern uint8_t DAT_146733848[];
extern void FUN_141b15a30(uint64_t, uint64_t, uint64_t);
extern void FUN_141b15ba0(uint64_t, uint32_t);
extern uint64_t FUN_141b41fe0(uint64_t);

void FUN_142926f70(int64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141b41fe0((uint64_t)(DAT_146733840));
  FUN_141b15a30((uint64_t)(argument1 + 0x18), (uint64_t)(0x10000), (uint64_t)(value1));
  FUN_141b15ba0((uint64_t)(argument1 + 0x18), (uint32_t)(0xffffffff));
  value1 = FUN_141b41fe0((uint64_t)(DAT_146733848));
  FUN_141b15a30((uint64_t)(argument1 + 0x98), (uint64_t)(0x10000), (uint64_t)(value1));
  FUN_141b15ba0((uint64_t)(argument1 + 0x98), (uint32_t)(0xffffffff));
  return;
}
}   // namespace f4m_142926f70

// @f4 0x142926ff0
namespace f4m_142926ff0 {
struct Worker_142926ff0 {
    char pad00[8];
    HANDLE event;          // 08
    char pad10[8];
    char first[0x80];      // 18
    char second[1];        // 98
};
void FUN_141b15b20(void* member);

// Signals the worker's event, then runs FUN_141b15b20 on its members at +0x98 and +0x18.
void FUN_142926ff0(Worker_142926ff0* worker)
{
    SetEvent(worker->event);
    FUN_141b15b20(worker->second);
    FUN_141b15b20(worker->first);
}
}   // namespace f4m_142926ff0
