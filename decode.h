#ifndef DECODE_H
#define DECODE_H
#include "common.h"

typedef struct DecodeInfo
{
    /* Source Image info */
    char *src_image_fname;  // => Store the Src_Image_fname
    FILE *src_image_fptr;   // => File pointer for src_image

    /* Secret File Info */
    char secret_extn[7];   // => Store the secret file extn
    int secret_extn_size;  // => Store the secret file extn size

    /* Stego Image Info */
    char *output_image_fname;   // => Store the Output_img_fname
    FILE *output_image_fptr;    // => File pointer for output_Img

} DecodeInfo;

Opr_type check_operation(char *option);

Status validate_decode_args(char *argv[], DecodeInfo *decodeInfo);

Status do_decoding(char *argv[], DecodeInfo *decodeInfo);

Status open_decode_files(DecodeInfo *decodeInfo);

Status decode_magic_string(const char *magic_string, DecodeInfo *decodeInfo);

Status decode_secret_file_extn(DecodeInfo *decodeInfo);

Status decode_secret_file_data(DecodeInfo *decodeInfo);

Status decode_4byte_from_lsb(char *buffer);

Status decode_byte_from_lsb(char *buffer);

#endif
