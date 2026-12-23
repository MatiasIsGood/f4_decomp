// src/f4staging/f4blk_1402a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"

// @f4 0x1402a6030
namespace f4m_1402a6030 {
// Stand-ins for the engine types whose layouts the shared headers do not carry yet.
enum CHUNK_ID
{
    CHUNK_TTGP = 0x50475454,
    CHUNK_TTEB = 0x42455454,
    CHUNK_TTEF = 0x46455454,
    CHUNK_CTDA = 0x41445443
};

class TESFile;

struct BGSLocalizedString
{
    void LoadChunk(TESFile& apFile);

    void* data;
};

struct TESCondition
{
    void Load(TESFile* apFile);

    void* head;
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);
};

class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry
        {
        public:
            virtual ~Entry();
            virtual void Unk_01();
            virtual void Unk_02();
            virtual void Unk_03();
            virtual void Unk_04(TESFile* apFile);

            void Load(TESFile* apFile);

            BGSLocalizedString localizedString;
            TESCondition condition;
            uint8_t unk18[6];
            uint8_t unk1E;
        };
    };
};

// src: PC_PDB_2019 0x1402a6030
void BGSCharacterTint::Template::Entry::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() != CHUNK_TTGP)
        return;

    localizedString.LoadChunk(*apFile);
    if (!apFile->NextChunk())
        return;

    if (apFile->GetTESChunk() == CHUNK_TTEB)
    {
        if (!apFile->NextChunk())
            return;
    }

    if (apFile->GetTESChunk() == CHUNK_TTEF)
    {
        uint16_t ussaveFlags = 0;
        apFile->GetChunkData(&ussaveFlags, 2);
        unk1E = static_cast<uint8_t>(ussaveFlags);
        if (!apFile->NextChunk())
            return;
    }

    while (apFile->GetTESChunk() == CHUNK_CTDA)
    {
        condition.Load(apFile);
        if (!apFile->NextChunk())
            return;
    }

    Unk_04(apFile);
}
}   // namespace f4m_1402a6030

// @f4 0x1402a6130
namespace f4m_1402a6130 {
extern "C" void FUN_141b42850(void* a, void* b);
extern "C" void FUN_14072ac20(void* a, void* b, uint32_t c);
extern "C" void FUN_141b41ed0(void* a, void* b);

struct Cls_1402a6130 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
};

static inline int Helper_1402a6130(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        ++r;
    }
    return r;
}

extern "C" void FUN_1402a6130(Cls_1402a6130* self, Cls_1402a6130* other)
{
    int a = Helper_1402a6130(other->unk18);
    int b = Helper_1402a6130(self->unk18);
    if (b == a) {
        FUN_141b42850(self->unk08, other->unk08);
        uint8_t v = other->unk1e;
        self->unk1e = v;
        FUN_14072ac20(self->unk10, other->unk10, 0);
    }
    int c = Helper_1402a6130(other->unk18);
    if (c == 0 || Helper_1402a6130(other->unk18) == 1) {
        FUN_141b41ed0(self->unk20, other->unk20);
        self->unk28 = other->unk28;
    }
}
}   // namespace f4m_1402a6130

// @f4 0x1402a61f0
namespace f4m_1402a61f0 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

struct TESFile;
uint32_t FUN_1401316e0(TESFile* file);
bool FUN_140131730(TESFile* file);
bool FUN_1401317f0(TESFile* file, void* data, uint32_t size);
bool FUN_140131a50(TESFile* file, char* buffer);

struct TerminalEntry {
    void FUN_1402a61f0(TESFile* file);

    uint8_t unk00[0x20];
    BSFixedString text;
    uint32_t type;
};

// Loads the entry text (TETT) and its type (TETB).
void TerminalEntry::FUN_1402a61f0(TESFile* file) {
    if (FUN_1401316e0(file) == 0x54455454) {
        char buffer[0x104];
        FUN_140131a50(file, buffer);
        text = buffer;
        if (FUN_140131730(file) && FUN_1401316e0(file) == 0x42455454) {
            uint32_t value = 0;
            FUN_1401317f0(file, &value, 4);
            type = value >= 5 ? 0 : value;
            FUN_140131730(file);
        }
    }
}
}   // namespace f4m_1402a61f0

