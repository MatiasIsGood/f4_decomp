// src/f4staging/f4blk_140bc0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>

// @f4 0x140bcc050
namespace f4m_140bcc050 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class ActorValueInfo;

class ActorValue {
public:
    char pad00[0x100];
    ActorValueInfo *pIntelligence;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T &QInstance();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

struct PlayerCharacterBase {
    virtual ~PlayerCharacterBase();
    char pad08[0x50];
};

class PlayerCharacter : public PlayerCharacterBase, public ActorValueOwner {
};

namespace GamePlayFormulas {
unsigned GetHackingWordCount(float afPlayerIntelligence);
}

namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
}

namespace BSTArrayInternal {
void SwapElements(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned aiElemSize);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS &arOther);
    ~BSFixedStringCS();
    const char *QString() const;

private:
    const char *pData;
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void *pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned auiSize) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    struct iterator {
        T *cur;
        Page *page;
        iterator() {}
        iterator(T *c, Page *p) : cur(c), page(p) {}
        bool operator!=(const iterator &o) const { return cur != o.cur; }
        T &operator*() const { return *cur; }
        void operator++() {
            ++cur;
            if (cur >= page->items + N) {
                page = page->next;
                if (page)
                    cur = page->items;
            }
        }
    };

    BSTObjectArena() : head(0), tailNext(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena();

    void PopPage() {
        Page *n = head->next;
        if (head == tail) {
            pEnd = 0;
            pBegin = 0;
            tailNext = &head;
            tail = 0;
        } else {
            pBegin = n->items;
        }
        head->next = freePages;
        freePages = head;
        head = n;
    }
    T *EndCursor() {
        T *e = pEnd;
        if (tail && e >= tail->items + N) {
            Page *n = tail->next;
            if (n)
                e = n->items;
        }
        return e;
    }
    iterator end() { return iterator(EndCursor(), 0); }
    iterator begin() { return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head); }
    __forceinline void Clear() {
        for (; size; --size) {
            pBegin->~T();
            ++pBegin;
            if (pBegin >= head->items + N)
                PopPage();
        }
        while (head)
            PopPage();
        tailNext = &head;
        tail = 0;
        pEnd = 0;
        pBegin = 0;
    }
    __forceinline void Push(const T &arValue) {
        if (!tail || pEnd == tail->items + N) {
            Page *p = freePages;
            if (p)
                freePages = p->next;
            else
                p = static_cast<Page *>(this->Allocate(sizeof(Page)));
            if (p) {
                p->next = 0;
                *tailNext = p;
                tailNext = &p->next;
                tail = p;
            } else {
                tail = 0;
            }
            pEnd = reinterpret_cast<T *>(tail);
            if (!pBegin)
                pBegin = pEnd;
        }
        ++size;
        T *slot = pEnd++;
        new (slot) T(arValue);
    }

    Page *head;
    Page **tailNext;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
};

extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

struct HeapFunctor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
};

extern void FUN_140bcf380(void *self, unsigned auiRoot, unsigned auiCount, void *arCompare);

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T &operator[](unsigned auiIndex) { return static_cast<T *>(data)[auiIndex]; }
    void Add(const T &arItem) {
        unsigned uiCapacity = capacity;
        HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned uiIndex = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), uiCapacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (&static_cast<T *>(data)[uiIndex]) T(arItem);
    }
    template <class Compare>
    void Sort() {
        Compare aCompare;
        if (size > 1) {
            for (int i = (size >> 1) - 1; i >= 0; --i)
                FUN_140bcf380(this, i, size, &aCompare);
            for (int i = size - 1; i > 0; --i) {
                char temp[sizeof(T)];
                BSTArrayInternal::SwapElements(&(*this)[0], &(*this)[i], temp, sizeof(T));
                FUN_140bcf380(this, 0, i, &aCompare);
            }
        }
    }
};

namespace HackingGame {
struct WordBucket {
    unsigned __int64 uiID;
    BSTArray<BSFixedStringCS> DataA;
};

struct GameWord {
    GameWord(const BSFixedStringCS &arText, unsigned auiPosition) : Text(arText), uiPosition(auiPosition), bRemoved(false) {}
    BSFixedStringCS Text;
    unsigned uiPosition;
    bool bRemoved;
};

struct GameWordCompare {
};

void ParseDictionaryFile();
void ChooseGameWords();

inline unsigned CountMatches(const char *apWord, const char *apOther) {
    unsigned uiMatches = 0;
    if (apWord && apOther) {
        for (unsigned i = 0; apWord[i] && apOther[i]; ++i) {
            uiMatches += apWord[i] == apOther[i];
        }
    }
    return uiMatches;
}
}

extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_145a68d54;
extern BSTArray<HackingGame::WordBucket> DAT_145a68e80;
extern BSTArray<HackingGame::GameWord> DAT_145a68e98;
extern unsigned DAT_14378290c;

