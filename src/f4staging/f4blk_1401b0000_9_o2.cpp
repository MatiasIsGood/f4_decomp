// src/f4staging/f4blk_1401b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1401b9080
namespace f4m_1401b9080 {
struct Def_1401b9080 {
	char pad[0x18];
	uint16_t flag0 : 1;
	uint16_t enabled : 1;
	bool IsEnabled() const { return enabled; }
};
struct Source_1401b9080 {
	char pad[0xe0];
	Def_1401b9080* def;
};

struct Table_1401b9080 {
	int x;
};

uint32_t* FUN_140411410(Source_1401b9080* src, uint32_t* out);
void FUN_141b107a0(uint32_t* out, uint32_t id, int flag);
void FUN_1401b9650(Table_1401b9080* table, void* a, uint32_t b, uint32_t* c, uint8_t* out);

struct Owner_1401b9080 {
	char pad0[0x58];
	Table_1401b9080 table;
	char pad1[0x78 - 0x58 - sizeof(Table_1401b9080)];
	void* member78;

	void FUN_1401b9080(Source_1401b9080* src);
};

void Owner_1401b9080::FUN_1401b9080(Source_1401b9080* src)
{
	if (src->def->IsEnabled()) {
		uint32_t tmp1;
		uint32_t* id = FUN_140411410(src, &tmp1);
		uint32_t converted;
		FUN_141b107a0(&converted, *id, 0);
		uint8_t tmp2;
		FUN_1401b9650(&table, member78, converted, id, &tmp2);
	}
}
}   // namespace f4m_1401b9080

// @f4 0x1401b9100
namespace f4m_1401b9100 {
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(const Point3& source) : x(source.x), y(source.y), z(source.z) {}
};

struct SegmentQuery
{
    Point3 origin;
    Point3 direction;
    float lengthSquared;

    SegmentQuery(const Point3& start, const Point3& end)
        : origin(start)
    {
        direction.x = end.x - origin.x;
        direction.y = end.y - origin.y;
        direction.z = end.z - origin.z;
        lengthSquared = (direction.y * direction.y + direction.x * direction.x)
                      + direction.z * direction.z;
    }
};

struct SegmentVisitor
{
    const SegmentQuery* query;
    uint32_t* result;
    const uint32_t* filter;
};

struct SegmentTable;
struct SegmentIndex
{
    uint32_t FUN_1401b9100(const Point3& start, const Point3& end, uint32_t filter);
};

void FUN_1401b9750(SegmentTable* table, const SegmentVisitor& visitor);

uint32_t SegmentIndex::FUN_1401b9100(const Point3& start, const Point3& end, uint32_t filter)
{
    const SegmentQuery query(start, end);
    uint32_t result = 0;
    const SegmentVisitor visitor = { &query, &result, &filter };
    const size_t segmentTableOffset = 0x58;
    SegmentTable* table = reinterpret_cast<SegmentTable*>(reinterpret_cast<uint8_t*>(this)
                                                         + segmentTableOffset);
    FUN_1401b9750(table, visitor);
    return result;
}
}   // namespace f4m_1401b9100

// @f4 0x1401b91b0
namespace f4m_1401b91b0 {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it does its work through, so it keeps
// its address.
//
// It fills two consecutive blocks of the object it is given, twelve bytes apart,
// by handing each position to the routine that does the reading.  That routine
// keeps its own place - it steps over the bytes it has taken one at a time - and
// hands the reader back for the next block, so the second read picks up where the
// first one stopped and the pair reads as one chain.  Nothing the routine reports
// about the object is looked at here: only the reader is passed along, and what
// the second read ends with is what this function hands back.
//
// The reader is only ever handed along and never inspected, so it is an
// incomplete type rather than a modelled layout.  The object is only ever pointed
// into: nothing is read from it or written to it here, twelve bytes is all the
// spacing of the two positions says about each block, and which fields of the
// object those positions belong to is not visible from here.
struct Stream;

extern Stream* FUN_1401b95d0(Stream* stream, void* position);

Stream* FUN_1401b91b0(char* object, Stream* stream)
{
    return FUN_1401b95d0(FUN_1401b95d0(stream, object), object + 0xc);
}
}   // namespace f4m_1401b91b0

