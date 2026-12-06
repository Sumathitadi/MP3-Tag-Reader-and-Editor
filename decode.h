
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Structure to store decoding information */
typedef struct _DecodeInfo
{
    /* Input stego image */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Output file */
    char *output_fname;
    FILE *fptr_output;

} DecodeInfo;

/* Open input and output files */
Status open_files_decode(DecodeInfo *decInfo);

/* Decode one byte from image data */
Status decode_byte_from_lsb(char *data, char *byte);

/* Decode a string from image data */
Status decode_string_from_image(char *data, char *str, int size);

/* Decode an integer from image data */
Status decode_int_from_lsb(char *data, int *value);

/* Decode secret file contents */
Status decode_secret_file_data(DecodeInfo *decInfo, int size);

/* Perform the complete decoding process */
Status do_decoding(DecodeInfo *decInfo);

#endif