// src/f4staging/f4blk_140d20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140d2f010
namespace f4m_140d2f010 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f010(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f010

// @f4 0x140d2f030
namespace f4m_140d2f030 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f030(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f030

// @f4 0x140d2f050
namespace f4m_140d2f050 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100_140d2f050(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f050

// @f4 0x140d2f080
namespace f4m_140d2f080 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace f4m_140d2f080

// @f4 0x140d2f0a0
namespace f4m_140d2f0a0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f0a0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0a0

// @f4 0x140d2f0c0
namespace f4m_140d2f0c0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500_140d2f0c0(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0c0

// @f4 0x140d2f0e0
namespace f4m_140d2f0e0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f0e0

// @f4 0x140d2f100
namespace f4m_140d2f100 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At300And400(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace f4m_140d2f100

// @f4 0x140d2f120
namespace f4m_140d2f120 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}
}   // namespace f4m_140d2f120

// @f4 0x140d2f140
namespace f4m_140d2f140 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtA000AndA100(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f140

// @f4 0x140d2f170
namespace f4m_140d2f170 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At500And600(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f170

// @f4 0x140d2f190
namespace f4m_140d2f190 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f190(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f190

// @f4 0x140d2f1b0
namespace f4m_140d2f1b0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f1b0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f1b0

// @f4 0x140d2f1d0
namespace f4m_140d2f1d0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f1d0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f1d0

// @f4 0x140d2f1f0
namespace f4m_140d2f1f0 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtC000AndC100(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace f4m_140d2f1f0

// @f4 0x140d2f220
namespace f4m_140d2f220 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At180And280(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace f4m_140d2f220

// @f4 0x140d2f240
namespace f4m_140d2f240 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f240(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f240

// @f4 0x140d2f260
namespace f4m_140d2f260 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700_140d2f260(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace f4m_140d2f260

// @f4 0x140d2f280
namespace f4m_140d2f280 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_140d2f280() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f280() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f280

// @f4 0x140d2f2c0
namespace f4m_140d2f2c0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_140d2f2c0() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f2c0() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f2c0

// @f4 0x140d2f300
namespace f4m_140d2f300 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_140d2f300() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f300() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f300

// @f4 0x140d2f340
namespace f4m_140d2f340 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_140d2f340() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f340() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f340

// @f4 0x140d2f380
namespace f4m_140d2f380 {
// Object compared here.  src: reasoned name
struct Obj {
    char pad000[0x680];
    int field680;       // +0x680
    char pad684[0xfc];
    int field780;       // +0x780
    char pad784[0x734];
    int fieldeb8;       // +0xeb8
};

// Reports whether the object's heading advanced or its flag is set.  src: reasoned name
bool FUN_140d2f380(Obj* self)
{
    int first = self->field780;
    int second = self->field680;

    int delta;
    if ((first & 0x7f) >= (second & 0x7f))
        delta = (first & 0x7f) - (second & 0x7f);
    else
        delta = (first & 0x7f) - (second & 0x7f) + 0x80;

    bool result = delta > 0;
    if (!result)
        result = self->fieldeb8 != 0;
    if (result)
        return true;
    return false;
}
}   // namespace f4m_140d2f380

// @f4 0x140d2f3c0
namespace f4m_140d2f3c0 {
// A 16-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x180];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x3b4];
    int base;

    bool FUN_140d2f3c0() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f3c0() const
{
    int h = head;
    int t = tail;
    int n = ((h & 7) >= (t & 7) ? (h & 7) - (t & 7)
                                : (h & 7) - (t & 7) + 8);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f3c0

// @f4 0x140d2f400
namespace f4m_140d2f400 {
// src: RTTI -- ?$CleanupQueue@UMuzzleFlashQueuePolicy@?A0x488c7b61@@VPointerCleanupPolicy@2@
// VDoNothingProcessPolicy@@VDoNothingPostCleanupPolicy, virtual function slot 3.
struct MuzzleFlashCleanupQueue {
    char prefix[0x380];
    uint32_t readIndex;      // 0x380
    char gapBetweenIndices[0x480 - 0x384];
    uint32_t writeIndex;     // 0x480
    char gapBeforePending[0x9b8 - 0x484];
    uint32_t pendingCount;   // 0x9b8

    bool HasPendingWork() const;
};

bool MuzzleFlashCleanupQueue::HasPendingWork() const
{
    int tail = static_cast<int>(writeIndex);
    int head = static_cast<int>(readIndex);
    int used = ((tail & 0x3f) >= (head & 0x3f))
        ? ((tail & 0x3f) - (head & 0x3f))
        : ((tail & 0x3f) - (head & 0x3f) + 0x40);
    bool any = used > 0;
    if (!any)
        any = pendingCount != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f400

// @f4 0x140d2f440
namespace f4m_140d2f440 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_140d2f440() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_140d2f440() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_140d2f440

// @f4 0x140d2f480
namespace f4m_140d2f480 {
namespace {

struct ReferenceQueuePolicy {};

template <class T, uint32_t Capacity>
class LocklessRingQueue {
public:
    int32_t GetCount() const {
        int32_t tail = static_cast<int32_t>(uiTail) & (Capacity - 1);
        int32_t head = static_cast<int32_t>(uiHead) & (Capacity - 1);
        if (tail >= head) {
            return tail - head;
        }
        return tail - head + static_cast<int32_t>(Capacity);
    }

    bool HasItems() const {
        return GetCount() > 0;
    }

    uint8_t storage[0x500];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
};

template <class T, uint32_t Capacity>
class QueueWithOverflow {
public:
    bool HasItems() const {
        bool result = Queue.HasItems();
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    LocklessRingQueue<T, Capacity * 2> Queue;
    uint8_t overflowStorage[0x734];
    uint32_t uiOverflowCount;
};

template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    uint8_t policyStorage[0x80];
};

template <class Policy>
class ReferenceHandleProcessPolicy {
public:
    bool HasItems() const {
        int32_t tail = static_cast<int32_t>(uiTail) & 0xFFF;
        int32_t head = static_cast<int32_t>(uiHead) & 0xFFF;
        int32_t count = (tail >= head) ? (tail - head) : (tail - head + 0x1000);
        bool result = (count > 0);
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    uint8_t ringStorage[0xA080];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
    uint8_t overflowStorage[0x8334];
    uint32_t uiOverflowCount;
};

template <class Policy>
class QueuePostCleanupPolicy {};

} // namespace

class IGCQueue {
public:
    virtual ~IGCQueue();
    virtual void ProcessCleanup();
    virtual void PostCleanup();
    virtual bool HasItems() const = 0;
};

template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    // src: PC_PDB_2019 0x140d2f480
    virtual bool HasItems() const;

    uint8_t singletonBuffer[0x78];
    QueueWithOverflow<uint32_t, 64> ItemQueue;
    uint8_t queueAlignmentGap[0x44];
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2f480
template <>
bool CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy, ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::HasItems() const
{
    return ItemQueue.HasItems() || ItemProcessPolicy.HasItems();
}
}   // namespace f4m_140d2f480

// @f4 0x140d2f500
namespace f4m_140d2f500 {
struct Queue1 {
    uint8_t pad00[0x200];
    volatile int32_t read;
    uint8_t pad204[0xfc];
    volatile int32_t write;
    uint8_t pad304[0x434];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0x1f;
        int32_t wi = w & 0x1f;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x20);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct Queue2 {
    volatile int32_t read;
    uint8_t pad04[0xfc];
    volatile int32_t write;
    uint8_t pad104[0x8334];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0xfff;
        int32_t wi = w & 0xfff;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct RingQueues2 {
    Queue1 q1;
    uint8_t pad73C[0xc144];
    Queue2 q2;
};

extern "C" bool FUN_140d2f500(const RingQueues2* self) {
    if (self->q1.HasItems() || self->q2.HasItems()) {
        return true;
    }
    return false;
}
}   // namespace f4m_140d2f500

// @f4 0x140d2f580
namespace f4m_140d2f580 {
// Always false (a trivial override).
bool FUN_140d2f580()
{
    return false;
}
}   // namespace f4m_140d2f580

// @f4 0x140d2f590
namespace f4m_140d2f590 {
// Always false (a trivial override).
bool FUN_140d2f590()
{
    return false;
}
}   // namespace f4m_140d2f590

// @f4 0x140d2f5a0
namespace f4m_140d2f5a0 {
// Always false (a trivial override).
bool FUN_140d2f5a0()
{
    return false;
}
}   // namespace f4m_140d2f5a0

// @f4 0x140d2f5b0
namespace f4m_140d2f5b0 {
// Always false (a trivial override).
bool FUN_140d2f5b0()
{
    return false;
}
}   // namespace f4m_140d2f5b0

// @f4 0x140d2f5c0
namespace f4m_140d2f5c0 {
// Always false (a trivial override).
bool FUN_140d2f5c0()
{
    return false;
}
}   // namespace f4m_140d2f5c0

// @f4 0x140d2f5d0
namespace f4m_140d2f5d0 {
// Always false (a trivial override).
bool FUN_140d2f5d0()
{
    return false;
}
}   // namespace f4m_140d2f5d0

// @f4 0x140d2f5e0
namespace f4m_140d2f5e0 {
// Always false (a trivial override).
bool FUN_140d2f5e0()
{
    return false;
}
}   // namespace f4m_140d2f5e0

// @f4 0x140d2f5f0
namespace f4m_140d2f5f0 {
// Always false (a trivial override).
bool FUN_140d2f5f0()
{
    return false;
}
}   // namespace f4m_140d2f5f0

// @f4 0x140d2f600
namespace f4m_140d2f600 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt124B8(const int* fields) {
    const int to = fields[10336];
    const int from = fields[10272];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18734] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f600

// @f4 0x140d2f640
namespace f4m_140d2f640 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt144B8(const int* fields) {
    const int to = fields[12384];
    const int from = fields[12320];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20782] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f640

// @f4 0x140d2f680
namespace f4m_140d2f680 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f680

// @f4 0x140d2f6c0
namespace f4m_140d2f6c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries64WithPendingAt938(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    const int count = (to & 63) >= (from & 63) ? ((to & 63) - (from & 63)) : ((to & 63) - (from & 63) + 64);
    bool present = count > 0;
    if (!present) {
        present = fields[590] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f6c0

// @f4 0x140d2f700
namespace f4m_140d2f700 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries8WithPendingAt5B8(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    const int count = (to & 7) >= (from & 7) ? ((to & 7) - (from & 7)) : ((to & 7) - (from & 7) + 8);
    bool present = count > 0;
    if (!present) {
        present = fields[366] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f700

// @f4 0x140d2f740
namespace f4m_140d2f740 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtD38(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[846] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f740

// @f4 0x140d2f780
namespace f4m_140d2f780 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt12438(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18702] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f780

// @f4 0x140d2f7c0
namespace f4m_140d2f7c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f7c0(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f7c0

// @f4 0x140d2f800
namespace f4m_140d2f800 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f800(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f800

// @f4 0x140d2f840
namespace f4m_140d2f840 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f840(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f840

// @f4 0x140d2f880
namespace f4m_140d2f880 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries32WithPendingAt6B8(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    const int count = (to & 31) >= (from & 31) ? ((to & 31) - (from & 31)) : ((to & 31) - (from & 31) + 32);
    bool present = count > 0;
    if (!present) {
        present = fields[430] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f880

// @f4 0x140d2f8c0
namespace f4m_140d2f8c0 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt14438(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20750] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f8c0

// @f4 0x140d2f900
namespace f4m_140d2f900 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f900(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f900

// @f4 0x140d2f940
namespace f4m_140d2f940 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_140d2f940(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_140d2f940

// @f4 0x140d2f980
namespace f4m_140d2f980 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d38;
extern SingletonSource DAT_145a89e00;
Singleton* FUN_140d26110(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2f980()
{
    if (!DAT_145a73d38)
        DAT_145a73d38 = FUN_140d26110(&DAT_145a89e00);
}
}   // namespace f4m_140d2f980

// @f4 0x140d2f9b0
namespace f4m_140d2f9b0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d20;
extern SingletonSource DAT_145a73e00;
Singleton* FUN_140d261c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2f9b0()
{
    if (!DAT_145a73d20)
        DAT_145a73d20 = FUN_140d261c0(&DAT_145a73e00);
}
}   // namespace f4m_140d2f9b0

// @f4 0x140d2f9e0
namespace f4m_140d2f9e0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d28;
extern SingletonSource DAT_145a74d80;
Singleton* FUN_140d26270(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2f9e0()
{
    if (!DAT_145a73d28)
        DAT_145a73d28 = FUN_140d26270(&DAT_145a74d80);
}
}   // namespace f4m_140d2f9e0

// @f4 0x140d2fa10
namespace f4m_140d2fa10 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d40;
extern SingletonSource DAT_145a8ad80;
Singleton* FUN_140d26320(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fa10()
{
    if (!DAT_145a73d40)
        DAT_145a73d40 = FUN_140d26320(&DAT_145a8ad80);
}
}   // namespace f4m_140d2fa10

// @f4 0x140d2fa40
namespace f4m_140d2fa40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d58;
extern SingletonSource DAT_145aa1a00;
Singleton* FUN_140d263d0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fa40()
{
    if (!DAT_145a73d58)
        DAT_145a73d58 = FUN_140d263d0(&DAT_145aa1a00);
}
}   // namespace f4m_140d2fa40

// @f4 0x140d2fa70
namespace f4m_140d2fa70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d68;
extern SingletonSource DAT_145aa3400;
Singleton* FUN_140d26480(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fa70()
{
    if (!DAT_145a73d68)
        DAT_145a73d68 = FUN_140d26480(&DAT_145aa3400);
}
}   // namespace f4m_140d2fa70

// @f4 0x140d2faa0
namespace f4m_140d2faa0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d60;
extern SingletonSource DAT_145aa2980;
Singleton* FUN_140d26570(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2faa0()
{
    if (!DAT_145a73d60)
        DAT_145a73d60 = FUN_140d26570(&DAT_145aa2980);
}
}   // namespace f4m_140d2faa0

// @f4 0x140d2fad0
namespace f4m_140d2fad0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d50;
extern SingletonSource DAT_145aa0a80;
Singleton* FUN_140d26620(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fad0()
{
    if (!DAT_145a73d50)
        DAT_145a73d50 = FUN_140d26620(&DAT_145aa0a80);
}
}   // namespace f4m_140d2fad0

// @f4 0x140d2fb00
namespace f4m_140d2fb00 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d30;
extern SingletonSource DAT_145a75d00;
Singleton* FUN_140d266d0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fb00()
{
    if (!DAT_145a73d30)
        DAT_145a73d30 = FUN_140d266d0(&DAT_145a75d00);
}
}   // namespace f4m_140d2fb00

// @f4 0x140d2fb30
namespace f4m_140d2fb30 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d48;
extern SingletonSource DAT_145a8bd00;
Singleton* FUN_140d267e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fb30()
{
    if (!DAT_145a73d48)
        DAT_145a73d48 = FUN_140d267e0(&DAT_145a8bd00);
}
}   // namespace f4m_140d2fb30

// @f4 0x140d2fb60
namespace f4m_140d2fb60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d18;
extern SingletonSource DAT_145a73d70;
Singleton* FUN_140d28ae0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fb60()
{
    if (!DAT_145a73d18)
        DAT_145a73d18 = FUN_140d28ae0(&DAT_145a73d70);
}
}   // namespace f4m_140d2fb60

// @f4 0x140d2fb90
namespace f4m_140d2fb90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d38;
extern SingletonSource DAT_145a89e00;
Singleton* FUN_140d26110(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fb90()
{
    if (!DAT_145a73d38)
        DAT_145a73d38 = FUN_140d26110(&DAT_145a89e00);
}
}   // namespace f4m_140d2fb90

// @f4 0x140d2fbc0
namespace f4m_140d2fbc0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d20;
extern SingletonSource DAT_145a73e00;
Singleton* FUN_140d261c0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fbc0()
{
    if (!DAT_145a73d20)
        DAT_145a73d20 = FUN_140d261c0(&DAT_145a73e00);
}
}   // namespace f4m_140d2fbc0

// @f4 0x140d2fbf0
namespace f4m_140d2fbf0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d28;
extern SingletonSource DAT_145a74d80;
Singleton* FUN_140d26270(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fbf0()
{
    if (!DAT_145a73d28)
        DAT_145a73d28 = FUN_140d26270(&DAT_145a74d80);
}
}   // namespace f4m_140d2fbf0

// @f4 0x140d2fc20
namespace f4m_140d2fc20 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d40;
extern SingletonSource DAT_145a8ad80;
Singleton* FUN_140d26320(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fc20()
{
    if (!DAT_145a73d40)
        DAT_145a73d40 = FUN_140d26320(&DAT_145a8ad80);
}
}   // namespace f4m_140d2fc20

// @f4 0x140d2fc50
namespace f4m_140d2fc50 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d58;
extern SingletonSource DAT_145aa1a00;
Singleton* FUN_140d263d0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fc50()
{
    if (!DAT_145a73d58)
        DAT_145a73d58 = FUN_140d263d0(&DAT_145aa1a00);
}
}   // namespace f4m_140d2fc50

// @f4 0x140d2fc80
namespace f4m_140d2fc80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d68;
extern SingletonSource DAT_145aa3400;
Singleton* FUN_140d26480(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fc80()
{
    if (!DAT_145a73d68)
        DAT_145a73d68 = FUN_140d26480(&DAT_145aa3400);
}
}   // namespace f4m_140d2fc80

// @f4 0x140d2fcb0
namespace f4m_140d2fcb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d60;
extern SingletonSource DAT_145aa2980;
Singleton* FUN_140d26570(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fcb0()
{
    if (!DAT_145a73d60)
        DAT_145a73d60 = FUN_140d26570(&DAT_145aa2980);
}
}   // namespace f4m_140d2fcb0

// @f4 0x140d2fce0
namespace f4m_140d2fce0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d50;
extern SingletonSource DAT_145aa0a80;
Singleton* FUN_140d26620(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fce0()
{
    if (!DAT_145a73d50)
        DAT_145a73d50 = FUN_140d26620(&DAT_145aa0a80);
}
}   // namespace f4m_140d2fce0

// @f4 0x140d2fd10
namespace f4m_140d2fd10 {
struct ReferenceCleanupQueue
{
    ReferenceCleanupQueue* FUN_140d266d0();
};

extern ReferenceCleanupQueue* DAT_145a73d30;
extern ReferenceCleanupQueue DAT_145a75d00;

void FUN_140d2fd10()
{
    if (!DAT_145a73d30)
        DAT_145a73d30 = DAT_145a75d00.FUN_140d266d0();
}
}   // namespace f4m_140d2fd10

// @f4 0x140d2fd40
namespace f4m_140d2fd40 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d48;
extern SingletonSource DAT_145a8bd00;
Singleton* FUN_140d267e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fd40()
{
    if (!DAT_145a73d48)
        DAT_145a73d48 = FUN_140d267e0(&DAT_145a8bd00);
}
}   // namespace f4m_140d2fd40

// @f4 0x140d2fd70
namespace f4m_140d2fd70 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a73d18;
extern SingletonSource DAT_145a73d70;
Singleton* FUN_140d28ae0(SingletonSource* source);

// Creates the global object on first use.
void FUN_140d2fd70()
{
    if (!DAT_145a73d18)
        DAT_145a73d18 = FUN_140d28ae0(&DAT_145a73d70);
}
}   // namespace f4m_140d2fd70

// @f4 0x140d2fda0
namespace f4m_140d2fda0 {
struct Object;
struct Type_145a73360;

struct Object
{
	char pad00[0x80];
	unsigned char u80;
};

struct Type_145a73360
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type_145a73360* DAT_145a73360;

unsigned char FUN_140d2fda0(Object* apThis)
{
	if (apThis->u80)
	{
	Type_145a73360* v0 = DAT_145a73360;
	unsigned int v1 = v0->u360 >> 1;
	if (!v0 || !((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140d2fda0

// @f4 0x140d2fdd0
namespace f4m_140d2fdd0 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int FUN_140d2fdd0() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::FUN_140d2fdd0() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fdd0

// @f4 0x140d2fe00
namespace f4m_140d2fe00 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int FUN_140d2fe00() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::FUN_140d2fe00() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe00

// @f4 0x140d2fe30
namespace f4m_140d2fe30 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d2fe30() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_140d2fe30() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe30

// @f4 0x140d2fe60
namespace f4m_140d2fe60 {
struct Queue_140d2fe60
{
    char pad000[0x680];
    volatile uint32_t readIndex;         // 0x680
    char pad684[0xfc];
    volatile uint32_t writeIndex;        // 0x780
    char pad784[0xeb8 - 0x784];
    int32_t extraCount;         // 0xeb8

    int Count() const
    {
        int write = writeIndex & 0x7f;
        int read = readIndex & 0x7f;
        if (write >= read)
            return write - read;
        return write - read + 0x80;
    }

    int FUN_140d2fe60();
};

int Queue_140d2fe60::FUN_140d2fe60()
{
    return extraCount + Count();
}
}   // namespace f4m_140d2fe60

// @f4 0x140d2fe90
namespace f4m_140d2fe90 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d2fe90() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_140d2fe90() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2fe90

// @f4 0x140d2fec0
namespace f4m_140d2fec0 {
// A position in an 8-slot ring.  src: reasoned name
struct RingIndex {
    int value;
    int Slot() const { return value & 7; }
};

// A queue with an 8-slot ring: read slot at +0x180, write slot at +0x280, overflow count at +0x638.  src: reasoned name
struct RingQueue {
    char unknown000[0x180];
    RingIndex readIndex;
    char unknown184[0xfc];
    RingIndex writeIndex;
    char unknown284[0x3b4];
    int overflowCount;

    int FUN_140d2fec0() const;
};

// The number of queued items: the ring's fill plus the overflow.
int RingQueue::FUN_140d2fec0() const
{
    int wv = writeIndex.value;
    int rv = readIndex.value & 7;
    int fill = (wv & 7) >= rv ? (wv & 7) - rv : (wv & 7) - rv + 8;
    return fill + overflowCount;
}
}   // namespace f4m_140d2fec0

// @f4 0x140d2fef0
namespace f4m_140d2fef0 {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x380];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t FUN_140d2fef0(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace f4m_140d2fef0

// @f4 0x140d2ff20
namespace f4m_140d2ff20 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_140d2ff20() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_140d2ff20() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_140d2ff20

// @f4 0x140d2ff50
namespace f4m_140d2ff50 {
// src: PC_PDB_2019 0x140d2ff50
// CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy,
//   ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::ItemCount() const
// (Game/Misc/DeferredDeleter.cpp, vtable slot 4). The class template is
// instantiated on anonymous-namespace policies, so the function goes by its
// address. Only the fields ItemCount reads have names; the rest of each member
// is padding of the size the PDB gives.

struct UnknownBlock80
{
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
};

// One ring cursor on its own 0x100-byte line. The cursor runs freely and is
// wrapped with the ring's power-of-two mask when read.
struct RingCursorLine
{
    volatile unsigned int uiIndex;           // +0x00
    unsigned int uiUnknown04;                // +0x04
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// Read and write cursors of a ring of N entries; the read cursor line sits
// directly in front of the write cursor line.
template <int N>
struct RingCursors
{
    RingCursorLine ReadCursor;               // +0x000
    RingCursorLine WriteCursor;              // +0x100

    int Count() const
    {
        int iWrite = (int)(WriteCursor.uiIndex & (N - 1));
        int iRead = (int)(ReadCursor.uiIndex & (N - 1));
        if (iWrite >= iRead)
            return iWrite - iRead;
        return iWrite - iRead + N;
    }
};

// QueueWithOverflow<ObjectRefHandle,64>, size 0xD80: a 128-entry ring plus
// what is presumably the count of items held in the overflow storage.
struct ReferenceItemQueue
{
    UnknownBlock80 Unknown000[10];           // +0x000
    RingCursors<128> Ring;                   // +0x500
    UnknownBlock80 Unknown700[12];           // +0x700
    void* pUnknownD00;
    void* pUnknownD08;
    void* pUnknownD10;
    void* pUnknownD18;
    void* pUnknownD20;
    void* pUnknownD28;
    void* pUnknownD30;
    unsigned int uiOverflowCount;            // +0xD38
    unsigned int uiUnknownD3C;               // +0xD3C
    void* pUnknownD40;
    void* pUnknownD48;
    void* pUnknownD50;
    void* pUnknownD58;
    void* pUnknownD60;
    void* pUnknownD68;
    void* pUnknownD70;
    void* pUnknownD78;
};

// ReferenceHandleProcessPolicy<ReferenceQueuePolicy>, size 0x12500: a
// 4096-entry ring plus a count of items being processed.
struct ReferenceProcessPolicy
{
    UnknownBlock80 Unknown00000[0x141];      // +0x00000
    RingCursors<4096> Ring;                  // +0x0A080
    UnknownBlock80 Unknown0A280[0x104];      // +0x0A280
    void* pUnknown12480;
    void* pUnknown12488;
    void* pUnknown12490;
    void* pUnknown12498;
    void* pUnknown124A0;
    void* pUnknown124A8;
    void* pUnknown124B0;
    unsigned int uiPendingCount;             // +0x124B8
    unsigned int uiUnknown124BC;             // +0x124BC
    void* pUnknown124C0;
    void* pUnknown124C8;
    void* pUnknown124D0;
    void* pUnknown124D8;
    void* pUnknown124E0;
    void* pUnknown124E8;
    void* pUnknown124F0;
    void* pUnknown124F8;
};

struct ReferenceCleanupQueue
{
    void* vtable;                            // +0x00 IGCQueue
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    ReferenceItemQueue ItemQueue;            // +0x80
    UnknownBlock80 ItemCleanupPolicy;        // +0xE00
    ReferenceProcessPolicy ItemProcessPolicy;// +0xE80
};

unsigned int FUN_140d2ff50(const ReferenceCleanupQueue* self)
{
    unsigned int uiQueued = self->ItemQueue.Ring.Count();
    unsigned int uiOverflow = self->ItemQueue.uiOverflowCount;
    return uiQueued + self->ItemProcessPolicy.Ring.Count()
         + self->ItemProcessPolicy.uiPendingCount + uiOverflow;
}
}   // namespace f4m_140d2ff50

// @f4 0x140d2ffc0
namespace f4m_140d2ffc0 {
// A fixed-size ring of pointers shared between threads; the two cursors run freely and are masked on use.
template <class T, int Size>
struct BSTRingQueue {
    int Count() const
    {
        const int iWrite = iWriteIndex & (Size - 1);
        const int iRead = iReadIndex & (Size - 1);
        if (iWrite >= iRead) {
            return iWrite - iRead;
        }
        return iWrite - iRead + Size;
    }

    T* apItems[Size];
    volatile int iReadIndex;
    char unk004[0xFC];
    volatile int iWriteIndex;
    char unk104[0xFC];
};

// A ring of pointers with a second store for what does not fit in it.
template <class T, int Size>
struct BSTOverflowQueue {
    unsigned int Count() const
    {
        const unsigned int uiRing = Ring.Count();
        const unsigned int uiOverflow = uiOverflowCount;
        return uiRing + uiOverflow;
    }

    BSTRingQueue<T, Size> Ring;
    T* apOverflow[Size];
    char unkOverflow[0x238];
    volatile unsigned int uiOverflowCount;
};

class TempEffect;

// The interface of the deferred cleanup queues.
class ICleanupQueue {
public:
    virtual ~ICleanupQueue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual unsigned int ItemCount() const = 0;
};

// The temporary effects waiting to be cleaned up, in a small queue and a large one.
class TempEffectCleanupQueue : public ICleanupQueue {
public:
    virtual unsigned int ItemCount() const;

    char unk008[0xF8];
    BSTOverflowQueue<TempEffect, 32> SmallQueue;
    char unk740[0x4140];
    BSTOverflowQueue<TempEffect, 4096> LargeQueue;
};

// src: PC_PDB_2019 0x140d2ffc0
unsigned int TempEffectCleanupQueue::ItemCount() const
{
    return SmallQueue.Count() + LargeQueue.Count();
}
}   // namespace f4m_140d2ffc0
