#include "decode.h"
#include "common.h"	

Status decode_4byte_from_lsb(char *buffer)
{
    int data = 0;
    for (int i = 0; i < 32; i++)
    {
        data |= (buffer[i] & 1) << (31 - i);
    }
    return data;
}

Status decode_byte_from_lsb(char *buffer)
{
    unsigned char data = 0;
    for (int i = 0; i < 8; i++)
    {
        data |= (buffer[i] & 1) << (7 - i);
    }
    return data;
}

Status validate_decode_args(char *argv[], DecodeInfo *decodeInfo)
{
    if(strchr(argv[2],'.') != NULL)
    {
        if(strstr(argv[2],".bmp") != NULL)
        {
            decodeInfo->src_image_fname = argv[2];
        }
        else
        {
            return failure;
        }
    }
    else
    {
        return failure;
    }

    // 3. Destination image validation(argv[3])
    if(argv[3] == NULL)
    {
        decodeInfo->output_image_fname = "output.txt";
    }
    else
    {
        if(strchr(argv[3],'.') !=NULL)
        {
            if(strstr(argv[3],".txt") !=NULL ||
                    strstr(argv[3],".c") !=NULL ||
                    strstr(argv[3],".cpp") !=NULL)
            {
                decodeInfo->output_image_fname=argv[3];
            }
            else
            {
                return failure;
            } 
        }
        else
        {
            return failure;
        }
    }

    return success;
}

Status open_decode_files(DecodeInfo *decodeInfo)
{
    printf("Opening required files\n");
    decodeInfo->src_image_fptr = fopen(decodeInfo->src_image_fname, "rb");
    if (decodeInfo->src_image_fptr == NULL)
    {
        return failure;
    }

    decodeInfo->output_image_fptr = fopen(decodeInfo->output_image_fname, "wb");
    if (decodeInfo->output_image_fptr == NULL)
    {
        fclose(decodeInfo->src_image_fptr);
        return failure;
    }

    // skip the 54 byte BMP header
    fseek(decodeInfo->src_image_fptr, 54, SEEK_SET);

    printf("Done\n");
    return success;

}

Status decode_magic_string(const char *magic_string, DecodeInfo *decodeInfo)
{
    printf("Decoding Magic String\n");
    char buffer[8];
    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        if (fread(buffer, 1, 8, decodeInfo->src_image_fptr) != 8)
        {
            return failure;
        }

        if (decode_byte_from_lsb(buffer) != magic_string[i])
        {
            return failure;
        }
    }

    printf("Done\n");
    return success;
}

Status decode_secret_file_extn(DecodeInfo *decodeInfo)
{
    printf("Decoding Secret File Extension\n");
    char buffer[8];
    char size_buffer[32];
    int extn_size;

    // Decode the size of the secret file extension
    if (fread(size_buffer, 1, 32, decodeInfo->src_image_fptr) != 32)
    {
        return failure;
    }
    extn_size = decode_4byte_from_lsb(size_buffer);

    // Decode the secret file extension
    for (int i = 0; i < extn_size; i++)
    {
        if (fread(buffer, 1, 8, decodeInfo->src_image_fptr) != 8)
        {
            return failure;
        }
        decodeInfo->secret_extn[i] = decode_byte_from_lsb(buffer);
    }
    decodeInfo->secret_extn[extn_size] = '\0'; // Null-terminate the string

    printf("Done\n");
    return success;
}

Status decode_secret_file_data(DecodeInfo *decodeInfo)
{
    printf("Decoding Secret File Data\n");
    char buffer[8];
    char size_buffer[32];
    int file_size;
    unsigned char secret_byte;

    // Decode the size of the secret file
    if (fread(size_buffer, 1, 32, decodeInfo->src_image_fptr) != 32)
    {
        return failure;
    }
    file_size = decode_4byte_from_lsb(size_buffer);

    // Decode exactly file_size bytes
    for (int i = 0; i < file_size; i++)
    {
        if (fread(buffer, 1, 8, decodeInfo->src_image_fptr) != 8)
        {
            return failure;
        }
        secret_byte = decode_byte_from_lsb(buffer);
        fwrite(&secret_byte, 1, 1, decodeInfo->output_image_fptr);
    }

    printf("Done\n");
    return success;
}

Status do_decoding(char *argv[], DecodeInfo *decodeInfo)
{
    if(validate_decode_args(argv, decodeInfo) == failure)
    {
        printf("Error: Please Enter Valid File Name\n");
        return failure;
    }
    else if(open_decode_files(decodeInfo) == failure)
    {
        printf("Error: Unable to open files\n");
        return failure;
    }
    else if(decode_magic_string(MAGIC_STRING, decodeInfo) == failure)
    {
        printf("Error: Magic String not found. Not a valid stego image.\n");
        return failure;
    }
    else if(decode_secret_file_extn(decodeInfo) == failure)
    {
        printf("Error: Unable to Decode Secret File Extension\n");
        return failure;
    }
    else if(decode_secret_file_data(decodeInfo) == failure)
    {
        printf("Error: Unable to Decode Secret File Data\n");
        return failure;
    }
    else
    {
        printf("Decoding Successful!\n");
        return success;
    }
}
