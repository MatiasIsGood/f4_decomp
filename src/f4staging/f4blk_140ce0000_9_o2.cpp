// src/f4staging/f4blk_140ce0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdarg.h>
#include <stdio.h>
#include <new>

// @f4 0x140ce9160
namespace f4m_140ce9160 {
// Loads a settings record from a save stream: checks the stream header string, then
// reads the version and, from version 11 on, the record's fields into the target.

extern __declspec(thread) int32_t DAT_146a8c9c0;   // current allocation context of this thread
extern const char* DAT_143789a38;                   // expected header string

struct StoredPair {
    int32_t first;
    int32_t second;
};
extern StoredPair DAT_145b5bc10;                    // default pair values

struct AllocationContextScope {
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct SaveLoader;
struct RecordReader;
struct LoadedRecord;

void FUN_140cda530(SaveLoader* loader, int32_t flags);
void FUN_140cda3e0(SaveLoader* loader, char* buffer, size_t length);
int32_t FUN_140cda4c0(SaveLoader* loader);
void FUN_140d069a0(RecordReader* reader);
void FUN_140d069d0(RecordReader* reader);
void FUN_140d06a10(RecordReader* reader, SaveLoader* loader);
void FUN_140d06e20(RecordReader* reader, void* destination, uint32_t size, uint32_t count);
const char* FUN_140d06c40(RecordReader* reader, char* buffer);
void* FUN_140152eb0(const char* editorID);
char* FUN_140042ee0(size_t size);
void FUN_140ce9a60(LoadedRecord* record, const char* text);
void FUN_140ce9980(LoadedRecord* record, const char* text);
void FUN_140ce99e0(LoadedRecord* record, const char* text);
void FUN_140ce9ac0(LoadedRecord* record, char* name);
void FUN_140cdacb0(LoadedRecord* record, int32_t first, int32_t second);

struct RecordReader {
    void* stream;
    uint64_t position;
    uint64_t size;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    template <class T> void Read(T& value) { FUN_140d06e20(this, &value, sizeof(T), sizeof(T)); }
};

struct NamedObject {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedForm {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NamedObject name;   // 0x20
};

struct Point2 {
    float x;
    float y;
    Point2() : x(0.0f), y(0.0f) {}
};

struct LoadedRecord {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t version;    // 0x30
    int32_t unk34;
    int32_t unk38;
    Point2 offset;      // 0x3c
    int32_t unk44;
    int32_t unk48;
    int32_t unk4C;
    int32_t unk50;
    int32_t unk54;
    int32_t unk58;
    int32_t unk5C;
    int32_t unk60;
    uint8_t unk64;
    bool invalid;       // 0x65
};

void FUN_140ce9160(SaveLoader* loader, LoadedRecord* record)
{
    AllocationContextScope scope;
    scope.Enter(0x58);
    FUN_140cda530(loader, 0);
    char header[260] = "";
    FUN_140cda3e0(loader, header, static_cast<uint32_t>(strlen(DAT_143789a38)));
    if (strcmp(header, DAT_143789a38) != 0) {
        record->invalid = true;
    } else {
        RecordReader reader;
        FUN_140d069a0(&reader);
        FUN_140d06a10(&reader, loader);
        int32_t version;
        reader.Read(version);
        record->version = version;
        if (version >= 11) {
            int32_t unk34 = 0;
            reader.Read(unk34);
            record->unk34 = unk34;
            FUN_140ce9a60(record, FUN_140d06c40(&reader, 0));
            int32_t unk38 = 0;
            reader.Read(unk38);
            record->unk38 = unk38;
            FUN_140ce9980(record, FUN_140d06c40(&reader, 0));
            FUN_140ce99e0(record, FUN_140d06c40(&reader, 0));
            NamedForm* form = static_cast<NamedForm*>(FUN_140152eb0(FUN_140d06c40(&reader, header)));
            if (form) {
                const char* name = form->name.GetName();
                size_t length = strlen(name);
                char* copy = FUN_140042ee0(length + 1);
                strcpy_s(copy, length + 1, name);
                FUN_140ce9ac0(record, copy);
            }
            int16_t unused = 0;
            reader.Read(unused);
            float offsetX = 0.0f;
            float offsetY = 0.0f;
            reader.Read(offsetX);
            reader.Read(offsetY);
            record->offset.x = offsetX;
            record->offset.y = offsetY;
            int32_t first;
            reader.Read(first);
            int32_t second;
            reader.Read(second);
            FUN_140cdacb0(record, first, second);
            StoredPair pair;
            pair.first = DAT_145b5bc10.first;
            pair.second = DAT_145b5bc10.second;
            reader.Read(pair.first);
            reader.Read(pair.second);
            record->unk44 = pair.first;
            record->unk48 = pair.second;
            record->unk4C = FUN_140cda4c0(loader);
        }
        FUN_140d069d0(&reader);
    }
    scope.Leave();
}
}   // namespace f4m_140ce9160

// @f4 0x140ce94c0
namespace f4m_140ce94c0 {
struct HeapManager;
struct ScrapHeap;
struct ImageReader;
struct RendererTextures;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern RendererTextures DAT_1461e0900;
extern const char* DAT_143789a98;
extern const char* DAT_143789a80;

// An interned engine string (one pointer).
struct FixedString {
    const char* data;
};

// A reference-counted texture object.
struct Texture {
    virtual ~Texture();
    virtual void DeleteThis();

