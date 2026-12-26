#include "encode.h"
#include "common.h"								

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

Status encode_byte_to_lsb(char data, char *buffer_8)
{
    for (int i = 0; i < 8; i++)
    {
        buffer_8[i] = (data >> (7 - i)) & 1;
    }

    return success;
}

Status encode_4byte_to_lsb(int data, char *buffer_32)
{
    for (int i = 0; i < 32; i++)
    {
        buffer_32[i] = (data >> (31 - i)) & 1;
    }

    return success;
}

Status get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    unsigned long int size = ftell(fptr);
    rewind(fptr);
    return size;
}

unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: success or failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    printf("Opening required files\n");
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "r");

    if (encInfo->src_image_fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return failure;
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "r");

    if (encInfo->secret_fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return failure;
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "w");

    if (encInfo->output_image_fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);

        return failure;
    }

    printf("Opened %s\n", encInfo->src_image_fname);
    printf("Opened %s\n", encInfo->secret_fname);
    printf("Opened %s\n", encInfo->output_image_fname);

    printf("Done\n");
    return success;
}
Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if(strchr(argv[2],'.') != NULL)
    {
        if(strstr(argv[2],".bmp") != NULL)
        {
            encInfo->src_image_fname = argv[2];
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
    if(strchr(argv[3],'.') != NULL)
    {
        char *ext=strchr(argv[3],'.');
        if(strstr(argv[3],".txt") != NULL ||
                strstr(argv[3],".c") != NULL ||
                strstr(argv[3],".cpp") != NULL)
        {
            encInfo->secret_fname = argv[3];
            strcpy(encInfo->secret_extn,ext);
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

    // 3. Destination image validation(argv[4])
    if(argv[4] == NULL)
    {
        encInfo->output_image_fname = "stego.bmp";
    }
    else if(strchr(argv[4],'.') == NULL)
    {
        static char name[100];
        snprintf(name, sizeof(name), "%s", argv[4]);
        encInfo->output_image_fname = name;
    }
    else if(strstr(argv[4],".bmp") != NULL)
    {
        encInfo->output_image_fname = argv[4];
    }
    else
    {
        return failure;
    }

    printf("Src file is .bmp\n");
    return success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    printf("Checking for %s capacity to handle %s\n", encInfo->src_image_fname, encInfo->output_image_fname);
    unsigned int size_secret_file, image_capacity, needed;

    // Get the size of secret file
    fseek(encInfo->secret_fptr, 0, SEEK_END);
    size_secret_file = ftell(encInfo->secret_fptr);
    rewind(encInfo->secret_fptr);
    printf("Checking for %s size\n", encInfo->secret_fname);
    if (size_secret_file > 0)
    {
        printf("Done. Not Empty\n");
    }

    // Get the maximum bytes that can be encoded in the image
    image_capacity = get_image_size_for_bmp(encInfo->src_image_fptr);

    // magic string + extn size (4) + extn + file size (4) + file data, 8 image bytes for each
    needed = (strlen(MAGIC_STRING) + 4 + strlen(encInfo->secret_extn) + 4 + size_secret_file) * 8;

    if (image_capacity < needed)
    {
        return failure;
    }

    printf("Done. Found OK\n");
    return success;
}

Status copy_bmp_header(EncodeInfo *encInfo)
{
    printf("## Encoding Procedure Started ##\n");
    printf("Copying Image Header\n");
    // Copy the BMP header from source image to output image
    unsigned char header[54];
    fseek(encInfo->src_image_fptr, 0, SEEK_SET);
    fread(header, sizeof(unsigned char), 54, encInfo->src_image_fptr);
    fwrite(header, sizeof(unsigned char), 54, encInfo->output_image_fptr);

    printf("Done\n");
    return success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("Encoding Magic String Signature\n");
    char image_buffer[8];

    for (size_t i = 0; i < strlen(magic_string); i++)
    {
        if (fread(image_buffer, 1, 8, encInfo->src_image_fptr) != 8)
        {
            return failure;
        }

        encode_byte_to_lsb(magic_string[i], image_buffer);

        fwrite(image_buffer, 1, 8, encInfo->output_image_fptr);
    }

    printf("Done\n");
    return success;
}

Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    printf("Encoding %s File Extension\n", encInfo->secret_fname);
    char image_buffer[8];
    char size_buffer[32];

    // Encode the size of the secret file extension
    int extn_size = strlen(encInfo->secret_extn);
    if (fread(size_buffer, 1, 32, encInfo->src_image_fptr) != 32)
    {
        return failure;
    }
    encode_4byte_to_lsb(extn_size, size_buffer);
    fwrite(size_buffer, 1, 32, encInfo->output_image_fptr);

    // Encode the secret file extension
    for (int i = 0; i < extn_size; i++)
    {
        if (fread(image_buffer, 1, 8, encInfo->src_image_fptr) != 8)
        {
            return failure;
        }
        encode_byte_to_lsb(encInfo->secret_extn[i], image_buffer);
        fwrite(image_buffer, 1, 8, encInfo->output_image_fptr);
    }

    printf("Done\n");
    return success;
}

Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    printf("Copying Left Over Data\n");
    unsigned char buffer[1024];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), encInfo->src_image_fptr)) > 0)
    {
        fwrite(buffer, 1, bytes_read, encInfo->output_image_fptr);
    }

    printf("Done\n");
    return success;
}

