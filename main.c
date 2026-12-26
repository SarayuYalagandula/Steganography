/*
NAME : SARAYU YALAGANDULA
START DATE: 16-12-2026 TO END DATE: 26-12-2026
PROJECT NAME: IMAGE STEGANOGRAPHY
PROJECT DESCRIPTION: Developed a command-line Image Steganography application using C to hide a secret file inside a BMP image and extract it using the LSB technique. Implemented command-line argument validation, image capacity checking, magic string verification, and encoding and decoding of the file extension, file size and file data.
Technologies: C, Structures, Pointers, Arrays, Strings, Functions, Bitwise Operations, File Handling, Command-Line Arguments.
*/
#include "common.h"
#include "encode.h"
#include "decode.h"

Opr_type check_operation(char *argv)
{
    if (!strcmp(argv, "-e"))
        return encode;
    else if (!strcmp(argv, "-d"))
        return decode;
    else
        return unsupported;
}

int main(int argc, char *argv[])
{
    EncodeInfo encoInfo;
    DecodeInfo decodeInfo;

    if (argc < 2)
    {
        printf("Use:\n./a.out -e <src.bmp> <secret.txt>\n");
        printf("./a.out -d <stego.bmp>\n");
        return 0;
    }

    int opr = check_operation(argv[1]);

    if( opr == encode )
    {
        if( argc < 4 || argc > 5 )
        {
            // print -> Error + usage msg
            printf("Error: Enter valid CLA\n");
            return 0;
        }
        else
        {
            do_encoding(argv, &encoInfo);
        }

    }
    else if( opr == decode )
    {
        if( argc < 3 || argc > 4 )
        {
            // print -> Error + usage msg
            printf("Error: Enter valid CLA\n");
            return 0;
        }
        else
        {
            do_decoding(argv, &decodeInfo);
        }
    }
    else
    {
        printf("Invalid option. Use -e or -d\n");
    }
    return 0;
}
