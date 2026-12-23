// src/f4staging/f4blk_142820000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142821d20
namespace f4m_142821d20 {
class BSGeometry;
class BSShaderUtil;
class BSTriShape;
struct CanMergeStruct;
namespace BSCRC32 { void GenerateCRC(unsigned int &, void const *__restrict, unsigned int, unsigned int); }
namespace BSCRC32 { void GenerateCRC(unsigned int &, unsigned int, unsigned int); }
namespace BSGraphics { void FillCanMergeStruct(CanMergeStruct &, BSTriShape const &); }
void FUN_142821d20(uint8_t **apGeoms, uint32_t auiCount, bool abUndo);
class BSShaderUtil {
public:
    static void UndoTintGeometry(BSGeometry *);
};

struct NiColorA { float r, g, b, a; };

extern uint8_t DAT_1436cdad4;
extern NiColorA DAT_143848ca0;
extern NiColorA DAT_143848cd0;
extern NiColorA DAT_143848ce0;
extern NiColorA DAT_143848cf0;
extern NiColorA DAT_143848d00;
extern NiColorA DAT_143848d10;
extern NiColorA DAT_143848d20;

struct Entry { uint32_t key; uint32_t value; Entry *next; };
struct NoOp { };

void FUN_142822030(uint8_t *, const NiColorA &, bool);

void *ScatterAlloc(size_t);
void ScatterFree(void *);

struct BucketMap;
void FUN_1400363d0(BucketMap *m);
struct BucketMap {
    uint32_t pad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry *pSentinel;
    uint64_t pad18;
    Entry *pTable;
};

static Entry *GetFreeEntry(BucketMap *m)
{
    if (m->uiFree == 0) return 0;
    for (;;) {
        m->uiLastFree = (m->uiLastFree + 1) & (m->uiCapacity - 1);
        Entry *e = &m->pTable[m->uiLastFree];
        if (!e->next) return e;
    }
}

bool FUN_1400345a0(BucketMap *m, Entry *table, uint32_t hash, const uint32_t &key, const uint32_t &value, NoOp &op)
{
    __try {
    if (!table) return false;
    Entry *e = &table[hash & (m->uiCapacity - 1)];
    if (!e->next) {
        if (m->uiFree == 0) return false;
        --m->uiFree;
        e->key = key;
        e->value = value;
        e->next = m->pSentinel;
        return true;
    }
    Entry *p = e;
    do {
        if (p->key == key) { p->value = value; return true; }
        p = p->next;
    } while (p != m->pSentinel);
    Entry *f = GetFreeEntry(m);
    if (!f) return false;
    --m->uiFree;
    f->key = key;
    f->value = value;
    f->next = e->next;
    e->next = f;
    return true;
    } __finally { }
}

void FUN_1400363d0(BucketMap *m)
{
    __try {
    uint32_t oldCap = m->uiCapacity;
    Entry *oldTable = m->pTable;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry *t = (Entry *)ScatterAlloc(newCap * sizeof(Entry));
    for (uint32_t i = 0; i < newCap; i++) t[i].next = 0;
    m->pTable = t;
    m->uiCapacity = newCap;
    m->uiFree = newCap;
    m->uiLastFree = 0;
    if (oldTable) {
        for (uint32_t i = 0; i < oldCap; i++) {
            if (oldTable[i].next) {
                uint32_t h;
                NoOp op;
                BSCRC32::GenerateCRC(h, oldTable[i].key, 0);
                FUN_1400345a0(m, m->pTable, h, oldTable[i].key, oldTable[i].value, op);
            }
        }
        ScatterFree(oldTable);
    }
    } __finally { }
}

void FUN_140034fd0(BucketMap *m)
{
    if (m->pTable) {
        __try { ScatterFree(m->pTable); } __finally { }
        m->pTable = 0;
        m->uiCapacity = 0;
        m->uiFree = 0;
    }
}

struct BSTHashMap {
    uint64_t pad00;
    BucketMap kTable;
    BSTHashMap() { kTable.uiCapacity = 0; kTable.uiFree = 0; kTable.uiLastFree = 0; kTable.pSentinel = (Entry *)&DAT_1436cdad4; kTable.pTable = 0; }
    ~BSTHashMap() { FUN_140034fd0(&kTable); }