    long refCount;          // 08
    uint32_t unk0c;         // 0c
    void* unk10;            // 10
    void* unk18;            // 18
    void* unk20;            // 20
    void* unk28;            // 28
    void* unk30;            // 30
    void* rendererTexture;  // 38
};

// A smart pointer to a texture.
struct TexturePointer {
    Texture* object;

    TexturePointer& operator=(Texture* texture)
    {
        Texture* old = object;
        if (old != texture) {
            _InterlockedIncrement(&texture->refCount);
            object = texture;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

void FUN_141b0f450(HeapManager* manager, int* state);
ScrapHeap* FUN_141b0e470(HeapManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, uint32_t size, uint32_t alignment);
void FUN_141b14580(ScrapHeap* heap, void* memory);
void FUN_140cda530(ImageReader* reader, uint32_t level);
void FUN_140cda3e0(ImageReader* reader, void* buffer, uint32_t size);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41e60(FixedString* string);
Texture* FUN_141ba5220(const FixedString* name, uint32_t flags, uint32_t extra);
void* FUN_141d0ee30(RendererTextures* textures, uint32_t width, uint32_t height, const void* pixels, bool a, bool b, uint32_t format, uint32_t usage, bool c);

// Reads one level of an image into scrap memory and wraps it in a new renderer texture.
void FUN_140ce94c0(TexturePointer* out, ImageReader* reader, uint32_t level, uint32_t width, uint32_t height, int alternate, uint32_t format)
{
    FUN_140cda530(reader, level);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    uint32_t size = width * height * 4;
    void* pixels = FUN_141b13f70(FUN_141b0e470(&DAT_1438cc980), size, 8);
    FUN_140cda3e0(reader, pixels, size);
    Texture* texture;
    {
        // The texture's name string only lives for the create call.
        FixedString name;
        texture = FUN_141ba5220(FUN_141b41d40(&name, alternate == 0 ? DAT_143789a80 : DAT_143789a98), 0, 0);
        FUN_141b41e60(&name);
    }
    texture->rendererTexture = FUN_141d0ee30(&DAT_1461e0900, width, height, pixels, false, false, format, 0x1c, false);
    *out = texture;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), pixels);
}
}   // namespace f4m_140ce94c0

// @f4 0x140ce9630
namespace f4m_140ce9630 {
extern "C" __declspec(dllimport) void __stdcall GetLocalTime(void* lpSystemTime);
extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const void* lpSystemTime, void* lpFileTime);
extern "C" __declspec(dllimport) int __stdcall LocalFileTimeToFileTime(const void* lpLocalFileTime, void* lpFileTime);
extern "C" void* DAT_142c17150;
extern "C" void* DAT_142c17158;
extern "C" void* DAT_142c17148;

extern "C" int FUN_140ce9630(void* out)
{
    uint8_t systemTime[16];
    uint8_t fileTime[8];
    GetLocalTime(systemTime);
    SystemTimeToFileTime(systemTime, fileTime);
    return LocalFileTimeToFileTime(fileTime, out);
}
}   // namespace f4m_140ce9630

// @f4 0x140ce96c0
namespace f4m_140ce96c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce96c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce96c0

// @f4 0x140ce9740
namespace f4m_140ce9740 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce9740(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce9740

// @f4 0x140ce97d0
namespace f4m_140ce97d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ce97d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce97d0

// @f4 0x140ce97f0
namespace f4m_140ce97f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ce97f0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce97f0

// @f4 0x140ce9840
namespace f4m_140ce9840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce9840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce9840

// @f4 0x140ce9890
namespace f4m_140ce9890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce9890(ManagedObject* const& object)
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
}   // namespace f4m_140ce9890

// @f4 0x140ce9980
namespace f4m_140ce9980 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140ce9980_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_140ce9980(FUN_140ce9980_Struct* self, void* param_rdx)
{
    void* old = self->unk18;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, old, false);
    self->unk18 = param_rdx;
}
}   // namespace f4m_140ce9980