// src: PC_PDB_2019 0x140bcc050
void HackingGame::ChooseGameWords() {
    PlayerCharacter *pPlayer = DAT_145aa4388;
    ActorValueInfo *pIntelligence = BSTSingletonImplicit<ActorValue>::QInstance().pIntelligence;
    unsigned uiWordCount = GamePlayFormulas::GetHackingWordCount(pPlayer->GetActorValue(*pIntelligence));
    if (DAT_145a68d54 == 0 || uiWordCount == 0)
        return;
    if (DAT_145a68e80.size == 0)
        ParseDictionaryFile();
    unsigned uiBucket = 0xffffffff;
    for (unsigned i = 0; i < DAT_145a68e80.size && uiBucket == 0xffffffff; ++i) {
        if (DAT_145a68e80[i].uiID == DAT_145a68d54)
            uiBucket = i;
    }
    if (uiBucket >= DAT_145a68e80.size)
        return;
    BSTObjectArena<BSFixedStringCS, BSTObjectArenaScrapAlloc, 32> chosenWords;
    unsigned uiMaxTally = (uiWordCount - 2) / DAT_145a68d54 + 1;
    unsigned uiAttempts = 0;
    bool bDone = false;
    while (!bDone) {
        unsigned __int64 uiEndTime = GetTickCount64() + 100;
        while (chosenWords.size != uiWordCount && GetTickCount64() < uiEndTime) {
            chosenWords.Clear();
            WordBucket &bucket = DAT_145a68e80[uiBucket];
            for (unsigned i = 0; i < bucket.DataA.size; ++i) {
                unsigned j = BSRandom::UnsignedInt(bucket.DataA.size);
                if (i != j) {
                    const char **ppA = reinterpret_cast<const char **>(&bucket.DataA[i]);
                    const char **ppB = reinterpret_cast<const char **>(&bucket.DataA[j]);
                    const char *pTemp = *ppA;
                    *ppA = *ppB;
                    *ppB = pTemp;
                }
            }
            for (unsigned i = 0; chosenWords.size < uiWordCount && i < DAT_145a68e80[uiBucket].DataA.size; ++i) {
                unsigned char uctally[8];
                memset(uctally, 0, sizeof(uctally));
                bool bAdd = true;
                for (BSFixedStringCS &word : chosenWords) {
                    const char *pChosen = word.QString();
                    unsigned uiMatches = CountMatches(DAT_145a68e80[uiBucket].DataA[i].QString(), pChosen);
                    if (uiMatches == DAT_145a68d54) {
                        bAdd = false;
                    } else if (chosenWords.size < uiWordCount - 1) {
                        if (uiMatches == 0 && BSRandom::UnsignedInt(10) >= uiAttempts)
                            bAdd = false;
                        else
                            bAdd = true;
                    } else if (uiMatches < 8 && ++uctally[uiMatches] > uiMaxTally) {
                        bAdd = false;
                    } else {
                        bAdd = true;
                    }
                }
                if (bAdd) {
                    BSFixedStringCS *pWords = static_cast<BSFixedStringCS *>(DAT_145a68e80[uiBucket].DataA.data);
                    chosenWords.Push(pWords[i]);
                }
            }
        }
        if (chosenWords.size == uiWordCount) {
            bDone = true;
        } else if (++uiAttempts == 10) {
            uiAttempts = 0;
            ++uiMaxTally;
            bDone = uiMaxTally > uiWordCount / 2;
        }
    }
    unsigned uiRange = 385 - DAT_145a68d54;
    bool bFits = true;
    for (auto it = chosenWords.begin(), itEnd = chosenWords.end(); bFits && it != itEnd; ++it) {
        unsigned char ucTries = 0;
        unsigned uiPosition;
        do {
            bFits = true;
            uiPosition = BSRandom::UnsignedInt(uiRange);
            for (unsigned j = 0; bFits && j < DAT_145a68e98.size; ++j) {
                unsigned uiOther = DAT_145a68e98[j].uiPosition;
                int iLow = uiOther - DAT_145a68d54 - 2;
                bFits = static_cast<unsigned>(iLow < 0 ? 0 : iLow) > uiPosition || uiPosition > uiOther + DAT_145a68d54 + 2;
            }
        } while (!bFits && ucTries++ < 100);
        if (bFits)
            DAT_145a68e98.Add(GameWord(*it, uiPosition));
    }
    DAT_145a68e98.Sort<GameWordCompare>();
    DAT_14378290c = BSRandom::UnsignedInt(DAT_145a68e98.size);
}
}   // namespace f4m_140bcc050

