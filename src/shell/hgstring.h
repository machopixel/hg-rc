/*
 * The shell's text string (HGSHELL 1.2, 0x100242d0 ..): 16-bit characters, so double-byte (Japanese / Korean /
 * Chinese) text keeps one character per element. Ported as it is, including the shared scratch strings of
 * operator+ and ToBytes (not re-entrant, as in the original).
 */
#ifndef HG_SHELL_HGSTRING_H
#define HG_SHELL_HGSTRING_H

#include <cstdint>

class HgString {
public:
    HgString();                                   // 0x100242d0
    HgString(const HgString &other);              // 0x10024305
    explicit HgString(const HgString *other);     // 0x100243ad: null gives an empty string
    explicit HgString(char c);                    // 0x10024488
    HgString(const char *text, int language);     // 0x100245c6: null gives an empty string
    ~HgString();                                  // 0x1002543f
    HgString &operator=(const HgString &other);   // 0x10025468
    HgString operator+(const HgString &other) const; // 0x1002554d
    HgString &operator+=(const HgString &other);  // 0x100256b4
    /* The text as bytes, double-byte characters as two bytes, in one shared buffer (0x10026630). */
    const char *ToBytes() const;
    void ToBytes(char *out) const;                // 0x1002655e: the same into out
    static HgString Byte(uint8_t c);              // 0x10024527: one character (0 .. 255)
    static HgString Number(int value);            // 0x10024ac4: the decimal digits of value
    HgString Left(int n) const;                   // 0x100259fb: the first n characters
    HgString Right(int n) const;                  // 0x10025c0d: the last n characters
    const uint16_t *CharAt(int i) const;          // 0x100259a9: character i, or a 0 outside the string
    int Equals(const HgString &other) const;      // 0x1002581f
    int Differs(const HgString &other) const;     // 0x100258e4
    int Length() const { return length; }        // 0x100259d9
    int Bytes() const { return bytes; }          // 0x100259ea
    /* the string as a pilot file stores it: length, bytes, then (when not empty) the characters with their 0 */
    int Save(uint8_t *out) const;                 // 0x100261d3: the bytes written
    int SavedSize() const;                        // 0x10026241: the bytes Save writes
    int Load(const uint8_t *in);                  // 0x1002609f: the bytes read

    uint16_t *text;   // +0x00
    int length;       // +0x04 characters
    int bytes;        // +0x08 bytes in the source text
    int capacity;     // +0x0c characters the buffer holds; -1 for a string never given text
};

#endif