// @f4 0x1401b9210
namespace f4m_1401b9210 {
// Stand-in for the form class used here: the check is the virtual at table offset 0x170,
// the forty-seventh slot.
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* FUN_140152c90(uint32_t formID);
void FUN_1401547a0(FormObject* form, int16_t kind, bool flag);

// Resolves the form, asks it whether it may be handled, and passes it on with mode 2.
int32_t FUN_1401b9210(void* context, uint32_t formID)
{
    FormObject* form = FUN_140152c90(formID);
    if (form && form->Unk170())
        FUN_1401547a0(form, 2, true);
    return 1;
}
}   // namespace f4m_1401b9210

// @f4 0x1401b9260
namespace f4m_1401b9260 {
class FormObject
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual bool Unk170();
};

FormObject* FUN_140152c90(uint32_t formID);
void FUN_1401547a0(FormObject* form, int16_t kind, bool flag);

int32_t FUN_1401b9260(uint32_t formID)
{
    FormObject* form = FUN_140152c90(formID);
    if (form && form->Unk170())
        FUN_1401547a0(form, 2, true);
    return 1;
}
}   // namespace f4m_1401b9260

// @f4 0x1401b92e0
namespace f4m_1401b92e0 {
struct SphereQuery1401b92e0 {
    uint16_t flags;
    uint8_t layer;
    uint8_t mode;
    float x;
    float y;
    float z;
    float radius;
};

struct QueryTarget1401b92e0 {
    char pad[0x40];
    float x;
    float y;
    float z;
    char pad4c[0x14];
    float radius;
};

struct CountingVisitor1401b92e0 {
    void* context;
    uint32_t* found;
    uint32_t* limit;

    int Visit(void* unused, QueryTarget1401b92e0& target);
};

extern uint8_t DAT_145a5cfb4;
bool FUN_1408c4fe0(void* context, SphereQuery1401b92e0* query);
bool FUN_1408c51a0(void* context, QueryTarget1401b92e0* target);

// src: reasoned name (counts targets that pass both tests; keeps going while under the limit)
int CountingVisitor1401b92e0::Visit(void* unused, QueryTarget1401b92e0& target)
{
    SphereQuery1401b92e0 query;
    query.flags = 0;
    query.layer = DAT_145a5cfb4;
    query.mode = 0;
    query.x = target.x;
    query.y = target.y;
    query.z = target.z;
    query.radius = target.radius;
    if (FUN_1408c4fe0(context, &query) && FUN_1408c51a0(context, &target))
        ++*found;
    return *found < *limit;
}
}   // namespace f4m_1401b92e0

// @f4 0x1401b93a0
namespace f4m_1401b93a0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401b93a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401b93a0

