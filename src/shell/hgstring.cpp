#include <cstring>

#include "hgstring.h"

/* FUNCTION: HGSHELL 0x100242d0 */
HgString::HgString()
{
    capacity = -1;
    bytes = 0;
    length = 0;
    text = nullptr;
}

/* FUNCTION: HGSHELL 0x10024305 */
HgString::HgString(const HgString &other)
{
    int i;

    capacity = other.capacity;
    bytes = other.bytes;
    length = other.length;
    if (other.text == nullptr) {
        text = nullptr;
    } else {
        text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        for (i = 0; i < other.length; i++)
            text[i] = other.text[i];
        text[i] = 0;
    }
}

/* FUNCTION: HGSHELL 0x100243ad */
HgString::HgString(const HgString *other)
{
    int i;

    if (other == nullptr) {
        capacity = -1;
        bytes = 0;
        length = 0;
        text = nullptr;
        return;
    }
    capacity = other->capacity;
    bytes = other->bytes;
    length = other->length;
    if (other->text == nullptr) {
        text = nullptr;
    } else {
        text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        for (i = 0; i < other->length; i++)
            text[i] = other->text[i];
        text[i] = 0;
    }
}

/* FUNCTION: HGSHELL 0x10024488 */
HgString::HgString(char c)
{
    capacity = 1;
    bytes = 1;
    length = 1;
    text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
    text[0] = (uint16_t)(int16_t)c;
    text[1] = 0;
}

/*
 * FUNCTION: HGSHELL 0x100245c6
 * Languages 0, 5 and 6 are single-byte; the others read a byte with the top bit set as the first of a double-byte
 * character (first byte in the high half).
 */
HgString::HgString(const char *src, int language)
{
    int i;
    int n;

    if (src == nullptr) {
        capacity = -1;
        bytes = 0;
        length = 0;
        text = nullptr;
    } else if (language == 0 || (4 < language && language < 7)) {
        bytes = 0;
        while (src[bytes] != '\0')
            bytes++;
        length = bytes;
        capacity = length;
        text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        for (i = 0; i < bytes; i++)
            text[i] = (uint8_t)src[i];
        text[i] = 0;
    } else {
        bytes = 0;
        length = 0;
        while (src[bytes] != '\0') {
            if ((src[bytes] & 0x80) != 0)
                bytes++;
            bytes++;
            length++;
        }
        capacity = length;
        text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        n = 0;
        /* <= : the terminator is copied too (as in the original) */
        for (i = 0; i <= bytes; i++) {
            text[n] = (uint16_t)(int16_t)src[i];
            if ((src[i] & 0x80) != 0) {
                i++;
                text[n] = (uint16_t)(text[n] << 8);
                text[n] = (uint16_t)(text[n] | (uint16_t)(int16_t)src[i]);
            }
            n++;
        }
    }
}

/* FUNCTION: HGSHELL 0x1002543f */
HgString::~HgString()
{
    if (text != nullptr)
        operator delete(text);
}

/* FUNCTION: HGSHELL 0x10025468 */
HgString &HgString::operator=(const HgString &other)
{
    int i;

    if (other.text == nullptr) {
        if (text != nullptr) {
            length = 0;
            bytes = 0;
            text[0] = 0;
        }
    } else {
        if (capacity < other.length) {
            capacity = other.capacity;
            if (text != nullptr)
                operator delete(text);
            text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        }
        bytes = other.bytes;
        length = other.length;
        for (i = 0; i <= length; i++)
            text[i] = other.text[i];
    }
    return *this;
}

/* 1.2 0x10246bf8: operator+'s scratch string, freed at exit (0x100256a5) */
static HgString g_concat;

