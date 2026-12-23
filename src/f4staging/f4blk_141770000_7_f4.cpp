// src/f4staging/f4blk_141770000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141777260
namespace f4m_141777260 {
struct hknpSpaceSplitter {
    struct Link {
        hkUint8 m_a;
        hkUint8 m_b;
        Link() {}
        Link(hkUint8 a, hkUint8 b) : m_a(a), m_b(b) {}
    };
    static void scheduleLinks(int n, int numLinks, Link* inLinks, Link* outLinks);
};

struct SplitterTarget_777260 {
    hkUint64 m_pad;
    hkArray<hknpSpaceSplitter::Link> m_links;

    void init(int n);
};

void SplitterTarget_777260::init(int n) {
    int numLinks = (n * (n + 1)) >> 1;
    hkArray<hknpSpaceSplitter::Link> links;
    for (int s = 0; s < n; ++s) {
        for (int i = 0; i + s < n; ++i) {
            hknpSpaceSplitter::Link l((hkUint8)i, (hkUint8)(i + s));
            links.pushBack(l);
        }
    }
    m_links.setSize(links.getSize());
    hknpSpaceSplitter::scheduleLinks(n, numLinks, links.begin(), m_links.begin());
}
}   // namespace f4m_141777260

// @f4 0x1417773c0
namespace f4m_1417773c0 {
extern void FUN_140fa0db0(void *self, int startBit, int numNewBits,
                          int fillValue);
struct OccupiedCells {
  hkArray<unsigned> words;
  int numBits;
  OccupiedCells(int n) : numBits(0) { FUN_140fa0db0(this, 0, n, 0); }
  int get(int index) const {
    return (words[hkLong(index) >> 5] >> (index & 31)) & 1;
  }
  void set(int index) { words[hkLong(index) >> 5] |= 1u << (index & 31); }
};
class hknpSpaceSplitter {
public:
  struct Link {
    unsigned char m_cellA, m_cellB;
  };
  static void scheduleLinks(int numCells, int numLinks, Link *sortedLinks,
                            Link *outLinks);
};

// src: PC_PDB_2019 0x1417773c0
void hknpSpaceSplitter::scheduleLinks(int numCells, int numLinks,
                                      Link *sortedLinks, Link *outLinks) {
  int numSlots = numCells / 2;
  int numRounds = numCells + 1;
  OccupiedCells ocBits(numCells * numRounds);
  hkArray<int> nextFree;
  nextFree.setSize(numRounds);
  for (int i = 0; i < nextFree.getSize(); ++i)
    nextFree[i] = 0;
  for (int i = 0; i < numLinks; ++i) {
    const Link &link = sortedLinks[i];
    int lastRound = -1;
    for (int round = 0; round < numRounds; ++round) {
      if (nextFree[round] >= numSlots)
        continue;
      lastRound = round;
      int cellA = round * numCells + link.m_cellA;
      int cellB = round * numCells + link.m_cellB;
      if (!ocBits.get(cellA) && !ocBits.get(cellB)) {
        outLinks[round * numSlots + nextFree[round]++] = link;
        ocBits.set(cellA);
        ocBits.set(cellB);
        goto placed;
      }
    }
    {
      int round = lastRound;
      int cellA = round * numCells + link.m_cellA;
      int cellB = round * numCells + link.m_cellB;
      outLinks[round * numSlots + nextFree[round]++] = link;
      ocBits.set(cellA);
      ocBits.set(cellB);
    }
  placed:;
  }
}
}   // namespace f4m_1417773c0

// @f4 0x141777690
namespace f4m_141777690 {
class hknpSpaceSplitter : public hkBaseObject {
public:
    enum SpaceSplitterType { SINGLE_CELL = 0 };
    struct Link {
        hkUint8 m_cellA, m_cellB;
        Link() {}
        Link(hkUint8 a, hkUint8 b):m_cellA(a),m_cellB(b) {}
    };
    hkArray<Link> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
    hkPadSpu<int> m_numGridCells;
    hkPadSpu<int> m_numLinks;
    hknpSpaceSplitter(SpaceSplitterType type);
    void setNumCells(int count);
};
class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter {
public:
    hknpSingleCellSpaceSplitter();
    virtual ~hknpSingleCellSpaceSplitter();
};
// src: PC_PDB_2019 0x141777690
hknpSingleCellSpaceSplitter::hknpSingleCellSpaceSplitter():hknpSpaceSplitter(SINGLE_CELL) {
    setNumCells(1);
    m_linksSortedForMultithreadedSolving.setSize(1);
    m_linksSortedForMultithreadedSolving[0] = Link(0,0);
}
}   // namespace f4m_141777690