// @f4 0x1402a62b0
namespace f4m_1402a62b0 {
namespace BSStreamer
{
    // src: PC_PDB_2019 (class name from LoadFrom's signature)
    class ScrapStreamer
    {
    public:
        // src: reasoned name
        template <class T> void Read(T& value) const
        {
            uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
            for (uint32_t i = 0; i < sizeof(T); ++i)
            {
                bytes[i] = *current++;
            }
        }

        void* unk00;
        void* unk08;
        mutable const uint8_t* current; // src: reasoned name
        uint16_t version;               // src: reasoned name
    };
}

namespace BGSCharacterTint
{
    namespace Template
    {
        // src: PC_PDB_2019 (class name)
        class Palette
        {
        public:
            // src: PC_PDB_2019 (class name)
            class ColorValue
            {
            public:
                // src: PC_PDB_2019 0x1402a62b0
                void LoadFrom(const BSStreamer::ScrapStreamer& stream);

                uint64_t color;      // src: reasoned name
                float alpha;         // src: reasoned name
                uint32_t blendOp;    // src: reasoned name
                uint16_t index;      // src: reasoned name
            };
        };
    }
}

// src: PC_PDB_2019 0x1402a62b0
void BGSCharacterTint::Template::Palette::ColorValue::LoadFrom(const BSStreamer::ScrapStreamer& stream)
{
    uint32_t colorID = 0;
    stream.Read(colorID);
    stream.Read(alpha);
    stream.Read(index);
    if (stream.version >= 0x6e)
    {
        stream.Read(blendOp);
    }
    color = colorID;
}
}   // namespace f4m_1402a62b0

// @f4 0x1402a63b0
namespace f4m_1402a63b0 {
struct S_1402a63b0 { char pad0[0x28]; uint32_t idx; char pad2c[4]; char* base; char pad38[8]; uint32_t count; };
float FUN_1402a63b0(S_1402a63b0* self)
{
    uint32_t i = self->idx;
    float r = 0.0f;
    if (i < self->count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        r = *(float*)(self->base + k * 8 + 8);
    }
    return r;
}
}   // namespace f4m_1402a63b0

// @f4 0x1402a63e0
namespace f4m_1402a63e0 {
struct Obj_1402a63e0 { char pad0[0x30]; uint32_t id; char pad34[0xc]; uint8_t flags; };
struct S_1402a63e0 { char pad0[0x28]; uint32_t idx; char pad2c[4]; Obj_1402a63e0** base; char pad38[8]; uint32_t count; };
uint32_t FUN_1402a63e0(S_1402a63e0* self)
{
    uint32_t i = self->idx;
    uint32_t r = 0xffffff;
    if (i < self->count) {
        uint64_t k = (uint64_t)i + (uint64_t)i * 2;
        Obj_1402a63e0* o = self->base[k];
        if (o) r = (o->flags & 2) ? 0 : o->id;
    }
    return r;
}
}   // namespace f4m_1402a63e0