// @f4 0x140ce99e0
namespace f4m_140ce99e0 {
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ce99e0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
}
}   // namespace f4m_140ce99e0

// @f4 0x140ce9a60
namespace f4m_140ce9a60 {
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ce9a60(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
}
}   // namespace f4m_140ce9a60

// @f4 0x140ce9ac0
namespace f4m_140ce9ac0 {
void FUN_141b0f450(char*, uint32_t*);
void FUN_141b0f2e0(char*, char*, uint32_t);
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ce9ac0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_1438cce00;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, value2, 0);
    *reinterpret_cast<char**>((arg0 + 0x28)) = arg1;
}
}   // namespace f4m_140ce9ac0

// @f4 0x140ce9b70
namespace f4m_140ce9b70 {
void FUN_141b10fd0();
void FUN_141b10d00(char*);
void FUN_141b10f40(char*, void*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c4a948[];
extern uint8_t DAT_143789ab0;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140ce9b70(char* arg0)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    FUN_141b10fd0();
    FUN_141b10d00((arg0 + 0x10));
    uint8_t value3 = DAT_143789ab0;
    if (value3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
        out1.f0 = DAT_142c4a948;
        out1.f8 = arg0;
        FUN_141b10f40((arg0 + 0x10), &out1, value4, 0x40, 0x8);
    }
    return arg0;
}
}   // namespace f4m_140ce9b70

// @f4 0x140ce9be0
namespace f4m_140ce9be0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// An array whose elements need their own teardown.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140cea110(bool freeMemory);
    void FUN_140ce9be0();
};

