// src/f4staging/f4blk_1410b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410bc5b0
namespace f4m_1410bc5b0 {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void FUN_1424891c0(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { FUN_1424891c0(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool FUN_142489a90(const BSFixedString& name);
bool FUN_142489a60(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool FUN_1410bc660(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* FUN_1424acdf0(void* data);
// Builds the display string for one lookup record.
BSFixedString FUN_1424890c0(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void FUN_1424891f0(BSFixedString* dest, const BSFixedString& source);

// FUN_1410bc5b0
bool FUN_1410bc5b0(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (FUN_142489a90(*name) && FUN_142489a60(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = FUN_1410bc660(*name, table, &result, context);
        const char* text = FUN_1424acdf0(result.data);
        FUN_1424891f0(out, FUN_1424890c0(&result.source, text, result.count));
        return found;
    }
    FUN_1424891f0(out, *name);
    return false;
}
}   // namespace f4m_1410bc5b0

// @f4 0x1410bc760
namespace f4m_1410bc760 {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void FUN_1424891c0(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { FUN_1424891c0(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool FUN_142489a90(const BSFixedString& name);
bool FUN_142489a60(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool FUN_1410bc810(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* FUN_1424acdf0(void* data);
// Builds the display string for one lookup record.
BSFixedString FUN_1424890c0(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void FUN_1424891f0(BSFixedString* dest, const BSFixedString& source);

// FUN_1410bc760
bool FUN_1410bc760(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (FUN_142489a90(*name) && FUN_142489a60(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = FUN_1410bc810(*name, table, &result, context);
        const char* text = FUN_1424acdf0(result.data);
        FUN_1424891f0(out, FUN_1424890c0(&result.source, text, result.count));
        return found;
    }
    FUN_1424891f0(out, *name);
    return false;
}

}   // namespace f4m_1410bc760