/* FUNCTION: HGSHELL 0x1002554d */
HgString HgString::operator+(const HgString &other) const
{
    int i;
    int n;

    if (g_concat.text != nullptr)
        operator delete(g_concat.text);
    g_concat.bytes = bytes + other.bytes;
    g_concat.length = length + other.length;
    g_concat.capacity = g_concat.length;
    g_concat.text = static_cast<uint16_t *>(operator new(g_concat.length * 2 + 2));
    for (i = 0; i < length; i++)
        g_concat.text[i] = text[i];
    n = i;
    for (i = 0; i < other.length; i++)
        g_concat.text[n++] = other.text[i];
    g_concat.text[n] = 0;
    return HgString(g_concat);
}

/* FUNCTION: HGSHELL 0x100256b4: other added at the end (the buffer grown to the exact length when too small) */
HgString &HgString::operator+=(const HgString &other)
{
    int i;

    if (other.text == nullptr)
        return *this;
    if (capacity < length + other.length) {
        if (length + other.length != 0) {
            uint16_t *grown;

            capacity = length + other.length;
            grown = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
            for (i = 0; i < length; i++)
                grown[i] = text[i];
            for (i = 0; i <= other.length; i++)
                grown[length + i] = other.text[i];
            if (text != nullptr)
                operator delete(text);
            text = grown;
        }
    } else {
        for (i = 0; i <= other.length; i++)
            text[length + i] = other.text[i];
    }
    length += other.length;
    bytes += other.bytes;
    return *this;
}

/* 1.2 0x10246c30, 2000 bytes (up to 0x10247400) */
static char g_bytes[2000];

/* FUNCTION: HGSHELL 0x10026630 */
const char *HgString::ToBytes() const
{
    int n = 0;
    int i;

    if (text != nullptr) {
        for (i = 0; i < length; i++) {
            if (text[i] < 0x100) {
                g_bytes[n] = (char)text[i];
            } else {
                g_bytes[n] = (char)(text[i] >> 8);
                g_bytes[n + 1] = (char)text[i];
                n++;
            }
            n++;
        }
    }
    g_bytes[n] = 0;
    return g_bytes;
}

/* FUNCTION: HGSHELL 0x1002655e */
void HgString::ToBytes(char *out) const
{
    int n = 0;
    int i;

    if (text != nullptr) {
        for (i = 0; i < length; i++) {
            if (text[i] < 0x100) {
                out[n] = (char)text[i];
            } else {
                out[n] = (char)(text[i] >> 8);
                out[n + 1] = (char)text[i];
                n++;
            }
            n++;
        }
    }
    out[n] = 0;
}

/* FUNCTION: HGSHELL 0x10024527 */
HgString HgString::Byte(uint8_t c)
{
    HgString s;

    s.capacity = 1;
    s.bytes = 1;
    s.length = 1;
    s.text = static_cast<uint16_t *>(operator new(s.capacity * 2 + 2));
    s.text[0] = c;
    s.text[1] = 0;
    return s;
}

/* FUNCTION: HGSHELL 0x10024ac4: the digits counted, then written from the last one, the value taken again (its
 * negation for a negative value, after a '-') and divided by 10 at each digit */
HgString HgString::Number(int value)
{
    HgString s;
    int digits = 0;
    int v;
    int i;

    if (value < 1) {
        if (value < 0) {
            for (v = value; v != 0; v = v / 10)
                digits++;
            s.capacity = digits + 1;
            s.length = s.capacity;
            s.bytes = s.length;
            s.text = static_cast<uint16_t *>(operator new(s.capacity * 2 + 2));
            s.text[0] = '-';
            v = -value;
            for (i = 0; i < digits; i++) {
                s.text[digits - i] = (uint16_t)(v % 10 + 0x30);
                v = v / 10;
            }
            s.text[s.capacity] = 0;
        } else {
            s.capacity = 1;
            s.length = 1;
            s.bytes = 1;
            s.text = static_cast<uint16_t *>(operator new(s.capacity * 2 + 2));
            s.text[0] = '0';
            s.text[1] = 0;
        }
    } else {
        for (v = value; v != 0; v = v / 10)
            digits++;
        s.capacity = digits;
        s.length = digits;
        s.bytes = digits;
        s.text = static_cast<uint16_t *>(operator new(s.capacity * 2 + 2));
        v = value;
        for (i = 0; i < digits; i++) {
            s.text[digits - (i + 1)] = (uint16_t)(v % 10 + 0x30);
            v = v / 10;
        }
        s.text[s.capacity] = 0;
    }
    return s;
}