// @f4 0x140bcce20
namespace f4m_140bcce20 {
class BSFixedString {
public:
  const char *entry;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  const char *entry;
};
class TerminalMenu;
class TutorialEvent {
public:
  BSFixedString name;
  void *data;
  TutorialEvent(const BSFixedString &n) : name(n), data(0) {}
};
enum UI_MESSAGE_TYPE { HideMenu = 3 };
class UIMessageQueue {
public:
  void AddMessage(const BSFixedString &, enum UI_MESSAGE_TYPE);
};
extern class BSFixedString const &FUN_14204c570();
extern void FUN_140bcd1a0();
extern unsigned int FUN_140bcddc0(unsigned int auiIndex);
extern char const *FUN_141b42900(BSFixedStringCS const *self);
extern void FUN_1412be320(char const *apSoundNameA);
extern void FUN_140bcd3f0(int auiIndexMain, char const *apSelectionMain,
                          int auiIndexRunover, char const *apSelectionRunover);
extern void FUN_140bca1e0(TerminalMenu *self, char const *apText,
                          unsigned int auiHowLongMS);
extern bool FUN_140bca390(TerminalMenu *self);
extern void FUN_140b14510(void *self, class TutorialEvent const &arEvent);
struct HackWord {
  BSFixedStringCS text;
  unsigned pos;
};
extern HackWord *DAT_145a68e98;
extern unsigned char DAT_145a68d46;
extern unsigned __int64 DAT_145a68d58;
extern UIMessageQueue *DAT_1458d0ac8;
extern unsigned DAT_143782938, DAT_145a68ea8, DAT_145a68d54, DAT_145a68d50,
    DAT_14378293c;
extern char DAT_145a68f48[13], DAT_145a68f58[13];
struct BSString {
  const char *pData;
  const char *c_str() const { return pData ? pData : ""; }
  char operator[](size_t i) const { return c_str()[i]; }
};
extern BSString DAT_145a68ee0;
extern TerminalMenu *DAT_145a68c30;
struct ScriptEventSourceHolder {
  char sources[0x120];
  char tutorial;
};
extern ScriptEventSourceHolder *DAT_1458d0898;
namespace HackingGame {
// src: PC_PDB_2019 0x140bcce20
void Update(unsigned __int64 auiTime) {
  if (DAT_145a68d46 & 1) {
    if (DAT_145a68d46 & 4) {
      if (!DAT_145a68d58)
        DAT_145a68d58 = auiTime + 3000;
      if (auiTime > DAT_145a68d58) {
        UIMessageQueue *queue = DAT_1458d0ac8;
        queue->AddMessage(FUN_14204c570(), HideMenu);
      }
    } else if (DAT_145a68d46 & 2) {
      unsigned previous = DAT_143782938;
      int mainIndex, runover = -1;
      const char *response;
      FUN_140bcd1a0();
      if (DAT_143782938 >= DAT_145a68ea8 || previous != DAT_143782938) {
        if (DAT_143782938 < DAT_145a68ea8) {
          const HackWord &selected = DAT_145a68e98[DAT_143782938];
          mainIndex = FUN_140bcddc0(selected.pos);
          response = FUN_141b42900(&selected.text);
          const HackWord &current = DAT_145a68e98[DAT_143782938];
          unsigned next = (current.pos / 12 + 1) * 12;
          if (next - current.pos >= DAT_145a68d54) {
            strcpy_s(DAT_145a68f48,
                     strlen(FUN_141b42900(&DAT_145a68e98[DAT_143782938].text)) +
                         1,
                     FUN_141b42900(&current.text));
          } else {
            memset(DAT_145a68f48, 0, sizeof DAT_145a68f48);
            memset(DAT_145a68f58, 0, sizeof DAT_145a68f58);
            unsigned count = next - current.pos;
            for (unsigned i = 0; i < DAT_145a68d54; ++i) {
              if (i < count)
                DAT_145a68f48[i] =
                    FUN_141b42900(&DAT_145a68e98[DAT_143782938].text)[i];
              else
                DAT_145a68f58[i - count] =
                    FUN_141b42900(&DAT_145a68e98[DAT_143782938].text)[i];
            }
            runover = FUN_140bcddc0(next);
          }
          FUN_1412be320("UITerminalCharMultiple");
        } else {
          unsigned start = DAT_145a68d50;
          mainIndex = FUN_140bcddc0(start);
          if (DAT_14378293c < 384) {
            memset(DAT_145a68f48, 0, sizeof DAT_145a68f48);
            memcpy_s(DAT_145a68f48, sizeof DAT_145a68f48,
                     &DAT_145a68ee0.c_str()[mainIndex],
                     DAT_14378293c - start + 1);
            FUN_1412be320("UITerminalCharMultiple");
          } else {
            DAT_145a68f48[0] = DAT_145a68ee0[mainIndex];
            DAT_145a68f48[1] = 0;
            FUN_1412be320("UITerminalCharSingle");
          }
          response = DAT_145a68f48;
        }
        FUN_140bcd3f0(mainIndex, DAT_145a68f48, runover, DAT_145a68f58);
        FUN_140bca1e0(DAT_145a68c30, response, 5000);
      }
      DAT_145a68d46 &= ~2;
    }
  } else if (!FUN_140bca390(DAT_145a68c30)) {
    DAT_145a68d46 |= 3;
    FUN_140b14510(&DAT_1458d0898->tutorial,
                  TutorialEvent(BSFixedString("HackingEntered")));
  }
}
} // namespace HackingGame
}   // namespace f4m_140bcce20