Status encode_secret_file_size(EncodeInfo *encInfo)
{
    printf("Encoding %s File Size\n", encInfo->secret_fname);
    char size_buffer[32];

    fseek(encInfo->secret_fptr, 0, SEEK_END);
    int size = ftell(encInfo->secret_fptr);
    rewind(encInfo->secret_fptr);

    if (fread(size_buffer, 1, 32, encInfo->src_image_fptr) != 32)
    {
        return failure;
    }
    encode_4byte_to_lsb(size, size_buffer);
    fwrite(size_buffer, 1, 32, encInfo->output_image_fptr);

    printf("Done\n");
    return success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("Encoding %s File Data\n", encInfo->secret_fname);
    char image_buffer[8];
    unsigned char secret_byte;

    while (fread(&secret_byte, 1, 1, encInfo->secret_fptr) == 1)
    {
        if (fread(image_buffer, 1, 8, encInfo->src_image_fptr) != 8)
        {
            return failure;
        }

        encode_byte_to_lsb(secret_byte, image_buffer);

        fwrite(image_buffer, 1, 8, encInfo->output_image_fptr);
    }

    printf("Done\n");
    return success;
}

Status do_encoding(char *argv[],EncodeInfo *encInfo)
{
    if(validate_encode_args(argv, encInfo) == failure)
    {
        printf("Error: Please Enter Valid File Name\n");
        return failure;
    }
    else if(open_files(encInfo) == failure)
    {
        printf("Error: Unable to open files\n");
        return failure;
    }
    else if(check_capacity(encInfo) == failure)
    {
        printf("Error: Insufficient Capacity in Image\n");
        return failure;
    }
    else if(copy_bmp_header(encInfo) == failure)
    {
        printf("Error: Unable to copy BMP Header\n");
        return failure;
    }
    else if(encode_magic_string(MAGIC_STRING,encInfo) == failure)
    {
        printf("Error: Unable to Encode Magic String\n");
        return failure;
    }
    else if(encode_secret_file_extn(encInfo) == failure)
    {
        printf("Error: Unable to Encode Secret File Extension\n");
        return failure;
    }
    else if(encode_secret_file_size(encInfo) == failure)
    {
        printf("Error: Unable to Encode Secret File Size\n");
        return failure;
    }
    else if(encode_secret_file_data(encInfo) == failure)
    {
        printf("Error: Unable to Encode Secret File Data\n");
        return failure;
    }
    else if(copy_remaining_img_data(encInfo) == failure)
    {
        printf("Error: Unable to copy remaining image data\n");
        return failure;
    }
    else
    {
        printf("Encoding Successful!\n");
        return success;
    }
}