// @f4 0x1402a6420
namespace f4m_1402a6420 {
struct StateEntry
{
    void* data;
    void* transition;
    uint16_t id;
};

struct StateTable
{
    uint32_t currentIndex;
    StateEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct StateController
{
    const StateTable& States() const
    {
        const size_t stateTableOffset = 0x28;
        return *reinterpret_cast<const StateTable*>(
            reinterpret_cast<const char*>(this) + stateTableOffset);
    }
};

uint16_t FUN_1402a6420(const StateController* controller)
{
    const StateTable& states = controller->States();
    uint16_t id = 0xffff;
    if (states.currentIndex < states.count)
        id = states.entries[states.currentIndex].id;
    return id;
}
}   // namespace f4m_1402a6420

// @f4 0x1402a6530
namespace f4m_1402a6530 {
struct Elem
{
    uint8_t  m_auGap00[0x10];
    uint16_t m_uField10;
    uint8_t  m_auGap12[6];
};

struct Self
{
    uint8_t  m_auGap00[0x30];
    Elem*    m_pField30;
    uint8_t  m_auGap38[8];
    uint32_t m_uField40;
};

int FUN_1402a6530(Self* self, uint16_t key)
{
    uint32_t count = self->m_uField40;
    int result = -1;
    uint32_t i = 0;
    Elem*& arr = self->m_pField30;
    do
    {
        if (i >= count)
            break;
        if (key == arr[i].m_uField10)
            result = (int)i;
        i++;
    } while (result == -1);
    return result;
}
}   // namespace f4m_1402a6530

// @f4 0x1402a66b0
namespace f4m_1402a66b0 {
struct Object;
struct Localm28;
struct Local8;

struct Member10_Object
{
	char data[0x18];
};

struct Member30_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned int u28;
	char pad2c[0x4];
	Member30_Object k30;
	unsigned int u40;
};

struct Localm28
{
	void* p0;
	void* p8;
	Object* p10;
};

struct Local8
{
	unsigned int u0;
};

void FUN_14072aae0(void*);
unsigned __int64 FUN_1402a8140(void*, void*, unsigned int);

unsigned __int64 FUN_1402a66b0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	FUN_14072aae0(&apThis->k10);
	kLocalm28.p0 = &auiArg1;
	kLocal8.u0 = 0;
	kLocalm28.p10 = apThis;
	kLocalm28.p8 = &kLocal8;
	unsigned __int64 r1 = FUN_1402a8140(&apThis->k30, &kLocalm28, 0);
	if (!apThis->u40)
	{
	apThis->u28 = 0xffffffff;
	}
	return r1;
}
}   // namespace f4m_1402a66b0

// @f4 0x1402a6720
namespace f4m_1402a6720 {
extern "C" void FUN_141b42850(void* dst, void* src);
extern "C" void FUN_14072ac20(void* dst, void* src, uint32_t a);
extern "C" void FUN_141b41ed0(void* dst, void* src);
extern "C" void FUN_1402a8410(void* dst, void* src);

struct Cls_1402a6720 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    int32_t unk18;
    uint8_t unk1c[2];
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20[8];
    uint32_t unk28;
    uint8_t unk2c[4];
    uint8_t unk30[8];
};

static inline int Classify_1402a6720(int32_t v)
{
    int r = 0;
    if (v >= 7) {
        r = (v >= 0x15) ? 1 : 0;
        r += 1;
    }
    return r;
}

extern "C" void FUN_1402a6720(Cls_1402a6720* self, Cls_1402a6720* other)
{
    int32_t edx = other->unk18;

    int a = Classify_1402a6720(edx);
    int32_t r8d = self->unk18;
    int c = Classify_1402a6720(r8d);
    if (c != a) {
        return;
    }

    int c2 = Classify_1402a6720(edx);
    int a2 = Classify_1402a6720(r8d);
    if (a2 == c2) {
        FUN_141b42850(&self->unk08, &other->unk08);
        uint8_t b = other->unk1e;
        self->unk1e = b;
        FUN_14072ac20(&self->unk10, &other->unk10, 0);
    }

    if (Classify_1402a6720(other->unk18) == 1) {
        FUN_141b41ed0(&self->unk20, &other->unk20);
        self->unk28 = other->unk28;
        FUN_1402a8410(&other->unk30, &self->unk30);
    }
}
}   // namespace f4m_1402a6720

// @f4 0x1402a6800
namespace f4m_1402a6800 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString::operator=)
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);

    const char* data;
};

// A plugin file being read chunk by chunk.
class Unknown1402a6800File;

uint32_t FUN_1401316e0(Unknown1402a6800File* file);
void FUN_140131a50(Unknown1402a6800File* file, char* text);
void FUN_140131730(Unknown1402a6800File* file);
void FUN_1401317f0(Unknown1402a6800File* file, void* data, uint32_t size);

