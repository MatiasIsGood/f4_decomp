// src/f4staging/f4blk_1423d0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423d4290
namespace f4m_1423d4290 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void FUN_1421aca00(Node*);
void FUN_1420c6890(Number*);
void FUN_1420c6b30(Number*);
Node* FUN_1421abe60(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* FUN_1421ab780(Text* result, const Text& suffix) const;
    Text() {}
    void FUN_1421abb80(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = FUN_1421abe60(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) FUN_1421aca00(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) FUN_1420c6b30(this);
            else FUN_1420c6890(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* FUN_142080d50(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct ColorTransform {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double alphaMultiplier, alphaOffset, blueMultiplier, blueOffset, greenMultiplier, greenOffset, redMultiplier, redOffset; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void FUN_1423d4290(Text& result);
};

void ColorTransform::FUN_1423d4290(Text& result)
{
    Text close = Literal(")");
    Number alphaOffsetValue(Size().alphaOffset);
    Formatter* alphaOffsetFormatter = Format();
    Text alphaOffsetLabel = Literal("alphaOffset=");
    Text alphaOffsetSeparator = Literal(", ");
    Number blueOffsetValue(Size().blueOffset);
    Formatter* blueOffsetFormatter = Format();
    Text blueOffsetLabel = Literal("blueOffset=");
    Text blueOffsetSeparator = Literal(", ");
    Number greenOffsetValue(Size().greenOffset);
    Formatter* greenOffsetFormatter = Format();
    Text greenOffsetLabel = Literal("greenOffset=");
    Text greenOffsetSeparator = Literal(", ");
    Number redOffsetValue(Size().redOffset);
    Formatter* redOffsetFormatter = Format();
    Text redOffsetLabel = Literal("redOffset=");
    Text redOffsetSeparator = Literal(", ");
    Number alphaMultiplierValue(Size().alphaMultiplier);
    Formatter* alphaMultiplierFormatter = Format();
    Text alphaMultiplierLabel = Literal("alphaMultiplier=");
    Text alphaMultiplierSeparator = Literal(", ");
    Number blueMultiplierValue(Size().blueMultiplier);
    Formatter* blueMultiplierFormatter = Format();
    Text blueMultiplierLabel = Literal("blueMultiplier=");
    Text blueMultiplierSeparator = Literal(", ");
    Number greenMultiplierValue(Size().greenMultiplier);
    Formatter* greenMultiplierFormatter = Format();
    Text greenMultiplierLabel = Literal("greenMultiplier=");
    Text greenMultiplierSeparator = Literal(", ");
    Number redMultiplierValue(Size().redMultiplier);
    Formatter* redMultiplierFormatter = Format();
    Text redMultiplierLabel = Literal("(redMultiplier=");
    Text alphaOffsetText;
    Text blueOffsetText;
    Text greenOffsetText;
    Text redOffsetText;
    Text alphaMultiplierText;
    Text blueMultiplierText;
    Text greenMultiplierText;
    Text redMultiplierText;
    Text redMultiplierField;
    Text greenMultiplierStart;
    Text greenMultiplierPrefix;
    Text greenMultiplierField;
    Text blueMultiplierStart;
    Text blueMultiplierPrefix;
    Text blueMultiplierField;
    Text alphaMultiplierStart;
    Text alphaMultiplierPrefix;
    Text alphaMultiplierField;
    Text redOffsetStart;
    Text redOffsetPrefix;
    Text redOffsetField;
    Text greenOffsetStart;
    Text greenOffsetPrefix;
    Text greenOffsetField;
    Text blueOffsetStart;
    Text blueOffsetPrefix;
    Text blueOffsetField;
    Text alphaOffsetStart;
    Text alphaOffsetPrefix;
    Text alphaOffsetField;
    Text complete;
    result.FUN_1421abb80(*redMultiplierLabel.FUN_1421ab780(&redMultiplierField, *redMultiplierFormatter->FUN_142080d50(&redMultiplierText, redMultiplierValue))
        ->FUN_1421ab780(&greenMultiplierStart, greenMultiplierSeparator)
        ->FUN_1421ab780(&greenMultiplierPrefix, greenMultiplierLabel)
        ->FUN_1421ab780(&greenMultiplierField, *greenMultiplierFormatter->FUN_142080d50(&greenMultiplierText, greenMultiplierValue))
        ->FUN_1421ab780(&blueMultiplierStart, blueMultiplierSeparator)
        ->FUN_1421ab780(&blueMultiplierPrefix, blueMultiplierLabel)
        ->FUN_1421ab780(&blueMultiplierField, *blueMultiplierFormatter->FUN_142080d50(&blueMultiplierText, blueMultiplierValue))
        ->FUN_1421ab780(&alphaMultiplierStart, alphaMultiplierSeparator)
        ->FUN_1421ab780(&alphaMultiplierPrefix, alphaMultiplierLabel)
        ->FUN_1421ab780(&alphaMultiplierField, *alphaMultiplierFormatter->FUN_142080d50(&alphaMultiplierText, alphaMultiplierValue))
        ->FUN_1421ab780(&redOffsetStart, redOffsetSeparator)
        ->FUN_1421ab780(&redOffsetPrefix, redOffsetLabel)
        ->FUN_1421ab780(&redOffsetField, *redOffsetFormatter->FUN_142080d50(&redOffsetText, redOffsetValue))
        ->FUN_1421ab780(&greenOffsetStart, greenOffsetSeparator)
        ->FUN_1421ab780(&greenOffsetPrefix, greenOffsetLabel)
        ->FUN_1421ab780(&greenOffsetField, *greenOffsetFormatter->FUN_142080d50(&greenOffsetText, greenOffsetValue))
        ->FUN_1421ab780(&blueOffsetStart, blueOffsetSeparator)
        ->FUN_1421ab780(&blueOffsetPrefix, blueOffsetLabel)
        ->FUN_1421ab780(&blueOffsetField, *blueOffsetFormatter->FUN_142080d50(&blueOffsetText, blueOffsetValue))
        ->FUN_1421ab780(&alphaOffsetStart, alphaOffsetSeparator)
        ->FUN_1421ab780(&alphaOffsetPrefix, alphaOffsetLabel)
        ->FUN_1421ab780(&alphaOffsetField, *alphaOffsetFormatter->FUN_142080d50(&alphaOffsetText, alphaOffsetValue))
        ->FUN_1421ab780(&complete, close));
    complete.Release();
    alphaOffsetField.Release();
    alphaOffsetPrefix.Release();
    alphaOffsetStart.Release();
    blueOffsetField.Release();
    blueOffsetPrefix.Release();
    blueOffsetStart.Release();
    greenOffsetField.Release();
    greenOffsetPrefix.Release();
    greenOffsetStart.Release();
    redOffsetField.Release();
    redOffsetPrefix.Release();
    redOffsetStart.Release();
    alphaMultiplierField.Release();
    alphaMultiplierPrefix.Release();
    alphaMultiplierStart.Release();
    blueMultiplierField.Release();
    blueMultiplierPrefix.Release();
    blueMultiplierStart.Release();
    greenMultiplierField.Release();
    greenMultiplierPrefix.Release();
    greenMultiplierStart.Release();
    redMultiplierField.Release();
    redMultiplierLabel.Release();
    redMultiplierText.Release();
    redMultiplierValue.Release();
    greenMultiplierSeparator.Release();
    greenMultiplierLabel.Release();
    greenMultiplierText.Release();
    greenMultiplierValue.Release();
    blueMultiplierSeparator.Release();
    blueMultiplierLabel.Release();
    blueMultiplierText.Release();
    blueMultiplierValue.Release();
    alphaMultiplierSeparator.Release();
    alphaMultiplierLabel.Release();
    alphaMultiplierText.Release();
    alphaMultiplierValue.Release();
    redOffsetSeparator.Release();
    redOffsetLabel.Release();
    redOffsetText.Release();
    redOffsetValue.Release();
    greenOffsetSeparator.Release();
    greenOffsetLabel.Release();
    greenOffsetText.Release();
    greenOffsetValue.Release();
    blueOffsetSeparator.Release();
    blueOffsetLabel.Release();
    blueOffsetText.Release();
    blueOffsetValue.Release();
    alphaOffsetSeparator.Release();
    alphaOffsetLabel.Release();
    alphaOffsetText.Release();
    alphaOffsetValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4290

// @f4 0x1423d4d20
namespace f4m_1423d4d20 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void FUN_1421aca00(Node*);
void FUN_1420c6890(Number*);
void FUN_1420c6b30(Number*);
Node* FUN_1421abe60(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* FUN_1421ab780(Text* result, const Text& suffix) const;
    Text() {}
    void FUN_1421abb80(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = FUN_1421abe60(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) FUN_1421aca00(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) FUN_1420c6b30(this);
            else FUN_1420c6890(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* FUN_142080d50(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Matrix {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double a, b, c, d, tx, ty; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void FUN_1423d4d20(Text& result);
};

void Matrix::FUN_1423d4d20(Text& result)
{
    Text close = Literal(")");
    Number tyValue(Size().ty);
    Formatter* tyFormatter = Format();
    Text tyLabel = Literal("ty=");
    Text tySeparator = Literal(", ");
    Number txValue(Size().tx);
    Formatter* txFormatter = Format();
    Text txLabel = Literal("tx=");
    Text txSeparator = Literal(", ");
    Number dValue(Size().d);
    Formatter* dFormatter = Format();
    Text dLabel = Literal("d=");
    Text dSeparator = Literal(", ");
    Number cValue(Size().c);
    Formatter* cFormatter = Format();
    Text cLabel = Literal("c=");
    Text cSeparator = Literal(", ");
    Number bValue(Size().b);
    Formatter* bFormatter = Format();
    Text bLabel = Literal("b=");
    Text bSeparator = Literal(", ");
    Number aValue(Size().a);
    Formatter* aFormatter = Format();
    Text aLabel = Literal("(a=");
    Text tyText;
    Text txText;
    Text dText;
    Text cText;
    Text bText;
    Text aText;
    Text aField;
    Text bStart;
    Text bPrefix;
    Text bField;
    Text cStart;
    Text cPrefix;
    Text cField;
    Text dStart;
    Text dPrefix;
    Text dField;
    Text txStart;
    Text txPrefix;
    Text txField;
    Text tyStart;
    Text tyPrefix;
    Text tyField;
    Text complete;
    result.FUN_1421abb80(*aLabel.FUN_1421ab780(&aField, *aFormatter->FUN_142080d50(&aText, aValue))
        ->FUN_1421ab780(&bStart, bSeparator)
        ->FUN_1421ab780(&bPrefix, bLabel)
        ->FUN_1421ab780(&bField, *bFormatter->FUN_142080d50(&bText, bValue))
        ->FUN_1421ab780(&cStart, cSeparator)
        ->FUN_1421ab780(&cPrefix, cLabel)
        ->FUN_1421ab780(&cField, *cFormatter->FUN_142080d50(&cText, cValue))
        ->FUN_1421ab780(&dStart, dSeparator)
        ->FUN_1421ab780(&dPrefix, dLabel)
        ->FUN_1421ab780(&dField, *dFormatter->FUN_142080d50(&dText, dValue))
        ->FUN_1421ab780(&txStart, txSeparator)
        ->FUN_1421ab780(&txPrefix, txLabel)
        ->FUN_1421ab780(&txField, *txFormatter->FUN_142080d50(&txText, txValue))
        ->FUN_1421ab780(&tyStart, tySeparator)
        ->FUN_1421ab780(&tyPrefix, tyLabel)
        ->FUN_1421ab780(&tyField, *tyFormatter->FUN_142080d50(&tyText, tyValue))
        ->FUN_1421ab780(&complete, close));
    complete.Release();
    tyField.Release();
    tyPrefix.Release();
    tyStart.Release();
    txField.Release();
    txPrefix.Release();
    txStart.Release();
    dField.Release();
    dPrefix.Release();
    dStart.Release();
    cField.Release();
    cPrefix.Release();
    cStart.Release();
    bField.Release();
    bPrefix.Release();
    bStart.Release();
    aField.Release();
    aLabel.Release();
    aText.Release();
    aValue.Release();
    bSeparator.Release();
    bLabel.Release();
    bText.Release();
    bValue.Release();
    cSeparator.Release();
    cLabel.Release();
    cText.Release();
    cValue.Release();
    dSeparator.Release();
    dLabel.Release();
    dText.Release();
    dValue.Release();
    txSeparator.Release();
    txLabel.Release();
    txText.Release();
    txValue.Release();
    tySeparator.Release();
    tyLabel.Release();
    tyText.Release();
    tyValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4d20
