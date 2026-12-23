// src/f4staging/f4blk_1401b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x1401b1290
namespace f4m_1401b1290 {

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401b1290Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase)
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// The engine heap.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer members)
class MemoryManager {
public:
    // A block of scrap memory freed when it goes out of scope.
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();

    const char* pString;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The separators between the words of a keyword's editor ID.
extern const char DAT_142c5cf1c[];

class NiAVObject;

// src: f4decomp_symbols.json (BGSKeyword::IsType)
class BGSKeyword {
public:
    enum KeywordType {
        KT_FUNCTION_CALL = 8
    };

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
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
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
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual const char* GetFormEditorID() const;

    bool IsType(KeywordType aeType) const;
};

// A BSScrapArray<BSFixedString>.
struct Unknown1401b1290Array {
    Unknown1401b1290Array()
    {
        allocator.pHeap = nullptr;
        allocator.pBuffer = nullptr;
        allocator.uiBufferSize = 0;
        FUN_141b10d00(&base);
    }
    ~Unknown1401b1290Array()
    {
        Clear();
        FUN_141b10fc0(&base);
    }

    void Clear()
    {
        if (allocator.pBuffer) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.pBuffer);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(BSFixedString&& item)
    {
        Unknown1401b1290Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiBufferSize, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.pBuffer) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// What a keyword function is given: the words of the keyword, the keyword and the 3D.
struct Unknown1401b1290Parameters {
    Unknown1401b1290Parameters(const BGSKeyword* apKeyword, NiAVObject* ap3D) : pKeyword(apKeyword), p3D(ap3D) {}

    Unknown1401b1290Array Words;
    const BGSKeyword* pKeyword;
    NiAVObject* p3D;
};

typedef void (*Unknown1401b1290Function)(Unknown1401b1290Parameters& arParameters);

// One slot of the map: the name, its function and the next slot of the chain.
struct Unknown1401b1290Entry {
    const char* key;
    Unknown1401b1290Function value;
    Unknown1401b1290Entry* next;
};

// A position in the map, or nowhere.
struct Unknown1401b1290Iterator {
    explicit Unknown1401b1290Iterator(Unknown1401b1290Entry* entry) : entry(entry) {}

    Unknown1401b1290Entry* entry;
};

// A BSTHashMap<BSFixedString, function>.  src: modding community (BSTScatterTable layout)
struct Unknown1401b1290Map {
    Unknown1401b1290Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, Unknown1401b1290Function& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown1401b1290Entry* found = nullptr;
        if (entries) {
            Unknown1401b1290Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown1401b1290Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown1401b1290Entry* sentinel;
    void* unk20;
    Unknown1401b1290Entry* entries;
};

// The keyword functions by name.
extern Unknown1401b1290Map DAT_1436d9498;

namespace BGSKeywordFunc {
void RegisterFunctions();
void InterpretKeyword(NiAVObject* ap3D, const BGSKeyword* apKeyword);
}

// Splits the keyword's editor ID into words and runs the function the first word names.
// src: PC_PDB_2019 0x1401b1290
void BGSKeywordFunc::InterpretKeyword(NiAVObject* ap3D, const BGSKeyword* apKeyword)
{
    if (ap3D && apKeyword && apKeyword->IsType(BGSKeyword::KT_FUNCTION_CALL)) {
        RegisterFunctions();
        Unknown1401b1290Parameters parameters(apKeyword, ap3D);
        {
            const char* editorID = apKeyword->GetFormEditorID();
            uint32_t length = static_cast<uint32_t>(strlen(editorID)) + 1;
            MemoryManager::AutoScrapBuffer buffer(length, 8);
            char* text = static_cast<char*>(buffer.pPtr);
            strcpy_s(text, length, editorID);
            parameters.Words.Clear();
            char* ptokContext = nullptr;
            for (char* token = strtok_s(text, DAT_142c5cf1c, &ptokContext); token; token = strtok_s(nullptr, DAT_142c5cf1c, &ptokContext)) {
                parameters.Words.Add(BSFixedString(token));
            }
        }
        if (parameters.Words.base.size) {
            Unknown1401b1290Function pFunction = nullptr;
            DAT_1436d9498.GetAt(*static_cast<BSFixedString*>(parameters.Words.allocator.pBuffer), pFunction);
            if (pFunction) {
                pFunction(parameters);
            }
        }
    }
}
}   // namespace f4m_1401b1290
