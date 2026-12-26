# Steganography

A command-line application developed using C that hides a secret file inside a BMP image and extracts it using the LSB technique.

## Features

- Encode Secret File
  - Text File (.txt)
  - C File (.c)
  - C++ File (.cpp)
- Decode Secret File
- Image Capacity Check
- Magic String Verification
- Command-Line Argument Validation

## Technologies Used

- C Programming
- Structures
- Pointers
- File Handling
- String Handling
- Bitwise Operations
- GitHub

## Project Structure

```
Image-Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── geautiful.bmp
├── secret.txt
└── README.md
```

## How to Compile

```bash
gcc main.c encode.c decode.c
           or
gcc *.c
```

## How to Run

Encoding:

```bash
./a.out -e <source.bmp> [secret.txt]

Example: ./a.out -e beautiful.bmp secret.txt
```

Decoding:

```bash
./a.out -d <stego.bmp> [output.txt]

Example: ./a.out -d stego.bmp output.txt
```

## Author

**SARAYU YALAGANDULA**

GitHub: [https://github.com/SarayuYalagandula](https://github.com/SarayuYalagandula)