// @f4 0x1401b9420
namespace f4m_1401b9420 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401b9420(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401b9420

// @f4 0x1401b94b0
namespace f4m_1401b94b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401b94b0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401b94b0

// @f4 0x1401b9500
namespace f4m_1401b9500 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401b9500(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401b9500

// @f4 0x1401b9580
namespace f4m_1401b9580 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401b9580(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401b9580

// @f4 0x1401b95a0
namespace f4m_1401b95a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401b95a0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401b95a0

// @f4 0x1401b95d0
namespace f4m_1401b95d0 {
struct Stream_1401b95d0
{
    char pad00[0x10];
    const uint8_t* cursor;              // 0x10

    Stream_1401b95d0* FUN_1401b95d0(uint8_t* dst);
};

Stream_1401b95d0* Stream_1401b95d0::FUN_1401b95d0(uint8_t* dst)
{
    for (int i = 0; i < 2; ++i)
    {
        dst[0] = *cursor;
        ++cursor;
        dst[1] = *cursor;
        ++cursor;
        dst[2] = *cursor;
        ++cursor;
        dst[3] = *cursor;
        ++cursor;
        dst[4] = *cursor;
        ++cursor;
        dst[5] = *cursor;
        ++cursor;
        dst += 6;
    }
    return this;
}
}   // namespace f4m_1401b95d0

// @f4 0x1401b9650
namespace f4m_1401b9650 {
struct VisibilityEntry {
    uint32_t handle;
    uint8_t visibilityData[0x7c];
    VisibilityEntry* next;
    uint64_t storage;
};

struct VisibilityTable {
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    VisibilityEntry* chainEnd;

    bool FUN_1401b9650(VisibilityEntry* entries, uint32_t hash,
                       const uint32_t& handle, const void* predicate);
};

bool VisibilityTable::FUN_1401b9650(VisibilityEntry* entries, uint32_t hash,
                                    const uint32_t& handle, const void*) {
    bool removed = false;
    if (entries) {
        VisibilityEntry* entry = entries + ((capacity - 1) & hash);
        if (entry->next) {
            const uint32_t key = handle;
            VisibilityEntry* previous = 0;
            do {
                if (entry->handle == key) {
                    VisibilityEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd) {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1401b9650

// @f4 0x1401b9750
namespace f4m_1401b9750 {
// src: PC_PDB_2019 0x1401b9750

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QueryTarget1401b92e0
{
    float fData[28];
};

struct CountingVisitor1401b92e0
{
    int Visit(void* apUnused, QueryTarget1401b92e0& arTarget);
};

// src: PC_PDB_2019 (BSTScatterTableEntry of a handle/box pair)
struct VisibilityBoxEntry
{
    unsigned int uiHandle;
    __declspec(align(16)) float fBoxData[28];
    VisibilityBoxEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableBase), the fields ForEachImpl reads
class VisibilityBoxTable
{
public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    char pad08[0x20 - 0x08];
    VisibilityBoxEntry* pTable;
};

static bool IsEmpty(const VisibilityBoxEntry* cur, const VisibilityBoxEntry* end)
{
    return cur < end && cur->pNext == 0;
}

void FUN_1401b9750(const VisibilityBoxTable* t, CountingVisitor1401b92e0& aFunctor)
{
    VisibilityBoxEntry* end = 0;
    VisibilityBoxEntry* it = 0;
    VisibilityBoxEntry* pEnd = 0;
    if (t->pTable) {
        it = t->pTable;
        pEnd = t->pTable + t->uiCapacity;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (t->pTable)
        end = t->pTable + t->uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end) {
        if (eResult != BSContainer::kContinue)
            break;
        char cUnused;
        eResult = static_cast<BSContainer::ForEachResult>(
            aFunctor.Visit(&cUnused, *reinterpret_cast<QueryTarget1401b92e0*>(&it->fBoxData)));
        do {
            ++it;
        } while (it < pEnd && !it->pNext);
    }
}
}   // namespace f4m_1401b9750

// @f4 0x1401b9810
namespace f4m_1401b9810 {
struct Form
{
    typedef bool (*Predicate)(Form*);
    static const size_t EligibilitySlot = 0x170 / sizeof(Predicate);
    const Predicate* vtable;

    bool IsEligible()
    {
        return vtable[EligibilitySlot](this);
    }
};

Form* FUN_140152c90(uint32_t formID);
void FUN_1401547a0(Form* form, uint16_t flags, bool enabled);

struct Entry
{
    uint32_t formID;
    uint32_t changeFlags;
    void* data;
    void* previousData;
    void* auxiliaryData;
    Entry* next;
};

struct EntryIterator
{
    Entry* current;
    Entry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct ChangeTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const
    {
        EntryIterator iterator = { 0, 0 };
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void FUN_1401b9810();
};

void ChangeTable::FUN_1401b9810()
{
    EntryIterator iterator = Begin();
    Entry* end = End();
    for (; iterator.current != end; iterator.Advance())
    {
        Form* form = FUN_140152c90(iterator.current->formID);
        if (form && form->IsEligible())
            FUN_1401547a0(form, 2, true);
    }
}
}   // namespace f4m_1401b9810

// @f4 0x1401b98e0
namespace f4m_1401b98e0 {
class BGSObjectVisibilityManager
{
public:
    struct ObjectVisibilityData
    {
        NiPoint3 Min;
        NiPoint3 Max;
        ObjectVisibilityData& operator=(const ObjectVisibilityData& r) { Min.x = r.Min.x; Min.y = r.Min.y; Min.z = r.Min.z; Max.x = r.Max.x; Max.y = r.Max.y; Max.z = r.Max.z; return *this; }
    };
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
};

template <class Traits>
class BSTScatterTableKernel : Traits, BSTScatterTableDefaultHashPolicy<typename Traits::KeyType>
{
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;
};

typedef BGSObjectVisibilityManager::ObjectVisibilityData ObjectVisibilityData;
typedef BSTScatterTableEntry<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage> ObjectVisibilityEntry;
typedef BSTScatterTableTraits<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ObjectVisibilityEntry>, 8>
    ObjectVisibilityTableTraits;

// src: PC_PDB_2019 0x1401b98e0
template <>
template <>
bool BSTScatterTableKernel<ObjectVisibilityTableTraits>::GetAt<ObjectVisibilityData>(
    const ObjectVisibilityEntry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
    ObjectVisibilityData& aValue) const
{
    const Entry* found = 0;
    if (apTable)
    {
        const Entry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            const Key key = aKey;
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    const bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace f4m_1401b98e0

// @f4 0x1401b9970
namespace f4m_1401b9970 {
namespace BGSObjectVisibilityManager {
struct ObjectVisibilityData {
    NiPoint3 Min;
    NiPoint3 Max;
};
}

class BSStreamer {
public:
    class ScrapAllocator {
    protected:
        void Allocate();
        void Free();

        char* pBuffer;
        uint32_t uiSize;
    };

    class ScrapStream : public ScrapAllocator {
    public:
        ScrapStream(uint32_t auiSize, const uint16_t& arVersion)
        {
            uiSize = auiSize;
            Allocate();
            pCurrent = pBuffer;
            usVersion = arVersion;
        }
        void Release() { Free(); }

        char* GetBuffer() const { return pBuffer; }
        uint32_t GetSize() const { return uiSize; }

        void Read(void* apDest, size_t auiBytes)
        {
            char* pDest = static_cast<char*>(apDest);
            for (size_t i = 0; i < auiBytes; ++i) {
                *pDest++ = *pCurrent++;
            }
        }

        char* pCurrent;
        uint16_t usVersion;
    };
};

inline BSStreamer::ScrapStream& operator>>(BSStreamer::ScrapStream& arStream, NiPoint3& arPoint)
{
    arStream.Read(&arPoint, sizeof(NiPoint3));
    return arStream;
}

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t kHeaderData[0x29c];
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x1401b9970
template <>
bool TESFile::GetChunkDataStructStream<BGSObjectVisibilityManager::ObjectVisibilityData>(BGSObjectVisibilityManager::ObjectVisibilityData& aStruct)
{
    BSStreamer::ScrapStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool bResult = GetChunkData(buffer.GetBuffer(), buffer.GetSize());
    if (bResult) {
        buffer >> aStruct.Min >> aStruct.Max;
    }
    buffer.Release();
    return bResult;
}
}   // namespace f4m_1401b9970

// @f4 0x1401b9a20
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401b9a20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1401b9a20(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 40) {
            void*& next = *reinterpret_cast<void**>(entry + 32);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1401b9a20
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b9ae0
namespace f4m_1401b9ae0 {
struct OwnedObject;

struct HashEntry_1401b9ae0
{
    uint32_t key;                
    uint32_t unk04;              
    uint64_t unk08;              
    uint8_t value[0x70];         
    void* unk80;                 
    uint64_t unk88;              
};

struct HashTable_1401b9ae0
{
    int unk00;
    uint32_t count;      
    uint32_t limit;      
    uint32_t unk0C;      
    void* end;           
    int unk18;
    HashEntry_1401b9ae0* buckets;   
};

typedef void (*ReleaseEntryFn_1401b9ae0)(uint32_t* key, uint8_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t*, int*);
void FUN_141b0f2e0(uint64_t*,void*,int);

void FUN_1401b9ae0(HashTable_1401b9ae0* table, ReleaseEntryFn_1401b9ae0 release, bool freeBuckets)
{
    HashEntry_1401b9ae0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk80 != 0)
            {
                uint32_t key = entry->key;
                release(&key, entry->value);
                entry->unk80 = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1401b9ae0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (void*)((OwnedObject*)block), 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1401b9ae0

// @f4 0x1401b9ef0
namespace f4m_1401b9ef0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1401b9bc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1401bb310(Object* object);

// Retries an operation until it succeeds.
void FUN_1401b9ef0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1401b9bc0(object, object->field_20, value, id, arg, extra))
        FUN_1401bb310(object);
}
}   // namespace f4m_1401b9ef0

// @f4 0x1401b9f80
namespace f4m_1401b9f80 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1401b9d60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1401bb420(Object* object);

// Retries an operation until it succeeds.
void FUN_1401b9f80(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1401b9d60(object, object->field_20, value, id, arg, extra))
        FUN_1401bb420(object);
}
}   // namespace f4m_1401b9f80