class Unknown1402a6800File {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint16_t unk2b0;
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t unk2b8;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402a6800Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// One 24-byte entry of the chunk.
struct Unknown1402a6800Item {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

static const uint32_t kUnknown1402a6800ItemSize = sizeof(Unknown1402a6800Item);

// A temporary buffer that frees itself.
struct Unknown1402a6800Buffer {
    void* data;
};

void FUN_141b0ecc0(Unknown1402a6800Buffer* buffer, size_t size, uint32_t alignment) throw();
void FUN_141b0ed40(Unknown1402a6800Buffer* buffer) throw();

void FUN_1402a90c0(Unknown1402a6800File* file, Unknown1402a6800Item* items, uint32_t count);

// A BSTArray of 24-byte entries.
struct Unknown1402a6800Array {
    void Add(const Unknown1402a6800Item& item)
    {
        Unknown1402a6800Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown1402a6800ItemSize);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown1402a6800Item*>(allocator.data) + index) Unknown1402a6800Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The chunk types this object reads.
static const uint32_t kUnknown1402a6800ChunkTETT = 0x54455454;
static const uint32_t kUnknown1402a6800ChunkTECT = 0x43455454;
static const uint32_t kUnknown1402a6800ChunkTEDT = 0x44455454;

class Unknown1402a6800 {
public:
    void FUN_1402a6800(Unknown1402a6800File* file);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSFixedString unk20;
    uint32_t unk28;
    Unknown1402a6800Array unk30;
};

// Reads the text, the entries and the value chunks of the object.
void Unknown1402a6800::FUN_1402a6800(Unknown1402a6800File* file)
{
    if (FUN_1401316e0(file) == kUnknown1402a6800ChunkTETT) {
        char text[260];
        FUN_140131a50(file, text);
        unk20 = text;
        FUN_140131730(file);
    }
    if (FUN_1401316e0(file) == kUnknown1402a6800ChunkTECT) {
        uint32_t entrySize = file->unk2b0 < 0x6e ? 10 : 14;
        uint32_t count = file->unk2b8 / entrySize;
        Unknown1402a6800Buffer buffer;
        FUN_141b0ecc0(&buffer, count * sizeof(Unknown1402a6800Item), 8);
        Unknown1402a6800Item* items = static_cast<Unknown1402a6800Item*>(buffer.data);
        FUN_1402a90c0(file, items, count);
        for (uint32_t i = 0; i < count; ++i) {
            if (items[i].unk0c > 4) {
                items[i].unk0c = 0;
            }
            unk30.Add(items[i]);
        }
        FUN_140131730(file);
        FUN_141b0ed40(&buffer);
    }
    if (FUN_1401316e0(file) == kUnknown1402a6800ChunkTEDT) {
        FUN_1401317f0(file, &unk28, 4);
        FUN_140131730(file);
    }
}
}   // namespace f4m_1402a6800

// @f4 0x1402a69f0
namespace f4m_1402a69f0 {
// Owner of a float at 0x3c; the class is not identified yet.
class Unknown1402a69f0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    int unk38;
    float unk3c;

    float FUN_1402a69f0() const;
};

// Returns the float stored at 0x3c.
float Unknown1402a69f0::FUN_1402a69f0() const
{
    return unk3c;
}
}   // namespace f4m_1402a69f0

// @f4 0x1402a6a00
namespace f4m_1402a6a00 {
void FUN_141b42850(void* dest, const void* source);              // assigns the name string

void FUN_141b41ed0(void* dest, const void* source);              // copies a texture path string
void FUN_14072ac20(void* dest, const void* source, int flags);   // copies the condition list

// src: RTTI
class BGSCharacterTint
{
public:
    // src: RTTI
    class Template
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        // Copies another template of the same slot group.
        virtual void CopyFrom(const Template& other) // slot 3
        {
            int32_t group = other.GetGroup();
            if (GetGroup() == group)
            {
                FUN_141b42850(name, other.name);
                flag1E = other.flag1E;
                FUN_14072ac20(conditions, other.conditions, 0);
            }
        }

        // The slot group of the template: 0 for slots below 7, 1 below 21, 2 above.
        int32_t GetGroup() const
        {
            if (slot < 7)
                return 0;
            return slot >= 0x15 ? 2 : 1;
        }

        uint8_t       name[8]; // 0x08
        uint8_t       conditions[8]; // 0x10
        int32_t       slot;       // 0x18
        uint16_t      unk1C;
        uint8_t       flag1E;     // 0x1E
    };

    // src: RTTI
    class TextureSet : public Template
    {
    public:
        virtual void CopyFrom(const Template& other);