/* FUNCTION: HGSHELL 0x100259fb (1.2 built it in a shared scratch string, then copied it) */
HgString HgString::Left(int n) const
{
    HgString s;
    int i;

    if (n < 1 || text == nullptr)
        return s;
    if (n < length) {
        s.length = n;
        s.capacity = n;
        s.text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        s.bytes = 0;
        for (i = 0; i < n; i++) {
            s.text[i] = text[i];
            if (text[i] > 0xff)
                s.bytes++;
            s.bytes++;
        }
        s.text[i] = 0;
    } else {
        s.capacity = capacity;
        s.length = length;
        s.bytes = bytes;
        s.text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        for (i = 0; i <= length; i++)
            s.text[i] = text[i];
    }
    return HgString(s);
}

/* FUNCTION: HGSHELL 0x10025c0d (as Left). The terminator is copied in the loop and counted in the bytes, as in 1.2. */
HgString HgString::Right(int n) const
{
    HgString s;
    int i;
    int k = 0;

    if (n < 1 || text == nullptr)
        return s;
    if (n < length) {
        s.length = n;
        s.capacity = n;
        s.text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        s.bytes = 0;
        for (i = length - n; i <= length; i++) {
            s.text[k] = text[i];
            if (text[i] > 0xff)
                s.bytes++;
            s.bytes++;
            k++;
        }
    } else {
        s.bytes = bytes;
        s.length = length;
        s.capacity = capacity;
        s.text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        for (i = 0; i <= length; i++)
            s.text[i] = text[i];
    }
    return HgString(s);
}

/* FUNCTION: HGSHELL 0x100259a9 */
const uint16_t *HgString::CharAt(int i) const
{
    static const uint16_t none = 0;   // 1.2 0x1024743c

    if (i < length && i > -1)
        return &text[i];
    return &none;
}

/* FUNCTION: HGSHELL 0x1002581f: two empty strings (no text or no characters) are equal */
int HgString::Equals(const HgString &other) const
{
    int i;

    if (text == nullptr || length < 1)
        return other.text == nullptr || other.length == 0;
    if (length != other.length || bytes != other.bytes)
        return 0;
    for (i = 0; text[i] == other.text[i] && text[i] != 0; i++)
        ;
    return text[i] == 0;
}

/* FUNCTION: HGSHELL 0x100258e4 */
int HgString::Differs(const HgString &other) const
{
    return !Equals(other);
}

/* FUNCTION: HGSHELL 0x100261d3: length and bytes, then the characters with their 0 when there are any */
int HgString::Save(uint8_t *out) const
{
    int32_t word;

    word = length;
    memcpy(out, &word, 4);
    word = bytes;
    memcpy(out + 4, &word, 4);
    if (length == 0)
        return 8;
    memcpy(out + 8, text, length * 2 + 2);
    return length * 2 + 10;
}

/* FUNCTION: HGSHELL 0x10026241 */
int HgString::SavedSize() const
{
    if (length == 0)
        return 8;
    return length * 2 + 10;
}

/* FUNCTION: HGSHELL 0x1002609f: the old text freed; a string without characters keeps no buffer (capacity -1) */
int HgString::Load(const uint8_t *in)
{
    int32_t word;

    if (text != nullptr) {
        operator delete(text);
        text = nullptr;
    }
    memcpy(&word, in, 4);
    length = word;
    memcpy(&word, in + 4, 4);
    bytes = word;
    in += 8;
    if (length != 0) {
        capacity = length;
        text = static_cast<uint16_t *>(operator new(capacity * 2 + 2));
        memcpy(text, in, capacity * 2 + 2);
    } else {
        capacity = -1;
    }
    return capacity * 2 + 10;
}