    static uint32_t CalcHash(const uint32_t &key) { uint32_t h; BSCRC32::GenerateCRC(h, key, 0); return h; }
    Entry *Find(const uint32_t &key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        Entry *result = 0;
        if (kTable.pTable) {
            Entry *e = &kTable.pTable[hash & (kTable.uiCapacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != kTable.pSentinel);
            }
        }
        return result;
    }
    bool GetAt(const uint32_t &key, uint32_t &value) const {
        Entry *e = Find(key);
        bool found = e != 0;
        if (found) { value = e->value; }
        return found;
    }
    void SetAt(const uint32_t &key, const uint32_t &value) {
        uint32_t hash = CalcHash(key);
        NoOp op;
        while (!FUN_1400345a0(&kTable, kTable.pTable, hash, key, value, op)) {
            FUN_1400363d0(&kTable);
        }
    }
};

class BSShaderProperty {
public:
    virtual void f00(); virtual void f01(); virtual void f02(); virtual void f03(); virtual void f04(); virtual void f05(); virtual void f06(); virtual void f07();
    virtual void f08(); virtual void f09(); virtual void f0a(); virtual void f0b(); virtual void f0c(); virtual void f0d(); virtual void f0e(); virtual void f0f();
    virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17();
    virtual void f18(); virtual void f19(); virtual void f1a(); virtual void f1b(); virtual void f1c(); virtual void f1d(); virtual void f1e(); virtual void f1f();
    virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void f24(); virtual void f25(); virtual void f26(); virtual void f27();
    virtual void f28(); virtual void f29(); virtual void f2a(); virtual void f2b(); virtual void f2c(); virtual void f2d(); virtual void f2e(); virtual void f2f();
    virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35();
    virtual int GetType();
};

void FUN_142821d20(uint8_t **apGeoms, uint32_t auiCount, bool abUndo)
{
    uint32_t uicrc;
    uint32_t uinumBuckets = 1;
    BSTHashMap bucketmap;
    NiColorA TintColors[19] = {
        DAT_143848ca0, DAT_143848cd0, DAT_143848ce0, DAT_143848cf0,
        DAT_143848d00, DAT_143848d10, DAT_143848d20,
        {0.5f, 0.0f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 0.5f, 0.0f, 1.0f},
        {0.0f, 0.5f, 0.5f, 1.0f},
        {0.5f, 0.0f, 0.5f, 1.0f},
        {1.0f, 0.5f, 0.0f, 1.0f},
        {1.0f, 0.0f, 0.5f, 1.0f},
        {0.5f, 1.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.5f, 1.0f},
        {0.5f, 0.0f, 1.0f, 1.0f},
        {0.0f, 0.5f, 1.0f, 1.0f},
    };
    auto ApplyTint = [&](uint8_t *pG, const NiColorA &kColor) {
        if (abUndo)
            BSShaderUtil::UndoTintGeometry((BSGeometry *)(pG));
        else
            FUN_142822030(pG, kColor, true);
    };
    for (uint32_t i = 0; i < auiCount; i++) {
        uint8_t *pGeom = apGeoms[i];
        if (pGeom && (*(BSShaderProperty **)(pGeom + 0x138))->GetType() == 8) {
            uint8_t cm[80];
            BSGraphics::FillCanMergeStruct(*(CanMergeStruct *)(cm), *(BSTriShape const *)(pGeom));
            
            BSCRC32::GenerateCRC(uicrc, (void const *__restrict)(cm), 0x50, 0);
            uint32_t uiBucket;
            if (!bucketmap.GetAt(uicrc, uiBucket)) {
                bucketmap.SetAt(uicrc, uinumBuckets);
                uiBucket = uinumBuckets++;
            }
            ApplyTint(pGeom, TintColors[uiBucket]);
        } else {
            ApplyTint(pGeom, TintColors[0]);
        }
    }
    
}
}   // namespace f4m_142821d20