// Destroys every element, frees the block and tears down both array bases.
void ElementArray::FUN_140ce9be0()
{
    FUN_140cea110(true);
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140ce9be0

// @f4 0x140ce9c30
namespace f4m_140ce9c30 {
void FUN_140cea110();

void FUN_140ce9c30(void)
{
    FUN_140cea110();
    return;
}
}   // namespace f4m_140ce9c30

// @f4 0x140ce9c40
namespace f4m_140ce9c40 {
void FUN_140ce9c70(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_140ce9c70: it packs its arguments into a va_list and forwards them).
void FUN_140ce9c40(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_140ce9c70(target, format, args);
    va_end(args);
}
}   // namespace f4m_140ce9c40

// @f4 0x140ce9c70
namespace f4m_140ce9c70 {
// Formats a note and appends a heap copy of it to the save/load history.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Whether notes are recorded.
extern bool DAT_143789ab0;

// src: PC_PDB_2019 (class name)
class BGSSaveLoadHistory {
public:
    void AddNoteVarArgs(const char* format, char* args);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase notes;
};

// src: PC_PDB_2019 0x140ce9c70
void BGSSaveLoadHistory::AddNoteVarArgs(const char* format, char* args)
{
    if (!DAT_143789ab0) {
        return;
    }
    char buffer[1024];
    int length = vsprintf(buffer, format, args);
    if (length > 0) {
        char* note = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(note, length + 1, buffer);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = notes.AddUninitialized(functor, allocator.capacity, sizeof(char*));
        if (index != 0xFFFFFFFF) {
            new (static_cast<char**>(allocator.data) + index) char*(note);
        }
    }
}
}   // namespace f4m_140ce9c70

// @f4 0x140ce9e10
namespace f4m_140ce9e10 {
class BGSLoadGameBuffer;
class BGSSaveLoadFile;
class BGSSaveLoadHistory;
class BGSLoadGameBuffer {
public:
    void Load(BGSSaveLoadFile *);
    char * LoadStringA(char *);
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BGSSaveLoadHistory {
public:
    void Load(BGSSaveLoadFile * apFile);
};

extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c4a948;
uint8_t FUN_140d069a0(uint8_t *);
void FUN_140d069d0(uint8_t *);

uint32_t FUN_141b10d80(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool FUN_141b10f40(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x140ce9e10
void BGSSaveLoadHistory::Load(BGSSaveLoadFile * apFile)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apFile;
    uint64_t *v1;
    uint32_t v2;
    char *v3;
    uint32_t v4;
    uint32_t home_8;
    struct { uint8_t **f0; uint8_t *f1; } m_s58;
    uint8_t s48[48];

    FUN_140d069a0(s48);
    ((BGSLoadGameBuffer *)(s48))->Load((BGSSaveLoadFile *)(a1));
    home_8 = 0;
    ((BGSLoadGameBuffer *)(s48))->LoadDataEndian((void *)((uint8_t *)(&home_8)), 4, 4);
    if (*(int *)(self + 0x10) + home_8 > *(uint32_t *)(self + 8)) {
        m_s58.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s58.f1 = self;
        FUN_141b10f40((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0,*(uint32_t *)(self + 8), *(int *)(self + 0x10) + home_8,8);
    }
    for (v4 = 0; v4 < home_8; v4 = v4 + 1) {
        v3 = ((BGSLoadGameBuffer *)(s48))->LoadStringA((char *)0x0);
        m_s58.f0 = (uint8_t **)(&DAT_142c4a948);
        m_s58.f1 = self;
        v2 = FUN_141b10d80((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0, acc_8_1((uint8_t *)(self)),8);
        m_s58.f0 = (uint8_t **)(&DAT_142c496c8);
        if ((v2 != 0xffffffff) && (v1 = (uint64_t *)(*(int64_t *)self + (uint64_t)v2 * 8), v1 != (uint64_t *)0x0)) {
            *v1 = (uint64_t)(v3);
        }
    }
    FUN_140d069d0(s48);
    return;
}
}   // namespace f4m_140ce9e10

// @f4 0x140ce9f50
namespace f4m_140ce9f50 {
// src: PC_PDB_2019 0x140ce9f50 (BGSSaveLoadHistory::Rewind, Game/SaveGame/BGSSaveLoadHistory.cpp)
// Frees the notes from index aiCount on and drops them from the array.

extern char DAT_1438cc980[];          // the memory manager's storage (cbuffer)
extern unsigned int DAT_1438cce00;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

// src: PC_PDB_2019 (BGSSaveLoadHistory)
class BGSSaveLoadHistory
{
public:
    void Rewind(unsigned int aiCount);

    BSTArray<char*> Notes;   // 00
};

void BGSSaveLoadHistory::Rewind(unsigned int aiCount)
{
    if (aiCount < Notes.size) {
        uint32_t uiSize = Notes.size;
        for (uint32_t i = aiCount; i < uiSize; ++i) {
            char* pNote = Notes[i];
            MemoryManager::GetSingleton().Deallocate(pNote, false);
        }
        Notes.RemoveFast(aiCount, uiSize - aiCount);
    }
}
}   // namespace f4m_140ce9f50