        uint8_t  diffuse[8]; // 0x20
        uint8_t  normal[8];  // 0x28
        uint8_t  specular[8]; // 0x30
        uint32_t unk38;      // 0x38
        uint32_t unk3C;      // 0x3C
    };
};

// Copies another tint template of the same slot group, including its texture paths.
void BGSCharacterTint::TextureSet::CopyFrom(const Template& base)
{
    Template::CopyFrom(base);
    const TextureSet& other = static_cast<const TextureSet&>(base);
    if (GetGroup() == other.GetGroup())
    {
        slot = other.slot;
        FUN_141b41ed0(diffuse, other.diffuse);
        FUN_141b41ed0(normal, other.normal);
        FUN_141b41ed0(specular, other.specular);
        unk3C = other.unk3C;
        unk38 = other.unk38;
    }
}
}   // namespace f4m_1402a6a00

// @f4 0x1402a6ae0
namespace f4m_1402a6ae0 {
struct PluginReader;
struct StringEntry;

struct FixedString
{
    StringEntry* entry;
};

struct TextureSetData
{
    FixedString primaryTexture;
    FixedString secondaryTexture;
    FixedString tertiaryTexture;
    uint32_t blendSettings;
    uint32_t detailSettings;
};

struct TintTextureSet
{
    TextureSetData& Data()
    {
        const size_t textureDataOffset = 0x20;
        return *reinterpret_cast<TextureSetData*>(reinterpret_cast<char*>(this) + textureDataOffset);
    }

    void FUN_1402a6ae0(PluginReader* reader);
};

FixedString* FUN_141b41e70(FixedString* destination, const char* source);
void FUN_140131a50(PluginReader* reader, char* destination);
uint32_t FUN_1401316e0(PluginReader* reader);
bool FUN_140131730(PluginReader* reader);
void FUN_1401317f0(PluginReader* reader, void* destination, uint32_t size);

inline void ReadTexturePath(PluginReader* reader, char* path, FixedString& destination)
{
    FUN_140131a50(reader, path);
    FUN_141b41e70(&destination, path);
    FUN_140131730(reader);
}

void TintTextureSet::FUN_1402a6ae0(PluginReader* reader)
{
    char texturePath[260];
    ReadTexturePath(reader, texturePath, Data().primaryTexture);
    ReadTexturePath(reader, texturePath, Data().secondaryTexture);
    ReadTexturePath(reader, texturePath, Data().tertiaryTexture);

    const uint32_t blendChunk = 0x42455454;
    const uint32_t detailChunk = 0x44455454;
    if (FUN_1401316e0(reader) == blendChunk)
    {
        uint32_t settings = 0;
        FUN_1401317f0(reader, &settings, sizeof(settings));
        Data().blendSettings = settings;
        if (!FUN_140131730(reader))
            return;
    }
    if (FUN_1401316e0(reader) == detailChunk)
    {
        FUN_1401317f0(reader, &Data().detailSettings, sizeof(Data().detailSettings));
        FUN_140131730(reader);
    }
}
}   // namespace f4m_1402a6ae0

// @f4 0x1402a6e00
namespace f4m_1402a6e00 {
struct Item_1402a6e00
{
    char pad00[0x10];
    uint16_t id;
};

struct Elem_1402a6e00
{
    char pad00[0x1c];
    uint16_t id;
};

struct List_1402a6e00
{
    char pad00[0x10];
    Elem_1402a6e00** data;
    char pad18[8];
    uint32_t size;

    Elem_1402a6e00** begin() { return size == 0 ? 0 : data; }
    Elem_1402a6e00** end() { return size == 0 ? 0 : data + size; }
};

struct Ctx_1402a6e00
{
    Item_1402a6e00** head;
    uint32_t* out;
    uint32_t* cursor;
    uint32_t* count;
    Item_1402a6e00*** items;
};

// src: PC_PDB_2019 0x1402a6e00
int FUN_1402a6e00(Ctx_1402a6e00* ctx, List_1402a6e00* list)
{
    int result = 1;
    Elem_1402a6e00** it = list->begin();
    Elem_1402a6e00** last = list->end();
    for (; it != last; ++it)
    {
        Elem_1402a6e00* e = *it;
        uint16_t id = e->id;
        Item_1402a6e00** headPtr = ctx->head;
        if (headPtr[0]->id == id)
        {
            result = 0;
            *ctx->out = *ctx->cursor;
        }
        else
        {
            uint32_t idx = *ctx->cursor;
            if (idx < *ctx->count && (*ctx->items)[idx]->id == id)
                (*ctx->cursor)++;
        }
    }
    return result;
}
}   // namespace f4m_1402a6e00

// @f4 0x1402a6ec0
namespace f4m_1402a6ec0 {
// Produces the value that is appended to the collection.  src: reasoned name
extern "C" void* FUN_1402a54c0(void* description);

// A heap-backed BSTArray: the heap allocator's data and capacity followed by the element count.  src: reasoned name
struct HeapArray {
    BSTArrayHeapAllocator heap;  // 0x00
    BSTArrayBase base;           // 0x10
};

// Appends one uninitialized slot through the shared BSTArrayBase entry point.  src: reasoned name
__forceinline uint32_t AddUninitializedSlot(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator,
                                            uint32_t capacity, uint32_t itemSize)
{
    return base->AddUninitialized(const_cast<BSTArrayBase::IAllocatorFunctor&>(allocator), capacity, itemSize);
}

// Appends the value produced from the description to the array held by the context.  src: reasoned name
int CollectHeapPointer(void* context, void* description)
{
    void* value = FUN_1402a54c0(description);
    HeapArray* array = *(HeapArray**)context;

    uint32_t index = AddUninitializedSlot(&array->base,
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->heap), array->heap.capacity, 8);

    int result = 1;
    void** slot = &((void**)array->heap.data)[index];
    if (slot)
        *slot = value;

    return result;
}
}   // namespace f4m_1402a6ec0

// @f4 0x1402a6f50
namespace f4m_1402a6f50 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// The tint layers a character can wear.
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        // A tint layer of a race's template list.
        class Entry
        {
        public:
            unsigned char ucData[0x18];  // 0x00
            unsigned int eType;          // 0x18
            unsigned short usID;         // 0x1C
        };
    };

    // A tint layer applied to a character.
    class Entry
    {
    public:
        static Entry* Create(const Template::Entry& arTemplate);

        void* pVtable;               // 0x00
        const Template::Entry* pTemplate;   // 0x08
        unsigned short usID;         // 0x10
    };
};

template <class T, class A> T* begin(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data; }
template <class T, class A> T* end(BSTArray<T, A>& arArray) { return arArray.size == 0 ? 0 : (T*)arArray.data + arArray.size; }

template <>
class BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(BGSCharacterTint::Entry* const& arValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(BGSCharacterTint::Entry*));
        if (uiIndex != (unsigned int)-1)
            new (&((BGSCharacterTint::Entry**)data)[uiIndex]) BGSCharacterTint::Entry*(arValue);
    }
};

// The lambda that adds an entry for each template the character does not have yet.
struct AddMissingEntries
{
    BSContainer::ForEachResult FUN_1402a6f50(const BGSCharacterTint::Template::Entry* apTemplate) const;

    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>* pEntries;  // 0x00
    const bool* pbSkipType23;                                           // 0x08
};

// src: PC_PDB_2019 0x1402a6f50
BSContainer::ForEachResult AddMissingEntries::FUN_1402a6f50(const BGSCharacterTint::Template::Entry* apTemplate) const
{
    const unsigned short usID = apTemplate->usID;
    BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>& rEntries = *pEntries;
    BGSCharacterTint::Entry* pEntry = 0;
    for (BGSCharacterTint::Entry** pIter = begin(rEntries), **pEnd = end(rEntries); pIter != pEnd; ++pIter)
    {
        if ((*pIter)->usID == usID)
        {
            pEntry = *pIter;
            break;
        }
    }
    if (pEntry)
    {
        pEntry->pTemplate = apTemplate;
    }
    else if (!(*pbSkipType23 && apTemplate->eType == 23))
    {
        BGSCharacterTint::Entry* pNew = BGSCharacterTint::Entry::Create(*apTemplate);
        pNew->pTemplate = apTemplate;
        pEntries->push_back(pNew);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1402a6f50
